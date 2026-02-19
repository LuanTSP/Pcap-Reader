// MainDlg.cpp : implementation of the CMainDlg class
//
/////////////////////////////////////////////////////////////////////////////

#include <iostream>
#include <string>
#include <memory>
#include <cstdint>
#include <functional>

#include "MainDlg.h"
#include "FileSelectorPredicates.h"
#include "UDMF2Fast.h"
#include "utilities.h"


using namespace std;
using namespace std::filesystem;

const wstring CMainDlg::DBTemplateDir = L"DBTemplates";
const wstring CMainDlg::OrderBookSQLiteTemplate = L"OrderBook.sqlite";
const wstring CMainDlg::OrderBookAccessTemplate = L"OrderBook.accdb";


LRESULT CMainDlg::OnInitDialog(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/)
{
	// center the dialog on the screen
	CenterWindow();

	// set icons
	HICON hIcon = AtlLoadIconImage(IDR_MAINFRAME, LR_DEFAULTCOLOR, ::GetSystemMetrics(SM_CXICON), ::GetSystemMetrics(SM_CYICON));
	SetIcon(hIcon, TRUE);
	HICON hIconSmall = AtlLoadIconImage(IDR_MAINFRAME, LR_DEFAULTCOLOR, ::GetSystemMetrics(SM_CXSMICON), ::GetSystemMetrics(SM_CYSMICON));
	SetIcon(hIconSmall, FALSE);	
	hWaitCursor = LoadCursor(NULL, IDC_WAIT);

	TemplateDir = current_path() / DBTemplateDir;
	

	/*dbFile = "E:\\TEMP\\1.sqlite";
	this->PCAPDirectory = "E:\\TEMP";
	this->strStartDate = "23/07/2024";
	strEndDate = strStartDate;
	dbType = 0;
	dbFormat = 0;*/


	DoDataExchange(FALSE);	
		
	return TRUE;
}

LRESULT CMainDlg::OnCancel(WORD /*wNotifyCode*/, WORD wID, HWND /*hWndCtl*/, BOOL& /*bHandled*/)
{
	EndDialog(wID);
	return 0;
}

LRESULT CMainDlg::OnBnClickedPcapDirectory(WORD /*wNotifyCode*/, WORD /*wID*/, HWND /*hWndCtl*/, BOOL& /*bHandled*/)
{
	CFolderDialog fd;

	if (IDOK == fd.DoModal())
	{
		PCAPDirectory = fd.GetFolderPath();
		DoDataExchange(DDX_LOAD, IDC_PCAP_DIRECTORY);
	}

	return 0;
}

LRESULT CMainDlg::OnBnClickedDBFile(WORD /*wNotifyCode*/, WORD /*wID*/, HWND /*hWndCtl*/, BOOL& /*bHandled*/)
{
	CFileDialog fd(TRUE, NULL, NULL, OFN_PATHMUSTEXIST | OFN_FILEMUSTEXIST, Filter, m_hWnd);
	DoDataExchange(DDX_SAVE, IDC_RADIO_SQLITE);
	fd.m_ofn.nFilterIndex = dbFormat + 1;
	
	if (IDOK == fd.DoModal())
	{
		dbFile = fd.m_szFileName;
		path p = dbFile.GetString();
		wstring ext = p.extension().wstring();
		
		int df  = (int)GetDBFormatByExt(ext);
		if (df != dbFormat)
		{
			dbFormat = df;
			DoDataExchange(DDX_LOAD, IDC_RADIO_SQLITE);
		}

		DoDataExchange(DDX_LOAD, IDC_DB_FILE);
		
	}

	return 0;
}

bool CMainDlg::CheckPCAPEntryFields()
{
	DoDataExchange(DDX_SAVE, IDC_PCAP_DIRECTORY);
	DoDataExchange(DDX_SAVE, IDC_START_DATE);
	DoDataExchange(DDX_SAVE, IDC_END_DATE);

	PCAPDirectory.Trim();
	strStartDate.Trim();
	strEndDate.Trim();

	if (PCAPDirectory.IsEmpty() || strStartDate.IsEmpty() || strEndDate.IsEmpty())
	{
		AtlMessageBox(m_hWnd, L"Entry fields cannot be empty", L"Error", MB_OK | MB_ICONERROR);
		return false;
	}

	return true;
}

void CMainDlg::ZeroTotFilesFound()
{
	TotFilesFound = 0;
	DoDataExchange(DDX_LOAD, IDC_TOT_FILES_FOUND);

}

// User interface 
LRESULT CMainDlg::OnEnChangePcapDirectory(WORD /*wNotifyCode*/, WORD /*wID*/, HWND /*hWndCtl*/, BOOL& /*bHandled*/)
{
	ZeroTotFilesFound();

	return 0;
}

LRESULT CMainDlg::OnEnChangeStartDate(WORD /*wNotifyCode*/, WORD /*wID*/, HWND /*hWndCtl*/, BOOL& /*bHandled*/)
{
	ZeroTotFilesFound();

	return 0;
}

LRESULT CMainDlg::OnEnChangeEndDate(WORD /*wNotifyCode*/, WORD /*wID*/, HWND /*hWndCtl*/, BOOL& /*bHandled*/)
{
	ZeroTotFilesFound();

	return 0;
}

LRESULT CMainDlg::OnBnClickedScan(WORD /*wNotifyCode*/, WORD /*wID*/, HWND /*hWndCtl*/, BOOL& /*bHandled*/)
{
	if (!CheckPCAPEntryFields())
		return 0;

	try
	{
		system("cls");

		wstring sd(strStartDate);
		wstring ed(strEndDate);
		StartDate = Date(sd);
		EndDate = Date(ed);
		dirScanner.Reset();
		dirScanner.SetRootDir(PCAPDirectory.GetString());
		PCAPFileSelectorByDate fs;
		fs.SetDates(StartDate, EndDate);
		dirScanner.SetFileSelectionPredicate(fs);
		cout << "Scanning for pcap files that meet the criteria...\n";
		HCURSOR hOldCursor = SetCursor(hWaitCursor);
		dirScanner.Scan();
		TotFilesFound = dirScanner.GetSelectedFiles()->size();
		DoDataExchange(DDX_LOAD, IDC_TOT_FILES_FOUND);
		cout << "Total files found: " << TotFilesFound << endl;
		SetCursor(hOldCursor);

	}
	catch (exception& e)
	{
		CString err = e.what();
		AtlMessageBox(m_hWnd, err.GetString());

	}

	KillFocus();


	return 0;
}

LRESULT CMainDlg::OnBnClickedRadioSqlite(WORD /*wNotifyCode*/, WORD wID, HWND /*hWndCtl*/, BOOL& bHandled)
{
	if (dbFormat == (int)DBFormat::SQLite)
		return 0;

	ChangeDBFileExt(wID);

	return 0;
}

LRESULT CMainDlg::OnBnClickedRadioAccess(WORD /*wNotifyCode*/, WORD wID, HWND /*hWndCtl*/, BOOL& bHandled)
{
	if (dbFormat == (int)DBFormat::Access)
		return 0;

	ChangeDBFileExt(wID);

	return 0;
}

void CMainDlg::ChangeDBFileExt(int RadioButtonID)
{
	DoDataExchange(DDX_SAVE, IDC_DB_FILE);

	if (dbFile.IsEmpty())
		return;

	path p(dbFile.GetString());
	file_type ft = status(p).type();
	if (ft == file_type::directory)
	{
		wstring err = format(L"{} is not a regular file name", p.wstring());
		AtlMessageBox(m_hWnd, err.c_str(), L"Error", MB_OK | MB_ICONERROR);
		return;
	}

	wstring ext = p.extension().c_str();
	transform(ext.begin(), ext.end(), ext.begin(), ::tolower);

	DBFormat df = GetDBFormatByExt(ext);

	if (df == DBFormat::Undefined)
		return;

	switch (RadioButtonID)
	{
	case IDC_RADIO_SQLITE:
		dbFormat = (int)DBFormat::SQLite;
		p.replace_extension(L".sqlite");
		break;
	case IDC_RADIO_ACCESS:
		dbFormat = (int)DBFormat::Access;
		p.replace_extension(L".accdb");
		break;
	default:
		break;

	}

	dbFile = p.c_str();

	DoDataExchange(DDX_LOAD, IDC_DB_FILE);

}

LRESULT CMainDlg::OnBnClickedCreateDB(WORD /*wNotifyCode*/, WORD /*wID*/, HWND /*hWndCtl*/, BOOL& /*bHandled*/)
{
	DoDataExchange(DDX_SAVE, IDC_DB_FILE);
	DoDataExchange(DDX_SAVE, IDC_RADIO_GENERAL);
	DoDataExchange(DDX_SAVE, IDC_RADIO_SQLITE);

	dbFile.Trim();

	if (dbFile.IsEmpty())
	{
		AtlMessageBox(m_hWnd, L"Database file not specified", L"Error", MB_OK | MB_ICONERROR);
		return 0;
	}

	if (dirScanner.GetSelectedFiles()->size() == 0)
	{
		AtlMessageBox(m_hWnd, L"No pcap files selected", L"Error", MB_OK | MB_ICONERROR);
		return 0;

	}

	try
	{

		MakeDBFileName();

		if ((DBFormat)dbFormat == DBFormat::Access)
		{
			wstring msg = L"Format not implemented";
			AtlMessageBox(m_hWnd, msg.c_str(), L"Info", MB_OKCANCEL);
			return 0;

		}



		const path p(dbFile.GetString());

		file_type ft = status(p).type();

		if (ft == file_type::not_found)
		{
			wstring msg = format(L"File does not exist.\nCreate file: \"{}\"?", dbFile.GetString());
			int ret = AtlMessageBox(m_hWnd, msg.c_str(), L"Info", MB_OKCANCEL);
			if (ret == IDOK)
			{
				CreateDBFile();
			}
			else
				return 0;
		}

		HCURSOR hOldCursor = SetCursor(hWaitCursor);
		Database* db = nullptr;


		switch ((DBType)dbType)
		{
		case DBType::General:
			CreateGeneralDB(db);
			break;

		case DBType::OrderBook:
			CreateOrderBook(db);
			break;

		default:
			cout << "Undefined database type\n";
			return 0;
		}

		if (db)
		{
			db->Connect();
			cout << "\nSaving to database..." << endl;
			auto start = chrono::high_resolution_clock::now();
			db->Write();
			db->Close();
			auto stop = chrono::high_resolution_clock::now();
			auto duration = chrono::duration_cast<chrono::microseconds>(stop - start);
			cout << "\nProcessing time: " << (double)duration.count() / 1000000. << " secs\n";
			db->Release();
			
		}

		SetCursor(hOldCursor);

			
	 }
	
	 catch (exception& e)
	 {
			CString err = e.what();
			AtlMessageBox(m_hWnd, err.GetString(), L"Error", MB_OK | MB_ICONERROR); 
	 }

	 cout << "\nDeallocating memory...\n";
	 
	 fastMessages.Release();
	 channels.Release();
	 pcapReader.Release();

	 KillFocus();
	 cout << "\nDone!\n";
		

	return 0;
	
}

void CMainDlg::MakeDBFileName()
{
	const path p(dbFile.GetString());
	file_type ft = status(p).type();
	if (ft == file_type::directory)
	{
		string msg = std::format("{} is not a regular file name", p.string());
		throw exception(msg.c_str());
	}

	wstring ext = p.extension().wstring();
	transform(ext.begin(), ext.end(), ext.begin(), ::tolower);	

	DBFormat dbf = GetDBFormatByExt(ext);
	if (dbf != DBFormat::Undefined)
	{
		dbFormat = (int)dbf;
		return;
	}

	ext = DBFileExt.at(static_cast<DBFormat>(dbFormat));
	dbFile.AppendFormat(ext.c_str());    
	DoDataExchange(DDX_LOAD, IDC_DB_FILE);

}

void CMainDlg::CreateDBFile()
{
	
	wstring ext = DBFileExt.at(static_cast<DBFormat>(dbFormat));
	wstring fname = DBTypeTemplateFile.at(static_cast<DBType>(dbType));
	path src = TemplateDir / (fname + ext);
	path dest = dbFile.GetString();

	create_directories(dest.parent_path());

	copy_file(src, dest);

}

// Processing
void  CMainDlg::ParsePCAPFiles()
{
	cout << "\nParsing pcap files...\n";

	auto start = chrono::high_resolution_clock::now();

	pcapReader.SetFiles(dirScanner.GetSelectedFiles());
	pcapReader.ReadPCAPFiles();


	auto stop = chrono::high_resolution_clock::now();
	auto duration = chrono::duration_cast<chrono::microseconds>(stop - start);
	cout << "Processed " << pcapReader.GetParsedFiles().size() << " files." << endl;
	cout << "Processing time: " << (double)duration.count() / 1000000. << " secs\n";

}

void CMainDlg::CreateChannels()
{
	cout << "\nCreating channels..." << endl;

	auto selectedFiles = dirScanner.GetSelectedFiles();
	assert(selectedFiles != nullptr);

	channels.setFileList(selectedFiles);
	if (channels.Channels.size() != 0)
		channels.Channels.clear();

	channels.CreateChannels();

	cout << "Total channels created: " << channels.Channels.size() << endl;

}

void CMainDlg::ParseChannels()
{
	if (channels.Channels.size() == 0)
		throw exception("\nNo channels created\n");
	

	cout << "\nParsing channel pcap files..." << endl;
	
	auto start = chrono::high_resolution_clock::now();

	auto files = pcapReader.GetParsedFiles();
	if (files.size() != 0)
		files.clear();

	pcapReader.SetFiles(channels);

	pcapReader.ReadPCAPFiles();

	auto stop = chrono::high_resolution_clock::now();
	auto duration = chrono::duration_cast<chrono::microseconds>(stop - start);
	cout << "Processed " << pcapReader.GetParsedFiles().size() << " files." << endl;
	cout << "Processing time: " << (double)duration.count() / 1000000. << " secs\n";

}

void  CMainDlg::AssembleMessages(){

	cout << "\nAssembling FAST messages...\n";

	auto start = chrono::high_resolution_clock::now();
	fastMessages.SetParsedFiles(pcapReader.GetParsedFiles());
	fastMessages.AssembleMessages();
	fastMessages.AssignChannelIDs(&channels.Channels);
	auto stop = chrono::high_resolution_clock::now();
	auto duration = chrono::duration_cast<chrono::microseconds>(stop - start);
	cout << "Processing time: " << (double)duration.count() / 1000000. << " secs\n";
	
	auto mA = fastMessages.getMessageAssemblers();
	
		
	size_t tot = 0;

	for (size_t i = 0; i < mA.size(); i++)
	{
		auto m = mA[i]->getFastMessages();
		tot += m.size();
				
	}

	cout << "Total messages assembled: " << tot << endl;
	
	
}

void  CMainDlg::DecodeMessages()
{

	cout << "\nDecoding FAST messages and populating tables...\n";

	auto start = chrono::high_resolution_clock::now();
	decodeMng.SetDecoder(fastMessages.getMessageAssemblers());
	decodeMng.DecodeMessages();
	auto stop = chrono::high_resolution_clock::now();
	auto duration = chrono::duration_cast<chrono::microseconds>(stop - start);
	cout << "Processing time: " << (double)duration.count() / 1000000. << " secs\n";

	
}

//remove focus from the action buttons to prevent inadvertent excecuton when the space key is pressed 
void CMainDlg::KillFocus()
{
	CWindow w = GetDlgItem(IDC_STATIC);
	w.SetFocus();
}

void CMainDlg::CreateOrderBook(Database*& db)
{
	orderBookDB.SetConnectionString((DBFormat)dbFormat, wstring_to_string(dbFile.GetString()));	
	if (!orderBookDB.isValidDBType((DBType)dbType))
		throw exception("Invalid database type");


	vector<uint32_t> exCh = orderBookDB.GetChannelIDs();
	channels.setExistingChannelIDs(exCh);
	CreateChannels();
	ParseChannels();
	AssembleMessages();
	orderBookDB.SetChannels(&channels.Channels);
	orderBookDB.PopulateChannelTable();
	Callback c = std::bind(&OrderBookDB::OnMessage, &orderBookDB, std::placeholders::_1, std::placeholders::_2);
	decodeMng.Subscribe(c);
	DecodeMessages();
	decodeMng.UnsubscribeAll();
	orderBookDB.PrintDBStatistics();
	
	db = &orderBookDB;

}

void CMainDlg::CreateGeneralDB(Database*& db)
{
	generalDB.SetConnectionString((DBFormat)dbFormat, wstring_to_string(dbFile.GetString()));
	if (!generalDB.isValidDBType((DBType)dbType))
		throw exception("Invalid database type");

	vector<uint32_t> exCh = generalDB.GetChannelIDs();
	channels.setExistingChannelIDs(exCh);
	CreateChannels();
	ParseChannels();
	AssembleMessages();
	generalDB.SetChannels(&channels.Channels);
	generalDB.PopulateChannelTable();
	Callback c = std::bind(&GeneralDB::OnMessage, &generalDB, std::placeholders::_1, std::placeholders::_2);
	decodeMng.Subscribe(c);
	DecodeMessages();
	decodeMng.UnsubscribeAll();
	generalDB.PrintDBStatistics();
	db = &generalDB;

}


