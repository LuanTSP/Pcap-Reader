#pragma once

#include <vector>
#include <thread>
#include <functional>

#include "MessageAssembler.h"
#include "FASTDecoder.h"

using Callback = std::function<void(uint32_t, const mfast::message_cref&)>;

class DecodeManager{
	static const uint8_t MAX_THREADS = 8;
	static  const uint32_t MAX_FILTER = 3;

public:

	DecodeManager() { FASTDecoder::callback = std::bind(&DecodeManager::Publish, this, std::placeholders::_1, std::placeholders::_2); };
	void SetDecoder(std::vector <MessageAssembler*> msgAssemblers_) { msgAssemblers = msgAssemblers_; }
	void DecodeMessages();
	void Release();
	void Subscribe(Callback callback) { callbacks.push_back(callback);}
	void UnsubscribeAll() { callbacks.clear(); }
	void Publish(uint32_t channelID, const mfast::message_cref& ref);

private:
	//void DecodeThread(uint32_t start_index, uint32_t numFiles, FASTDecoder* d);
	bool hasMessage(uint32_t msgID);

	std::vector <MessageAssembler*> msgAssemblers;
	std::thread Threads[MAX_THREADS];
	std::vector <Callback> callbacks;
	const uint32_t MsgFilter[MAX_FILTER] = { MDSecurityList_155_ID, MDSnapshotFullRefresh_153_ID, MDIncRefresh_152_ID };

	
};