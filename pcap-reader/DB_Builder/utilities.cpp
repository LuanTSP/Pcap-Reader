#include <random>
#include <limits>
#include "utilities.h"

using namespace std;


static std::random_device rd; // Obtain a random number from hardware
static std::mt19937 gen(rd()); // Seed the engine
static std::uniform_int_distribution<uint32_t> distrib(1, std::numeric_limits<uint32_t>::max()); // Define a distribution for




uint32_t get_id()
{
    return distrib(gen);

}

std::string GetMDEntryParty(puma_template::MDSnapshotFullRefresh_153_cref::MDEntries_element_cref me)
{
    string party = "";

    if (me.get_MDEntryBuyer().present())
        party = (string)me.get_MDEntryBuyer().value();
    else
        if (me.get_MDEntrySeller().present())
            party = (string)me.get_MDEntrySeller().value();

    return party;
}

std::string GetMDEntryParty(puma_template::MDIncRefresh_152_cref::MDEntries_element_cref me)
{

    string party = "";

    if (me.get_MDEntryBuyer().present())
        party = (string)me.get_MDEntryBuyer().value();
    else
        if (me.get_MDEntrySeller().present())
            party = (string)me.get_MDEntrySeller().value();

    return party;

}




string wstring_to_string(const wstring wstr)
{
	return string(wstr.begin(), wstr.end());

}

uint32_t hash_func(const char* str)
{
    const uint32_t FNV_PRIME = 16777619u;
    const uint32_t FNV_OFFSET = 2166136261u;

    uint32_t hash = FNV_OFFSET;

    while (*str) {
        hash ^= static_cast<uint32_t>(*str++);  // XOR with current character
        hash *= FNV_PRIME;                      // Multiply by prime number
    }

    return hash;
}

uint32_t hash_func(const std::wstring& wstr)
{
    string str(wstr.begin(), wstr.end());

    return hash_func(str.c_str());
}



//
//bool IsValidSqliteFile(const std::wstring file)
//{
//    static const int len = 16;
//    static char SQLiteSignature[len] = "SQLite format 3";
//
//    char buf[len];
//
//    ifstream fs(file, std::ios::binary);
//
//    if (fs.fail())
//    {
//        string err = "Error opening file: " + wstring_to_string(file);
//        throw exception(err.c_str());
//    }
//
//
//    fs.read(buf, len);
//    fs.close();
//
//    for (int i = 0; i < len; i++)
//        if (buf[i] != SQLiteSignature[i])
//            return false;
//    
//    return true;
//}