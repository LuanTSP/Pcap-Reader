// DB_Builder.cpp : main source file for DB_Builder.exe
//


#include "MainDlg.h"
#include "AppConsole.h"






CAppModule _Module;

int WINAPI _tWinMain(HINSTANCE hInstance, HINSTANCE /*hPrevInstance*/, LPTSTR /*lpstrCmdLine*/, int /*nCmdShow*/)
{
	HRESULT hRes = ::CoInitialize(NULL);
	ATLASSERT(SUCCEEDED(hRes));

	hRes = _Module.Init(NULL, hInstance);
	ATLASSERT(SUCCEEDED(hRes));

	Console.Alloc();
	Console.SetPos(0, 0, 580, 800, SWP_SHOWWINDOW);
	Console.SetTextAttrib(FOREGROUND_GREEN | FOREGROUND_INTENSITY);
	
	CMainDlg dlgMain;
	dlgMain.DoModal();
		
	Console.Close();

	_Module.Term();
	::CoUninitialize();

   return 0;
}
