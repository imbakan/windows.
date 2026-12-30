
#pragma once

DEFINE_GUID(guidServiceClass, 0xe4e4a25b, 0x8f50, 0xe540, 0xba, 0x5d, 0xda, 0x71, 0x94, 0x98, 0x80, 0xa5);

class CClient
{
private:

    static const int MAX_ADDRESS_SIZE = 20;

    HANDLE thread;
    HWND hWnd;
    SOCKET socket;
    DWORD thread_id;
    wchar_t address[MAX_ADDRESS_SIZE];
    unsigned char* image;

    int GetInteger(char* buffer);

    static DWORD WINAPI Function(LPVOID lpParam);

public:

    CClient();
    ~CClient();

    void Run(HWND hWnd, wchar_t* address);
    void Shutdown();
};

