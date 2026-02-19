
#pragma once

#include <string>
#include <map>

enum class DBFormat : int { Undefined = -1, SQLite, Access };
enum class DBType : int { Undefined = -1, General, OrderBook };

const std::map <DBType, std::wstring> DBTypeTemplateFile
{
	{ 
		{DBType::General, L"General"},
		{DBType::OrderBook, L"OrderBook"}
	}

};

const std::map <DBFormat, std::wstring> DBFileExt =
{
	{DBFormat::SQLite, L".sqlite"},
	{DBFormat::Access, L".accdb" }
};


const std::map <DBFormat, std::string> ConnectionStringFormat
{
	
	//{DBFormat::SQLite, "DRIVER=SQLite3 ODBC Driver;SyncPragma=NORMAL;journal_mode=WAL;Database="},
	{DBFormat::SQLite, "DRIVER=SQLite3 ODBC Driver;SyncPragma=OFF;journal_mode=MEMORY;cash_size=-16000;Database="},
	{DBFormat::Access, "Driver={Microsoft Access Driver (*.mdb, *.accdb)};UID=admin;DBQ="}
		
};


DBFormat GetDBFormatByExt(const std:: wstring& ext);


	 