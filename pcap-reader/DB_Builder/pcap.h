/********************************************************************
 NAME:		pcap.h
 DESCR:		Class for handling Packet CAPTure (PCAP) file format
 DATE:		13.11.24
 AUTHOR:	Copyright (C) Serge Uogintas 2024
 UPDATE:
/*******************************************************************/

#pragma once

#include <cstdint>
#include <string>
#include <vector>

namespace pcap
{
	struct PCAPHeader
	{
		uint32_t magic_number;   // magic number 
		uint16_t version_major;  // major version number 
		uint16_t version_minor;  // minor version number 
		int32_t  reserved1;      // must be zero 
		uint32_t reserved2;      // must be zero
		uint32_t snaplen;        // max length of captured packets, in octets (bytes)
		uint32_t network;        // data link type 
	};

	struct PacketRecord
	{
		// Packet Header
		uint32_t ts_sec;	// timestamp seconds (seconds that have elapsed since 1970-01-01 00:00:00 UTC)
		uint32_t ts_usec;	// timestamp microseconds (nanosecs for NANO_TIMESTAMP)
		uint32_t cap_len;	// captured size of packet in bytes (size of the packet data)
		uint32_t orig_len;	// original length of packet 

		// Packet Data
		char* PacketData;
	};

	class PCAPParser
	{

	public:
		void static GetFirstPacketHeader(const char* pcapFile, PacketRecord& pr);
		PCAPParser() {};
		~PCAPParser();
		void setFile(const std::wstring& pcapFile); 
		void readFile();
		size_t TotalPackets() const { return m_Records.size(); }
		const std::string& getFileName() const { return m_PCAPFile; };
		const PCAPHeader& getPCAPHeader() const { return m_pcapHeader; };
		inline const PacketRecord& getPacketRecord(size_t recNum) const { return m_Records.at(recNum - 1); };
		const char* getRawPacketData(size_t recNum) const { return m_Records.at(recNum - 1).PacketData; };
		const char* getPayload(size_t recNum) const;
		uint16_t getPayloadSize(size_t recNum) const;
		bool isNanoTimestamp() const;
		uint32_t getEpochTime(size_t recNum) const; // UNIX-epoch time
		uint32_t getNanoSecs(size_t recNum) const;
		void Release();

	private:
		bool isValidPCAPFile() const;		

	private:
		std::string m_PCAPFile;
		PCAPHeader m_pcapHeader = {};
		std::vector<PacketRecord> m_Records;
	
	};

}