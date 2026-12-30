// header.h : include file for standard system include files,
// or project specific include files
//

#pragma once

#include "targetver.h"

#define WIN32_LEAN_AND_MEAN             // Exclude rarely-used stuff from Windows headers

#define WM_CONNECTING		WM_USER + 5
#define WM_RUNNING			WM_USER + 6
#define WM_SHUTTING_DOWN	WM_USER + 7
#define WM_IMAGE_AVAILABLE	WM_USER + 8

// Windows Header Files
#include <windows.h>
#include <commctrl.h>
#include <winsock2.h>
#include <ws2bth.h>
#include <initguid.h>

// C RunTime Header Files
#include <stdlib.h>
#include <stdio.h>
#include <stdio.h>
#include <malloc.h>
#include <memory.h>
#include <tchar.h>
#include <time.h> 

// png headers
#include <png.h>

wchar_t* GetErrorMessage(int err);

/*
comctl32.lib
ws2_32.lib
libpngd.lib
libpng.lib
zlibstatd.lib
zlibstat.lib
*/