#include "MessageAssembler.h"
#include "utilities.h"
#include "ChannelFiles.h"

using namespace std;

const int NO_CHUNKS_OFF = 4;	// offset to the number of chunks
const int CURR_CHUNK = 6;		// offset to the current chunk num
const int MSG_LENGTH_OFF = 8;	// offset to MsgLen
const int HEADER_SIZE = 10;


MessageAssembler::MessageAssembler(pcap::PCAPParser& pA) 
{
	m_pA = &pA;
	
}

void MessageAssembler::ConvertToFast()
{
	size_t tot = m_pA->TotalPackets();

	for (int i = 1 ; i <= tot; )
	{
		size_t size = m_pA->getPayloadSize(i) ;
		const char* ptr = m_pA->getPayload(i);

		uint16_t noChunks = _byteswap_ushort(*(uint16_t*)&ptr[NO_CHUNKS_OFF]);  // swap the byte order (litle-endian)
		FastMessage fMsg;	

		if (noChunks == 1)
		{
			uint16_t msgLen = _byteswap_ushort(*(uint16_t*)&ptr[MSG_LENGTH_OFF]);
			if ((size - HEADER_SIZE) == msgLen)
			{
				fMsg.Msg = ptr;
				fMsg.MsgLen = msgLen;
				Messages.push_back(fMsg);
			}
			else
				SplitToFast(ptr, size);
		   i++;

			continue;
		}
		else
		{
			AssembleChunks(i); 
			i += noChunks;  // skip assembled chunks

			// A rule of thumb:
			// If a sequence of chunks includes multiple messages, the last chunk is duplicated
			// 
			uint32_t sq1 = getMsgSeqNum(i);
			uint32_t sq2 = getMsgSeqNum(i - 1);
			if (sq1 == sq2)  
			{
				ptr = m_pA->getPayload(i);				// the last chunk payload
				size_t size = m_pA->getPayloadSize(i);  // the toatl chunk payload
				uint16_t msgLen = _byteswap_ushort(*(uint16_t*)&ptr[MSG_LENGTH_OFF]);  
				
				ptr += msgLen + HEADER_SIZE;   // point to the start of individual messages included in the chunk sequence
				
				size -= msgLen + HEADER_SIZE; // total size of messages

				SplitToFast(ptr, size);

				i++;
			}
			
		}

	}

}




void MessageAssembler::SplitToFast(const char* ptr, size_t payLoadSize)
{
	size_t total_size = 0;
	FastMessage fMsg;

	while (total_size != payLoadSize)
	{
		uint16_t MsgLen = _byteswap_ushort(*(uint16_t*)&ptr[MSG_LENGTH_OFF]);
		
		fMsg.Msg = ptr;
		fMsg.MsgLen = MsgLen;
		Messages.push_back(fMsg);

		uint16_t next_msg_off = MsgLen + HEADER_SIZE;		
		ptr += next_msg_off;
				
		total_size += next_msg_off;
	}

}

// record enumeration starts at 1
void MessageAssembler::AssembleChunks(int startPayload)
{
	const char* ptr = m_pA->getPayload(startPayload);
	uint16_t noChunks = _byteswap_ushort(*(uint16_t*)&ptr[NO_CHUNKS_OFF]);
	
	if (noChunks == 1)
		return; // no chunks present 

	size_t alloc_size = getTotalChunkSize(startPayload);

	char* chunks = (char*) new char[alloc_size];
	char* ptr1 = chunks;

	// copy the first chunk
	size_t sz = m_pA->getPayloadSize(startPayload);
	memcpy((void*)ptr1, ptr, sz);
	ptr1 += sz;

	for (int ch = 1; ch < noChunks; ch++)
	{
		ptr = m_pA->getPayload(++startPayload);
		ptr += HEADER_SIZE;
		sz = m_pA->getPayloadSize(startPayload) - HEADER_SIZE;
		memcpy((void*)ptr1, ptr, sz);
		ptr1 += sz;

	}
		
	FastMessage fMsg;
	fMsg.Msg = chunks;
	fMsg.MsgLen = alloc_size - HEADER_SIZE;
	
	Messages.push_back(fMsg);
	Chunks.push_back(chunks);

}



size_t MessageAssembler::getMessageLen(size_t msgNo)
{
	return Messages[msgNo].MsgLen;
}


uint32_t MessageAssembler::getMsgSeqNum(size_t msgNo)
{
	assert(msgNo > 0 && "MsgSeqNum must be greater than 0");

	const char* ptr = m_pA->getPayload(msgNo);

	return _byteswap_ulong(*(uint32_t*)ptr);
}

uint16_t MessageAssembler::getNumChunks(int msgNo)
{
	const char* ptr = m_pA->getPayload(msgNo);
	return _byteswap_ushort(*(uint16_t*)&ptr[NO_CHUNKS_OFF]);
}


size_t MessageAssembler::getTotalChunkSize(int startRec)
{
		
	size_t size = m_pA->getPayloadSize(startRec);	
	const char* ptr = m_pA->getPayload(startRec);
	uint16_t nChunks = getNumChunks(startRec);

	for (int i = 1; i < nChunks; i++)
	{
		size += m_pA->getPayloadSize(++startRec) - HEADER_SIZE;
	}

	return size;
}

void MessageAssembler::AssignChannelID(std::vector<ChannelFiles>* channelFiles)
{
	
	if (channelFiles == nullptr)
	{
		ChannelID = 0;
		return;

	}
	
	string fname = getFileName();

	for (size_t i = 0; i < channelFiles->size(); i++)
	{
		if (fname == (*channelFiles)[i].InstrumentsFile || fname == (*channelFiles)[i].SnapshotFile || fname == (*channelFiles)[i].IncrementalFile)
		{
			ChannelID = (*channelFiles)[i].ChannelID;
			return;
		}
		
	}

	ChannelID = 0;
}

void MessageAssembler::Release()
{

	m_pA->Release();	
	for (int i = 0; i < Chunks.size(); i++)
		delete[] Chunks[i];
	
	Chunks.clear();
	//channelFiles = nullptr;

}


MessageAssembler::~MessageAssembler()
{

	if (Chunks.size() == 0)
		return;

	Release();

}

