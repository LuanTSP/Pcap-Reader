#include "FileSelectorPredicates.h"

#include <string>

#include "pcap.h"

using namespace std;

//void DirectoryScanner::SetExtFilter(const std::wstring ext) // extension filter  "ext1;ext2;..."
//{
//
//	std::wstring token;
//	std::wstringstream ss(ext);
//
//
//	while (std::getline(ss, token, Delim))
//	{
//		extFilter.push_back(token);
//	}
//
//
//}

const wchar_t* PCAPFileSelectorByDate::pcapExt = L".pcap";


bool PCAPFileSelectorByDate::operator()(const std::filesystem::path& p) const
{
	wstring ext = p.extension().c_str();
	if (ext != pcapExt)
		return false;
	
	pcap::PacketRecord pR;

	string fn = p.generic_string();
	pcap::PCAPParser::GetFirstPacketHeader(fn.c_str(), pR);
	Date dt(pR.ts_sec);
	
	return  (dt >= startDate && dt <= endDate) ? true : false;

}
