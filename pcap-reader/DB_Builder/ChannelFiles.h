
#pragma once
#include <string>
#include <filesystem>

class ChannelFiles
{
public:

	uint32_t ChannelID;
	uint32_t UTCTimestamp;	
	// a UMDF channel is broken into three streams
	std::filesystem::path IncrementalFile;
	std::filesystem::path InstrumentsFile; 
	std::filesystem::path SnapshotFile;
	

	void BuildFileNames(const std::string& filename);
	void BuildFileNames(const std::filesystem::path& p);
	void AssignChannelID();

private:
	bool isValidExt(const std::filesystem::path& fname);
	

};

