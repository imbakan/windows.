
#pragma once

class CDownloadFile
{
private:

	const wchar_t* TEMPORARY_PATHNAME = L"E:\\temporary\\";
	const wchar_t* DOWNLOAD_PATHNAME = L"E:\\download\\";

	HWND hWnd;
	wchar_t pathname[MAX_PATH], filename[MAX_PATH], format[200];
	int number, p1;
	long long count, file_size;
	bool cancel;

	void GetUniqueName(wchar_t* name, DWORD size);
	void GetSameExtension(wchar_t* destination, DWORD size, wchar_t* source);

	void BufferToFile(wchar_t* filename, char* buffer, int size);
	void FileToBuffer(wchar_t* filename, char** buffer, long long* size);

public:

	CDownloadFile();
	~CDownloadFile();

	void PreExecute(HWND hWnd, wchar_t* filename, long long file_size);
	void ProgressUpdate(char* buffer, int size);
	void PostExecute();

	void Cancel();
};

