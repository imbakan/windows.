
#pragma once

DEFINE_GUID(guidServiceClass, 0x6cad9819, 0xef95, 0xf147, 0xba, 0x5d, 0x94, 0x22, 0x69, 0xf5, 0xf5, 0xbc);

class CServer
{
private:

	HANDLE thread;
	HWND hWnd;
	SOCKET serversocket;
	DWORD thread_id;

	static DWORD WINAPI Function(LPVOID lpParam);

public:
	CServer();
	~CServer();

	void Run(HWND hWnd);
	void Shutdown();
};

