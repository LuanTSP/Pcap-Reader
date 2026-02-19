#include <cstdlib>
#include <string>
#include <syncstream>

#include "utilities.h"
#include "DecodeManager.h"
#include "FASTDecoder.h"

using namespace std;


void DecodeManager::DecodeMessages()
{
	uint32_t sz = (uint32_t)msgAssemblers.size();
	assert(sz != 0 && "NO FAST messages found");

	//FASTDecoder decoder[MAX_THREADS];

	FASTDecoder decoder;

	for (uint32_t i = 0; i < sz; i++)
		decoder.Decode(*msgAssemblers[i]);

	//div_t d = div(sz, MAX_THREADS);
	//size_t start_index = 0;
	//
	//uint32_t rem = d.rem;

	//if (d.quot == 0)
	//{

	//	Threads[0] = thread(&DecodeManager::DecodeThread, this, start_index, d.rem, &decoder[0]);
	//	Threads[0].join();
	//	return;
	//}

	//uint32_t numFiles;


	//for (int i = 0; i < MAX_THREADS; i++)
	//{

	//	if (rem != 0)
	//	{
	//		numFiles = d.quot + 1; // distrubute the remainder files over the threads
	//		rem--;
	//	}
	//	else
	//		numFiles = d.quot;


	//	Threads[i] = thread(&DecodeManager::DecodeThread, this, start_index, numFiles, &decoder[i]);
	//	start_index += numFiles;

	//}

	//for (int i = 0; i < MAX_THREADS; i++)
	//{
	//	Threads[i].join();
	//}  

}

void DecodeManager::Publish(uint32_t channelID, const mfast::message_cref& ref)
{
	if (!hasMessage(ref.id()))
		return;
	
	for (int i = 0; i < callbacks.size(); i++)
		callbacks[i](channelID, ref);
}

//void DecodeManager::DecodeThread(uint32_t start_index, uint32_t numFiles, FASTDecoder* d)
//{
//	uint32_t i = 0;
//	osyncstream out{ cout };
//	
//
//	while (i++ < numFiles)
//	{
//		try
//		{
//			d->Decode(*(msgAssemblers[start_index]));
//			start_index++;
//		}
//		catch (exception& e)
//		{
//			out << e.what() << endl;
//		}
//		
//	}
//		
//	
//}

bool DecodeManager::hasMessage(uint32_t msgID)
{
	for (uint32_t i = 0; i < MAX_FILTER; i++)
		if (msgID == MsgFilter[i])
			return true;

	return false;
}

void DecodeManager::Release()
{

	//for (int i = 0; i < MAX_THREADS; i++)
	//{
	//	;
	//	
	//}

}