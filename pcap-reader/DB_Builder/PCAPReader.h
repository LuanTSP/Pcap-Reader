#pragma once

#include <string>
#include <thread>
#include <filesystem>
#include "pcap.h"
#include "Channels.h"



class PCAPReader
{
	static const uint8_t MAX_THREADS = 8;
public:
	PCAPReader() {};
	void SetFiles(const std::vector<std::filesystem::path>* list); 
	void SetFiles(Channels& channels);
	void ReadPCAPFiles();
	const std::vector<pcap::PCAPParser*> GetParsedFiles() { return ParsedFiles; }
	void Release();
	
protected:
	void ReadThread(uint32_t start_index, uint32_t numFiles);

protected:
	std::vector<pcap::PCAPParser*> ParsedFiles;
	std::thread Threads[MAX_THREADS];
	
};

