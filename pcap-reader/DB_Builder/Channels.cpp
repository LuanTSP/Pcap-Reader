#include <iostream>
#include <algorithm>
#include <cassert>

#include "Channels.h"

using namespace std;
using namespace std::filesystem;


void Channels::setFileList(std::vector<std::filesystem::path>* f)
{
	
	delete[] searchIndex;
	searchIndex = nullptr;
	fileList = nullptr;

	fileList = f;
	size_t sz = fileList->size();
	
	searchIndex = new int[sz] {}; // initialise all elements to zero

}

void Channels::CreateChannels()
{
	assert(fileList->size() != 0 && "Empty file list");

	for (size_t i = 0; i != -1; i = getNextIndex())
	{
		
		ChannelFiles ch;
		path p = (*fileList)[i];
		ch.BuildFileNames(p);
		
		bool b = DoesExistFile(ch.IncrementalFile) && DoesExistFile(ch.InstrumentsFile) && DoesExistFile(ch.SnapshotFile);
		
		if (b == false)
		{
			cout << "No matching channel files found for : " << p.string() << endl;
			searchIndex[i] = 1;
		}

		else
		{
			ch.AssignChannelID();

			if(CanAdd(ch.ChannelID))
				Channels.push_back(ch);
			else
				cout << "Channel with ID = " << ch.ChannelID << " already exists or added\n";
			
		}

	}
	
}

size_t Channels::getNextIndex()
{

	size_t sz = fileList->size();
		
		for (size_t i = 0; i < sz; i++)
		{
			if (searchIndex[i] == 0)
				return i;
		}

	return size_t(-1);
}

bool Channels::DoesExistFile(std::filesystem::path p)
{

	for (size_t i = 0; i < fileList->size(); i++)
	{
		if (searchIndex[i] == 1)
			continue;

		if (p.string() == (*fileList)[i].string())
		{
			searchIndex[i] = 1;
			return true;
		}

	}

	return false;
}

bool Channels::CanAdd(const uint32_t id)
{
	bool ret1; 
	bool ret2 = true;

	auto it = std::find(existChannels.cbegin(), existChannels.cend(), id);
	ret1 = (it == existChannels.end()) ? true : false;  // can add if channelID is not in the database
	
	for (size_t i = 0; i < Channels.size(); i++)
		if (id == Channels[i].ChannelID)
		{
			ret2 = false;    // channel has already been added
			break;
		}


	return (ret1 && ret2); // add if the id is not in the database or not previously added 
}

void Channels::Release()
{
	delete [] searchIndex;
	searchIndex = nullptr;
	fileList = nullptr;
	existChannels.clear();
	Channels.clear();

}