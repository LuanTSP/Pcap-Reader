#include <string>
#include <vector>
#include <algorithm>
#include "ChannelFiles.h"
#include "pcap.h"
#include "utilities.h"

using namespace std;
using namespace std::filesystem;


const vector<string> StreamFileName = { "INCREMENTAL", "INSTRUMENTS", "SNAPSHOT",};
const char DELIM = '_';
const string EXT = ".pcap";


bool ChannelFiles::isValidExt(const std::filesystem::path& fname)
{
	string ext = fname.extension().string();
    
	for (int i = 0; i < ext.length(); i++)
		ext[i] = tolower(ext[i]);

	return ext == EXT ? true : false;

}

void ChannelFiles::BuildFileNames(const std::filesystem::path& p)
{
	string err;

	string fileName = p.filename().string();
	
	if (!isValidExt(p))
	{
		err = "Invalid file extension\n" + fileName;
		throw exception(err.c_str());
	}

	string fname = p.stem().string();

	size_t pos = fname.find(DELIM);

	if (pos == string::npos)
	{
		err = "Invalid file naming\n" + fileName;
		throw exception(err.c_str());
	}

	string prepend = fname.substr(0, pos + 1);
	path dir = p.parent_path();

	IncrementalFile = dir / (prepend + StreamFileName[0] + EXT);
	InstrumentsFile = dir / (prepend + StreamFileName[1] + EXT);
	SnapshotFile = dir / (prepend + StreamFileName[2] + EXT);
	

	

}

void ChannelFiles::BuildFileNames(const std::string& fileName)
{

	BuildFileNames(path(fileName));	

}

void ChannelFiles::AssignChannelID()
{
	// assign the first packet timestamp in Incremental file as the channel timestamp 
	pcap::PacketRecord pR;
	pcap::PCAPParser::GetFirstPacketHeader(IncrementalFile.string().c_str(), pR);
	UTCTimestamp = pR.ts_sec;

	// make a hash based on file names without full paths
	string inst = InstrumentsFile.filename().string();
	string snap = SnapshotFile.filename().string();
	string incr = IncrementalFile.filename().string();
	string s = to_string(UTCTimestamp) + incr + inst + snap;
	ChannelID = hash_func(s.c_str());

}
