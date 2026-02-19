#pragma once

#include "ChannelFiles.h"
#include <vector>
#include <filesystem>



class Channels
{
public:
	void setFileList(std::vector<std::filesystem::path>* f);
	void setExistingChannelIDs(std::vector<uint32_t> exCh) { existChannels = exCh; }
	void CreateChannels();
	std::vector<ChannelFiles> Channels;
	void Release();

private:
	size_t getNextIndex();
	bool DoesExistFile(std::filesystem::path);
	bool CanAdd(const uint32_t id);

private:
	std::vector<std::filesystem::path>* fileList = nullptr;
	std::vector <uint32_t> existChannels;
	int* searchIndex = nullptr;
	

};

