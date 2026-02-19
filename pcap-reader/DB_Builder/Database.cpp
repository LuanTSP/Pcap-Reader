#include <iostream>
#include <algorithm>
#include "Database.h"

using namespace std;

void Database::Connect()
{
	
	odbcProvider.Connect();
}

void Database::Close()
{
	
	odbcProvider.Close();

}


Database::~Database()
{
	Release();
	
}


void Database::SetConnectionString(const DBFormat& dbFormat, const std::string& dbFile)
{
	
	odbcProvider.SetConnectionString(dbFormat, dbFile);
}

bool Database::isValidDBType(const DBType type)
{

	bool ret = true;
	string query = "SELECT * FROM dbType";

	Connect();
	SQLAllocStmt(odbcProvider.hDbc, &odbcProvider.hStmt);
	SQLPrepareA(odbcProvider.hStmt, (SQLCHAR*)query.c_str(), SQL_NTS);
	SQLExecute(odbcProvider.hStmt);
	SQLFetch(odbcProvider.hStmt);
	int32_t tp;
	SQLGetData(odbcProvider.hStmt, 1, SQL_C_LONG, &tp, sizeof(tp), 0);

	if (tp != (int32_t)type)
		ret = false;

	Close();

	return ret;

}

std::vector<uint32_t> Database::GetChannelIDs()
{
	unsigned char query[] = "SELECT ChannelID FROM tblChannels";

	vector<uint32_t> id_vec;

	Connect();

	SQLAllocStmt(odbcProvider.hDbc, &odbcProvider.hStmt);
	SQLPrepareA(odbcProvider.hStmt, query, SQL_NTS);
	SQLExecute(odbcProvider.hStmt);

	SQLExecDirectA(odbcProvider.hStmt, query, SQL_NTS);
	uint64_t id;
	SQLLEN sz = sizeof(id);

	SQLBindCol(odbcProvider.hStmt, 1, SQL_C_UBIGINT, &id, 0, &sz);


	while (SQLFetch(odbcProvider.hStmt) == SQL_SUCCESS)
	{
		id_vec.push_back(id);
	}
	

	Close();

	
	return id_vec;
}


void Database::PopulateChannelTable()
{
	if (Channels == nullptr)
		throw exception("No channel files specified");

	for (size_t i = 0; i < Channels->size(); i++)
	{
		rcdChannel rcd;
		rcd.ChannelID = (*Channels)[i].ChannelID;
		rcd.UTCTimestamp = (*Channels)[i].UTCTimestamp;
		rcd.Incremental = (*Channels)[i].IncrementalFile.string();
		rcd.Instruments = (*Channels)[i].InstrumentsFile.string();
		rcd.Snapshot = (*Channels)[i].SnapshotFile.string();	

		tblChannels.push_back(rcd);

	}

}


#define op odbcProvider

void Database::WriteChannelTable()
{
	cout << endl << "Saving Channel table..." << endl;

	string sql = "INSERT INTO tblChannels (ChannelID, UTCTimestamp, Incremental, Instruments, Snapshot) VALUES(?, ?, ? , ?, ?)";

	SQLRETURN rc = SQLSetConnectAttr(op.hDbc, SQL_ATTR_AUTOCOMMIT, (SQLPOINTER)SQL_AUTOCOMMIT_OFF, SQL_IS_UINTEGER);
	if (rc != SQL_SUCCESS && rc != SQL_SUCCESS_WITH_INFO)
	{
		HandleDiagnosticRecord(op.hStmt, SQL_HANDLE_STMT, rc);
		throw exception("Failed to switch AUTOCOMMIT off ");
	}

	rc = SQLPrepareA(op.hStmt, (SQLCHAR*)sql.c_str(), SQL_NTS);

	uint64_t chID;
	uint64_t tStamp;
	const int BUF_SZ = 260;
	SQLCHAR instrFile[BUF_SZ];
	SQLCHAR snapFile[BUF_SZ];
	SQLCHAR incrFile[BUF_SZ];
	SQLLEN len = SQL_NTS;

	SQLBindParameter(op.hStmt, 1, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &chID, 0, 0);
	SQLBindParameter(op.hStmt, 2, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &tStamp, 0, 0);
	SQLBindParameter(op.hStmt, 3, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_CHAR, BUF_SZ, 0, incrFile, 0, &len);
	SQLBindParameter(op.hStmt, 4, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_CHAR, BUF_SZ, 0, instrFile, 0, &len);
	SQLBindParameter(op.hStmt, 5, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_CHAR, BUF_SZ, 0, snapFile, 0, &len);
	

	size_t sz = tblChannels.size();
	size_t count = 0;

	for (int i = 0; i < sz; i++) {

		chID = tblChannels[i].ChannelID;
		tStamp = tblChannels[i].UTCTimestamp;
		strcpy((char*)&incrFile, tblChannels[i].Incremental.c_str());
		strcpy((char*)&instrFile, tblChannels[i].Instruments.c_str());
		strcpy((char*)&snapFile, tblChannels[i].Snapshot.c_str());		

		rc = SQLExecute(op.hStmt);
		count++;

		if (rc != SQL_SUCCESS && rc != SQL_SUCCESS_WITH_INFO)
		{
			count--;
			HandleDiagnosticRecord(op.hStmt, SQL_HANDLE_STMT, rc);
			channelsToErase.push_back(chID);
			//string err = format("Failed to write channel record  with ChannelID: {}", tblChannels[i].ChannelID);
			
		}
	}

	rc = SQLEndTran(SQL_HANDLE_DBC, op.hDbc, SQL_COMMIT);


	SQLFreeStmt(op.hStmt, SQL_CLOSE);
	SQLFreeStmt(op.hStmt, SQL_RESET_PARAMS);

	cout << "  Discarded " << (sz - count) << " records." << endl;

}

void Database::Release()
{
	Channels = nullptr;
	tblChannels.clear();
}