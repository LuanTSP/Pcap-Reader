#pragma once

#include <string>
#include <windows.h>
#include <sql.h>
#include <sqlext.h>

#include "DBFormats.h"

void HandleDiagnosticRecord(SQLHANDLE hHandle, SQLSMALLINT hType, RETCODE retCode);


class ODBCProvider
{
public:
	void Connect();
	void Close();
	void SetConnectionString(const DBFormat& dbFormat, const std::string& dbFile);
	const std::string& GetConnectionString() { return connectionString; }
	SQLHENV hEnv = nullptr;    // Environment handle
	SQLHDBC hDbc = nullptr;    // Connection handle
	SQLHSTMT hStmt = nullptr;  // Statement handle


protected:
	std::string connectionString;
	std::string dbFile;
		
};

