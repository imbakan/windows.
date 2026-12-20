
#include "framework.h"
#include "client.h"

CClient::CClient()
{
	thread = NULL;
	hWnd = NULL;
}

CClient::~CClient()
{
	if (thread != NULL) CloseHandle(thread);
}

void CClient::PrintOutput(int cmd)
{
	wchar_t str[100];

	switch (cmd) {
	case MOVE_DATA: wcscpy_s(str, 100, L"MOVE_DATA\n");  break;
	case SET_ORDER: wcscpy_s(str, 100, L"SET_ORDER\n");  break;
	case GET_INTEGER: wcscpy_s(str, 100, L"GET_INTEGER\n");  break;
	case GET_LONGLONG: wcscpy_s(str, 100, L"GET_LONGLONG\n");  break;
	case GET_STRING: wcscpy_s(str, 100, L"GET_STRING\n");  break;
	case GET_CLIENT_ID: wcscpy_s(str, 100, L"GET_CLIENT_ID\n");  break;
	case GET_BUFFER: wcscpy_s(str, 100, L"GET_BUFFER\n");  break;

	case BUFFERS: wcscpy_s(str, 100, L"BUFFERS\n");  break;
	case STRINGS: wcscpy_s(str, 100, L"STRINGS\n");  break;
	case COLLECT_STRING: wcscpy_s(str, 100, L"COLLECT_STRING\n");  break;
	case COLLECT_CLIENT: wcscpy_s(str, 100, L"COLLECT_CLIENT\n");  break;

	case FIRST_RUN: wcscpy_s(str, 100, L"FIRST_RUN\n");  break;
	case JOIN: wcscpy_s(str, 100, L"JOIN\n");  break;
	case CLIENT_ID: wcscpy_s(str, 100, L"CLIENT_ID\n");  break;
	case LEAVE: wcscpy_s(str, 100, L"LEAVE\n");  break;

	case CLIENT: wcscpy_s(str, 100, L"CLIENT\n");  break;
	case DEVICE: wcscpy_s(str, 100, L"DEVICE\n");  break;
	case DRIVE: wcscpy_s(str, 100, L"DRIVE\n");  break;
	case FOLDER: wcscpy_s(str, 100, L"FOLDER\n");  break;
	case FILE: wcscpy_s(str, 100, L"FILE\n");  break;

	case REQUEST_DRIVE: wcscpy_s(str, 100, L"REQUEST_DRIVE\n");  break;
	case REQUEST_DIRECTORY: wcscpy_s(str, 100, L"REQUEST_DIRECTORY\n");  break;

	case FORWARD: wcscpy_s(str, 100, L"FORWARD\n");  break;

	case ENUMERATE_DRIVE: wcscpy_s(str, 100, L"ENUMERATE_DRIVE\n");  break;
	case ENUMERATE_DIRECTORY: wcscpy_s(str, 100, L"ENUMERATE_DIRECTORY\n");  break;
	case ENUMERATE_FILE: wcscpy_s(str, 100, L"ENUMERATE_FILE\n");  break;

	case POPULATE_WITH_DEVICE: wcscpy_s(str, 100, L"POPULATE_WITH_DEVICE\n");  break;
	case POPULATE_WITH_DRIVE: wcscpy_s(str, 100, L"POPULATE_WITH_DRIVE\n");  break;
	case POPULATE_WITH_FOLDER: wcscpy_s(str, 100, L"POPULATE_WITH_FOLDER\n");  break;
	case DEPOPULATE_BY_DEVICE: wcscpy_s(str, 100, L"DEPOPULATE_BY_DEVICE\n");  break;

	case POPULATE_WITH_FILE: wcscpy_s(str, 100, L"POPULATE_WITH_FILE\n");  break;

	case PREDOWNLOAD_FILE:		wcscpy_s(str, 100, L"PREDOWNLOAD_FILE\n");  break;
	case DOWNLOAD_FILE:	wcscpy_s(str, 100, L"DOWNLOAD_FILE\n");  break;

	default: swprintf_s(str, 100, L"************* %d\n", cmd);
	}

	OutputDebugString(str);
}

void CClient::FormatWithCommas(wchar_t* str, size_t size, unsigned __int64 num)
{
	unsigned __int64 quo, rem, dividend;
	wchar_t* str1, * str2, * str3;

	str1 = new wchar_t[size];
	str2 = new wchar_t[size];
	str3 = new wchar_t[size];

	quo = num;

	wcscpy_s(str2, size, L"");

	do {

		dividend = quo;

		quo = dividend / 1000LL;
		rem = dividend % 1000LL;

		if (quo == 0)
			swprintf_s(str1, size, L",%lld", rem);
		else
			swprintf_s(str1, size, L",%03lld", rem);

		wcscpy_s(str3, size, str1);
		wcscat_s(str3, size, str2);
		wcscpy_s(str2, size, str3);

	} while (quo > 0);

	wcscpy_s(str, size, &str3[1]);

	delete[] str1;
	delete[] str2;
	delete[] str3;
}

void CClient::ByteArrayToLinkedList(CLinkedList<wchar_t*>* stack, char* buffer)
{
	int i, j, k, m, n;
	wchar_t* p;
	wchar_t str[MAX_PATH];

	k = 0;

	p = (wchar_t*)&buffer[k];
	n = *p;
	k += sizeof(wchar_t);

	for (i = 0; i < n; i++) {

		p = (wchar_t*)&buffer[k];
		m = *p;
		k += sizeof(wchar_t);

		for (j = 0; j < m; j++) {

			str[j] = buffer[k];
			k += sizeof(wchar_t);
		}

		str[m] = L'\0';

		stack->Push(str);
	}
}

void CClient::GetPathName(wchar_t* pathname, size_t size, char* buffer)
{
	CLinkedList<wchar_t*> que;
	int i, j, k, m, n;
	wchar_t* p, *pStr;
	wchar_t str[MAX_PATH];
	bool once;

	k = 0;

	p = (wchar_t*)&buffer[k];
	n = *p;
	k += sizeof(wchar_t);

	for (i = 0; i < n; i++) {

		p = (wchar_t*)&buffer[k];
		m = *p;
		k += sizeof(wchar_t);

		for (j = 0; j < m; j++) {

			str[j] = buffer[k];
			k += sizeof(wchar_t);
		}

		str[m] = L'\0';

		que.Push(str);
	}

	once = true;

	// alisin ang device name
	que.Pop(&p);

	wcscpy_s(pathname, size, L"");

	while (!que.IsEmpty()) {

		que.Pop(&p);

		if (once) {

			// Local Disk (D:)
			//              ^
			//              |
			//              pStr

			once = false;

			pStr = wcschr(p, ':');

			if (pStr != NULL) {

				p[0] = *(pStr - 1);
				p[1] = *pStr;
				p[2] = '\0';
			}
		}

		wcscat_s(pathname, size, p);
		wcscat_s(pathname, size, L"\\");

		delete[] p;
	}
}

// ilagay sa list ang mga drive
void CClient::FillListWithDrive(CLinkedList<wchar_t*>* que, long long* size)
{
	wchar_t root[MAX_PATH], volume[MAX_PATH], drive[MAX_PATH], str[MAX_PATH];
	wchar_t* buffer;
	int count;
	size_t n;

	//  root[0]     C
	//  root[1]     :
	//  root[2]     \
    //  root[3]     \0
	//  root[4]     D
	//  root[5]     :
	//  root[6]     \
    //  root[7]     \0
	//  root[8]     \0

	* size = 0LL;

	if (GetLogicalDriveStrings(MAX_PATH, root)) {

		buffer = root;

		while (*buffer) {

			GetVolumeInformation(buffer, volume, MAX_PATH, NULL, NULL, NULL, NULL, 0);

			if (wcslen(volume) == 0)
				wcscpy_s(volume, MAX_PATH, L"Local Disk");

			wcscpy_s(drive, MAX_PATH, buffer);
			n = wcslen(drive);
			drive[n - 1] = '\0';

			swprintf_s(str, MAX_PATH, L"%s (%s)", volume, drive);

			que->Add(str);

			*size += (wcslen(str) * sizeof(wchar_t) + sizeof(int));

			buffer += (n + 1);
		}
	}

	count = que->GetCount();
	*size += ((count + 1) * sizeof(int));
}

// ilagay sa list ang mga directory name
void CClient::FillListWithDirectory(CLinkedList<wchar_t*>* que, wchar_t* str, long long* size)
{
	HANDLE handle;
	WIN32_FIND_DATA data;
	int count;
	wchar_t pathname[MAX_PATH];

	wcscpy_s(pathname, MAX_PATH, str);
	wcscat_s(pathname, MAX_PATH, L"*.*");

	handle = FindFirstFile(pathname, &data);
	if (handle == INVALID_HANDLE_VALUE) return;

	*size = 0LL;

	do {
		if (!wcscmp(data.cFileName, L"..") || !wcscmp(data.cFileName, L".")) continue;
		if (data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {

			que->Add(data.cFileName);

			*size += (wcslen(data.cFileName) * sizeof(wchar_t) + sizeof(int));
		}
	} while (FindNextFile(handle, &data));

	count = que->GetCount();
	*size += ((count + 1) * sizeof(int));

	FindClose(handle);
}

// ilagay sa list ang mga file name
void CClient::FillListWithFile(CLinkedList<wchar_t*>* que, wchar_t* str, long long* size)
{
	HANDLE handle;
	WIN32_FIND_DATA data;
	SYSTEMTIME st1, st2;
	unsigned long long size2;
	int count;
	wchar_t pathname[MAX_PATH], str1[MAX_PATH], str2[50], str3[50];

	wcscpy_s(pathname, MAX_PATH, str);
	wcscat_s(pathname, MAX_PATH, L"*.*");

	handle = FindFirstFile(pathname, &data);
	if (handle == INVALID_HANDLE_VALUE) return;

	*size = 0LL;

	do {
		if (!wcscmp(data.cFileName, L"..") || !wcscmp(data.cFileName, L".")) continue;
		if (data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
			// DO NOTHING
		}
		else {

			wcscpy_s(str1, MAX_PATH, data.cFileName);

			FileTimeToSystemTime(&data.ftLastWriteTime, &st1);
			SystemTimeToTzSpecificLocalTime(NULL, &st1, &st2);
			swprintf_s(str2, 50, L"%2d/%02d/%04d %2d:%02d:%02d", st2.wMonth, st2.wDay, st2.wYear, st2.wHour, st2.wMinute, st2.wSecond);

			size2 = (unsigned long long)data.nFileSizeHigh * ((unsigned long long)MAXDWORD + 1) + (unsigned long long)data.nFileSizeLow;
			FormatWithCommas(str3, 50, size2);

			*size += (wcslen(str1) * sizeof(wchar_t) + sizeof(int));
			*size += (wcslen(str2) * sizeof(wchar_t) + sizeof(int));
			*size += (wcslen(str3) * sizeof(wchar_t) + sizeof(int));

			que->Add(str1);
			que->Add(str2);
			que->Add(str3);
		}

	} while (FindNextFile(handle, &data));

	count = que->GetCount();
	*size += ((count + 1) * sizeof(int));

	FindClose(handle);
}

// ilagay sa linked list order ang mga gagawin in order
void CClient::OnSetOrder(bool* needdata, CLinkedList<int>* order, int* next, int cmd)
{
	*needdata = false;

	switch (cmd) {

	case STRINGS:
		order->Add(GET_INTEGER);
		order->Add(GET_STRING);
		order->Add(COLLECT_STRING);
		order->Add(GET_INTEGER);
		order->Add(SET_ORDER);
		break;

	case CLIENT_ID:
		order->Add(GET_LONGLONG);
		order->Add(GET_CLIENT_ID);
		order->Add(GET_INTEGER);
		order->Add(SET_ORDER);
		break;

	case REQUEST_DRIVE:
		order->Add(ENUMERATE_DRIVE);
		order->Add(GET_INTEGER);
		order->Add(SET_ORDER);
		break;

	case REQUEST_DIRECTORY:
		order->Add(GET_INTEGER);
		order->Add(GET_BUFFER);
		order->Add(ENUMERATE_DIRECTORY);
		order->Add(GET_INTEGER);
		order->Add(SET_ORDER);
		break;

	case REQUEST_FILE:
		order->Add(GET_INTEGER);
		order->Add(GET_BUFFER);
		order->Add(ENUMERATE_FILE);
		order->Add(GET_INTEGER);
		order->Add(SET_ORDER);
		break;

	case REQUEST_FILE_CONTENT:
		order->Add(GET_INTEGER);
		order->Add(GET_BUFFER);
		order->Add(UPLOAD_FILE);
		order->Add(GET_INTEGER);
		order->Add(SET_ORDER);
		break;

	case CLIENT:
		order->Add(GET_LONGLONG);
		order->Add(GET_INTEGER);
		order->Add(GET_STRING);
		order->Add(COLLECT_CLIENT);
		order->Add(GET_INTEGER);
		order->Add(SET_ORDER);
		break;

	case DEVICE:
		order->Add(POPULATE_WITH_DEVICE);
		order->Add(GET_INTEGER);
		order->Add(SET_ORDER);
		break;

	case DRIVE:
		order->Add(POPULATE_WITH_DRIVE);
		order->Add(GET_INTEGER);
		order->Add(SET_ORDER);
		break;

	case FOLDER:
		order->Add(POPULATE_WITH_FOLDER);
		order->Add(GET_INTEGER);
		order->Add(SET_ORDER);
		break;

	case FILE:
		order->Add(POPULATE_WITH_FILE);
		order->Add(GET_INTEGER);
		order->Add(SET_ORDER);
		break;

	case LEAVE:
		order->Add(GET_LONGLONG);
		order->Add(DEPOPULATE_BY_DEVICE);
		order->Add(GET_INTEGER);
		order->Add(SET_ORDER);
		break;

	case PREDOWNLOAD_FILE:
		order->Add(GET_INTEGER);
		order->Add(GET_STRING);
		order->Add(GET_LONGLONG);
		order->Add(PREDOWNLOAD_FILE);
		order->Add(GET_INTEGER);
		order->Add(SET_ORDER);
		break;

	case DOWNLOAD_FILE:
		order->Add(GET_INTEGER);
		order->Add(GET_BUFFER);
		order->Add(DOWNLOAD_FILE);
		order->Add(GET_INTEGER);
		order->Add(SET_ORDER);
		break;

	case UPLOAD_FILE_CANCEL:
		order->Add(UPLOAD_FILE_CANCEL);
		order->Add(GET_INTEGER);
		order->Add(SET_ORDER);
		break;

	default:
		order->Add(GET_INTEGER);
		order->Add(SET_ORDER);
	}

	order->Remove(next);
}

// imove ang mga byte mula index[0] hangang index[1] sa index 0 ng array of char
// 
//   +----+----+----+----+----+----+----+----+----+----+----+----+----+----+----+----+
//   |  0 |  1 |  2 |  3 |  4 |  5 |  6 |  7 |  8 |  9 | 10 | 11 | 12 | 13 | 14 | 15 |
//   +----+----+----+----+----+----+----+----+----+----+----+----+----+----+----+----+
//                ^                                  ^
//                |                                  |
//             index[0]                           index[1]

void CClient::OnMoveData(char* buffer, int* index, int* buffer_size, bool* needdata, CLinkedList<int>* order, int* next)
{
	int n;

	n = index[1] - index[0];

	memmove(buffer, buffer + index[0], n);

	index[0] = 0;
	index[1] = n;

	*buffer_size = BUFFER_SIZE - index[1];

	*needdata = true;

	order->Remove(next);
}

// kunin ang integer (value) na nasa index (index) ng array of char (buffer)
void CClient::OnGetInteger(char* buffer, int* index, CLinkedList<int>* order, int* next, int* value)
{
	int avail_size, req_size;
	int* p;

	avail_size = index[1] - index[0];
	req_size = sizeof(int);

	if (avail_size < req_size) {
		order->Push(GET_INTEGER);
		*next = MOVE_DATA;
		return;
	}

	p = (int*)&buffer[index[0]];
	*value = *p;

	index[0] += req_size;

	order->Remove(next);
}

// kunin ang long long (value) na nasa index (index) ng array of char (buffer)
void CClient::OnGetLongLong(char* buffer, int* index, CLinkedList<int>* order, int* next, long long* value)
{
	int avail_size, req_size;
	long long* p;

	avail_size = index[1] - index[0];
	req_size = sizeof(long long);

	if (avail_size < req_size) {
		order->Push(GET_LONGLONG);
		*next = MOVE_DATA;
		return;
	}

	p = (long long*)&buffer[index[0]];
	*value = *p;

	index[0] += req_size;

	order->Remove(next);
}

// kunin ang string (str) na nasa index (index) ng array of char (buffer)
void CClient::OnGetString(char* buffer, int* index, CLinkedList<int>* order, int* next, int len, wchar_t** str)
{
	int avail_size, req_size, i, k, size;

	size = sizeof(wchar_t);
	avail_size = index[1] - index[0];
	req_size = len * size;

	if (avail_size < req_size) {
		order->Push(GET_STRING);
		*next = MOVE_DATA;
		return;
	}

	if (*str != NULL) delete[] * str;
	*str = new wchar_t[len + 1];

	k = index[0];

	for (i = 0; i < len; i++) {
		*(*str + i) = *((wchar_t*)&buffer[k]);
		k += size;
	}

	*(*str + len) = '\0';

	index[0] += req_size;

	order->Remove(next);
}

// kunin ang id ng receiving client
void CClient::OnGetClientId(CLinkedList<int>* order, int* next, long long value, long long* id)
{
	*id = value;
	order->Remove(next);
}

// kunin ang array of char (value) na nasa index (index) ng array of char (buffer)
void CClient::OnGetBuffer(char* buffer, int* index, CLinkedList<int>* order, int* next, int size, char** value)
{
	int avail_size, req_size, i, k;

	avail_size = index[1] - index[0];
	req_size = size;

	if (avail_size < req_size) {
		order->Push(GET_BUFFER);
		*next = MOVE_DATA;
		return;
	}

	if (*value != NULL) delete[] * value;
	*value = new char[size];

	k = index[0];

	for (i = 0; i < size; i++)
		*(*value + i) = buffer[k++];

	index[0] += req_size;

	order->Remove(next);
}

// ito ang unang tatakbo pagkumonek ang client
void CClient::OnFirstRun(CLinkedList<int>* order, int* next)
{
	Send(JOIN);
	Send(name);

	order->Remove(next);
}

// iadd sa linked list (names, ids) ang pangalan at id ng client (str,  value)
void CClient::OnCollectClient(CLinkedList<int>* order, int* next, wchar_t* str, long long value, CLinkedList<long long>* ids, CLinkedList<wchar_t*>* names)
{
	ids->Add(value);
	names->Add(str);

	order->Remove(next);
}

// iadd sa linked list (que) ang string (str)
void CClient::OnCollectString(CLinkedList<int>* order, int* next, CLinkedList<wchar_t*>* que, wchar_t* str)
{
	que->Add(str);
	order->Remove(next);
}

// Ito ang response sa request ng storage.
void CClient::OnEnumerateDrive(CLinkedList<int>* order, int* next, long long id)
{
	CLinkedList<wchar_t*> que;
	wchar_t* str;
	long long size;

	FillListWithDrive(&que, &size);

	if (que.IsEmpty()) {
		order->Remove(next);
		return;
	}

	Send(FORWARD);
	Send(id);
	Send(size);

	while (!que.IsEmpty()) {

		que.Remove(&str);

		Send(STRINGS);
		Send(str);

		delete[] str;
	}

	Send(DRIVE);

	order->Remove(next);
}

// Ito ang response sa request ng directory.
void CClient::OnEnumerateDirectory(CLinkedList<int>* order, int* next, long long id, char* value)
{
	CLinkedList<wchar_t*> que;
	wchar_t* str;
	long long size;
	wchar_t pathname[MAX_PATH];

	GetPathName(pathname, MAX_PATH, value);

	FillListWithDirectory(&que, pathname, &size);

	if (que.IsEmpty()) {
		order->Remove(next);
		return;
	}

	Send(FORWARD);
	Send(id);
	Send(size);

	while (!que.IsEmpty()) {

		que.Remove(&str);

		Send(STRINGS);
		Send(str);

		delete[] str;
	}

	Send(FOLDER);

	order->Remove(next);
}

// Ito ang response sa request ng file.
void CClient::OnEnumerateFile(CLinkedList<int>* order, int* next, long long id, char* value)
{
	CLinkedList<wchar_t*> que;
	wchar_t* str;
	long long size;
	wchar_t pathname[MAX_PATH];

	GetPathName(pathname, MAX_PATH, value);

	FillListWithFile(&que, pathname, &size);

	if (que.IsEmpty()) {
		order->Remove(next);
		return;
	}

	Send(FORWARD);
	Send(id);
	Send(size);

	while (!que.IsEmpty()) {

		que.Remove(&str);

		Send(STRINGS);
		Send(str);

		delete[] str;
	}

	Send(FILE);

	order->Remove(next);
}

// isend sa client (id) and content ng file (value)
void CClient::OnUploadFile(CLinkedList<int>* order, int* next, long long id, char* value)
{
	CLinkedList<wchar_t*> stack;

	ByteArrayToLinkedList(&stack, value);

	SendMessage(hWnd, WM_UPLOAD_FILE, (WPARAM)id, (LPARAM)&stack);

	order->Remove(next);
}

// lagyan ng mga pangalan ng device ang Tree-View control
void CClient::OnPopulateWithDevice(CLinkedList<int>* order, int* next, CLinkedList<long long>* ids, CLinkedList<wchar_t*>* names)
{
	SendMessage(hWnd, WM_POPULATE_WITH_DEVICE, (WPARAM)names, (LPARAM)ids);

	order->Remove(next);
}

// lagyan ng mga pangalan ng drive ang Tree-View control
void CClient::OnPopulateWithDrive(CLinkedList<int>* order, int* next, CLinkedList<wchar_t*>* que)
{
	SendMessage(hWnd, WM_POPULATE_WITH_DRIVE, 0, (LPARAM)que);

	order->Remove(next);
}

// lagyan ng mga pangalan ng directory ang Tree-View control
void CClient::OnPopulateWithFolder(CLinkedList<int>* order, int* next, CLinkedList<wchar_t*>* que)
{
	SendMessage(hWnd, WM_POPULATE_WITH_FOLDER, 0, (LPARAM)que);

	order->Remove(next);
}

// lagyan ng mga pangalan ng file ang List-View control
void CClient::OnPopulateWithFile(CLinkedList<int>* order, int* next, CLinkedList<wchar_t*>* que)
{
	SendMessage(hWnd, WM_POPULATE_WITH_FILE, 0, (LPARAM)que);

	order->Remove(next);
}

// alisin sa Tree-View control ang device (value)
void CClient::OnDepopulateByDevice(CLinkedList<int>* order, int* next, long long value)
{
	SendMessage(hWnd, WM_DEPOPULATE_BY_DEVICE, 0, (LPARAM)&value);

	order->Remove(next);
}

void CClient::OnPreDownloadFile(CLinkedList<int>* order, int* next, long long value, wchar_t* str)
{
	download_file.PreExecute(hWnd, str, value);

	order->Remove(next);
}

void CClient::OnDownloadFile(CLinkedList<int>* order, int* next, int size, char* buffer)
{
	download_file.ProgressUpdate(buffer, size);

	order->Remove(next);
}

void CClient::OnUploadFileCancel(CLinkedList<int>* order, int* next)
{
	PostMessage(hWnd, WM_UPLOAD_FILE_CANCEL, 0, 0);

	order->Remove(next);
}

// kumonek sa server
void CClient::Run(HWND hWnd, wchar_t* name, wchar_t* address)
{
	this->hWnd = hWnd;
	wcscpy_s(this->address, MAX_ADDRESS_SIZE, address);
	wcscpy_s(this->name, MAX_NAME_STRING, name);

	if (thread != NULL) CloseHandle(thread);

	thread = CreateThread(NULL, 0, Function, this, 0, &thread_id);
}

// dumiskonek sa server
void CClient::Shutdown()
{
	int errcode = shutdown(socket, SD_SEND);

	if (errcode == SOCKET_ERROR) {
		OutputDebugString(GetErrorMessage(WSAGetLastError()));
		OutputDebugString(L"\n");
	}
}

// send integer
void CClient::Send(int value)
{
	const int n = sizeof(int);
	int* p;
	int count;
	char buffer[n];

	p = (int*)buffer;
	*p = value;

	count = send(socket, buffer, n, 0);

	if (count == SOCKET_ERROR) {
		OutputDebugString(GetErrorMessage(WSAGetLastError()));
		OutputDebugString(L"\n");
	}
}

// send long long
void CClient::Send(long long value)
{
	const int n = sizeof(long long);
	long long* p;
	int count;
	char buffer[n];

	p = (long long*)buffer;
	*p = value;

	count = send(socket, buffer, n, 0);

	if (count == SOCKET_ERROR) {
		OutputDebugString(GetErrorMessage(WSAGetLastError()));
		OutputDebugString(L"\n");
	}
}

// send string
void CClient::Send(wchar_t* str)
{
	int count, len, n;

	len = (int)wcslen(str);
	if (len == 0) return;

	Send(len);

	n = len * sizeof(wchar_t);
	count = send(socket, (char*)str, n, 0);

	if (count == SOCKET_ERROR) {
		OutputDebugString(GetErrorMessage(WSAGetLastError()));
		OutputDebugString(L"\n");
	}
}

// send array of char (buffer) of size (size)
void CClient::Send(char* buffer, int size)
{
	int count;

	if (size == 0) return;

	Send(size);
	count = send(socket, buffer, size, 0);

	if (count == SOCKET_ERROR) {
		OutputDebugString(GetErrorMessage(WSAGetLastError()));
		OutputDebugString(L"\n");
	}
}

// cancel download
void CClient::CancelDownload()
{
	download_file.Cancel();
}

// ito ang tatakbo pagnirun ang client
DWORD WINAPI CClient::Function(LPVOID lpParam)
{
	CClient* p = (CClient*)lpParam;
	CLinkedList<int> order;
	CLinkedList<wchar_t*> names;
	CLinkedList<long long> ids;
	SOCKADDR_BTH sab;
	int errcode, count, buffer_size, index[2], next, addrlen;
	char* buffer;
	char* pbuffer;
	bool need_data;
	int ivalue;
	long long llvalue, id;
	wchar_t* string;
	wchar_t str[100];

	swprintf_s(str, 100, L"THE CLIENT THREAD 0x%x HAS STARTED.\n", p->thread_id);
	OutputDebugString(str);

	SendMessage(p->hWnd, WM_CONNECTING, 0, 0);

	addrlen = sizeof(sab);
	errcode = WSAStringToAddress(p->address, AF_BTH, NULL, (LPSOCKADDR)&sab, &addrlen);
	if (errcode == SOCKET_ERROR) {
		OutputDebugString(GetErrorMessage(WSAGetLastError()));
		OutputDebugString(L"\n");
	}

	sab.addressFamily = AF_BTH;
	sab.serviceClassId = guidServiceClass;
	sab.port = 0;

	p->socket = ::socket(AF_BTH, SOCK_STREAM, BTHPROTO_RFCOMM);
	if (p->socket == INVALID_SOCKET) {
		OutputDebugString(GetErrorMessage(WSAGetLastError()));
		OutputDebugString(L"\n");
	}

	errcode = connect(p->socket, (struct sockaddr*)&sab, sizeof(SOCKADDR_BTH));
	if (errcode == SOCKET_ERROR) {
		OutputDebugString(GetErrorMessage(WSAGetLastError()));
		OutputDebugString(L"\n");
	}

	SendMessage(p->hWnd, WM_RUNNING, 0, 0);

	buffer_size = BUFFER_SIZE;
	buffer = new char[buffer_size];
	ivalue = count = 0;
	index[0] = index[1] = 0;
	string = NULL;
	pbuffer = NULL;
	need_data = false;
	next = FIRST_RUN;
	order.Add(GET_INTEGER);
	order.Add(SET_ORDER);

	while (true) {

		//   |<--------------------------------- BUFFER_SIZE ------------------------------->|
		//                                                |<---------- buffer size --------->|
		//             |<------------ on hand ----------->|<------ received------->|
		//   +----+----+----+----+----+----+----+----+----+----+----+----+----+----+----+----+
		//   |  0 |  1 |  2 |  3 |  4 |  5 |  6 |  7 |  8 |  9 | 10 | 11 | 12 | 13 | 14 | 15 |
		//   +----+----+----+----+----+----+----+----+----+----+----+----+----+----+----+----+
		//                ^                                  ^
		//                |                                  |
		//             index[0]                           index[1]

		if (need_data) {

			count = recv(p->socket, &buffer[index[1]], buffer_size, 0);

			if (count <= 0) break;

			index[1] += count;
			need_data = false;
		}

		//p->PrintOutput(next);

		switch (next) {
		case SET_ORDER:						p->OnSetOrder(&need_data, &order, &next, ivalue);							break;
		case MOVE_DATA:						p->OnMoveData(buffer, index, &buffer_size, &need_data, &order, &next);		break;
		case GET_INTEGER:					p->OnGetInteger(buffer, index, &order, &next, &ivalue);						break;
		case GET_LONGLONG:					p->OnGetLongLong(buffer, index, &order, &next, &llvalue);					break;
		case GET_STRING:					p->OnGetString(buffer, index, &order, &next, ivalue, &string);				break;
		case GET_CLIENT_ID:					p->OnGetClientId(&order, &next, llvalue, &id);								break;
		case GET_BUFFER:					p->OnGetBuffer(buffer, index, &order, &next, ivalue, &pbuffer);				break;
		case FIRST_RUN:						p->OnFirstRun(&order, &next);												break;
		case COLLECT_CLIENT:				p->OnCollectClient(&order, &next, string, llvalue, &ids, &names);			break;
		case COLLECT_STRING:				p->OnCollectString(&order, &next, &names, string);							break;
		case ENUMERATE_DRIVE:				p->OnEnumerateDrive(&order, &next, id);										break;
		case ENUMERATE_DIRECTORY:			p->OnEnumerateDirectory(&order, &next, id, pbuffer);						break;
		case ENUMERATE_FILE:				p->OnEnumerateFile(&order, &next, id, pbuffer);								break;
		case UPLOAD_FILE:					p->OnUploadFile(&order, &next, id, pbuffer);								break;
		case POPULATE_WITH_DEVICE:			p->OnPopulateWithDevice(&order, &next, &ids, &names);						break;
		case POPULATE_WITH_DRIVE:			p->OnPopulateWithDrive(&order, &next, &names);								break;
		case POPULATE_WITH_FOLDER:			p->OnPopulateWithFolder(&order, &next, &names);								break;
		case POPULATE_WITH_FILE:			p->OnPopulateWithFile(&order, &next, &names);								break;
		case DEPOPULATE_BY_DEVICE:			p->OnDepopulateByDevice(&order, &next, llvalue);							break;
		case PREDOWNLOAD_FILE:				p->OnPreDownloadFile(&order, &next, llvalue, string);						break;
		case DOWNLOAD_FILE:					p->OnDownloadFile(&order, &next, ivalue, pbuffer);							break;
		case UPLOAD_FILE_CANCEL:			p->OnUploadFileCancel(&order, &next);										break;
		}
	}

	if (string != NULL) delete[] string;
	if (pbuffer != NULL) delete[] pbuffer;
	delete[] buffer;

	errcode = shutdown(p->socket, SD_SEND);
	if (count == SOCKET_ERROR) {
		OutputDebugString(GetErrorMessage(WSAGetLastError()));
		OutputDebugString(L"\n");
	}

	errcode = closesocket(p->socket);
	if (count == SOCKET_ERROR) {
		OutputDebugString(GetErrorMessage(WSAGetLastError()));
		OutputDebugString(L"\n");
	}

	SendMessage(p->hWnd, WM_SHUTTING_DOWN, 0, 0);

	swprintf_s(str, 100, L"THE CLIENT THREAD 0x%x HAS EXITED.\n", p->thread_id);
	OutputDebugString(str);

	return 0;
}
