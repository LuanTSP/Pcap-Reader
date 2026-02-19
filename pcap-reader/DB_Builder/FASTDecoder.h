#pragma once

#include <memory>
#include <functional>
#include <mutex>

#include "mfast.h"
#include "MessageAssembler.h" 
#include "defs.h"


class FASTDecoder
{
  
 public:
     static std::function<void(uint32_t channelID, const mfast::message_cref&)> callback;
     static std::mutex Mutex;
 public:
	FASTDecoder();
	void Decode(MessageAssembler& mA);    
    
private:
    std::shared_ptr<mfast::fast_decoder> decoder;
   
};
