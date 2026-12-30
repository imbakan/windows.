
#include "framework.h"
#include "client.h"

CClient::CClient()
{
	thread = NULL;
	hWnd = NULL;

	image = NULL;
}

CClient::~CClient()
{
	if (thread != NULL) CloseHandle(thread);
	if (image != NULL) delete[] image;
}

void CClient::Run(HWND hWnd, wchar_t* address)
{
	this->hWnd = hWnd;
	wcscpy_s(this->address, MAX_ADDRESS_SIZE, address);

	if (thread != NULL) CloseHandle(thread);

	thread = CreateThread(NULL, 0, Function, this, 0, &thread_id);
}

int CClient::GetInteger(char* buffer)
{
	int value;
	int* p;

	p = (int*)buffer;
	value = *p;

	return value;
}

void CClient::Shutdown()
{
	int errcode = shutdown(socket, SD_SEND);

	if (errcode == SOCKET_ERROR) {
		OutputDebugString(GetErrorMessage(WSAGetLastError()));
		OutputDebugString(L"\n");
	}
}

DWORD WINAPI CClient::Function(LPVOID lpParam)
{
	CClient* p = (CClient*)lpParam;
	SOCKADDR_BTH sab;
	int addrlen, errcode, count, index, buffer_size;
	wchar_t str[100];

	swprintf_s(str, 100, L"THE CLIENT THREAD 0X%x HAS STARTED.\n", p->thread_id);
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

	int image_size, total;
	char* buffer;
	bool toggle;

	toggle = true;

	index = 0;
	buffer_size = sizeof(int);

	buffer = new char[buffer_size];

	while (true) {

		count = recv(p->socket, &buffer[index], buffer_size, 0);

		if (count <= 0) break;

		if (toggle) {

			toggle = false;

			image_size = p->GetInteger((char*)&buffer[index]);

			if (buffer != NULL) delete[] buffer;
			buffer = new char[image_size];

			index = 0;
			total = 0;
		}
		else {

			index += count;
			buffer_size = image_size - index;

			total += count;

			if (total == image_size) {

				SendMessage(p->hWnd, WM_IMAGE_AVAILABLE, (WPARAM)image_size, (LPARAM)buffer);

				toggle = true;

				index = 0;
				buffer_size = sizeof(int);

				if (buffer != NULL) delete[] buffer;
				buffer = new char[buffer_size];

			}
		}
	}

	if (buffer != NULL) delete[] buffer;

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

	swprintf_s(str, 100, L"THE CLIENT THREAD 0X%x HAS EXITED.\n", p->thread_id);
	OutputDebugString(str);

	return 0;
}
