#pragma once

#include <string>
#include "puma_template.h"


std::string wstring_to_string(const std::wstring wstr);
uint32_t hash_func(const char* str);
uint32_t hash_func(const std::wstring& wstr);
uint32_t get_id();

std::string GetMDEntryParty(puma_template::MDSnapshotFullRefresh_153_cref::MDEntries_element_cref me);
std::string GetMDEntryParty(puma_template::MDIncRefresh_152_cref::MDEntries_element_cref me);


//bool IsValidSqliteFile(const std::wstring file);

