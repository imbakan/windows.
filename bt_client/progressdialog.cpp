
#include "framework.h"
#include "progressdialog.h"

CProgressDialog::CProgressDialog()
{

}

CProgressDialog::~CProgressDialog()
{

}

void CProgressDialog::OnInitDialog(HWND hWnd)
{
	HWND hwnd;
	RECT rect1, rect2;
	int x, y;

	this->hWnd = hWnd;

	hwnd = GetParent(hWnd);
	GetWindowRect(hwnd, &rect1);
	GetWindowRect(hWnd, &rect2);

	x = rect1.left + ((rect1.right - rect1.left) - (rect2.right - rect2.left)) / 2;
	y = rect1.top + ((rect1.bottom - rect1.top) - (rect2.bottom - rect2.top)) / 2;

	SetWindowPos(hWnd, HWND_TOP, x, y, 0, 0, SWP_NOSIZE);
}

void CProgressDialog::OnCancel(HWND hWnd, WPARAM wParam)
{
	HWND hwnd = GetParent(hWnd);
	PostMessage(hwnd, WM_DIALOG_CANCEL, 0, 0);
	EndDialog(hWnd, wParam);
}

void CProgressDialog::SetProgress(wchar_t* format, int progress)
{
	//SetDlgItemInt(hWnd, IDC_TEXT1, progress, FALSE);

	wchar_t str[200];

	swprintf_s(str, 200, format, progress);
	SetDlgItemText(hWnd, IDC_TEXT1, str);
}

void CProgressDialog::CloseDialog()
{
	EndDialog(hWnd, IDOK);
}

void CProgressDialog::Show(HWND hWnd, HINSTANCE hInstance, DLGPROC pProc)
{
	DialogBox(hInstance, MAKEINTRESOURCE(IDD_DIALOG2), hWnd, pProc);
}

INT_PTR CProgressDialog::Proc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
	UNREFERENCED_PARAMETER(lParam);

	switch (message)
	{
	case WM_INITDIALOG:
		OnInitDialog(hWnd);
		return (INT_PTR)TRUE;

	case WM_COMMAND:
		switch (LOWORD(wParam))
		{
		case IDCANCEL:
			OnCancel(hWnd, wParam);
			return (INT_PTR)TRUE;
		}
		break;
	}

	return (INT_PTR)FALSE;
}
