
#include "framework.h"
#include "downloadfile.h"

CDownloadFile::CDownloadFile()
{
    number = 0;
    cancel = false;
}

CDownloadFile::~CDownloadFile()
{

}

void CDownloadFile::BufferToFile(wchar_t* filename, char* buffer, int size)
{
    FILE* pFile;
    errno_t err;

    if ((err = _wfopen_s(&pFile, filename, L"wb")) != 0) return;
    fwrite(buffer, sizeof(char), size, pFile);
    fclose(pFile);
}

void CDownloadFile::FileToBuffer(wchar_t* filename, char** buffer, long long* size)
{
    HANDLE handle;
    WIN32_FIND_DATA finddata;
    FILE* pFile;
    errno_t err;

    handle = FindFirstFile(filename, &finddata);
    *size = (int)((long long)finddata.nFileSizeHigh * ((long long)MAXDWORD + 1) + (long long)finddata.nFileSizeLow);
    FindClose(handle);

    if ((err = _wfopen_s(&pFile, filename, L"rb")) != 0) return;

    if (*buffer != NULL)
        delete[] *buffer;

    *buffer = new char[*size + 1];

    fread(*buffer, sizeof(char), *size, pFile);

    fclose(pFile);
}

void CDownloadFile::GetUniqueName(wchar_t* name, DWORD size)
{
    time_t ltime;
    struct tm a;

    time(&ltime);
    _localtime64_s(&a, &ltime);

    swprintf_s(name, size, L"%d%02d%02d%02d%02d%02d", a.tm_year + 1900, a.tm_mon + 1, a.tm_mday, a.tm_hour, a.tm_min, a.tm_sec);
}

void CDownloadFile::GetSameExtension(wchar_t* destination, DWORD size, wchar_t* source)
{
    time_t ltime;
    struct tm a;
    wchar_t extension[10];
    wchar_t* p;

    p = wcsrchr(filename, '.');

    if (p != NULL) {

        wcscpy_s(extension, 10, p);

        time(&ltime);
        _localtime64_s(&a, &ltime);

        swprintf_s(destination, size, L"%d%02d%02d%02d%02d%02d%s", a.tm_year + 1900, a.tm_mon + 1, a.tm_mday, a.tm_hour, a.tm_min, a.tm_sec, extension);
    }
}

void CDownloadFile::PreExecute(HWND hWnd, wchar_t* filename, long long file_size)
{
    this->hWnd = hWnd;
    wcscpy_s(this->filename, MAX_PATH, filename);
    this->file_size = file_size;
    count = 0;
    number = 1;
    p1 = 0;

    cancel = false;

    wcscpy_s(format, 200, L"Downloading... %d %% complete.");

    PostMessage(hWnd, WM_DIALOG_SHOW, 0, 0);

    wchar_t name[MAX_PATH];
    GetUniqueName(name, MAX_PATH);
    wcscpy_s(pathname, MAX_PATH, TEMPORARY_PATHNAME);
    wcscat_s(pathname, MAX_PATH, name);

    if (_wmkdir(pathname) < 0) OutputDebugString(L"MAKE DIRECTORY FAILED ...\n");
}

void CDownloadFile::ProgressUpdate(char* buffer, int size)
{
    if (cancel) return;

    int p2;
    wchar_t filename[MAX_PATH];

    swprintf_s(filename, MAX_PATH, L"%s\\%08d.tmp", pathname, number);
    BufferToFile(filename, buffer, size);

    count += size;
    p2 = (int)(100.0 * ((double) count / (double)file_size));

    if (p2 > p1) {
        SendMessage(hWnd, WM_DIALOG_UPDATE, (WPARAM)format, p2);
        p1 = p2;
    }
    
    ++number;

    if (count == file_size) {
        PostExecute();
    }

}

void CDownloadFile::PostExecute()
{
    FILE* pFile;
    errno_t err;
    int i, p1, p2;
    char* buffer = NULL;
    long long size;
    wchar_t tempfile[MAX_PATH], destfile[MAX_PATH], sameext[MAX_PATH];

    GetSameExtension(sameext, MAX_PATH, filename); // FOR DEBUGING

    // ito ang tama
    swprintf_s(destfile, MAX_PATH, L"%s%s", DOWNLOAD_PATHNAME, filename);

    OutputDebugString(destfile);
    OutputDebugString(L"\n");

    // ito ay for debugging
    swprintf_s(destfile, MAX_PATH, L"%s%s", DOWNLOAD_PATHNAME, sameext);

    OutputDebugString(destfile);
    OutputDebugString(L"\n");

    if ((err = _wfopen_s(&pFile, destfile, L"wb")) == 0) {

        wcscpy_s(format, 200, L"Merging... %d %% complete.");

        p1 = 0;

        for (i = 1; i < number; i++) {

            if (cancel) break;

            swprintf_s(tempfile, MAX_PATH, L"%s\\%08d.tmp", pathname, i);

            FileToBuffer(tempfile, &buffer, &size);

            fwrite(buffer, sizeof(char), size, pFile);

            p2 = (int)(100.0 * ((double)i / (double)number));

            if (p2 > p1) {
                SendMessage(hWnd, WM_DIALOG_UPDATE, (WPARAM)format, p2);
                p2 = p1;
            }
        }

        fclose(pFile);
    }

    if (buffer != NULL) delete[] buffer;
/*
    wcscpy_s(format, 200, L"Cleaning Up... %d %% complete.");

    p1 = 0;

    for (i = 1; i < number; i++) {

        if (cancel) break;

        swprintf_s(tempfile, MAX_PATH, L"%s\\%08d.tmp", pathname, i);
        DeleteFile(tempfile);

        p2 = (int)(100.0 * ((double)i / (double)number));

        if (p2 > p1) {
            SendMessage(hWnd, WM_DIALOG_UPDATE, (WPARAM)format, p2);
            p2 = p1;
        }
    }

    RemoveDirectory(pathname);
*/
    PostMessage(hWnd, WM_DIALOG_CLOSE, 0, 0);
}

void CDownloadFile::Cancel()
{
    cancel = true;
}