

#include "puma_template.h"
#include "FASTDecoder.h"


using namespace std;
using namespace mfast;

const puma_template::templates_description* descriptions = puma_template::description();
const int SKIP_HEADER_BYTES = 10;


std::function<void(uint32_t, const mfast::message_cref&)> FASTDecoder::callback;
std::mutex FASTDecoder::Mutex;

FASTDecoder::FASTDecoder()
{

    decoder = make_shared<fast_decoder>();
    decoder->include({ descriptions });     
 
}

void FASTDecoder::Decode(MessageAssembler& mA) 
{
    const char* first;
    const char* last;
                       
    auto msg = mA.getFastMessages();

    size_t sz =msg.size();  
    uint32_t id = mA.getChannelID();
   
    for (size_t i = 0; i < sz; i++)
    {
            first = msg[i].Msg;
            first += SKIP_HEADER_BYTES;
            size_t sz1 = mA.getMessageLen(i);
            last = first + sz1; 
            message_cref ref = decoder->decode(first, last, true);           
          //  Mutex.lock();      
                callback(id, ref);
           // Mutex.unlock();

    }
   
}



