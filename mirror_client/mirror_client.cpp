
// Mirror
// Client Side gamit ang Bluetooth
//
// companion app : mirror_server

#include "framework.h"
#include "mirror_client.h"
#include "connectdialog.h"
#include "client.h"

const int MAX_LOADSTRING = 100;
const int  IDT_MY_TIMER = 1;

// Struct to track our current reading position in memory
typedef struct {
    const png_byte* data;
    size_t size;
    size_t offset;
} IO_Pointer;

// Global Variables:
HINSTANCE hInst;                                // current instance
WCHAR szTitle[MAX_LOADSTRING];                  // The title bar text
WCHAR szWindowClass[MAX_LOADSTRING];            // main window class name

WSADATA wsadata;
CConnectDialog dlg1;
CClient client;

BITMAPINFOHEADER bih;
png_uint_32 width;
int height;
png_byte* image;

LARGE_INTEGER freq, t1, t2;

int x1, y1, x2, y2;
char target_device[] = { "HA0NEL68" };
bool timerkilled, longclick;

// Forward declarations of functions included in this code module:
LRESULT CALLBACK    WndProc(HWND, UINT, WPARAM, LPARAM);
INT_PTR CALLBACK	DlgProc1(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam);

void OnConnecting(HWND hWnd, WPARAM wParam, LPARAM lParam);
void OnRunning(HWND hWnd, WPARAM wParam, LPARAM lParam);
void OnShuttingDown(HWND hWnd, WPARAM wParam, LPARAM lParam);

void OnImageAvailable(HWND hWnd, WPARAM wParam, LPARAM lParam);

void read_data_fn(png_structp png_ptr, png_bytep out_bytes, png_size_t byte_count_to_read);
void load_png_stream(png_byte* buffer, size_t size, png_byte** image, png_uint_32* width, png_int_32* height, png_uint_16* bit_count);

void ExeAdbCli(char* command);

void DoClick(int x, int y);
void DoLongClick(int x, int y);
void DoSwipe(int x1, int y1, int x2, int y2, long long duration);

void OnLButtonDown(HWND hWnd, WPARAM wParam, int x, int y);
void OnLButtonUp(HWND hWnd, WPARAM wParam, int x, int y);
void OnMouseMove(HWND hWnd, WPARAM wParam, int x, int y);

void OnSize(HWND hWnd, int width, int height);

void OnPaint(HWND hWnd);
void OnCreate(HWND hWnd);
void OnDestroy(HWND hWnd);
void OnClose(HWND hWnd);

void OnClientConnect(HWND hWnd);
void OnClientDisonnect(HWND hWnd);
void OnClientExit(HWND hWnd);

void OnToolsPullDownNotification(HWND hWnd);

int APIENTRY wWinMain(_In_ HINSTANCE hInstance, _In_opt_ HINSTANCE hPrevInstance, _In_ LPWSTR lpCmdLine, _In_ int nCmdShow)
{
    UNREFERENCED_PARAMETER(hPrevInstance);
    UNREFERENCED_PARAMETER(lpCmdLine);

    // Initialize global strings.
    LoadStringW(hInstance, IDS_APP_TITLE, szTitle, MAX_LOADSTRING);
    LoadStringW(hInstance, IDC_MIRRORCLIENT, szWindowClass, MAX_LOADSTRING);

    // Registers the window class.
    WNDCLASSEXW wcex;

    wcex.cbSize = sizeof(WNDCLASSEX);

    wcex.style = CS_HREDRAW | CS_VREDRAW;
    wcex.lpfnWndProc = WndProc;
    wcex.cbClsExtra = 0;
    wcex.cbWndExtra = 0;
    wcex.hInstance = hInstance;
    wcex.hIcon = LoadIcon(hInstance, MAKEINTRESOURCE(IDI_MIRRORCLIENT));
    wcex.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wcex.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wcex.lpszMenuName = MAKEINTRESOURCEW(IDC_MIRRORCLIENT);
    wcex.lpszClassName = szWindowClass;
    wcex.hIconSm = LoadIcon(wcex.hInstance, MAKEINTRESOURCE(IDI_SMALL));

    RegisterClassExW(&wcex);

    // Store instance handle in our global variable.
    hInst = hInstance;

    // Creates main window.
    int X, Y, nWidth, nHeight, Cx, Cy;

    // Lenovo TAB10: 1280 x 800

    Cx = 1280;
    Cy = 800;

    nWidth = Cx + 16;
    nHeight = Cy + 59;

    X = (GetSystemMetrics(SM_CXSCREEN) - nWidth) / 2;
    Y = (GetSystemMetrics(SM_CYSCREEN) - nHeight) / 4;

    HWND hWnd = CreateWindowW(szWindowClass, szTitle, WS_OVERLAPPEDWINDOW,
        X, Y, nWidth, nHeight, nullptr, nullptr, hInstance, nullptr);

    if (!hWnd)
        return FALSE;

    ShowWindow(hWnd, nCmdShow);
    UpdateWindow(hWnd);

    HACCEL hAccelTable = LoadAccelerators(hInstance, MAKEINTRESOURCE(IDC_MIRRORCLIENT));

    MSG msg;

    // main message loop
    while (GetMessage(&msg, nullptr, 0, 0))
    {
        if (!TranslateAccelerator(msg.hwnd, hAccelTable, &msg))
        {
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }
    }

    return (int)msg.wParam;
}

// Processes messages for the main window.
LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
    int dx, dy;

    switch (message)
    {
    case WM_TIMER:

        if (wParam == IDT_MY_TIMER) {

            if (!timerkilled) {
                KillTimer(hWnd, IDT_MY_TIMER);
                timerkilled = true;
            }

            dx = abs(x2 - x1);
            dy = abs(y2 - y1);

            if (dx == 0 && dy == 0) {
                longclick = true;
                DoLongClick(x1, y1);
            }
        }
        else {
            return DefWindowProc(hWnd, message, wParam, lParam);
        }

        break;

    case WM_CONNECTING:     OnConnecting(hWnd, wParam, lParam);     break;
    case WM_RUNNING:        OnRunning(hWnd, wParam, lParam);        break;
    case WM_SHUTTING_DOWN:  OnShuttingDown(hWnd, wParam, lParam);   break;
    case WM_IMAGE_AVAILABLE:OnImageAvailable(hWnd, wParam, lParam); break;

    case WM_COMMAND:

        switch (LOWORD(wParam))
        {
        case IDM_CONNECT:                   OnClientConnect(hWnd);	            break;
        case IDM_DISCONNECT:                OnClientDisonnect(hWnd);            break;
        case IDM_EXIT:		                OnClientExit(hWnd);                 break;
        case IDM_PULL_DOWN_NOTIFICATION:    OnToolsPullDownNotification(hWnd);  break;
        default:
            return DefWindowProc(hWnd, message, wParam, lParam);
        }
        break;

    case WM_LBUTTONDOWN:    OnLButtonDown(hWnd, wParam, LOWORD(lParam), HIWORD(lParam));    break;
    case WM_LBUTTONUP:	    OnLButtonUp(hWnd, wParam, LOWORD(lParam), HIWORD(lParam));      break;
    case WM_MOUSEMOVE:	    OnMouseMove(hWnd, wParam, LOWORD(lParam), HIWORD(lParam));		break;
    case WM_SIZE:           OnSize(hWnd, LOWORD(lParam), HIWORD(lParam));   break;
    case WM_PAINT:          OnPaint(hWnd);                                              break;
    case WM_CREATE:         OnCreate(hWnd);                                             break;
    case WM_DESTROY:        OnDestroy(hWnd);                                            break;
    case WM_CLOSE:          OnClose(hWnd);                                              break;

    default:
        return DefWindowProc(hWnd, message, wParam, lParam);
    }
    return 0;
}

INT_PTR CALLBACK DlgProc1(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
    return dlg1.Proc(hWnd, message, wParam, lParam);
}

void OnConnecting(HWND hWnd, WPARAM wParam, LPARAM lParam)
{
    HMENU hMenu = GetMenu(hWnd);
    EnableMenuItem(hMenu, IDM_CONNECT, MF_DISABLED);
    EnableMenuItem(hMenu, IDM_DISCONNECT, MF_ENABLED);
    EnableMenuItem(hMenu, IDM_EXIT, MF_DISABLED);

    wchar_t str[MAX_LOADSTRING];
    wcscpy_s(str, MAX_LOADSTRING, szTitle);
    wcscat_s(str, MAX_LOADSTRING, L" - CONNECTING ...");
    SetWindowText(hWnd, str);
}

void OnRunning(HWND hWnd, WPARAM wParam, LPARAM lParam)
{
    HMENU hMenu = GetMenu(hWnd);
    EnableMenuItem(hMenu, IDM_CONNECT, MF_DISABLED);
    EnableMenuItem(hMenu, IDM_DISCONNECT, MF_ENABLED);
    EnableMenuItem(hMenu, IDM_EXIT, MF_DISABLED);
    EnableMenuItem(hMenu, IDM_PULL_DOWN_NOTIFICATION, MF_ENABLED);

    wchar_t str[MAX_LOADSTRING];
    wcscpy_s(str, MAX_LOADSTRING, szTitle);
    wcscat_s(str, MAX_LOADSTRING, L" - ONLINE");
    SetWindowText(hWnd, str);
}

void OnShuttingDown(HWND hWnd, WPARAM wParam, LPARAM lParam)
{
    wchar_t str[MAX_LOADSTRING];
    wcscpy_s(str, MAX_LOADSTRING, szTitle);
    wcscat_s(str, MAX_LOADSTRING, L" - OFFLINE");
    SetWindowText(hWnd, str);

    HMENU hMenu = GetMenu(hWnd);
    EnableMenuItem(hMenu, IDM_CONNECT, MF_ENABLED);
    EnableMenuItem(hMenu, IDM_DISCONNECT, MF_DISABLED);
    EnableMenuItem(hMenu, IDM_EXIT, MF_ENABLED);
    EnableMenuItem(hMenu, IDM_PULL_DOWN_NOTIFICATION, MF_DISABLED);
}

void OnImageAvailable(HWND hWnd, WPARAM wParam, LPARAM lParam)
{
    int size = (int)wParam;
    png_byte* buffer = (png_byte*)lParam;
    png_uint_16 bit_count;

    load_png_stream(buffer, size, &image, &width, &height, &bit_count);

    bih.biWidth = width;
    bih.biHeight = -height;
    bih.biBitCount = bit_count;

    InvalidateRect(hWnd, NULL, FALSE);
}

// Custom callback function called by libpng whenever it needs more bytes
void read_data_fn(png_structp png_ptr, png_bytep out_bytes, png_size_t byte_count_to_read)
{
    IO_Pointer* io_ptr = (IO_Pointer*)png_get_io_ptr(png_ptr);

    if (!io_ptr) {
        png_error(png_ptr, "Read callback missing MemReader pointer");
        return;
    }

    if (io_ptr->offset + byte_count_to_read > io_ptr->size) {
        png_error(png_ptr, "Attempted to read past end of memory buffer");
        return;
    }

    // Copy the requested bytes and advance the offset
    memcpy(out_bytes, io_ptr->data + io_ptr->offset, byte_count_to_read);
    io_ptr->offset += byte_count_to_read;
}

void load_png_stream(png_byte* buffer, size_t size, png_byte** image, png_uint_32* width, png_int_32* height, png_uint_16* bit_count)
{
    bool result = true;
    const unsigned int number = 8;
    png_infop end_info;
    png_structp png_ptr;
    png_infop info_ptr;
    IO_Pointer io_ptr;
    png_size_t rowbytes;
    png_byte color_type;
    png_bytepp row_pointers;

    // Optional: Verify the 8-byte PNG signature
    if (png_sig_cmp(buffer, 0, number)) return;

    // allocate and initialize
    png_ptr = png_create_read_struct(PNG_LIBPNG_VER_STRING, NULL, NULL, NULL);
    if (!png_ptr) return;

    info_ptr = png_create_info_struct(png_ptr);
    if (!info_ptr) {
        png_destroy_read_struct(&png_ptr, (png_infopp)NULL, (png_infopp)NULL);
        return;
    }

    end_info = png_create_info_struct(png_ptr);
    if (!end_info) {
        png_destroy_read_struct(&png_ptr, &info_ptr, (png_infopp)NULL);
        return;
    }

    // set up error handling
    if (setjmp(png_jmpbuf(png_ptr))) {
        png_destroy_read_struct(&png_ptr, &info_ptr, &end_info);
        return;
    }

    // Set up our memory pointer (offset starts at 0 because libpng will read the 8-byte signature)
    // Register the custom read function instead of png_init_io()
    io_ptr = { buffer, size, 0 };
    png_set_read_fn(png_ptr, &io_ptr, read_data_fn);

    // Read header info up to the actual image data
    png_read_info(png_ptr, info_ptr);

    // Read image's color type
    color_type = png_get_color_type(png_ptr, info_ptr);

    switch (color_type) {
    case PNG_COLOR_TYPE_RGB:        *bit_count = 24; break;
    case PNG_COLOR_TYPE_RGB_ALPHA:  *bit_count = 32; break;
    default: OutputDebugString(L"PNG_COLOR_TYPE_RGB_EWAN\n");
    }

    // Swap Red and Blue channels (RGB -> BGR or RGBA -> BGRA)
    if (color_type == PNG_COLOR_TYPE_RGB || color_type == PNG_COLOR_TYPE_RGB_ALPHA || color_type == PNG_COLOR_TYPE_PALETTE)
        png_set_bgr(png_ptr);

    // Read image size
    *width = png_get_image_width(png_ptr, info_ptr);
    *height = png_get_image_height(png_ptr, info_ptr);

    // row_pointers is for pointing to image_data for reading the png with libpng
    row_pointers = new png_bytep[*height];

    // Read number of bytes for row of an image
    rowbytes = png_get_rowbytes(png_ptr, info_ptr);

    // set the individual row_pointers to point at the correct offsets of image data
    if (*image != NULL) delete[] * image;
    *image = new png_byte[rowbytes * (*height)];

    size_t i, k;

    k = 0;

    for (i = 0; i < *height; i++) {
        row_pointers[i] = &(*image)[k];
        k += rowbytes;
    }

    // Read the entire image
    png_read_image(png_ptr, row_pointers);

    // free all memory
    delete[] row_pointers;

    png_destroy_read_struct(&png_ptr, &info_ptr, &end_info);
}

// square icon sa baba ng Lenovo tab10
// adb shell input tap 794 764

void ExeAdbCli(char* command) {
    HANDLE hReadPipe, hWritePipe;
    SECURITY_ATTRIBUTES sa = { sizeof(SECURITY_ATTRIBUTES), NULL, TRUE };

    if (!CreatePipe(&hReadPipe, &hWritePipe, &sa, 0)) {
        OutputDebugString(L"Error: CreatePipe failed\n");
        return;
    }

    // Ensure the read handle is not inherited
    SetHandleInformation(hReadPipe, HANDLE_FLAG_INHERIT, 0);

    STARTUPINFOA si = { sizeof(STARTUPINFOA) };
    si.dwFlags = STARTF_USESHOWWINDOW | STARTF_USESTDHANDLES;
    si.wShowWindow = SW_HIDE; // Hides the console window
    si.hStdOutput = hWritePipe;
    si.hStdError = hWritePipe;

    PROCESS_INFORMATION pi = { 0 };

    if (!CreateProcessA(NULL,    // No module name (use command line)
        command,                 // Command line
        NULL,                    // Process handle not inheritable
        NULL,                    // Thread handle not inheritable
        TRUE,                    // handles are inherited
        CREATE_NO_WINDOW,        // creation flags
        NULL,                    // Use parent's environment block
        NULL,                    // Use parent's starting directory
        &si,                     // Pointer to STARTUPINFO structure
        &pi))                    // Pointer to PROCESS_INFORMATION structure
    {
        CloseHandle(hReadPipe);
        CloseHandle(hWritePipe);
        OutputDebugString(L"Error: CreateProcess failed\n");
        return;
    }

    // Close write end in parent process so ReadFile reaches EOF when child finishes
    CloseHandle(hWritePipe);

    char buffer[256];
    DWORD bytesRead;
    BOOL bSuccess;

    for (;;) {

        bSuccess = ReadFile(hReadPipe, buffer, 256, &bytesRead, NULL);

        if (!bSuccess || &bytesRead == 0)
            break;
    }

    // Wait until child process exits.
    WaitForSingleObject(pi.hProcess, INFINITE);

    // Close process and thread handles. 
    CloseHandle(pi.hProcess);
    CloseHandle(pi.hThread);

    CloseHandle(hReadPipe);
}

void DoClick(int x, int y)
{
    char str[100];

    OutputDebugString(L"click          ");

    sprintf_s(str, 100, "adb -s %s shell input tap %d %d", target_device, x, y);
    ExeAdbCli(str);

    OutputDebugStringA(str);
    OutputDebugStringA("\n");
}

void DoLongClick(int x, int y)
{
    char str[100];

    OutputDebugString(L"long click     ");

    sprintf_s(str, 100, "adb -s %s shell input swipe %d %d %d %d %d", target_device, x, y, x, y, 1000);
    ExeAdbCli(str);

    OutputDebugStringA(str);
    OutputDebugStringA("\n");
}

void DoSwipe(int x1, int y1, int x2, int y2, long long duration)
{
    char str[100];

    OutputDebugString(L"swipe          ");

    sprintf_s(str, 100, "adb -s %s shell input swipe %d %d %d %d %lld", target_device, x1, y1, x2, y2, duration);

    ExeAdbCli(str);

    OutputDebugStringA(str);
    OutputDebugStringA("\n");
}

void OnLButtonDown(HWND hWnd, WPARAM wParam, int x, int y)
{
    x1 = x; y1 = y;

    timerkilled = false;
    SetTimer(hWnd, IDT_MY_TIMER, 300, NULL);

    QueryPerformanceCounter(&t1);
}

void OnLButtonUp(HWND hWnd, WPARAM wParam, int x, int y)
{
    int dx, dy;
    LONGLONG duration;

    if (!timerkilled) {
        KillTimer(hWnd, IDT_MY_TIMER);
        timerkilled = true;
    }

    dx = abs(x2 - x1);
    dy = abs(y2 - y1);

    if (!longclick && dx < 3 && dy < 3)
        DoClick(x, y);

    longclick = false;

    if (dx > 10 || dy > 10) {

        QueryPerformanceCounter(&t2);
        duration = ((t2.QuadPart - t1.QuadPart) * 1000) / freq.QuadPart;

        DoSwipe(x1, y1, x2, y2, duration);
    }
}

void OnMouseMove(HWND hWnd, WPARAM wParam, int x, int y)
{
    x2 = x; y2 = y;
}

void OnSize(HWND hWnd, int width, int height)
{
    ::width = width;
    ::height = height;

    bih.biWidth = width;
    bih.biHeight = height;
}

void OnPaint(HWND hWnd)
{
    PAINTSTRUCT ps;
    HDC hDC;
    HDC hdcMem;
    HBITMAP hBitmap;

    hDC = BeginPaint(hWnd, &ps);

    // creates a bitmap compatible with the device hDC
    hBitmap = CreateCompatibleBitmap(hDC, width, height);

    // sets the pixels in a compatible bitmap hBitmap using the color data found in the bih
    SetDIBits(hDC, hBitmap, 0, height, image, (BITMAPINFO*)&bih, DIB_RGB_COLORS);

    // creates a memory device context
    hdcMem = CreateCompatibleDC(NULL);

    // select bitmap into memory device context
    SelectObject(hdcMem, hBitmap);

    BitBlt(hDC, 0, 0, width, height, hdcMem, 0, 0, SRCCOPY);

    // release resources
    DeleteObject(hdcMem);
    DeleteObject(hBitmap);

    EndPaint(hWnd, &ps);
}

void OnCreate(HWND hWnd)
{
    wchar_t text[MAX_LOADSTRING];
    wcscpy_s(text, MAX_LOADSTRING, szTitle);
    wcscat_s(text, MAX_LOADSTRING, L" - OFFLINE");
    SetWindowText(hWnd, text);

    HMENU hMenu = GetMenu(hWnd);
    EnableMenuItem(hMenu, IDM_CONNECT, MF_ENABLED);
    EnableMenuItem(hMenu, IDM_DISCONNECT, MF_DISABLED);
    EnableMenuItem(hMenu, IDM_EXIT, MF_ENABLED);
    EnableMenuItem(hMenu, IDM_PULL_DOWN_NOTIFICATION, MF_DISABLED);

    QueryPerformanceFrequency(&freq);

    timerkilled = true;
    longclick = false;

    image = NULL;

    bih.biSize = sizeof(BITMAPINFOHEADER);
    bih.biPlanes = 1;
    bih.biBitCount = 24;
    bih.biCompression = BI_RGB;
    bih.biSizeImage = 0;
    bih.biXPelsPerMeter = 0;
    bih.biYPelsPerMeter = 0;
    bih.biClrUsed = 0;
    bih.biClrImportant = 0;

    // initialize ang winsock
    int errcode = WSAStartup(MAKEWORD(2, 2), &wsadata);

    if (errcode != 0)
        OutputDebugString(GetErrorMessage(WSAGetLastError()));
}

void OnDestroy(HWND hWnd)
{
    if (image != NULL) delete[] image;

    WSACleanup();

    PostQuitMessage(0);
}

void OnClose(HWND hWnd)
{
    MessageBox(hWnd, L"Gamitin ang Exit menu.", L"Paalala", MB_ICONINFORMATION);
}

void OnClientConnect(HWND hWnd)
{
    wchar_t* address = dlg1.Show(hWnd, hInst, DlgProc1);
    if (address == NULL) return;

    client.Run(hWnd, address);
}

void OnClientDisonnect(HWND hWnd)
{
    client.Shutdown();
}

void OnClientExit(HWND hWnd)
{
    DestroyWindow(hWnd);
}

void OnToolsPullDownNotification(HWND hWnd)
{
    int x1, y1, x2, y2, duration;
    char str[100];

    OutputDebugStringA("pull down notification\n");

    x1 = x2 = 500;
    y1 = 10;
    y2 = 1500;

    duration = 300;

    sprintf_s(str, 100, "adb -s %s shell input swipe %d %d %d %d %d", target_device, x1, y1, x2, y2, duration);
    ExeAdbCli(str);

    OutputDebugStringA(str);
    OutputDebugStringA("\n");
}
