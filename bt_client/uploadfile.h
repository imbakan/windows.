
#pragma once

#include "client.h"

class CUploadFile
{
private:

	static const int CLUSTER_SIZE = 8192;

	HWND hWnd, hEdit;
	HANDLE thread, stopevent;
	DWORD thread_id;
	CClient* client;
	wchar_t pathname[MAX_PATH], filename[MAX_PATH];
	long long id;

	static DWORD WINAPI Function(LPVOID lpParam);

public:

	CUploadFile();
	~CUploadFile();

	void Start(CClient* client, HWND hWnd, wchar_t* pathname, wchar_t* filename, long long id);
	void Stop();
};

