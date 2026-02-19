
#include "AppConsole.h"
#include <cstdio>

AppConsole Console;

void AppConsole::Alloc()
{
	AllocConsole();

	FILE* file = nullptr; ;
	freopen_s(&file, "CONOUT$", "w", stdout);
	freopen_s(&file, "CONOUT$", "w", stderr);
	freopen_s(&file, "CONIN$", "r", stdin);
	
    hStdOut = GetStdHandle(STD_OUTPUT_HANDLE);
	hWnd = GetConsoleWindow();


	EnableMenuItem(GetSystemMenu(hWnd, FALSE), SC_CLOSE, MF_BYCOMMAND | MF_DISABLED | MF_GRAYED);
	  

}

void AppConsole::SetTextAttrib(WORD a)
{
	SetConsoleTextAttribute(hStdOut, a);

}

void AppConsole::Hide()
{

	ShowWindow(hWnd, SW_HIDE);
}

void AppConsole::SetPos(int x, int y, int cx, int ce, UINT flags)
{
	
	SetWindowPos(hWnd, NULL, x, y, cx, ce, flags);

}


void AppConsole::Show()
{

	ShowWindow(hWnd, SW_SHOW);
}

void AppConsole::Close()
{	
	//ShowWindow(hWnd, SW_HIDE); //handle window
	FreeConsole();	
	
}