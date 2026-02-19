/********************************************************************
 NAME:		pcap.h
 DESCR:		Implementation of class PCAPAnalyser
 DATE:		13.11.24
 AUTHOR:	Copyright (C) Serge Uogintas 2024
 UPDATE:
/*******************************************************************/

#include <string>
#include <fstream>
#include <format>

#include "pcap.h"
#include "utilities.h"

using namespace std;

// Magic numbers
const uint32_t	MICRO_TIMESTAMP = 0xA1B2C3D4;  // microsecond timestamp
const uint32_t	NANO_TIMESTAMP = 0xA1B23C4D;  // nanosecond timestamp
const uint32_t  PAYLOAD_SIZE_OFFSET = 38;     // offset in PacketRecord to the payload size;
const uint32_t  PAYLOAD_DATA_OFFSET = PAYLOAD_SIZE_OFFSET + 4;     // ...

void pcap::PCAPParser::readFile()
{
	ifstream  pcapFile;
	string s;
		
	pcapFile.open(m_PCAPFile, ios::binary);

	if (pcapFile.fail())
	{
		s = format("Error opening file: {}", m_PCAPFile);
		throw exception(s.c_str());
	}
	
	// read in the file header
	pcapFile.read((char*)&m_pcapHeader, sizeof(PCAPHeader));
	if (!isValidPCAPFile())
	{
		s = format("Invalid PCAP file: {}", m_PCAPFile);
		throw exception(s.c_str());
	}

	PacketRecord pc;
	streamsize sz = sizeof(PacketRecord) - sizeof(char*);
	
	while (pcapFile.read((char*)&pc, sz))
	{
		pc.PacketData = new char[pc.cap_len];

		pcapFile.read(pc.PacketData, pc.cap_len);
		if (pcapFile.fail())
		{
			//cout <<  "The capture file appears to have been cut short in the middle of a packet" << endl;
			//throw exception("The capture file appears to have been cut short in the middle of a packet");
			break;
		}
	
		m_Records.push_back(pc); 

	}

	pcapFile.close();

}

const char* pcap::PCAPParser::getPayload(size_t recNum) const
{

	char* ptr = (char*)m_Records.at(recNum - 1).PacketData;
	ptr += PAYLOAD_DATA_OFFSET;

	return ptr;
}

uint16_t pcap::PCAPParser::getPayloadSize(size_t recNum) const
{
	char* ptr = (char*)m_Records.at(recNum - 1).PacketData;
	ptr += PAYLOAD_SIZE_OFFSET;

	return std::rotr(*((uint16_t*)ptr), 8) - 8;  // convert to little-endian format

}

bool pcap::PCAPParser::isValidPCAPFile() const
{	
	return	m_pcapHeader.magic_number == MICRO_TIMESTAMP || m_pcapHeader.magic_number == NANO_TIMESTAMP;
}

void pcap::PCAPParser::Release()
{
	if(m_Records.size() == 0)
		return;
	
	for (int i = 0; i < m_Records.size(); i++)
		delete[] m_Records[i].PacketData;

	m_Records.clear();

}

bool pcap::PCAPParser::isNanoTimestamp() const
{
	return (m_pcapHeader.magic_number == NANO_TIMESTAMP) ? true : false;	

}

uint32_t pcap::PCAPParser::getEpochTime(size_t recNum) const  // number of seconds since Unix Epoch (starts on January 1st, 1970 at UTC)
{
	return getPacketRecord(recNum).ts_sec;
}

uint32_t pcap::PCAPParser::getNanoSecs(size_t recNum) const
{
	return getPacketRecord(recNum).ts_usec;

}

pcap::PCAPParser::~PCAPParser()
{
	if (m_Records.size() == 0)
		return;

	 Release();

}

void pcap::PCAPParser::GetFirstPacketHeader(const char* pcapFile, PacketRecord& pr)
{
		ifstream  ifs;
		string s;

		ifs.open(pcapFile, ios::binary);

		if (ifs.fail())
		{
			s = format("Error opening file: {}", pcapFile);
			throw exception(s.c_str());
		}

		PCAPHeader ph;
		//read in the file header
		 ifs.read((char*)&ph, sizeof(PCAPHeader));
		 if (ph.magic_number != MICRO_TIMESTAMP && ph.magic_number != NANO_TIMESTAMP)
		 {
			 s = format("Invalid PCAP file: {}", pcapFile);
			 throw exception(s.c_str());
		 }

		 // read in the first packet record
		 streamsize sz = sizeof(PacketRecord) - sizeof(char*);
		 ifs.read((char*)&pr, sz);
		 pr.PacketData = nullptr; // discard reading packet data

		 ifs.close();
}


void pcap::PCAPParser::setFile(const std::wstring& pcapFile)
{
	m_PCAPFile = wstring_to_string(pcapFile);
			
}