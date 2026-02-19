#pragma once

#include <vector>
#include <thread>
#include "pcap.h"
#include "MessageAssembler.h"




class UDMF2Fast
{
	static const uint8_t MAX_THREADS = 8;
public:
	UDMF2Fast() {};
	void SetParsedFiles(std::vector<pcap::PCAPParser*> parsedFiles);
	void AssembleMessages();
	const std::vector <MessageAssembler*>& getMessageAssemblers() {return  msgAssemblers;}
	void AssignChannelIDs(std::vector<ChannelFiles>* channelFiles);
	void Release();

protected:
	void ReadThread(uint32_t start_index, uint32_t numFiles);

private:
	std::vector <MessageAssembler*> msgAssemblers;
	std::vector<pcap::PCAPParser*> parsedFiles;
	std::thread Threads[MAX_THREADS]; 

};

