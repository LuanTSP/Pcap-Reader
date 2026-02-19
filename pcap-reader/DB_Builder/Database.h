#pragma once
#include <vector>

#include "ChannelFiles.h"
#include "ODBCProvider.h"

struct rcdChannel;

class Database
{
public:
	void Connect();
	void Close();
	void SetConnectionString(const DBFormat& dbFormat, const std::string& dbFile);
	bool isValidDBType(const DBType type);
	std::vector<uint32_t> GetChannelIDs();
	void SetChannels(std::vector<ChannelFiles>* ch) { Channels = ch; }
	void PopulateChannelTable();
	virtual void Write() {};
	virtual void Release();
	virtual void PrintDBStatistics() {};
	virtual ~Database();

protected:
	virtual void WriteChannelTable();
	
	ODBCProvider odbcProvider;
	std::vector<ChannelFiles>* Channels = nullptr;
	std::vector<rcdChannel> tblChannels;
	std::vector<uint32_t> channelsToErase;

};

struct rcdChannel // channel record
{
	uint32_t ChannelID;
	uint32_t UTCTimestamp;    // timestamp of the first message in the Instruments channel (seconds from UNIX epoch)
	std::string Instruments;
	std::string Snapshot;
	std::string Incremental;
};