#include <cassert>
#include <string>
#include <cstdint> // for uint32_t
#include <format>

#include "OrderBookDB.h"
#include "DecodeManager.h"
#include "utilities.h"
#include "puma_template.h"
#include "defs.h"

using namespace std;
using namespace puma_template;

void OrderBookDB::Write()
{
	WriteChannelTable();
	WriteInstrumentsTable();
	WriteMDSnapshotFullRefreshTable();
	WriteMDSnapshotEntryTable();
	WriteMDIncRefreshTable();
	WriteMDIncrRefreshEntryTable();
}


void OrderBookDB::AddInstrument(uint32_t channelID, const mfast::message_cref& ref)
{
	MDSecurityList_155_cref SecRef = (MDSecurityList_155_cref)ref;

	MDSecurityList_155_cref::RelatedSym_cref rs = SecRef.get_RelatedSym();

	size_t sz = rs.size();

	rcdInstrument rcd;
	rcd.ChannelID = channelID;

	for (size_t i= 0; i < sz; i++)
	{		
		rcd.ID = get_id();
		rcd.SecurityID = rs[i].get_SecurityID().value();
		rcd.Symbol = (string)rs[i].get_Symbol().value();
			
		tblInstruments.push_back(rcd);
	}

}

void OrderBookDB::AddSnapshot(uint32_t channelID, const mfast::message_cref& ref)
{

		MDSnapshotFullRefresh_153_cref SnapRef = (MDSnapshotFullRefresh_153_cref)ref;
		
		rcdMDSnapshotFullRefresh mdfr;

		mdfr.ID = get_id();
		mdfr.ChannelID = channelID;
		mdfr.SecurityID = SnapRef.get_SecurityID().value();
		mdfr.MsgSeqNum = SnapRef.get_MsgSeqNum().value();
		mdfr.SendingTime = SnapRef.get_SendingTime().value();
		mdfr.RptSeq = SnapRef.get_RptSeq().value();

		tblMDSnapshotFullRefresh.push_back(mdfr);
		
		
		MDSnapshotFullRefresh_153_cref::MDEntries_cref me = (MDSnapshotFullRefresh_153_cref::MDEntries_cref)SnapRef.get_MDEntries();
	
			size_t sz = me.size();
				
		rcdMDSnapshotEntry r;
		r.ParentID = mdfr.ID;

		for (size_t i = 0; i < sz; i++)
		{
			string oID = (string)me[i].get_OrderID().value();    // skip messages without order ID
			if (oID.empty())
				continue;			
		
			r.ID = get_id();
			r.OrderID = oID;
			r.MDEntryType = (string)me[i].get_MDEntryType().value(); 
			r.MDEntryPx = me[i].get_MDEntryPx().present() ? me[i].get_MDEntryPx().value().convert_to<double>() : -1;			
			r.MDEntrySize = me[i].get_MDEntrySize().present() ? me[i].get_MDEntrySize().value() : -1;		
			r.MDEntryParty = GetMDEntryParty(me[i]);
			r.MDEntryPositionNo = me[i].get_MDEntryPositionNo().value();
			r.MDEntryDate = me[i].get_MDEntryDate().value();
			r.MDEntryTime = stoul((string)me[i].get_MDEntryTime().value());

			tblMDSnapshotEntries.push_back(r);	

		}

}

void OrderBookDB::AddIncremental(uint32_t channelID, const mfast::message_cref& ref)
{
	
		MDIncRefresh_152_cref IncRef = (MDIncRefresh_152_cref)ref;
		
		rcdMDIncRefresh rcdInc;

		rcdInc.ID = get_id();
		rcdInc.ChannelID = channelID;
		rcdInc.MsgSeqNum = IncRef.get_MsgSeqNum().value();
		rcdInc.SendingTime = IncRef.get_SendingTime().value();

		tblMDIncRefresh.push_back(rcdInc);
				
		
		MDIncRefresh_152_cref::MDEntries_cref me = (MDIncRefresh_152_cref::MDEntries_cref)IncRef.get_MDEntries();

		size_t sz = me.size();	
	
		rcdMDIncRefreshEntries r;
		r.ParentID = rcdInc.ID;
			
		for (int i = 0; i < sz; i++)
		{
			string oID = (string)me[i].get_OrderID().value();

			if (oID.empty())  // filter out only MDEntries with OrderID's
				continue;
			
			r.ID = get_id();
			r.MDUpdateAction = me[i].get_MDUpdateAction().value();
			r.MDEntryType = (string)me[i].get_MDEntryType().value();
			r.SecurityID = me[i].get_SecurityID().value();
			r.RptSeq = me[i].get_RptSeq().value();
			r.MDEntryPx = me[i].get_MDEntryPx().value().convert_to<double>();
			r.MDEntrySize = me[i].get_MDEntrySize().value();
			r.MDEntryDate = me[i].get_MDEntryDate().value();
			r.MDEntryTime = me[i].get_MDEntryTime().value();
			r.OrderID = oID;
			r.MDEntryParty = GetMDEntryParty(me[i]);
			r.MDEntryPositionNo = me[i].get_MDEntryPositionNo().value();
			
			tblMDIncRefreshEntries.push_back(r);
		}
}

OrderBookDB::~OrderBookDB()
{
	Release();
}

void OrderBookDB::OnMessage(uint32_t channelID, const mfast::message_cref& ref)
{
	uint32_t msgID = ref.id();

	switch (msgID)
	{
		case MDSecurityList_155_ID:
			AddInstrument(channelID, ref);
			break;
		case  MDSnapshotFullRefresh_153_ID:
			AddSnapshot(channelID, ref);
			break;
		case  MDIncRefresh_152_ID:
			AddIncremental(channelID, ref);
			break;

		default:
			break;
	}


}

void OrderBookDB::Release()
{	
	tblMDIncRefreshEntries.clear();
	tblMDIncRefresh.clear();
	tblMDIncRefreshEntries.clear();
	tblMDSnapshotFullRefresh.clear();
	tblMDSnapshotEntries.clear();
	tblInstruments.clear();
	Database::Release();
}


#define op odbcProvider
void OrderBookDB::WriteInstrumentsTable()
{
	cout << "Saving Instruments table..." << endl;
	string sql = "INSERT INTO tblInstruments (ID, ChannelID, SecurityID, Symbol) VALUES (?,?,?,?)";

	SQLRETURN rc = SQLSetConnectAttr(op.hDbc, SQL_ATTR_AUTOCOMMIT, (SQLPOINTER)SQL_AUTOCOMMIT_OFF, SQL_IS_UINTEGER);
	if (rc != SQL_SUCCESS && rc != SQL_SUCCESS_WITH_INFO)
	{
		HandleDiagnosticRecord(op.hStmt, SQL_HANDLE_STMT, rc);
		throw exception("Failed to switch AUTOCOMMIT off ");
	}

	rc = SQLPrepareA(op.hStmt, (SQLCHAR*)sql.c_str(), SQL_NTS);

	uint64_t ID;
	uint64_t chID;
	uint64_t secID;
	const int BUF_SZ = 60;
	SQLCHAR symbol[BUF_SZ];
	SQLLEN len = SQL_NTS;

	SQLBindParameter(op.hStmt, 1, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &ID, 0, 0);
	SQLBindParameter(op.hStmt, 2, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &chID, 0, 0);
	SQLBindParameter(op.hStmt, 3, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &secID, 0, 0);
	SQLBindParameter(op.hStmt, 4, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_CHAR,BUF_SZ, 0, symbol, 0, &len);

	size_t count = 0;

	size_t sz = tblInstruments.size();
	for (int i = 0; i < sz; i++)
	{

		ID = tblInstruments[i].ID;
		chID = tblInstruments[i].ChannelID;
		secID = tblInstruments[i].SecurityID;
		strcpy((char*)&symbol, tblInstruments[i].Symbol.c_str());

		rc = SQLExecute(op.hStmt);

		count++;

		if (rc != SQL_SUCCESS && rc != SQL_SUCCESS_WITH_INFO)
		{
			count--;
			HandleDiagnosticRecord(op.hStmt, SQL_HANDLE_STMT, rc);
			//string err = format("Failed to write instruments record  with SecurityID: {}", tblInstruments[i].SecurityID);
			//cout << err << endl;

			//throw exception("Failed to write instrument ID: ");
		}
	}

	rc = SQLEndTran(SQL_HANDLE_DBC, op.hDbc, SQL_COMMIT);

	SQLFreeStmt(op.hStmt, SQL_CLOSE);
	SQLFreeStmt(op.hStmt, SQL_RESET_PARAMS);

	cout << "  Discarded " << (sz - count) << " records." << endl;
}

void OrderBookDB::WriteMDSnapshotFullRefreshTable()
{
	cout << "Saving MDSnapshotFullRefresh table..." << endl;
	string sql = "INSERT INTO tblMDSnapshotFullRefresh (ID, ChannelID, SecurityID, MsgSeqNum, SendingTime, RptSeq) \
                                              VALUES (?,?,?,?,?,?)";

	SQLRETURN rc = SQLSetConnectAttr(op.hDbc, SQL_ATTR_AUTOCOMMIT, (SQLPOINTER)SQL_AUTOCOMMIT_OFF, SQL_IS_UINTEGER);
	if (rc != SQL_SUCCESS && rc != SQL_SUCCESS_WITH_INFO)
	{
		HandleDiagnosticRecord(op.hStmt, SQL_HANDLE_STMT, rc);
		throw exception("Failed to switch AUTOCOMMIT off ");
	}

	rc = SQLPrepareA(op.hStmt, (SQLCHAR*)sql.c_str(), SQL_NTS);

	uint64_t id;
	uint64_t channelID;
	uint64_t secID;	
	uint32_t MsgSeqNum;
	uint64_t SendingTime;	
	uint32_t RptSeq;

	SQLBindParameter(op.hStmt, 1, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &id, 0, 0);
	SQLBindParameter(op.hStmt, 2, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &channelID, 0, 0);
	SQLBindParameter(op.hStmt, 3, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &secID, 0, 0);
	SQLBindParameter(op.hStmt, 4, SQL_PARAM_INPUT, SQL_C_ULONG, SQL_INTEGER, 0, 0, &MsgSeqNum, 0, 0);
	SQLBindParameter(op.hStmt, 5, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &SendingTime, 0, 0);
	SQLBindParameter(op.hStmt, 6, SQL_PARAM_INPUT, SQL_C_ULONG, SQL_INTEGER, 0, 0, &RptSeq, 0, 0);

	size_t sz = tblMDSnapshotFullRefresh.size();
	size_t count = 0;

	for (int i = 0; i < sz; i++) {

		id = tblMDSnapshotFullRefresh[i].ID;
		channelID = tblMDSnapshotFullRefresh[i].ChannelID;
		secID = tblMDSnapshotFullRefresh[i].SecurityID;
		MsgSeqNum = tblMDSnapshotFullRefresh[i].MsgSeqNum;
		SendingTime = tblMDSnapshotFullRefresh[i].SendingTime;
		RptSeq = tblMDSnapshotFullRefresh[i].RptSeq;

		rc = SQLExecute(op.hStmt);
		count++;

		if (rc != SQL_SUCCESS && rc != SQL_SUCCESS_WITH_INFO)
		{
			count--;
			HandleDiagnosticRecord(op.hStmt, SQL_HANDLE_STMT, rc);
			//string err = "Failed to write MDSnapshotFullRefresh record  with ChannelID: ";
			//cout << err << tblMDSnapshotFullRefresh[i].ChannelID << "\tMsgSeqNum: " << tblMDSnapshotFullRefresh[i].MsgSeqNum << endl;
			//throw exception(err.c_str());
		}


	}
	rc = SQLEndTran(SQL_HANDLE_DBC, op.hDbc, SQL_COMMIT);

	SQLFreeStmt(op.hStmt, SQL_CLOSE);
	SQLFreeStmt(op.hStmt, SQL_RESET_PARAMS);

	cout << "  Discarded " << (sz - count) << " records." << endl;

}

void OrderBookDB::WriteMDSnapshotEntryTable()
{
	cout << "Saving MDSnapshotEntries table..." << endl;
	string sql = "INSERT INTO tblMDSnapshotEntries (ID, ParentID, MDEntryType, MDEntryPx, MDEntrySize, MDEntryDate, MDEntryTime, MDOrderID, MDEntryParty, MDEntryPositionNo) \
                                              VALUES (?,?,?,?,?,?,?,?,?,?)";

	SQLRETURN rc = SQLSetConnectAttr(op.hDbc, SQL_ATTR_AUTOCOMMIT, (SQLPOINTER)SQL_AUTOCOMMIT_OFF, SQL_IS_UINTEGER);
	if (rc != SQL_SUCCESS && rc != SQL_SUCCESS_WITH_INFO)
	{
		HandleDiagnosticRecord(op.hStmt, SQL_HANDLE_STMT, rc);
		throw exception("Failed to switch AUTOCOMMIT off ");
	}

	rc = SQLPrepareA(op.hStmt, (SQLCHAR*)sql.c_str(), SQL_NTS);

	const int BUF_SZ = 56;
	SQLLEN len SQL_NTS;


	uint64_t ID;
	uint64_t parentID;
	SQLCHAR mdEntryType[BUF_SZ];
	double mdEntryPx;
	uint64_t mdEntrySize;
	uint64_t mdEntryDate;
	uint64_t mdEntryTime;
	SQLCHAR orderID[BUF_SZ];
	SQLCHAR mdEntryParty[BUF_SZ];
	uint64_t mdEntryPositionNo;

	SQLBindParameter(op.hStmt, 1, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &ID, 0, 0);
	SQLBindParameter(op.hStmt, 2, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &parentID, 0, 0);
	SQLBindParameter(op.hStmt, 3, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_CHAR, BUF_SZ, 0, mdEntryType, 0, 0);
	SQLBindParameter(op.hStmt, 4, SQL_PARAM_INPUT, SQL_C_DOUBLE, SQL_DOUBLE, 0, 0, &mdEntryPx, 0, 0);
	SQLBindParameter(op.hStmt, 5, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &mdEntrySize, 0, 0);
	SQLBindParameter(op.hStmt, 6, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &mdEntryDate, 0, 0);
	SQLBindParameter(op.hStmt, 7, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &mdEntryTime, 0, 0);
	SQLBindParameter(op.hStmt, 8, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_CHAR, BUF_SZ, 0, orderID, 0, &len);
	SQLBindParameter(op.hStmt, 9, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_CHAR, BUF_SZ, 0, mdEntryParty, 0, &len);	
	SQLBindParameter(op.hStmt, 10, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &mdEntryPositionNo, 0, 0);


	size_t sz = tblMDSnapshotEntries.size();
	size_t count = 0;

	for (int i = 0; i < sz; i++)	{

		ID = tblMDSnapshotEntries[i].ID;
		parentID = tblMDSnapshotEntries[i].ParentID;
		strcpy((char*)mdEntryType, tblMDSnapshotEntries[i].MDEntryType.c_str());
		mdEntryPx = tblMDSnapshotEntries[i].MDEntryPx;
		mdEntrySize = tblMDSnapshotEntries[i].MDEntrySize;
		mdEntryDate = tblMDSnapshotEntries[i].MDEntryDate;
		mdEntryTime = tblMDSnapshotEntries[i].MDEntryTime;
		strcpy((char*)&orderID[0], tblMDSnapshotEntries[i].OrderID.c_str());
		strcpy((char*)&mdEntryParty[0], tblMDSnapshotEntries[i].MDEntryParty.c_str());
		mdEntryPositionNo = tblMDSnapshotEntries[i].MDEntryPositionNo;
		
		rc = SQLExecute(op.hStmt);
		
		count++;

		if (rc != SQL_SUCCESS && rc != SQL_SUCCESS_WITH_INFO)
		{
			count--;
			HandleDiagnosticRecord(op.hStmt, SQL_HANDLE_STMT, rc);
			//string err = "Failed to write snapshot record  with OrderID: ";
			//cout << err << tblMDSnapshotEntries[i].OrderID << "\tMsgSeqNum: " << tblMDSnapshotEntries[i].MsgSeqNum << endl;
			//throw exception(err.c_str());
		}


	}
	rc = SQLEndTran(SQL_HANDLE_DBC, op.hDbc, SQL_COMMIT);

	SQLFreeStmt(op.hStmt, SQL_CLOSE);
	SQLFreeStmt(op.hStmt, SQL_RESET_PARAMS);

	cout << "  Discarded " << (sz - count) << " records." << endl;
}

void OrderBookDB::WriteMDIncRefreshTable()
{
	cout << "Saving MDIncRefresh table..." << endl;
	string sql = "INSERT INTO tblMDIncRefresh (ID, ChannelID, MsgSeqNum, SendingTime) \
                                              VALUES (?,?,?,?)";

	SQLRETURN rc = SQLSetConnectAttr(op.hDbc, SQL_ATTR_AUTOCOMMIT, (SQLPOINTER)SQL_AUTOCOMMIT_OFF, SQL_IS_UINTEGER);
	if (rc != SQL_SUCCESS && rc != SQL_SUCCESS_WITH_INFO)
	{
		HandleDiagnosticRecord(op.hStmt, SQL_HANDLE_STMT, rc);
		throw exception("Failed to switch AUTOCOMMIT off ");
	}

	rc = SQLPrepareA(op.hStmt, (SQLCHAR*)sql.c_str(), SQL_NTS);

	uint64_t ID;
	uint64_t chID;
	uint32_t MsgSeqNum;
	uint64_t SendingTime;
	
	SQLBindParameter(op.hStmt, 1, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &ID, 0, 0);
	SQLBindParameter(op.hStmt, 2, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &chID, 0, 0);
	SQLBindParameter(op.hStmt, 3, SQL_PARAM_INPUT, SQL_C_ULONG, SQL_INTEGER, 0, 0, &MsgSeqNum, 0, 0);
	SQLBindParameter(op.hStmt, 4, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &SendingTime, 0, 0);
	
	size_t sz = tblMDIncRefresh.size();
	size_t count = 0;

	for (int i = 0; i < sz; i++) {

		ID = tblMDIncRefresh[i].ID;
		chID = tblMDIncRefresh[i].ChannelID;
		MsgSeqNum = tblMDIncRefresh[i].MsgSeqNum;
		SendingTime = tblMDIncRefresh[i].SendingTime;
		
		rc = SQLExecute(op.hStmt);
		count++;

		if (rc != SQL_SUCCESS && rc != SQL_SUCCESS_WITH_INFO)
		{
			count--;
			HandleDiagnosticRecord(op.hStmt, SQL_HANDLE_STMT, rc);
			//string err = "Failed to write MDSnapshotFullRefresh record  with ChannelID: ";
			//cout << err << tblMDSnapshotFullRefresh[i].ChannelID << "\tMsgSeqNum: " << tblMDSnapshotFullRefresh[i].MsgSeqNum << endl;
			//throw exception(err.c_str());
		}


	}
	rc = SQLEndTran(SQL_HANDLE_DBC, op.hDbc, SQL_COMMIT);

	SQLFreeStmt(op.hStmt, SQL_CLOSE);
	SQLFreeStmt(op.hStmt, SQL_RESET_PARAMS);

	cout << "  Discarded " << (sz - count) << " records." << endl;


}

void OrderBookDB::WriteMDIncrRefreshEntryTable()
{
	cout << "Saving MDIncRefreshEntries table..." << endl;

	string sql = "INSERT INTO tblMDIncRefreshEntries (ID, ParentID, MDUpdateAction, MDEntryType, SecurityID, RptSeq, MDEntryPx, MDEntrySize, MDEntryDate, MDEntryTime, OrderID, MDEntryParty, MDEntryPositionNo) \
                                              VALUES (?,?,?,?,?,?,?,?,?,?,?,?,?)";

	SQLRETURN rc = SQLSetConnectAttr(op.hDbc, SQL_ATTR_AUTOCOMMIT, (SQLPOINTER)SQL_AUTOCOMMIT_OFF, SQL_IS_UINTEGER);
	if (rc != SQL_SUCCESS && rc != SQL_SUCCESS_WITH_INFO)
	{
		HandleDiagnosticRecord(op.hStmt, SQL_HANDLE_STMT, rc);
		throw exception("Failed to switch AUTOCOMMIT off ");
	}

	rc = SQLPrepareA(op.hStmt, (SQLCHAR*)sql.c_str(), SQL_NTS);

	const int BUF_SZ = 56;
	SQLLEN len = SQL_NTS;

	uint64_t ID;
	uint64_t parentID;
	uint64_t MDUpdateAction;
	SQLCHAR MDEntryType[BUF_SZ];
	uint64_t SecurityID;
	uint64_t RptSeq;	
	double MDEntryPx;
	int64_t MDEntrySize;	
	uint64_t MDEntryDate;
	uint64_t MDEntryTime;
	SQLCHAR orderID[BUF_SZ];
	SQLCHAR MDEntryParty[BUF_SZ];
	uint64_t MDEntryPositionNo;
	

	SQLBindParameter(op.hStmt, 1, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &ID, 0, 0);
	SQLBindParameter(op.hStmt, 2, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &parentID, 0, 0);
	SQLBindParameter(op.hStmt, 3, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &MDUpdateAction, 0, 0);
	SQLBindParameter(op.hStmt, 4, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_CHAR, BUF_SZ, 0, MDEntryType, 0, 0);
	SQLBindParameter(op.hStmt, 5, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &SecurityID, 0, 0);
	SQLBindParameter(op.hStmt, 6, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &RptSeq, 0, 0);
	SQLBindParameter(op.hStmt, 7, SQL_PARAM_INPUT, SQL_C_DOUBLE, SQL_DOUBLE, 0, 0, &MDEntryPx, 0, 0);
	SQLBindParameter(op.hStmt, 8, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &MDEntrySize, 0, 0);
	SQLBindParameter(op.hStmt, 9, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &MDEntryDate, 0, 0);
	SQLBindParameter(op.hStmt, 10, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &MDEntryTime, 0, 0);
	SQLBindParameter(op.hStmt, 11, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_CHAR, BUF_SZ, 0, orderID, 0, &len);
	SQLBindParameter(op.hStmt, 12, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_CHAR, BUF_SZ, 0, MDEntryParty, 0, &len);	
	SQLBindParameter(op.hStmt, 13, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &MDEntryPositionNo, 0, 0);
	

	size_t sz = tblMDIncRefreshEntries.size();
	size_t count = 0;

	for (int i = 0; i < sz; i++)
	{

		ID = tblMDIncRefreshEntries[i].ID;
		parentID = tblMDIncRefreshEntries[i].ParentID;
		MDUpdateAction = tblMDIncRefreshEntries[i].MDUpdateAction;
		strcpy((char*)MDEntryType,tblMDIncRefreshEntries[i].MDEntryType.c_str());
		SecurityID = tblMDIncRefreshEntries[i].SecurityID;
		RptSeq = tblMDIncRefreshEntries[i].RptSeq;
		MDEntryPx = tblMDIncRefreshEntries[i].MDEntryPx;
		MDEntrySize = tblMDIncRefreshEntries[i].MDEntrySize;
		MDEntryDate = tblMDIncRefreshEntries[i].MDEntryDate;
		MDEntryTime = tblMDIncRefreshEntries[i].MDEntryTime;
		strcpy((char*)orderID, tblMDIncRefreshEntries[i].OrderID.c_str());
		strcpy((char*)MDEntryParty, tblMDIncRefreshEntries[i].MDEntryParty.c_str());
		MDEntryPositionNo = tblMDIncRefreshEntries[i].MDEntryPositionNo;

		rc = SQLExecute(op.hStmt);
		
		count++;

		if (rc != SQL_SUCCESS && rc != SQL_SUCCESS_WITH_INFO)
		{
			count--;
			HandleDiagnosticRecord(op.hStmt, SQL_HANDLE_STMT, rc);
			//string err = "Failed to write incremental record  with OrderID: ";
			//cout << endl << err << tblMDIncRefreshEntries[i].OrderID << "\tMsgSeqNum: " << tblMDIncRefreshEntries[i].MsgSeqNum << endl;
			//throw exception(err.c_str());

		}

	}

	rc = SQLEndTran(SQL_HANDLE_DBC, op.hDbc, SQL_COMMIT);
	
	SQLFreeStmt(op.hStmt, SQL_CLOSE);
	SQLFreeStmt(op.hStmt, SQL_RESET_PARAMS);

	cout << "  Discarded " << (sz - count) << " records." << endl;
}

void OrderBookDB::PrintDBStatistics()
{
	uint32_t totChannels = tblChannels.size();
	uint32_t totInstruments = tblInstruments.size();
	uint32_t totMDSnapshot = tblMDSnapshotFullRefresh.size();
	uint32_t totSnapshot = tblMDSnapshotEntries.size();
	uint32_t totIncRefresh = tblMDIncRefresh.size();
	uint32_t totIncRefreshEntries = tblMDIncRefreshEntries.size();
	 

	int w = 26;
	cout << endl << "***** Database statistics (No. of records) *****" << endl;
	cout << setw(w) << left << "Channels:" << right << totChannels << endl <<
		setw(w) << left << "Instruments:" << right << totInstruments << endl <<
		setw(w) << left << "MDSnapshotFullRefresh:" << right << totMDSnapshot << endl <<
		setw(w) << left << "MDSnapshotEntries:" << right << totSnapshot << endl <<
		setw(w) << left << "MDIncRefresh:" << right << totIncRefresh << endl <<
		setw(w) << left << "MDIncRefreshEntries:" << right << totIncRefreshEntries << endl;

}