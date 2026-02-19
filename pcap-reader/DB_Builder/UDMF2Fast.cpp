#include <syncstream>
#include <iostream>
#include "UDMF2Fast.h"
#include "ChannelFiles.h"

using namespace std;

void UDMF2Fast::SetParsedFiles(std::vector<pcap::PCAPParser*> parsedFiles_)
{ 
	Release();

	parsedFiles = parsedFiles_;

	for (size_t i = 0; i < parsedFiles.size(); i++)
	{
		MessageAssembler* mA = new MessageAssembler(*(parsedFiles[i]));
		msgAssemblers.push_back(mA);

	}

}

void UDMF2Fast::AssembleMessages()
{
	size_t sz = parsedFiles.size();
	assert(sz != 0 && "NO PCAP parsed files specified");

	div_t d = div(sz, MAX_THREADS);
	size_t k = 0;

	uint32_t numFiles;
	uint32_t rem = d.rem;

	int max_threads = MAX_THREADS;

	if (d.quot == 0)
	{

		Threads[0] = thread(&UDMF2Fast::ReadThread, this, k, d.rem);
		Threads[0].join();
		return;
	}

	for (int i = 0; i < max_threads; i++)
	{

		if (rem != 0)
		{
			numFiles = d.quot + 1; // distrubute the remainder files over threads
			rem--;
		}
		else
			numFiles = d.quot;


		Threads[i] = thread(&UDMF2Fast::ReadThread, this, k, numFiles);
		k += numFiles;

	}

	for (int i = 0; i < max_threads; i++)
	{
		Threads[i].join();
	}



}


void UDMF2Fast::ReadThread(uint32_t start_index, uint32_t numFiles)
{
	uint32_t i = 0;	

	while (i++ < numFiles)
	{
		
		try
		{			
			msgAssemblers[start_index++]->ConvertToFast();			
		}
		catch (exception& e)
		{
			osyncstream out{ cout };
			out << e.what() << endl;
		}

	}

}


void UDMF2Fast::AssignChannelIDs(std::vector<ChannelFiles>* channelFiles)
{
	
	for (size_t i = 0; i < msgAssemblers.size(); i++)
	{
		msgAssemblers[i]->AssignChannelID(channelFiles);
	}

}

void UDMF2Fast::Release()
{
	for (size_t i = 0; i < msgAssemblers.size(); i++)
	{
		delete msgAssemblers[i];
	}

	msgAssemblers.clear();
}
