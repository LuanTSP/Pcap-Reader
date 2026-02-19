#pragma once

#include <vector>

#include "mfast.h"
#include "Database.h"
#include "Channels.h"
#include "ODBCProvider.h"
#include "puma_template.h"

struct rcdChannel;
struct rcdInstrument;
static struct rcdMDSnapshotFullRefresh;
struct rcdMDSnapshotEntry;
struct rcdMDIncRefresh;
struct rcdMDIncRefreshEntries;

class OrderBookDB : public Database
{
public:
	void Write() override;	
	void OnMessage(uint32_t channelID, const mfast::message_cref& ref);
	void PrintDBStatistics() override;
	void Release() override;	
	~OrderBookDB() override;

private:
	
	void AddInstrument(uint32_t channelID, const mfast::message_cref& ref);
	void AddSnapshot(uint32_t channelID, const mfast::message_cref& ref);
	void AddIncremental(uint32_t channelID, const mfast::message_cref& ref);
	
	void WriteInstrumentsTable();
	void WriteMDSnapshotFullRefreshTable();
	void WriteMDSnapshotEntryTable();
	void WriteMDIncRefreshTable();
	void WriteMDIncrRefreshEntryTable();	

	std::vector<rcdInstrument> tblInstruments;
	std::vector<rcdMDSnapshotFullRefresh> tblMDSnapshotFullRefresh;
	std::vector<rcdMDSnapshotEntry> tblMDSnapshotEntries;
	std::vector<rcdMDIncRefresh> tblMDIncRefresh;
	std::vector<rcdMDIncRefreshEntries> tblMDIncRefreshEntries;	

};


// OrderBookDB tables

struct rcdInstrument    // Instrument record
{
	uint32_t ID;
	uint32_t ChannelID;
	uint64_t SecurityID;
	std::string Symbol;
};


struct rcdMDSnapshotFullRefresh
{
	uint32_t ID;
	uint32_t ChannelID;
	uint64_t SecurityID;
	uint32_t MsgSeqNum;
	uint64_t SendingTime;
	uint32_t RptSeq;
};

struct rcdMDSnapshotEntry    // Order book record
{
	uint32_t ID;
	uint32_t ParentID;
	std::string MDEntryType;
	double MDEntryPx;
	int64_t MDEntrySize;
	uint32_t MDEntryDate;
	uint32_t MDEntryTime;
	std::string OrderID;
	std::string MDEntryParty; // Buyer or Seller
	uint32_t MDEntryPositionNo;
	
};


struct rcdMDIncRefresh
{
	uint32_t ID;
	uint32_t ChannelID;
	uint32_t MsgSeqNum;
	uint64_t SendingTime;

};

/* Update action
0 = New
1 = Change
2 = Delete
3 = Delete Thru
4 = Delete From
5 = Overlay
*/


struct rcdMDIncRefreshEntries
{
	uint32_t ID;
	uint32_t ParentID;
	uint32_t MDUpdateAction;
	std::string  MDEntryType;
	uint64_t SecurityID;
	uint32_t RptSeq;
	double MDEntryPx;
	int32_t MDEntrySize;
	uint32_t MDEntryDate;
	uint32_t MDEntryTime;
	std::string OrderID;	
	std::string MDEntryParty;
	uint32_t MDEntryPositionNo;	
};
