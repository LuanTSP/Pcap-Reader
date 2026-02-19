// MainDlg.h : interface of the CMainDlg class
//
/////////////////////////////////////////////////////////////////////////////

#pragma once

#include <filesystem>

#define _WTL_USE_CSTRING

#include <atlbase.h>
#include <atlapp.h> 
#include <atldlgs.h>
#include <atlddx.h>
#include <atlwin.h>
#include <atlctrls.h>

#include "resource.h"
#include "Date.h"
#include "DBFormats.h"
#include "DirectoryScanner.h"
#include "PCAPReader.h"
#include "Channels.h"
#include "UDMF2Fast.h"
#include "DecodeManager.h"
#include "GeneralDB.h"
#include "OrderBookDB.h"


class CMainDlg : public CDialogImpl<CMainDlg>, public CWinDataExchange<CMainDlg>
{
public:
	static const std::wstring DBTemplateDir;
	static const std::wstring OrderBookSQLiteTemplate;
	static const std::wstring OrderBookAccessTemplate;

public:
	enum { IDD = IDD_MAINDLG };

	BEGIN_MSG_MAP(CMainDlg)
		MESSAGE_HANDLER(WM_INITDIALOG, OnInitDialog)
		COMMAND_ID_HANDLER(IDCANCEL, OnCancel)
		COMMAND_HANDLER(IDC_BUTTON_PCAP_DIRECTORY, BN_CLICKED, OnBnClickedPcapDirectory)
		COMMAND_HANDLER(IDC_BUTTON_DB_FILE, BN_CLICKED, OnBnClickedDBFile)
		COMMAND_HANDLER(IDC_BUTTON_SCAN, BN_CLICKED, OnBnClickedScan)
		COMMAND_HANDLER(IDC_PCAP_DIRECTORY, EN_CHANGE, OnEnChangePcapDirectory)
		COMMAND_HANDLER(IDC_START_DATE, EN_CHANGE, OnEnChangeStartDate)
		COMMAND_HANDLER(IDC_END_DATE, EN_CHANGE, OnEnChangeEndDate)
		COMMAND_HANDLER(IDC_BUTTON_CREATEDB, BN_CLICKED, OnBnClickedCreateDB)
		COMMAND_HANDLER(IDC_RADIO_SQLITE, BN_CLICKED, OnBnClickedRadioSqlite)
		COMMAND_HANDLER(IDC_RADIO_ACCESS, BN_CLICKED, OnBnClickedRadioAccess)
	END_MSG_MAP()

	BEGIN_DDX_MAP(CMainDlg)
		DDX_TEXT(IDC_PCAP_DIRECTORY, PCAPDirectory)
		DDX_TEXT(IDC_START_DATE, strStartDate)
		DDX_TEXT(IDC_END_DATE, strEndDate)
		DDX_UINT(IDC_TOT_FILES_FOUND, TotFilesFound)
		DDX_TEXT(IDC_DB_FILE, dbFile)
		DDX_RADIO(IDC_RADIO_GENERAL, dbType)
		DDX_RADIO(IDC_RADIO_SQLITE, dbFormat)

	END_DDX_MAP()

	// Handler prototypes (uncomment arguments if needed):
	//	LRESULT MessageHandler(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/)
	//	LRESULT CommandHandler(WORD /*wNotifyCode*/, WORD /*wID*/, HWND /*hWndCtl*/, BOOL& /*bHandled*/)
	//	LRESULT NotifyHandler(int /*idCtrl*/, LPNMHDR /*pnmh*/, BOOL& /*bHandled*/)

	LRESULT OnInitDialog(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/);
	LRESULT OnCancel(WORD /*wNotifyCode*/, WORD wID, HWND /*hWndCtl*/, BOOL& /*bHandled*/);
	LRESULT OnBnClickedPcapDirectory(WORD /*wNotifyCode*/, WORD /*wID*/, HWND /*hWndCtl*/, BOOL& /*bHandled*/);
	LRESULT OnBnClickedDBFile(WORD /*wNotifyCode*/, WORD /*wID*/, HWND /*hWndCtl*/, BOOL& /*bHandled*/);
	LRESULT OnBnClickedScan(WORD /*wNotifyCode*/, WORD /*wID*/, HWND /*hWndCtl*/, BOOL& /*bHandled*/);
	LRESULT OnEnChangePcapDirectory(WORD /*wNotifyCode*/, WORD /*wID*/, HWND /*hWndCtl*/, BOOL& /*bHandled*/);
	LRESULT OnEnChangeStartDate(WORD /*wNotifyCode*/, WORD /*wID*/, HWND /*hWndCtl*/, BOOL& /*bHandled*/);
	LRESULT OnEnChangeEndDate(WORD /*wNotifyCode*/, WORD /*wID*/, HWND /*hWndCtl*/, BOOL& /*bHandled*/);
	LRESULT OnBnClickedCreateDB(WORD /*wNotifyCode*/, WORD /*wID*/, HWND /*hWndCtl*/, BOOL& /*bHandled*/);
	LRESULT OnBnClickedRadioSqlite(WORD /*wNotifyCode*/, WORD /*wID*/, HWND /*hWndCtl*/, BOOL& /*bHandled*/);
	LRESULT OnBnClickedRadioAccess(WORD /*wNotifyCode*/, WORD /*wID*/, HWND /*hWndCtl*/, BOOL& /*bHandled*/);

	

private:
	bool CheckPCAPEntryFields();
	void ZeroTotFilesFound();
	void MakeDBFileName();
	void CreateDBFile();
	void ChangeDBFileExt(int RadioButtonID);
	void ParsePCAPFiles();
	void CreateChannels();
	void ParseChannels();
	void AssembleMessages();
	void DecodeMessages();
	void KillFocus();
	void CreateOrderBook(Database*& db);
	void CreateGeneralDB(Database*& db);

	// Data
private:
	HCURSOR hWaitCursor;

	CString PCAPDirectory;
	CString strStartDate;
	CString strEndDate;
	size_t TotFilesFound = 0;
	Date StartDate;
	Date EndDate;

	DirectoryScanner dirScanner;
	PCAPReader pcapReader;
	Channels channels;
	UDMF2Fast fastMessages;
	DecodeManager decodeMng;
	GeneralDB generalDB;
	OrderBookDB orderBookDB;

	CString dbFile;
	int dbType = (int)DBType::General;
	int dbFormat = (int)DBFormat::SQLite;

	std::filesystem::path TemplateDir;
	const wchar_t* Filter = L"SQLite database (*.sqlite)\0*.sqlite\0MS Access database (*.accdb)\0*.accdb\0\0";


};


