

#include <cassert>
#include <iostream>
#include <syncstream>
#include "PCAPReader.h"



using namespace std;
using namespace pcap;


void PCAPReader::SetFiles(const std::vector<std::filesystem::path>* list)
{		
	Release();
	
	for (int i = 0; i < list->size(); i++)	{

		PCAPParser* p = new PCAPParser();
		p->setFile((*list)[i].wstring());
		ParsedFiles.push_back(p);			

	}

}

void PCAPReader::SetFiles(Channels& channels)
{

	vector<std::filesystem::path> list;
	
	for (size_t i = 0; i < channels.Channels.size(); i++)
	{
		list.push_back(channels.Channels[i].InstrumentsFile);
		list.push_back(channels.Channels[i].SnapshotFile);
		list.push_back(channels.Channels[i].IncrementalFile);
	}

	SetFiles(&list);
}



void PCAPReader::ReadPCAPFiles()
{
	size_t sz = ParsedFiles.size();
    assert(sz != 0 && "NO PCAP files specified");
	
	div_t d = div(sz, MAX_THREADS);	
	size_t k = 0;

	uint32_t numFiles;
	uint32_t rem = d.rem;

	int max_threads = MAX_THREADS;

	if (d.quot == 0)
	{

		Threads[0] = thread(&PCAPReader::ReadThread, this, k, d.rem);
		Threads[0].join();
		return;
	}

	for (int i = 0; i < max_threads; i++)
	{
		
		if(rem != 0)
		{
			numFiles = d.quot + 1; // distrubute the remainder files over threads
			rem--;
		}
		else
			numFiles = d.quot;
		

		Threads[i] = thread(&PCAPReader::ReadThread, this, k, numFiles);
		k += numFiles;
		
	}
	
	for (int i = 0; i < max_threads; i++)
	{
		Threads[i].join();	
	}
	
}

void PCAPReader::ReadThread(uint32_t start_index, uint32_t numFiles)
{
	uint32_t i = 0;
	
	while (i++ < numFiles)
	{
		//wstring s = ParsedFiles[start_index]->getFileName();
		//string fn(s.begin(), s.end());
		//out << fn << endl;
		
		try
		{
			ParsedFiles[start_index++]->readFile();
		}
		catch (exception& e)
		{
			osyncstream out{ cout };
			out << e.what() << endl;
		}
		
	}
	
}

void PCAPReader::Release()
{
	size_t sz = ParsedFiles.size();
	if (sz == 0)
		return;
	for (int i = 0; i < sz; i++)
	{
		ParsedFiles[i]->Release();
		delete ParsedFiles[i];
	}
	
	ParsedFiles.clear();
}