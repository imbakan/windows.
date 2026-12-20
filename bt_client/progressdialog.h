
#pragma once

#include "resource.h"

class CProgressDialog
{
private:

	HWND hWnd;

	void OnInitDialog(HWND hWnd);
	void OnCancel(HWND hWnd, WPARAM wParam);

public:

	CProgressDialog();
	~CProgressDialog();

	void SetProgress(wchar_t* format, int progress);
	void CloseDialog();

	void Show(HWND hWnd, HINSTANCE hInstance, DLGPROC pProc);
	INT_PTR Proc(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam);
};

