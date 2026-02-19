#pragma once

#include <string>
#include <vector>
#include <memory>
#include <cassert>
#include "pcap.h"
#include "ChannelFiles.h"

struct FastMessage
{
	const char* Msg;
	size_t MsgLen;  // message chunks may exeed uint16_t, so we need to keep the size separately;

	uint32_t getMsgSeqNum()
	{
		assert(Msg != nullptr && "FastMessage null pointer");
		return _byteswap_ulong(*(uint32_t*)&Msg[0]);
	}

};

// class for converting UDP datagrams to a sequence
// of FAST messages in the UDMF format
class MessageAssembler
{
public:
	MessageAssembler(pcap::PCAPParser& pA);
	void ConvertToFast();	
	uint32_t getMsgSeqNum(size_t msgNo);
	size_t getMessageLen(size_t msgNo);
	const std::string& getFileName() { return m_pA->getFileName(); };
	const std::vector<FastMessage>& getFastMessages() { return Messages; };
	//void SetChannels(std::vector<ChannelFiles>* chFiles) { channelFiles = chFiles; }
	uint32_t getChannelID() { return ChannelID; }
	void AssignChannelID(std::vector<ChannelFiles>* channelFiles);
	void Release();
	~MessageAssembler();	
	
private:
	std::vector<FastMessage> Messages;
	void SplitToFast(const char* ptr, size_t payLoadSize);
	void AssembleChunks(int startPayLoad);
	size_t getTotalChunkSize(int startRec);
	uint16_t getNumChunks(int msgNo);
	pcap::PCAPParser* m_pA;
	std::vector<const char*> Chunks;
	uint32_t ChannelID;
};

