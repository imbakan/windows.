
#include "framework.h"
#include "client.h"

CClient::CClient(HWND hWnd, HWND hList, SOCKET socket)
{
	thread = NULL;
	wcscpy_s(name, MAX_NAME_STRING, L"");
	this->hWnd = hWnd;
	this->hList = hList;
	this->socket = socket;
}

CClient::~CClient()
{
	if (thread != NULL) CloseHandle(thread);
}

void CClient::Run()
{
	if (thread != NULL) CloseHandle(thread);

	thread = CreateThread(NULL, 0, Function, this, 0, &thread_id);
}

void CClient::Shutdown()
{
	int errcode = shutdown(socket, SD_SEND);

	if (errcode == SOCKET_ERROR) {
		OutputDebugString(GetErrorMessage(WSAGetLastError()));
		OutputDebugString(L"\n");
	}
}

wchar_t* CClient::GetName()
{
	return name;
}

long long CClient::GetId()
{
	return id;
}

void CClient::OnSetOrder(bool* needdata, CLinkedList<int>* order, int* next, int cmd)
{
	*needdata = false;

	switch (cmd) {

	case JOIN:
		order->Add(GET_INTEGER);
		order->Add(GET_STRING);
		order->Add(RUNNING);
		order->Add(GET_INTEGER);
		order->Add(SET_ORDER);
		break;

	case FORWARD:
		order->Add(GET_LONGLONG);
		order->Add(GET_LONGLONG);
		order->Add(GET_CLIENT_OBJECT);
		order->Add(SEND_CLIENT_ID);
		order->Add(FORWARD);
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

void CClient::OnGetLongLong(char* buffer, int* index, CLinkedList<int>* order, int* next, CLinkedList<long long>* arrayll)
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
	arrayll->Add(*p);

	index[0] += req_size;

	order->Remove(next);
}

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

void CClient::OnGetClientObject(CLinkedList<int>* order, int* next, CLinkedList <long long>* arrayll, long long* size, CClient** client)
{
	CClient* item;
	LV_ITEM lvi;
	int i, n;
	long long id;

	arrayll->Remove(&id);
	arrayll->Remove(size);

	n = ListView_GetItemCount(hList);

	lvi.mask = LVIF_PARAM;

	for (i = 0; i < n; i++) {

		lvi.iItem = i;
		ListView_GetItem(hList, &lvi);

		item = (CClient*)lvi.lParam;

		if (id == item->GetId()) {
			*client = item;
			break;
		}
	}

	order->Remove(next);
}

void CClient::OnRunning(CLinkedList<int>* order, int* next, wchar_t* str)
{
	wcscpy_s(name, MAX_NAME_STRING, str);

	SendMessage(hWnd, WM_CLIENT_RUNNING, 0, (LPARAM)this);

	order->Remove(next);
}

void CClient::OnForward(char* buffer, int* index, int* buffer_size, bool* needdata, CLinkedList<int>* order, int* next, CClient* client, long long* data_size)
{
	int avail_size;

	avail_size = index[1] - index[0];

	if (avail_size < *data_size) {

		if (avail_size > 0)
			client->Send(&buffer[index[0]], avail_size);

		index[0] = index[1] = 0;
		*buffer_size = BUFFER_SIZE;
		*data_size -= avail_size;
		*needdata = true;
	}
	else {

		client->Send(&buffer[index[0]], (int)*data_size);

		index[0] += (int)*data_size;
		order->Remove(next);
	}
}

void CClient::OnSendClientId(CLinkedList<int>* order, int* next, CClient* client)
{
	client->Send(CClient::CLIENT_ID);
	client->Send(id);

	order->Remove(next);
}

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

void CClient::Send(char* buffer, int size)
{
	int count;

	count = send(socket, buffer, size, 0);

	if (count == SOCKET_ERROR) {
		OutputDebugString(GetErrorMessage(WSAGetLastError()));
		OutputDebugString(L"\n");
	}
}

void CClient::PrintOutput(int cmd)
{
	switch (cmd) {
	case SET_ORDER:		OutputDebugString(L"SET_ORDER\n");		break;
	case MOVE_DATA:		OutputDebugString(L"MOVE_DATA\n");		break;
	case GET_INTEGER:	OutputDebugString(L"GET_INTEGER\n");	break;
	case GET_LONGLONG:	OutputDebugString(L"GET_LONGLONG\n");	break;
	case GET_STRING:	OutputDebugString(L"GET_STRING\n");		break;
	case GET_CLIENT_OBJECT:	OutputDebugString(L"GET_CLIENT_OBJECT\n");	break;
	case RUNNING:		OutputDebugString(L"RUNNING\n");		break;
	case FORWARD:		OutputDebugString(L"FORWARD\n");		break;
	case SEND_CLIENT_ID:OutputDebugString(L"SEND_CLIENT_ID\n"); break;
	default:			OutputDebugString(L"**************\n"); break;
	}
}

DWORD WINAPI CClient::Function(LPVOID lpParam)
{
	CClient* p = (CClient*)lpParam;
	CClient* client;
	CLinkedList<int> order;
	CLinkedList<long long> array_ll;
	int errcode, count, buffer_size, index[2], next;
	char* buffer;
	bool need_data;
	int ivalue;
	long long size;
	wchar_t* string;
	wchar_t str[100];

	swprintf_s(str, 100, L"THE CLIENT THREAD 0x%x HAS STARTED.\n", p->thread_id);
	OutputDebugString(str);

	client = NULL;
	buffer_size = BUFFER_SIZE;
	buffer = new char[buffer_size];
	count = 0;
	index[0] = index[1] = 0;
	need_data = true;
	string = NULL;
	next = GET_INTEGER;
	order.Add(SET_ORDER);

	p->id = (long long)GetTickCount64();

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
		case SET_ORDER:						p->OnSetOrder(&need_data, &order, &next, ivalue);										break;
		case MOVE_DATA:						p->OnMoveData(buffer, index, &buffer_size, &need_data, &order, &next);					break;
		case GET_INTEGER:					p->OnGetInteger(buffer, index, &order, &next, &ivalue);											break;
		case GET_LONGLONG:					p->OnGetLongLong(buffer, index, &order, &next, &array_ll);								break;
		case GET_STRING:					p->OnGetString(buffer, index, &order, &next, ivalue, &string);								break;
		case GET_CLIENT_OBJECT:				p->OnGetClientObject(&order, &next, &array_ll, &size, &client);							break;
		case RUNNING:						p->OnRunning(&order, &next, string);															break;
		case FORWARD:						p->OnForward(buffer, index, &buffer_size, &need_data, &order, &next, client, &size);	break;
		case SEND_CLIENT_ID:                p->OnSendClientId(&order, &next, client);															break;
		}

	}

	if (string != NULL) delete[] string;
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

	PostMessage(p->hWnd, WM_CLIENT_SHUTTING_DOWN, 0, (LPARAM)p);

	swprintf_s(str, 100, L"THE CLIENT THREAD 0x%x HAS EXITED.\n", p->thread_id);
	OutputDebugString(str);

	return 0;
}