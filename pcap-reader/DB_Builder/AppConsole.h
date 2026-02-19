/********************************************************************
 NAME:		AppConsole.h
 DESCR:		AppConsole class for attaching console window to application 
 DATE:		08.06.25
 AUTHOR:	Copyright (C) Serge Uogintas 2024
 UPDATE:
/*******************************************************************/

#pragma once
#include <wtypes.h>


class AppConsole
{
public:
	void Alloc();
	void Close();
	void SetTextAttrib(WORD d);
	void SetPos(int x, int y, int cx, int ce, UINT flags);
	void Hide();
	void Show();

protected:
	HWND hWnd;
	HANDLE hStdOut;


};


extern AppConsole Console;