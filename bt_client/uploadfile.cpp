

#include "framework.h"
#include "uploadfile.h"

CUploadFile::CUploadFile()
{
    thread = NULL;
    stopevent = NULL;
    thread_id = 0;

    stopevent = CreateEvent(NULL, TRUE, FALSE, L"UploadFileStopEvent");
    if (stopevent == NULL) {
        OutputDebugString(L"Create event failed.\n");
    }
}

CUploadFile::~CUploadFile()
{
    if (thread != NULL)    CloseHandle(thread);
    if (stopevent != NULL) CloseHandle(stopevent);
}

void CUploadFile::Start(CClient* client, HWND hWnd, wchar_t* pathname, wchar_t* filename, long long id)
{
    this->client = client;
    this->id = id;

    wcscpy_s(this->pathname, MAX_PATH, pathname);
    wcscpy_s(this->filename, MAX_PATH, filename);

    ResetEvent(stopevent);

    if (thread != NULL) CloseHandle(thread);
    thread = CreateThread(NULL, 0, (LPTHREAD_START_ROUTINE)Function, this, 0, &thread_id);
}

void CUploadFile::Stop()
{
    SetEvent(stopevent);
}


DWORD WINAPI CUploadFile::Function(LPVOID lpParam)
{
    CUploadFile* p = (CUploadFile*)lpParam;

    wchar_t str[100];
    swprintf_s(str, 100, L"THE UPLOAD THREAD 0x%x HAS STARTED.\n", p->thread_id);
    OutputDebugString(str);

    HANDLE handle;
    WIN32_FIND_DATA finddata;
    FILE* pFile;
    errno_t err;
    size_t count, total;
    long long size, file_size;
    char* buffer;
    wchar_t fullname[MAX_PATH];
    DWORD result;

    wcscpy_s(fullname, MAX_PATH, p->pathname);
    wcscat_s(fullname, MAX_PATH, L"\\");
    wcscat_s(fullname, MAX_PATH, p->filename);

    //OutputDebugString(p->pathname);
    //OutputDebugString(L"\n");

    //OutputDebugString(p->filename);
    //OutputDebugString(L"\n");

    //OutputDebugString(fullname);
    //OutputDebugString(L"\n");

    handle = FindFirstFile(fullname, &finddata);
    file_size = (int)((long long)finddata.nFileSizeHigh * ((long long)MAXDWORD + 1) + (long long)finddata.nFileSizeLow);
    FindClose(handle);

    err = _wfopen_s(&pFile, fullname, L"rb");

    if (err == 0) {

        size = 2LL * sizeof(int) + sizeof(long long) + wcslen(p->filename) * sizeof(wchar_t);

        p->client->Send(CClient::FORWARD);
        p->client->Send(p->id);
        p->client->Send(size);

        p->client->Send(CClient::PREDOWNLOAD_FILE);
        p->client->Send(p->filename);
        p->client->Send(file_size);

        buffer = new char[CLUSTER_SIZE];

        total = 0;

        while (true) {

            // para makaalis sa loop
            result = WaitForSingleObject(p->stopevent, 0);
            if (result == WAIT_OBJECT_0) {
                OutputDebugString(L"stop upload\n");
                break;
            }

            count = fread(buffer, sizeof(char), CLUSTER_SIZE, pFile);

            total += count;

            //swprintf_s(str, 100, L"%20lld%20lld%20lld\n", count, total, file_size);
            //OutputDebugString(str);

            size = 2LL * sizeof(int) + count;

            p->client->Send(CClient::FORWARD);
            p->client->Send(p->id);
            p->client->Send(size);

            p->client->Send(CClient::DOWNLOAD_FILE);
            p->client->Send(buffer, (int)count);

            if (feof(pFile)) break;

        }

        delete[] buffer;

        fclose(pFile);
    }

    swprintf_s(str, 100, L"THE UPLOAD THREAD 0x%x HAS EXITED.\n", p->thread_id);
    OutputDebugString(str);

	return 0;
}