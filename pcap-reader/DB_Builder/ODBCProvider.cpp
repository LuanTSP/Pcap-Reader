
#include "ODBCProvider.h"

#include <iostream>
#include <format>

using namespace std;

void HandleDiagnosticRecord(SQLHANDLE hHandle, SQLSMALLINT hType, RETCODE retCode)
{
    SQLSMALLINT iRec = 0;
    SQLINTEGER iError;
    SQLCHAR szMessage[1000];
    SQLCHAR szState[SQL_SQLSTATE_SIZE + 1];
  
    while (SQLGetDiagRecA(hType, hHandle, ++iRec, szState, &iError, szMessage, (SQLSMALLINT)(sizeof(szMessage) / sizeof(CHAR)), NULL) == SQL_SUCCESS)
    {
        cout << "State: " << szState << endl <<
                 "Error: " << szMessage << endl <<
                 "Error code: " << iError << endl;
    }
   
}

void ODBCProvider::SetConnectionString(const DBFormat& dbFormat, const std::string& dbFile_)
{
	auto it = ConnectionStringFormat.find(dbFormat);

	if (it == ConnectionStringFormat.end())
		throw std::exception("Database format not found");

     dbFile = dbFile_;
     connectionString = it->second + dbFile;

}



void ODBCProvider::Connect()
{ 

   
    // Allocate environment handle
    SQLRETURN retCode = SQLAllocHandle(SQL_HANDLE_ENV, SQL_NULL_HANDLE, &hEnv);

    if (retCode != SQL_SUCCESS && retCode != SQL_SUCCESS_WITH_INFO)
        throw exception("Failed to allocate environment handle");

    // Set ODBC version
    SQLSetEnvAttr(hEnv, SQL_ATTR_ODBC_VERSION, (SQLPOINTER)SQL_OV_ODBC3, 0);

    // Allocate connection handle
    retCode = SQLAllocHandle(SQL_HANDLE_DBC, hEnv, &hDbc);
    if (retCode != SQL_SUCCESS && retCode != SQL_SUCCESS_WITH_INFO)
    {
        SQLFreeHandle(SQL_HANDLE_ENV, hEnv);
        throw exception("Failed to allocate connection handle");
    }


    retCode = SQLDriverConnectA(hDbc, NULL, (SQLCHAR*)connectionString.c_str(), SQL_NTS, NULL, 0, NULL, SQL_DRIVER_NOPROMPT);
    if (retCode != SQL_SUCCESS && retCode != SQL_SUCCESS_WITH_INFO)
    {
        HandleDiagnosticRecord(hDbc, SQL_HANDLE_DBC, retCode);
        SQLFreeHandle(SQL_HANDLE_DBC, hDbc);
        SQLFreeHandle(SQL_HANDLE_ENV, hEnv);
        throw exception("Failed to connect to database\n");
    }

    // Allocate statement handle
    retCode = SQLAllocHandle(SQL_HANDLE_STMT, hDbc, &hStmt);
    if (retCode != SQL_SUCCESS && retCode != SQL_SUCCESS_WITH_INFO)
    {
        HandleDiagnosticRecord(hStmt, SQL_HANDLE_STMT, retCode);
        SQLFreeHandle(SQL_HANDLE_DBC, hDbc);
        SQLFreeHandle(SQL_HANDLE_ENV, hEnv);
        throw exception("Failed to allocate statement handle");
    }

};

void ODBCProvider::Close()
{
    SQLFreeHandle(SQL_HANDLE_STMT, hStmt);
    SQLDisconnect(hDbc);
    SQLFreeHandle(SQL_HANDLE_DBC, hDbc);
    SQLFreeHandle(SQL_HANDLE_ENV, hEnv);

};
