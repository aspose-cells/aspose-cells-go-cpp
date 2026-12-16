// Copyright (c) 2001-2025 Aspose Pty Ltd. All Rights Reserved.
// Powered by Aspose.Cells.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "CellsFunctionMap.h"
#include "aspose_loader_api.h"

static char g_aspose_error[1024] = {0};

static void aspose_set_error(const char* message) {
    snprintf(g_aspose_error, sizeof(g_aspose_error), "%s",
             message ? message : "unknown error");
}

const char* aspose_load_error(void) {
    return g_aspose_error;
}

#if defined(_WIN32)
#include <windows.h>
#include <wchar.h>
#ifndef LOAD_LIBRARY_SEARCH_DLL_LOAD_DIR
#define LOAD_LIBRARY_SEARCH_DLL_LOAD_DIR 0x00000100
#endif
#ifndef LOAD_LIBRARY_SEARCH_DEFAULT_DIRS
#define LOAD_LIBRARY_SEARCH_DEFAULT_DIRS 0x00001000
#endif

static HMODULE g_aspose_cells_module = NULL;
static HMODULE g_aspose_wrapper_module = NULL;

static wchar_t* aspose_utf8_to_wide(const char* s) {
    int n;
    wchar_t* w;
    if (!s) return NULL;
    n = MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, s, -1, NULL, 0);
    if (n <= 0) {
        n = MultiByteToWideChar(CP_ACP, 0, s, -1, NULL, 0);
        if (n <= 0) return NULL;
        w = (wchar_t*)malloc(sizeof(wchar_t) * (size_t)n);
        if (!w) return NULL;
        MultiByteToWideChar(CP_ACP, 0, s, -1, w, n);
        return w;
    }
    w = (wchar_t*)malloc(sizeof(wchar_t) * (size_t)n);
    if (!w) return NULL;
    MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, s, -1, w, n);
    return w;
}

static wchar_t* aspose_join_wide(const wchar_t* dir, const wchar_t* file) {
    size_t dl = wcslen(dir), fl = wcslen(file);
    int sep = (dl > 0 && dir[dl - 1] != L'\\' && dir[dl - 1] != L'/');
    wchar_t* out = (wchar_t*)malloc(sizeof(wchar_t) * (dl + (size_t)sep + fl + 1));
    if (!out) return NULL;
    wmemcpy(out, dir, dl);
    if (sep) out[dl++] = L'\\';
    wmemcpy(out + dl, file, fl);
    out[dl + fl] = L'\0';
    return out;
}

static void* aspose_resolve_sym(const char* name) {
    if (!g_aspose_wrapper_module) return NULL;
    return (void*)GetProcAddress(g_aspose_wrapper_module, name);
}

static int aspose_platform_load(const char* dir_utf8) {
    wchar_t* wdir;
    wchar_t* aspose_path;
    wchar_t* wrapper_path;
    const DWORD flags = LOAD_LIBRARY_SEARCH_DLL_LOAD_DIR | LOAD_LIBRARY_SEARCH_DEFAULT_DIRS;
    char msg[768];
    if (!dir_utf8 || !dir_utf8[0]) {
        aspose_set_error("empty native library directory");
        return 1;
    }
    wdir = aspose_utf8_to_wide(dir_utf8);
    if (!wdir) {
        snprintf(msg, sizeof(msg), "failed to convert library directory to UTF-16: %s", dir_utf8);
        aspose_set_error(msg);
        return 1;
    }
    aspose_path = aspose_join_wide(wdir, L"Aspose.Cells.dll");
    wrapper_path = aspose_join_wide(wdir, L"Aspose.Cells.CWrapper.dll");
    free(wdir);
    if (!aspose_path || !wrapper_path) {
        free(aspose_path); free(wrapper_path);
        aspose_set_error("out of memory");
        return 1;
    }
    g_aspose_cells_module = LoadLibraryExW(aspose_path, NULL, flags);
    if (!g_aspose_cells_module) {
        DWORD err = GetLastError();
        g_aspose_cells_module = LoadLibraryW(aspose_path);
        if (!g_aspose_cells_module) {
            snprintf(msg, sizeof(msg), "LoadLibraryExW(Aspose.Cells.dll) failed (error %lu): %s",
                     (unsigned long)err, dir_utf8);
            aspose_set_error(msg);
            free(aspose_path); free(wrapper_path);
            return 1;
        }
    }
    g_aspose_wrapper_module = LoadLibraryExW(wrapper_path, NULL, flags);
    if (!g_aspose_wrapper_module) {
        DWORD err = GetLastError();
        g_aspose_wrapper_module = LoadLibraryW(wrapper_path);
        if (!g_aspose_wrapper_module) {
            snprintf(msg, sizeof(msg), "LoadLibraryExW(Aspose.Cells.CWrapper.dll) failed (error %lu): %s",
                     (unsigned long)err, dir_utf8);
            aspose_set_error(msg);
            free(aspose_path); free(wrapper_path);
            return 1;
        }
    }
    free(aspose_path);
    free(wrapper_path);
    return 0;
}

#else
#include <dlfcn.h>

static void* g_aspose_cells_module = NULL;
static void* g_aspose_wrapper_module = NULL;

static void* aspose_resolve_sym(const char* name) {
    if (!g_aspose_wrapper_module) return NULL;
    return dlsym(g_aspose_wrapper_module, name);
}

static char* aspose_join_path(const char* dir, const char* file) {
    size_t dl = strlen(dir), fl = strlen(file);
    int sep = (dl > 0 && dir[dl - 1] != '/');
    char* out = (char*)malloc(dl + (size_t)sep + fl + 1);
    if (!out) return NULL;
    memcpy(out, dir, dl);
    if (sep) out[dl++] = '/';
    memcpy(out + dl, file, fl);
    out[dl + fl] = '\0';
    return out;
}

static int aspose_platform_load(const char* dir_utf8) {
    char* aspose_path;
    char* wrapper_path;
    char msg[768];
    const char* err;
    if (!dir_utf8 || !dir_utf8[0]) {
        aspose_set_error("empty native library directory");
        return 1;
    }
    aspose_path = aspose_join_path(dir_utf8, "libAspose.Cells.so");
    wrapper_path = aspose_join_path(dir_utf8, "libAspose.Cells.CWrapper.so");
    if (!aspose_path || !wrapper_path) {
        free(aspose_path); free(wrapper_path);
        aspose_set_error("out of memory");
        return 1;
    }
    dlerror();
    g_aspose_cells_module = dlopen(aspose_path, RTLD_NOW | RTLD_GLOBAL);
    if (!g_aspose_cells_module) {
        err = dlerror();
        snprintf(msg, sizeof(msg), "dlopen(libAspose.Cells.so) failed: %s", err ? err : "unknown error");
        aspose_set_error(msg);
        free(aspose_path); free(wrapper_path);
        return 1;
    }
    dlerror();
    g_aspose_wrapper_module = dlopen(wrapper_path, RTLD_NOW | RTLD_GLOBAL);
    if (!g_aspose_wrapper_module) {
        err = dlerror();
        snprintf(msg, sizeof(msg), "dlopen(libAspose.Cells.CWrapper.so) failed: %s", err ? err : "unknown error");
        aspose_set_error(msg);
        free(aspose_path); free(wrapper_path);
        return 1;
    }
    free(aspose_path);
    free(wrapper_path);
    return 0;
}
#endif

/* Resolved function pointers. */
typedef void (*aspose_pfn_Startup)(void);
static aspose_pfn_Startup aspose_ptr_Startup = NULL;
typedef void (*aspose_pfn_Cleanup)(void);
static aspose_pfn_Cleanup aspose_ptr_Cleanup = NULL;
typedef void* (*aspose_pfn_Get_Date)(int, int, int, int, int, int);
static aspose_pfn_Get_Date aspose_ptr_Get_Date = NULL;
typedef void (*aspose_pfn_Delete_GetDate)(void*);
static aspose_pfn_Delete_GetDate aspose_ptr_Delete_GetDate = NULL;
typedef c_return_ptr_value* (*aspose_pfn_New_Object_Null)(void);
static aspose_pfn_New_Object_Null aspose_ptr_New_Object_Null = NULL;
typedef c_return_ptr_value* (*aspose_pfn_ReferredAreaEnumerator_GetCurrent)(void*);
static aspose_pfn_ReferredAreaEnumerator_GetCurrent aspose_ptr_ReferredAreaEnumerator_GetCurrent = NULL;
typedef c_return_bool_value* (*aspose_pfn_ReferredAreaEnumerator_MoveNext)(void*);
static aspose_pfn_ReferredAreaEnumerator_MoveNext aspose_ptr_ReferredAreaEnumerator_MoveNext = NULL;
typedef c_return_void_value* (*aspose_pfn_ReferredAreaEnumerator_Reset)(void*);
static aspose_pfn_ReferredAreaEnumerator_Reset aspose_ptr_ReferredAreaEnumerator_Reset = NULL;
typedef void (*aspose_pfn_Delete_ReferredAreaEnumerator)(void*);
static aspose_pfn_Delete_ReferredAreaEnumerator aspose_ptr_Delete_ReferredAreaEnumerator = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellEnumerator_GetCurrent)(void*);
static aspose_pfn_CellEnumerator_GetCurrent aspose_ptr_CellEnumerator_GetCurrent = NULL;
typedef c_return_bool_value* (*aspose_pfn_CellEnumerator_MoveNext)(void*);
static aspose_pfn_CellEnumerator_MoveNext aspose_ptr_CellEnumerator_MoveNext = NULL;
typedef c_return_void_value* (*aspose_pfn_CellEnumerator_Reset)(void*);
static aspose_pfn_CellEnumerator_Reset aspose_ptr_CellEnumerator_Reset = NULL;
typedef void (*aspose_pfn_Delete_CellEnumerator)(void*);
static aspose_pfn_Delete_CellEnumerator aspose_ptr_Delete_CellEnumerator = NULL;
typedef c_return_ptr_value* (*aspose_pfn_ExternalLinkEnumerator_GetCurrent)(void*);
static aspose_pfn_ExternalLinkEnumerator_GetCurrent aspose_ptr_ExternalLinkEnumerator_GetCurrent = NULL;
typedef c_return_bool_value* (*aspose_pfn_ExternalLinkEnumerator_MoveNext)(void*);
static aspose_pfn_ExternalLinkEnumerator_MoveNext aspose_ptr_ExternalLinkEnumerator_MoveNext = NULL;
typedef c_return_void_value* (*aspose_pfn_ExternalLinkEnumerator_Reset)(void*);
static aspose_pfn_ExternalLinkEnumerator_Reset aspose_ptr_ExternalLinkEnumerator_Reset = NULL;
typedef void (*aspose_pfn_Delete_ExternalLinkEnumerator)(void*);
static aspose_pfn_Delete_ExternalLinkEnumerator aspose_ptr_Delete_ExternalLinkEnumerator = NULL;
typedef c_return_ptr_value* (*aspose_pfn_FilterValueEnumerator_GetCurrent)(void*);
static aspose_pfn_FilterValueEnumerator_GetCurrent aspose_ptr_FilterValueEnumerator_GetCurrent = NULL;
typedef c_return_bool_value* (*aspose_pfn_FilterValueEnumerator_MoveNext)(void*);
static aspose_pfn_FilterValueEnumerator_MoveNext aspose_ptr_FilterValueEnumerator_MoveNext = NULL;
typedef c_return_void_value* (*aspose_pfn_FilterValueEnumerator_Reset)(void*);
static aspose_pfn_FilterValueEnumerator_Reset aspose_ptr_FilterValueEnumerator_Reset = NULL;
typedef void (*aspose_pfn_Delete_FilterValueEnumerator)(void*);
static aspose_pfn_Delete_FilterValueEnumerator aspose_ptr_Delete_FilterValueEnumerator = NULL;
typedef c_return_ptr_value* (*aspose_pfn_RowEnumerator_GetCurrent)(void*);
static aspose_pfn_RowEnumerator_GetCurrent aspose_ptr_RowEnumerator_GetCurrent = NULL;
typedef c_return_bool_value* (*aspose_pfn_RowEnumerator_MoveNext)(void*);
static aspose_pfn_RowEnumerator_MoveNext aspose_ptr_RowEnumerator_MoveNext = NULL;
typedef c_return_void_value* (*aspose_pfn_RowEnumerator_Reset)(void*);
static aspose_pfn_RowEnumerator_Reset aspose_ptr_RowEnumerator_Reset = NULL;
typedef void (*aspose_pfn_Delete_RowEnumerator)(void*);
static aspose_pfn_Delete_RowEnumerator aspose_ptr_Delete_RowEnumerator = NULL;
typedef c_return_ptr_value* (*aspose_pfn_TextParagraphEnumerator_GetCurrent)(void*);
static aspose_pfn_TextParagraphEnumerator_GetCurrent aspose_ptr_TextParagraphEnumerator_GetCurrent = NULL;
typedef c_return_bool_value* (*aspose_pfn_TextParagraphEnumerator_MoveNext)(void*);
static aspose_pfn_TextParagraphEnumerator_MoveNext aspose_ptr_TextParagraphEnumerator_MoveNext = NULL;
typedef c_return_void_value* (*aspose_pfn_TextParagraphEnumerator_Reset)(void*);
static aspose_pfn_TextParagraphEnumerator_Reset aspose_ptr_TextParagraphEnumerator_Reset = NULL;
typedef void (*aspose_pfn_Delete_TextParagraphEnumerator)(void*);
static aspose_pfn_Delete_TextParagraphEnumerator aspose_ptr_Delete_TextParagraphEnumerator = NULL;
typedef c_return_ptr_value* (*aspose_pfn_ChartPointEnumerator_GetCurrent)(void*);
static aspose_pfn_ChartPointEnumerator_GetCurrent aspose_ptr_ChartPointEnumerator_GetCurrent = NULL;
typedef c_return_bool_value* (*aspose_pfn_ChartPointEnumerator_MoveNext)(void*);
static aspose_pfn_ChartPointEnumerator_MoveNext aspose_ptr_ChartPointEnumerator_MoveNext = NULL;
typedef c_return_void_value* (*aspose_pfn_ChartPointEnumerator_Reset)(void*);
static aspose_pfn_ChartPointEnumerator_Reset aspose_ptr_ChartPointEnumerator_Reset = NULL;
typedef void (*aspose_pfn_Delete_ChartPointEnumerator)(void*);
static aspose_pfn_Delete_ChartPointEnumerator aspose_ptr_Delete_ChartPointEnumerator = NULL;
typedef c_return_ptr_value* (*aspose_pfn_DigitalSignatureEnumerator_GetCurrent)(void*);
static aspose_pfn_DigitalSignatureEnumerator_GetCurrent aspose_ptr_DigitalSignatureEnumerator_GetCurrent = NULL;
typedef c_return_bool_value* (*aspose_pfn_DigitalSignatureEnumerator_MoveNext)(void*);
static aspose_pfn_DigitalSignatureEnumerator_MoveNext aspose_ptr_DigitalSignatureEnumerator_MoveNext = NULL;
typedef c_return_void_value* (*aspose_pfn_DigitalSignatureEnumerator_Reset)(void*);
static aspose_pfn_DigitalSignatureEnumerator_Reset aspose_ptr_DigitalSignatureEnumerator_Reset = NULL;
typedef void (*aspose_pfn_Delete_DigitalSignatureEnumerator)(void*);
static aspose_pfn_Delete_DigitalSignatureEnumerator aspose_ptr_Delete_DigitalSignatureEnumerator = NULL;
typedef c_return_void_value* (*aspose_pfn_Cell_PutValue_Null)(void*);
static aspose_pfn_Cell_PutValue_Null aspose_ptr_Cell_PutValue_Null = NULL;
typedef c_return_bool_value* (*aspose_pfn_CellsGoFunctoinZZZA)(const char *, void*);
static aspose_pfn_CellsGoFunctoinZZZA aspose_ptr_CellsGoFunctoinZZZA = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZZB)(const char *, void*, bool);
static aspose_pfn_CellsGoFunctoinZZZB aspose_ptr_CellsGoFunctoinZZZB = NULL;
typedef c_return_int_value* (*aspose_pfn_CellsGoFunctoinZZZC)(const char *, void*);
static aspose_pfn_CellsGoFunctoinZZZC aspose_ptr_CellsGoFunctoinZZZC = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZZD)(const char *, void*, int32_t);
static aspose_pfn_CellsGoFunctoinZZZD aspose_ptr_CellsGoFunctoinZZZD = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZZE)(const char *, void*);
static aspose_pfn_CellsGoFunctoinZZZE aspose_ptr_CellsGoFunctoinZZZE = NULL;
typedef c_return_bool_value* (*aspose_pfn_CellsGoFunctoinZZZF)(const char *, void*, char*);
static aspose_pfn_CellsGoFunctoinZZZF aspose_ptr_CellsGoFunctoinZZZF = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZZG)(const char *, void*, int32_t, int32_t, int32_t);
static aspose_pfn_CellsGoFunctoinZZZG aspose_ptr_CellsGoFunctoinZZZG = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZZH)(const char *, void*, void*);
static aspose_pfn_CellsGoFunctoinZZZH aspose_ptr_CellsGoFunctoinZZZH = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZZI)(const char *, void*);
static aspose_pfn_CellsGoFunctoinZZZI aspose_ptr_CellsGoFunctoinZZZI = NULL;
typedef c_return_int_value* (*aspose_pfn_CellsGoFunctoinZZZJ)(const char *, void*);
static aspose_pfn_CellsGoFunctoinZZZJ aspose_ptr_CellsGoFunctoinZZZJ = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZZK)(const char *, void*, int);
static aspose_pfn_CellsGoFunctoinZZZK aspose_ptr_CellsGoFunctoinZZZK = NULL;
typedef c_return_string_value* (*aspose_pfn_CellsGoFunctoinZZZL)(const char *, void*);
static aspose_pfn_CellsGoFunctoinZZZL aspose_ptr_CellsGoFunctoinZZZL = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZZM)(const char *, void*, char*);
static aspose_pfn_CellsGoFunctoinZZZM aspose_ptr_CellsGoFunctoinZZZM = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZZN)(const char *, void*, bool);
static aspose_pfn_CellsGoFunctoinZZZN aspose_ptr_CellsGoFunctoinZZZN = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZZO)(const char *, void*, int32_t, char*);
static aspose_pfn_CellsGoFunctoinZZZO aspose_ptr_CellsGoFunctoinZZZO = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZZP)(const char *, void*, int32_t, int, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t);
static aspose_pfn_CellsGoFunctoinZZZP aspose_ptr_CellsGoFunctoinZZZP = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZZQ)(const char *, void*, int32_t, bool, bool, int32_t);
static aspose_pfn_CellsGoFunctoinZZZQ aspose_ptr_CellsGoFunctoinZZZQ = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZZR)(const char *, void*, int32_t, int);
static aspose_pfn_CellsGoFunctoinZZZR aspose_ptr_CellsGoFunctoinZZZR = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZZS)(const char *, void*, int32_t, void*);
static aspose_pfn_CellsGoFunctoinZZZS aspose_ptr_CellsGoFunctoinZZZS = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZZT)(const char *, void*, int32_t, int, void*, void*);
static aspose_pfn_CellsGoFunctoinZZZT aspose_ptr_CellsGoFunctoinZZZT = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZZU)(const char *, void*, int32_t, int, int32_t);
static aspose_pfn_CellsGoFunctoinZZZU aspose_ptr_CellsGoFunctoinZZZU = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZZV)(const char *, void*, int32_t, int, void*);
static aspose_pfn_CellsGoFunctoinZZZV aspose_ptr_CellsGoFunctoinZZZV = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZZW)(const char *, void*, int32_t, int, void*, bool, int, void*);
static aspose_pfn_CellsGoFunctoinZZZW aspose_ptr_CellsGoFunctoinZZZW = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZZX)(const char *, void*);
static aspose_pfn_CellsGoFunctoinZZZX aspose_ptr_CellsGoFunctoinZZZX = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZZY)(const char *, void*, bool);
static aspose_pfn_CellsGoFunctoinZZZY aspose_ptr_CellsGoFunctoinZZZY = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZAA)(const char *);
static aspose_pfn_CellsGoFunctoinZZAA aspose_ptr_CellsGoFunctoinZZAA = NULL;
typedef c_return_double_value* (*aspose_pfn_CellsGoFunctoinZZAB)(const char *, void*);
static aspose_pfn_CellsGoFunctoinZZAB aspose_ptr_CellsGoFunctoinZZAB = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZAC)(const char *, void*, double);
static aspose_pfn_CellsGoFunctoinZZAC aspose_ptr_CellsGoFunctoinZZAC = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZAD)(const char *, void*);
static aspose_pfn_CellsGoFunctoinZZAD aspose_ptr_CellsGoFunctoinZZAD = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZAE)(const char *, void*, void*);
static aspose_pfn_CellsGoFunctoinZZAE aspose_ptr_CellsGoFunctoinZZAE = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZAF)(const char *, void*, int);
static aspose_pfn_CellsGoFunctoinZZAF aspose_ptr_CellsGoFunctoinZZAF = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZAG)(const char *, void*, int32_t);
static aspose_pfn_CellsGoFunctoinZZAG aspose_ptr_CellsGoFunctoinZZAG = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZAH)(const char *, void*, int32_t, int32_t, int32_t);
static aspose_pfn_CellsGoFunctoinZZAH aspose_ptr_CellsGoFunctoinZZAH = NULL;
typedef c_return_string_value* (*aspose_pfn_CellsGoFunctoinZZAI)(const char *, void*, int32_t);
static aspose_pfn_CellsGoFunctoinZZAI aspose_ptr_CellsGoFunctoinZZAI = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZAJ)(const char *, void*, void*, int32_t);
static aspose_pfn_CellsGoFunctoinZZAJ aspose_ptr_CellsGoFunctoinZZAJ = NULL;
typedef c_return_bool_value* (*aspose_pfn_CellsGoFunctoinZZAK)(const char *, void*, void*);
static aspose_pfn_CellsGoFunctoinZZAK aspose_ptr_CellsGoFunctoinZZAK = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZAL)(const char *, void*, char*, bool, bool);
static aspose_pfn_CellsGoFunctoinZZAL aspose_ptr_CellsGoFunctoinZZAL = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZAM)(const char *, void*, char*, bool);
static aspose_pfn_CellsGoFunctoinZZAM aspose_ptr_CellsGoFunctoinZZAM = NULL;
typedef c_return_string_value* (*aspose_pfn_CellsGoFunctoinZZAN)(const char *, void*, int);
static aspose_pfn_CellsGoFunctoinZZAN aspose_ptr_CellsGoFunctoinZZAN = NULL;
typedef c_return_float_value* (*aspose_pfn_CellsGoFunctoinZZAO)(const char *, void*);
static aspose_pfn_CellsGoFunctoinZZAO aspose_ptr_CellsGoFunctoinZZAO = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZAP)(const char *, void*, void*, bool);
static aspose_pfn_CellsGoFunctoinZZAP aspose_ptr_CellsGoFunctoinZZAP = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZAQ)(const char *, void*, void*, void*);
static aspose_pfn_CellsGoFunctoinZZAQ aspose_ptr_CellsGoFunctoinZZAQ = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZAR)(const char *, void*, char*, void*);
static aspose_pfn_CellsGoFunctoinZZAR aspose_ptr_CellsGoFunctoinZZAR = NULL;
typedef c_return_string_value* (*aspose_pfn_CellsGoFunctoinZZAS)(const char *, void*, bool, bool);
static aspose_pfn_CellsGoFunctoinZZAS aspose_ptr_CellsGoFunctoinZZAS = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZAT)(const char *, void*, char*, void*, void*);
static aspose_pfn_CellsGoFunctoinZZAT aspose_ptr_CellsGoFunctoinZZAT = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZAU)(const char *, void*, char*, int32_t, int32_t);
static aspose_pfn_CellsGoFunctoinZZAU aspose_ptr_CellsGoFunctoinZZAU = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZAV)(const char *, void*, char*, int32_t, int32_t, void*);
static aspose_pfn_CellsGoFunctoinZZAV aspose_ptr_CellsGoFunctoinZZAV = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZAW)(const char *, void*, char*, int32_t, int32_t, void*, void*, int32_t, int32_t);
static aspose_pfn_CellsGoFunctoinZZAW aspose_ptr_CellsGoFunctoinZZAW = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZAX)(const char *, void*);
static aspose_pfn_CellsGoFunctoinZZAX aspose_ptr_CellsGoFunctoinZZAX = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZAY)(const char *, void*, bool);
static aspose_pfn_CellsGoFunctoinZZAY aspose_ptr_CellsGoFunctoinZZAY = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZBA)(const char *, void*, char*, void*, bool);
static aspose_pfn_CellsGoFunctoinZZBA aspose_ptr_CellsGoFunctoinZZBA = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZBB)(const char *, void*, char*, void*, void*, int32_t, int32_t, bool, bool);
static aspose_pfn_CellsGoFunctoinZZBB aspose_ptr_CellsGoFunctoinZZBB = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZBC)(const char *, void*, char*, void*, void*, int32_t, int32_t, bool, bool, void*);
static aspose_pfn_CellsGoFunctoinZZBC aspose_ptr_CellsGoFunctoinZZBC = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZBD)(const char *, void*, int32_t, int32_t, char*, char*, void*, int32_t, int32_t);
static aspose_pfn_CellsGoFunctoinZZBD aspose_ptr_CellsGoFunctoinZZBD = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZBE)(const char *, void*, int32_t, int32_t, char*, bool, void*, int32_t, int32_t);
static aspose_pfn_CellsGoFunctoinZZBE aspose_ptr_CellsGoFunctoinZZBE = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZBF)(const char *, void*, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t, void*, int32_t, int32_t);
static aspose_pfn_CellsGoFunctoinZZBF aspose_ptr_CellsGoFunctoinZZBF = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZBG)(const char *, void*, int32_t, int32_t, int32_t, int32_t, bool, void*, int32_t, int32_t);
static aspose_pfn_CellsGoFunctoinZZBG aspose_ptr_CellsGoFunctoinZZBG = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZBH)(const char *, void*, int32_t, int32_t);
static aspose_pfn_CellsGoFunctoinZZBH aspose_ptr_CellsGoFunctoinZZBH = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZBI)(const char *, void*, char*, char*, void*);
static aspose_pfn_CellsGoFunctoinZZBI aspose_ptr_CellsGoFunctoinZZBI = NULL;
typedef c_return_string_value* (*aspose_pfn_CellsGoFunctoinZZBJ)(const char *, void*, bool);
static aspose_pfn_CellsGoFunctoinZZBJ aspose_ptr_CellsGoFunctoinZZBJ = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZBK)(const char *, void*);
static aspose_pfn_CellsGoFunctoinZZBK aspose_ptr_CellsGoFunctoinZZBK = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZBL)(const char *, void*, void*, int32_t);
static aspose_pfn_CellsGoFunctoinZZBL aspose_ptr_CellsGoFunctoinZZBL = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZBM)(const char *, int32_t, int32_t, int32_t, int32_t);
static aspose_pfn_CellsGoFunctoinZZBM aspose_ptr_CellsGoFunctoinZZBM = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZBN)(const char *, char*, char*);
static aspose_pfn_CellsGoFunctoinZZBN aspose_ptr_CellsGoFunctoinZZBN = NULL;
typedef c_return_int_value* (*aspose_pfn_CellsGoFunctoinZZBO)(const char *, void*);
static aspose_pfn_CellsGoFunctoinZZBO aspose_ptr_CellsGoFunctoinZZBO = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZBP)(const char *, void*, int32_t);
static aspose_pfn_CellsGoFunctoinZZBP aspose_ptr_CellsGoFunctoinZZBP = NULL;
typedef c_return_long_value* (*aspose_pfn_CellsGoFunctoinZZBQ)(const char *, void*);
static aspose_pfn_CellsGoFunctoinZZBQ aspose_ptr_CellsGoFunctoinZZBQ = NULL;
typedef c_return_bool_value* (*aspose_pfn_CellsGoFunctoinZZBR)(const char *, void*, int32_t);
static aspose_pfn_CellsGoFunctoinZZBR aspose_ptr_CellsGoFunctoinZZBR = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZBS)(const char *, void*, char*, char*);
static aspose_pfn_CellsGoFunctoinZZBS aspose_ptr_CellsGoFunctoinZZBS = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZBT)(const char *, void*, int32_t, int32_t, int32_t, int32_t);
static aspose_pfn_CellsGoFunctoinZZBT aspose_ptr_CellsGoFunctoinZZBT = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZBU)(const char *, void*, char*);
static aspose_pfn_CellsGoFunctoinZZBU aspose_ptr_CellsGoFunctoinZZBU = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZBV)(const char *, void*, int32_t, int32_t, bool);
static aspose_pfn_CellsGoFunctoinZZBV aspose_ptr_CellsGoFunctoinZZBV = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZBW)(const char *, void*, void*, int32_t, int32_t, int32_t, bool);
static aspose_pfn_CellsGoFunctoinZZBW aspose_ptr_CellsGoFunctoinZZBW = NULL;
typedef c_return_int_value* (*aspose_pfn_CellsGoFunctoinZZBX)(const char *, void*, int32_t, int32_t, int32_t, void*);
static aspose_pfn_CellsGoFunctoinZZBX aspose_ptr_CellsGoFunctoinZZBX = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZBY)(const char *, void*, char*, char*, bool, int32_t, int32_t);
static aspose_pfn_CellsGoFunctoinZZBY aspose_ptr_CellsGoFunctoinZZBY = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZCA)(const char *, void*, void*, int32_t, char*, bool, int32_t, int32_t);
static aspose_pfn_CellsGoFunctoinZZCA aspose_ptr_CellsGoFunctoinZZCA = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZCB)(const char *, void*, char*, void*, int32_t, int32_t);
static aspose_pfn_CellsGoFunctoinZZCB aspose_ptr_CellsGoFunctoinZZCB = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZCC)(const char *, void*, void*, int32_t, void*, int32_t, int32_t);
static aspose_pfn_CellsGoFunctoinZZCC aspose_ptr_CellsGoFunctoinZZCC = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZCD)(const char *, void*, int32_t, int32_t, int32_t, int32_t);
static aspose_pfn_CellsGoFunctoinZZCD aspose_ptr_CellsGoFunctoinZZCD = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZCE)(const char *, void*, int32_t, int32_t, int32_t, int32_t, bool);
static aspose_pfn_CellsGoFunctoinZZCE aspose_ptr_CellsGoFunctoinZZCE = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZCF)(const char *, void*, int32_t, int32_t, int32_t, int32_t, bool, bool);
static aspose_pfn_CellsGoFunctoinZZCF aspose_ptr_CellsGoFunctoinZZCF = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZCG)(const char *, void*, int32_t, double);
static aspose_pfn_CellsGoFunctoinZZCG aspose_ptr_CellsGoFunctoinZZCG = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZCH)(const char *, void*, int32_t, int32_t);
static aspose_pfn_CellsGoFunctoinZZCH aspose_ptr_CellsGoFunctoinZZCH = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZCI)(const char *, void*, int32_t, int32_t, double);
static aspose_pfn_CellsGoFunctoinZZCI aspose_ptr_CellsGoFunctoinZZCI = NULL;
typedef c_return_double_value* (*aspose_pfn_CellsGoFunctoinZZCJ)(const char *, void*, int32_t, bool, int);
static aspose_pfn_CellsGoFunctoinZZCJ aspose_ptr_CellsGoFunctoinZZCJ = NULL;
typedef c_return_double_value* (*aspose_pfn_CellsGoFunctoinZZCK)(const char *, void*, int32_t);
static aspose_pfn_CellsGoFunctoinZZCK aspose_ptr_CellsGoFunctoinZZCK = NULL;
typedef c_return_int_value* (*aspose_pfn_CellsGoFunctoinZZCL)(const char *, void*, int32_t);
static aspose_pfn_CellsGoFunctoinZZCL aspose_ptr_CellsGoFunctoinZZCL = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZCM)(const char *, void*, int32_t, void*, void*);
static aspose_pfn_CellsGoFunctoinZZCM aspose_ptr_CellsGoFunctoinZZCM = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZCN)(const char *, void*, void*, int32_t, int32_t, int32_t, void*);
static aspose_pfn_CellsGoFunctoinZZCN aspose_ptr_CellsGoFunctoinZZCN = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZCO)(const char *, void*, void*, int32_t, int32_t);
static aspose_pfn_CellsGoFunctoinZZCO aspose_ptr_CellsGoFunctoinZZCO = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZCP)(const char *, void*, void*, int32_t, int32_t, int32_t);
static aspose_pfn_CellsGoFunctoinZZCP aspose_ptr_CellsGoFunctoinZZCP = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZCQ)(const char *, void*, void*, int32_t, int32_t, int32_t, int32_t);
static aspose_pfn_CellsGoFunctoinZZCQ aspose_ptr_CellsGoFunctoinZZCQ = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZCR)(const char *, void*, void*, int32_t, int32_t, int32_t, void*, void*);
static aspose_pfn_CellsGoFunctoinZZCR aspose_ptr_CellsGoFunctoinZZCR = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZCS)(const char *, void*, bool, int32_t);
static aspose_pfn_CellsGoFunctoinZZCS aspose_ptr_CellsGoFunctoinZZCS = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZCT)(const char *, void*, int32_t, int32_t, bool);
static aspose_pfn_CellsGoFunctoinZZCT aspose_ptr_CellsGoFunctoinZZCT = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZCU)(const char *, void*, int32_t, bool);
static aspose_pfn_CellsGoFunctoinZZCU aspose_ptr_CellsGoFunctoinZZCU = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZCV)(const char *, void*, int32_t, int32_t, void*);
static aspose_pfn_CellsGoFunctoinZZCV aspose_ptr_CellsGoFunctoinZZCV = NULL;
typedef c_return_bool_value* (*aspose_pfn_CellsGoFunctoinZZCW)(const char *, void*, int32_t, int32_t, int32_t, int32_t);
static aspose_pfn_CellsGoFunctoinZZCW aspose_ptr_CellsGoFunctoinZZCW = NULL;
typedef c_return_bool_value* (*aspose_pfn_CellsGoFunctoinZZCX)(const char *, void*, int32_t, int32_t);
static aspose_pfn_CellsGoFunctoinZZCX aspose_ptr_CellsGoFunctoinZZCX = NULL;
typedef c_return_bool_value* (*aspose_pfn_CellsGoFunctoinZZCY)(const char *, void*, int32_t, int32_t, bool);
static aspose_pfn_CellsGoFunctoinZZCY aspose_ptr_CellsGoFunctoinZZCY = NULL;
typedef c_return_bool_value* (*aspose_pfn_CellsGoFunctoinZZDA)(const char *, void*, int32_t, int32_t, void*);
static aspose_pfn_CellsGoFunctoinZZDA aspose_ptr_CellsGoFunctoinZZDA = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZDB)(const char *, void*, char*, int32_t, int32_t, char*);
static aspose_pfn_CellsGoFunctoinZZDB aspose_ptr_CellsGoFunctoinZZDB = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZDC)(const char *, void*, void*, void*);
static aspose_pfn_CellsGoFunctoinZZDC aspose_ptr_CellsGoFunctoinZZDC = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZDD)(const char *, void*, void*, void*, void*);
static aspose_pfn_CellsGoFunctoinZZDD aspose_ptr_CellsGoFunctoinZZDD = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZDE)(const char *, void*, void*, int32_t, int32_t, int);
static aspose_pfn_CellsGoFunctoinZZDE aspose_ptr_CellsGoFunctoinZZDE = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZDF)(const char *, void*, void*, int32_t, int, bool);
static aspose_pfn_CellsGoFunctoinZZDF aspose_ptr_CellsGoFunctoinZZDF = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZDG)(const char *, void*, void*, int);
static aspose_pfn_CellsGoFunctoinZZDG aspose_ptr_CellsGoFunctoinZZDG = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZDH)(const char *, void*, void*, int32_t, int);
static aspose_pfn_CellsGoFunctoinZZDH aspose_ptr_CellsGoFunctoinZZDH = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZDI)(const char *, void*, int32_t, int32_t, int32_t, int32_t, int);
static aspose_pfn_CellsGoFunctoinZZDI aspose_ptr_CellsGoFunctoinZZDI = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZDJ)(const char *, void*, int32_t, int32_t, int32_t, int32_t);
static aspose_pfn_CellsGoFunctoinZZDJ aspose_ptr_CellsGoFunctoinZZDJ = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZDK)(const char *, void*, void*);
static aspose_pfn_CellsGoFunctoinZZDK aspose_ptr_CellsGoFunctoinZZDK = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZDL)(const char *, void*, void*, int32_t, int, void*, int32_t);
static aspose_pfn_CellsGoFunctoinZZDL aspose_ptr_CellsGoFunctoinZZDL = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZDM)(const char *, void*, void*, int32_t, int, void*, int32_t, bool, bool, bool);
static aspose_pfn_CellsGoFunctoinZZDM aspose_ptr_CellsGoFunctoinZZDM = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZDN)(const char *, void*, int32_t, int32_t, int32_t, int32_t, bool, void*, int32_t);
static aspose_pfn_CellsGoFunctoinZZDN aspose_ptr_CellsGoFunctoinZZDN = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZDO)(const char *, void*, bool, int32_t, int32_t);
static aspose_pfn_CellsGoFunctoinZZDO aspose_ptr_CellsGoFunctoinZZDO = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZDP)(const char *, void*, int32_t, int32_t, bool);
static aspose_pfn_CellsGoFunctoinZZDP aspose_ptr_CellsGoFunctoinZZDP = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZDQ)(const char *, void*, int32_t, int32_t, int);
static aspose_pfn_CellsGoFunctoinZZDQ aspose_ptr_CellsGoFunctoinZZDQ = NULL;
typedef c_return_int_value* (*aspose_pfn_CellsGoFunctoinZZDR)(const char *);
static aspose_pfn_CellsGoFunctoinZZDR aspose_ptr_CellsGoFunctoinZZDR = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZDS)(const char *, int);
static aspose_pfn_CellsGoFunctoinZZDS aspose_ptr_CellsGoFunctoinZZDS = NULL;
typedef c_return_double_value* (*aspose_pfn_CellsGoFunctoinZZDT)(const char *);
static aspose_pfn_CellsGoFunctoinZZDT aspose_ptr_CellsGoFunctoinZZDT = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZDU)(const char *, double);
static aspose_pfn_CellsGoFunctoinZZDU aspose_ptr_CellsGoFunctoinZZDU = NULL;
typedef c_return_double_value* (*aspose_pfn_CellsGoFunctoinZZDV)(const char *, char*, void*, double);
static aspose_pfn_CellsGoFunctoinZZDV aspose_ptr_CellsGoFunctoinZZDV = NULL;
typedef c_return_string_value* (*aspose_pfn_CellsGoFunctoinZZDW)(const char *);
static aspose_pfn_CellsGoFunctoinZZDW aspose_ptr_CellsGoFunctoinZZDW = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZDX)(const char *, char*, int32_t*, int32_t*);
static aspose_pfn_CellsGoFunctoinZZDX aspose_ptr_CellsGoFunctoinZZDX = NULL;
typedef c_return_string_value* (*aspose_pfn_CellsGoFunctoinZZDY)(const char *, int32_t, int32_t);
static aspose_pfn_CellsGoFunctoinZZDY aspose_ptr_CellsGoFunctoinZZDY = NULL;
typedef c_return_string_value* (*aspose_pfn_CellsGoFunctoinZZEA)(const char *, int32_t);
static aspose_pfn_CellsGoFunctoinZZEA aspose_ptr_CellsGoFunctoinZZEA = NULL;
typedef c_return_int_value* (*aspose_pfn_CellsGoFunctoinZZEB)(const char *, char*);
static aspose_pfn_CellsGoFunctoinZZEB aspose_ptr_CellsGoFunctoinZZEB = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZEC)(const char *, double, bool);
static aspose_pfn_CellsGoFunctoinZZEC aspose_ptr_CellsGoFunctoinZZEC = NULL;
typedef c_return_double_value* (*aspose_pfn_CellsGoFunctoinZZED)(const char *, void*, bool);
static aspose_pfn_CellsGoFunctoinZZED aspose_ptr_CellsGoFunctoinZZED = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZEE)(const char *, char*);
static aspose_pfn_CellsGoFunctoinZZEE aspose_ptr_CellsGoFunctoinZZEE = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZEF)(const char *, void*, int32_t, char*, char*);
static aspose_pfn_CellsGoFunctoinZZEF aspose_ptr_CellsGoFunctoinZZEF = NULL;
typedef c_return_string_value* (*aspose_pfn_CellsGoFunctoinZZEG)(const char *, char*);
static aspose_pfn_CellsGoFunctoinZZEG aspose_ptr_CellsGoFunctoinZZEG = NULL;
typedef c_return_string_value* (*aspose_pfn_CellsGoFunctoinZZEH)(const char *, char*, char);
static aspose_pfn_CellsGoFunctoinZZEH aspose_ptr_CellsGoFunctoinZZEH = NULL;
typedef c_return_bool_value* (*aspose_pfn_CellsGoFunctoinZZEI)(const char *, char*);
static aspose_pfn_CellsGoFunctoinZZEI aspose_ptr_CellsGoFunctoinZZEI = NULL;
typedef c_return_bool_value* (*aspose_pfn_CellsGoFunctoinZZEJ)(const char *);
static aspose_pfn_CellsGoFunctoinZZEJ aspose_ptr_CellsGoFunctoinZZEJ = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZEK)(const char *, bool);
static aspose_pfn_CellsGoFunctoinZZEK aspose_ptr_CellsGoFunctoinZZEK = NULL;
typedef c_return_int_value* (*aspose_pfn_CellsGoFunctoinZZEL)(const char *, void*, int32_t, int32_t);
static aspose_pfn_CellsGoFunctoinZZEL aspose_ptr_CellsGoFunctoinZZEL = NULL;
typedef c_return_int_value* (*aspose_pfn_CellsGoFunctoinZZEM)(const char *, void*, char*);
static aspose_pfn_CellsGoFunctoinZZEM aspose_ptr_CellsGoFunctoinZZEM = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZEN)(const char *, void*, void*);
static aspose_pfn_CellsGoFunctoinZZEN aspose_ptr_CellsGoFunctoinZZEN = NULL;
typedef c_return_int_value* (*aspose_pfn_CellsGoFunctoinZZEO)(const char *, void*);
static aspose_pfn_CellsGoFunctoinZZEO aspose_ptr_CellsGoFunctoinZZEO = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZEP)(const char *, void*, uint8_t);
static aspose_pfn_CellsGoFunctoinZZEP aspose_ptr_CellsGoFunctoinZZEP = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZEQ)(const char *, void*, int32_t, int32_t, void*, void*);
static aspose_pfn_CellsGoFunctoinZZEQ aspose_ptr_CellsGoFunctoinZZEQ = NULL;
typedef c_return_int_value* (*aspose_pfn_CellsGoFunctoinZZER)(const char *, void*, int32_t, int32_t, char*, void*);
static aspose_pfn_CellsGoFunctoinZZER aspose_ptr_CellsGoFunctoinZZER = NULL;
typedef c_return_int_value* (*aspose_pfn_CellsGoFunctoinZZES)(const char *, void*, char*, char*, void*);
static aspose_pfn_CellsGoFunctoinZZES aspose_ptr_CellsGoFunctoinZZES = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZET)(const char *, void*, void*);
static aspose_pfn_CellsGoFunctoinZZET aspose_ptr_CellsGoFunctoinZZET = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZEU)(const char *, int, int32_t);
static aspose_pfn_CellsGoFunctoinZZEU aspose_ptr_CellsGoFunctoinZZEU = NULL;
typedef c_return_int_value* (*aspose_pfn_CellsGoFunctoinZZEV)(const char *, void*, int, int32_t);
static aspose_pfn_CellsGoFunctoinZZEV aspose_ptr_CellsGoFunctoinZZEV = NULL;
typedef c_return_int_value* (*aspose_pfn_CellsGoFunctoinZZEW)(const char *, void*, int, char*);
static aspose_pfn_CellsGoFunctoinZZEW aspose_ptr_CellsGoFunctoinZZEW = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZEX)(const char *, void*, int, void*);
static aspose_pfn_CellsGoFunctoinZZEX aspose_ptr_CellsGoFunctoinZZEX = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZEY)(const char *, void*, int, void*, bool, int, void*);
static aspose_pfn_CellsGoFunctoinZZEY aspose_ptr_CellsGoFunctoinZZEY = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZFA)(const char *, void*, char*);
static aspose_pfn_CellsGoFunctoinZZFA aspose_ptr_CellsGoFunctoinZZFA = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZFB)(const char *, void*, void*, void*);
static aspose_pfn_CellsGoFunctoinZZFB aspose_ptr_CellsGoFunctoinZZFB = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZFC)(const char *, void*, int32_t, int, char*);
static aspose_pfn_CellsGoFunctoinZZFC aspose_ptr_CellsGoFunctoinZZFC = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZFD)(const char *, void*, int32_t, int, int, void*);
static aspose_pfn_CellsGoFunctoinZZFD aspose_ptr_CellsGoFunctoinZZFD = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZFE)(const char *, void*, int32_t, int, int, void*);
static aspose_pfn_CellsGoFunctoinZZFE aspose_ptr_CellsGoFunctoinZZFE = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZFF)(const char *, void*, int32_t, int, void*, int32_t);
static aspose_pfn_CellsGoFunctoinZZFF aspose_ptr_CellsGoFunctoinZZFF = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZFG)(const char *, void*, void*, int32_t, int32_t, int32_t, int32_t);
static aspose_pfn_CellsGoFunctoinZZFG aspose_ptr_CellsGoFunctoinZZFG = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZFH)(const char *, void*, void*, void*);
static aspose_pfn_CellsGoFunctoinZZFH aspose_ptr_CellsGoFunctoinZZFH = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZFI)(const char *, int, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t);
static aspose_pfn_CellsGoFunctoinZZFI aspose_ptr_CellsGoFunctoinZZFI = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZFJ)(const char *, bool);
static aspose_pfn_CellsGoFunctoinZZFJ aspose_ptr_CellsGoFunctoinZZFJ = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZFK)(const char *, int);
static aspose_pfn_CellsGoFunctoinZZFK aspose_ptr_CellsGoFunctoinZZFK = NULL;
typedef c_return_bool_value* (*aspose_pfn_CellsGoFunctoinZZFL)(const char *, void*, int);
static aspose_pfn_CellsGoFunctoinZZFL aspose_ptr_CellsGoFunctoinZZFL = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZFM)(const char *, void*, int, bool);
static aspose_pfn_CellsGoFunctoinZZFM aspose_ptr_CellsGoFunctoinZZFM = NULL;
typedef c_return_int_value* (*aspose_pfn_CellsGoFunctoinZZFN)(const char *, void*, void*);
static aspose_pfn_CellsGoFunctoinZZFN aspose_ptr_CellsGoFunctoinZZFN = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZFO)(const char *, void*, char*, char*);
static aspose_pfn_CellsGoFunctoinZZFO aspose_ptr_CellsGoFunctoinZZFO = NULL;
typedef c_return_int_value* (*aspose_pfn_CellsGoFunctoinZZFP)(const char *, void*, char*, void*, int32_t);
static aspose_pfn_CellsGoFunctoinZZFP aspose_ptr_CellsGoFunctoinZZFP = NULL;
typedef c_return_int_value* (*aspose_pfn_CellsGoFunctoinZZFQ)(const char *, void*, int, char*, void*, int32_t);
static aspose_pfn_CellsGoFunctoinZZFQ aspose_ptr_CellsGoFunctoinZZFQ = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZFR)(const char *, char*);
static aspose_pfn_CellsGoFunctoinZZFR aspose_ptr_CellsGoFunctoinZZFR = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZFS)(const char *, void*, int32_t);
static aspose_pfn_CellsGoFunctoinZZFS aspose_ptr_CellsGoFunctoinZZFS = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZFT)(const char *, void*, int32_t, char*);
static aspose_pfn_CellsGoFunctoinZZFT aspose_ptr_CellsGoFunctoinZZFT = NULL;
typedef c_return_bool_value* (*aspose_pfn_CellsGoFunctoinZZFU)(const char *, void*, int32_t, char*);
static aspose_pfn_CellsGoFunctoinZZFU aspose_ptr_CellsGoFunctoinZZFU = NULL;
typedef c_return_int_value* (*aspose_pfn_CellsGoFunctoinZZFV)(const char *, int);
static aspose_pfn_CellsGoFunctoinZZFV aspose_ptr_CellsGoFunctoinZZFV = NULL;
typedef c_return_int_value* (*aspose_pfn_CellsGoFunctoinZZFW)(const char *, char*);
static aspose_pfn_CellsGoFunctoinZZFW aspose_ptr_CellsGoFunctoinZZFW = NULL;
typedef c_return_string_value* (*aspose_pfn_CellsGoFunctoinZZFX)(const char *, int);
static aspose_pfn_CellsGoFunctoinZZFX aspose_ptr_CellsGoFunctoinZZFX = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZFY)(const char *, void*, int, int32_t, int32_t, int32_t);
static aspose_pfn_CellsGoFunctoinZZFY aspose_ptr_CellsGoFunctoinZZFY = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZGA)(const char *, void*, int, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t);
static aspose_pfn_CellsGoFunctoinZZGA aspose_ptr_CellsGoFunctoinZZGA = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZGB)(const char *, char*, bool);
static aspose_pfn_CellsGoFunctoinZZGB aspose_ptr_CellsGoFunctoinZZGB = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZGC)(const char *, void*, char*, int);
static aspose_pfn_CellsGoFunctoinZZGC aspose_ptr_CellsGoFunctoinZZGC = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZGD)(const char *, char*, bool, bool, bool);
static aspose_pfn_CellsGoFunctoinZZGD aspose_ptr_CellsGoFunctoinZZGD = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZGE)(const char *, char*, void*, int32_t);
static aspose_pfn_CellsGoFunctoinZZGE aspose_ptr_CellsGoFunctoinZZGE = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZGF)(const char *, char*);
static aspose_pfn_CellsGoFunctoinZZGF aspose_ptr_CellsGoFunctoinZZGF = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZGG)(const char *, char*, bool);
static aspose_pfn_CellsGoFunctoinZZGG aspose_ptr_CellsGoFunctoinZZGG = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZGH)(const char *, void*, int32_t, bool);
static aspose_pfn_CellsGoFunctoinZZGH aspose_ptr_CellsGoFunctoinZZGH = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZGI)(const char *, void*, int32_t);
static aspose_pfn_CellsGoFunctoinZZGI aspose_ptr_CellsGoFunctoinZZGI = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZGJ)(const char *);
static aspose_pfn_CellsGoFunctoinZZGJ aspose_ptr_CellsGoFunctoinZZGJ = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZGK)(const char *, int32_t, int32_t, void*);
static aspose_pfn_CellsGoFunctoinZZGK aspose_ptr_CellsGoFunctoinZZGK = NULL;
typedef c_return_string_value* (*aspose_pfn_CellsGoFunctoinZZGL)(const char *, void*, bool, bool, int32_t, int32_t);
static aspose_pfn_CellsGoFunctoinZZGL aspose_ptr_CellsGoFunctoinZZGL = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZGM)(const char *, void*, char*, char*, bool, bool);
static aspose_pfn_CellsGoFunctoinZZGM aspose_ptr_CellsGoFunctoinZZGM = NULL;
typedef c_return_string_value* (*aspose_pfn_CellsGoFunctoinZZGN)(const char *, void*, int32_t, int32_t);
static aspose_pfn_CellsGoFunctoinZZGN aspose_ptr_CellsGoFunctoinZZGN = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZGO)(const char *, void*, void*, int, int, char*, char*);
static aspose_pfn_CellsGoFunctoinZZGO aspose_ptr_CellsGoFunctoinZZGO = NULL;
typedef c_return_int_value* (*aspose_pfn_CellsGoFunctoinZZGP)(const char *, void*, int, int, char*, char*);
static aspose_pfn_CellsGoFunctoinZZGP aspose_ptr_CellsGoFunctoinZZGP = NULL;
typedef c_return_int_value* (*aspose_pfn_CellsGoFunctoinZZGQ)(const char *, void*, int);
static aspose_pfn_CellsGoFunctoinZZGQ aspose_ptr_CellsGoFunctoinZZGQ = NULL;
typedef c_return_string_value* (*aspose_pfn_CellsGoFunctoinZZGR)(const char *, void*, char*);
static aspose_pfn_CellsGoFunctoinZZGR aspose_ptr_CellsGoFunctoinZZGR = NULL;
typedef c_return_char_value* (*aspose_pfn_CellsGoFunctoinZZGS)(const char *, void*);
static aspose_pfn_CellsGoFunctoinZZGS aspose_ptr_CellsGoFunctoinZZGS = NULL;
typedef c_return_int_value* (*aspose_pfn_CellsGoFunctoinZZGT)(const char *, void*, char*, char*, bool);
static aspose_pfn_CellsGoFunctoinZZGT aspose_ptr_CellsGoFunctoinZZGT = NULL;
typedef c_return_int_value* (*aspose_pfn_CellsGoFunctoinZZGU)(const char *, void*, int32_t, int32_t, int32_t);
static aspose_pfn_CellsGoFunctoinZZGU aspose_ptr_CellsGoFunctoinZZGU = NULL;
typedef c_return_int_value* (*aspose_pfn_CellsGoFunctoinZZGV)(const char *, void*, char*, int32_t);
static aspose_pfn_CellsGoFunctoinZZGV aspose_ptr_CellsGoFunctoinZZGV = NULL;
typedef c_return_int_value* (*aspose_pfn_CellsGoFunctoinZZGW)(const char *, void*, char*, int32_t, int32_t);
static aspose_pfn_CellsGoFunctoinZZGW aspose_ptr_CellsGoFunctoinZZGW = NULL;
typedef c_return_int_value* (*aspose_pfn_CellsGoFunctoinZZGX)(const char *, void*, int32_t, int32_t, int32_t, int32_t, char*);
static aspose_pfn_CellsGoFunctoinZZGX aspose_ptr_CellsGoFunctoinZZGX = NULL;
typedef c_return_int_value* (*aspose_pfn_CellsGoFunctoinZZGY)(const char *, void*, char*, int32_t, int32_t, char*);
static aspose_pfn_CellsGoFunctoinZZGY aspose_ptr_CellsGoFunctoinZZGY = NULL;
typedef c_return_int_value* (*aspose_pfn_CellsGoFunctoinZZHA)(const char *, void*, char*, char*, char*, char*, char*);
static aspose_pfn_CellsGoFunctoinZZHA aspose_ptr_CellsGoFunctoinZZHA = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZHB)(const char *, void*, char*, void*, int32_t);
static aspose_pfn_CellsGoFunctoinZZHB aspose_ptr_CellsGoFunctoinZZHB = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZHC)(const char *, void*, void*, int32_t, bool);
static aspose_pfn_CellsGoFunctoinZZHC aspose_ptr_CellsGoFunctoinZZHC = NULL;
typedef c_return_int_value* (*aspose_pfn_CellsGoFunctoinZZHD)(const char *, void*);
static aspose_pfn_CellsGoFunctoinZZHD aspose_ptr_CellsGoFunctoinZZHD = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZHE)(const char *, void*, int);
static aspose_pfn_CellsGoFunctoinZZHE aspose_ptr_CellsGoFunctoinZZHE = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZHF)(const char *, void*, char);
static aspose_pfn_CellsGoFunctoinZZHF aspose_ptr_CellsGoFunctoinZZHF = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZHG)(const char *, void*, int32_t, int32_t, int32_t);
static aspose_pfn_CellsGoFunctoinZZHG aspose_ptr_CellsGoFunctoinZZHG = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZHH)(const char *, void*, int, int32_t);
static aspose_pfn_CellsGoFunctoinZZHH aspose_ptr_CellsGoFunctoinZZHH = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZHI)(const char *, int8_t);
static aspose_pfn_CellsGoFunctoinZZHI aspose_ptr_CellsGoFunctoinZZHI = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZHJ)(const char *, uint8_t);
static aspose_pfn_CellsGoFunctoinZZHJ aspose_ptr_CellsGoFunctoinZZHJ = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZHK)(const char *, int16_t);
static aspose_pfn_CellsGoFunctoinZZHK aspose_ptr_CellsGoFunctoinZZHK = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZHL)(const char *, uint16_t);
static aspose_pfn_CellsGoFunctoinZZHL aspose_ptr_CellsGoFunctoinZZHL = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZHM)(const char *, int32_t);
static aspose_pfn_CellsGoFunctoinZZHM aspose_ptr_CellsGoFunctoinZZHM = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZHN)(const char *, uint32_t);
static aspose_pfn_CellsGoFunctoinZZHN aspose_ptr_CellsGoFunctoinZZHN = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZHO)(const char *, int64_t);
static aspose_pfn_CellsGoFunctoinZZHO aspose_ptr_CellsGoFunctoinZZHO = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZHP)(const char *, uint64_t);
static aspose_pfn_CellsGoFunctoinZZHP aspose_ptr_CellsGoFunctoinZZHP = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZHQ)(const char *, float);
static aspose_pfn_CellsGoFunctoinZZHQ aspose_ptr_CellsGoFunctoinZZHQ = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZHR)(const char *, double);
static aspose_pfn_CellsGoFunctoinZZHR aspose_ptr_CellsGoFunctoinZZHR = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZHS)(const char *, void*);
static aspose_pfn_CellsGoFunctoinZZHS aspose_ptr_CellsGoFunctoinZZHS = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZHT)(const char *, void*, int32_t);
static aspose_pfn_CellsGoFunctoinZZHT aspose_ptr_CellsGoFunctoinZZHT = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZHU)(const char *, void*, int32_t, int32_t);
static aspose_pfn_CellsGoFunctoinZZHU aspose_ptr_CellsGoFunctoinZZHU = NULL;
typedef c_return_int8_value* (*aspose_pfn_CellsGoFunctoinZZHV)(const char *, void*);
static aspose_pfn_CellsGoFunctoinZZHV aspose_ptr_CellsGoFunctoinZZHV = NULL;
typedef c_return_int16_value* (*aspose_pfn_CellsGoFunctoinZZHW)(const char *, void*);
static aspose_pfn_CellsGoFunctoinZZHW aspose_ptr_CellsGoFunctoinZZHW = NULL;
typedef c_return_uint16_value* (*aspose_pfn_CellsGoFunctoinZZHX)(const char *, void*);
static aspose_pfn_CellsGoFunctoinZZHX aspose_ptr_CellsGoFunctoinZZHX = NULL;
typedef c_return_uint_value* (*aspose_pfn_CellsGoFunctoinZZHY)(const char *, void*);
static aspose_pfn_CellsGoFunctoinZZHY aspose_ptr_CellsGoFunctoinZZHY = NULL;
typedef c_return_ulong_value* (*aspose_pfn_CellsGoFunctoinZZIA)(const char *, void*);
static aspose_pfn_CellsGoFunctoinZZIA aspose_ptr_CellsGoFunctoinZZIA = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZIB)(const char *, void*, double, double);
static aspose_pfn_CellsGoFunctoinZZIB aspose_ptr_CellsGoFunctoinZZIB = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZIC)(const char *, void*, int, int32_t, char*);
static aspose_pfn_CellsGoFunctoinZZIC aspose_ptr_CellsGoFunctoinZZIC = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZID)(const char *, void*, int32_t, void*, int32_t);
static aspose_pfn_CellsGoFunctoinZZID aspose_ptr_CellsGoFunctoinZZID = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZIE)(const char *, void*, bool, bool, bool, int32_t, void*, int32_t);
static aspose_pfn_CellsGoFunctoinZZIE aspose_ptr_CellsGoFunctoinZZIE = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZIF)(const char *, void*, bool, int32_t);
static aspose_pfn_CellsGoFunctoinZZIF aspose_ptr_CellsGoFunctoinZZIF = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZIG)(const char *, void*, bool, bool, bool, int32_t);
static aspose_pfn_CellsGoFunctoinZZIG aspose_ptr_CellsGoFunctoinZZIG = NULL;
typedef c_return_int_value* (*aspose_pfn_CellsGoFunctoinZZIH)(const char *, void*, char*, int32_t, int32_t, int32_t, int32_t);
static aspose_pfn_CellsGoFunctoinZZIH aspose_ptr_CellsGoFunctoinZZIH = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZII)(const char *, int32_t, int32_t, int32_t, int32_t, void*);
static aspose_pfn_CellsGoFunctoinZZII aspose_ptr_CellsGoFunctoinZZII = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZIJ)(const char *, void*, char*, char*, char*);
static aspose_pfn_CellsGoFunctoinZZIJ aspose_ptr_CellsGoFunctoinZZIJ = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZIK)(const char *, void*, void*, int32_t);
static aspose_pfn_CellsGoFunctoinZZIK aspose_ptr_CellsGoFunctoinZZIK = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZIL)(const char *, void*, int, void*);
static aspose_pfn_CellsGoFunctoinZZIL aspose_ptr_CellsGoFunctoinZZIL = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZIM)(const char *, void*, void*, int32_t, void*, int32_t);
static aspose_pfn_CellsGoFunctoinZZIM aspose_ptr_CellsGoFunctoinZZIM = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZIN)(const char *, void*, int, int, void*);
static aspose_pfn_CellsGoFunctoinZZIN aspose_ptr_CellsGoFunctoinZZIN = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZIO)(const char *, void*, int, int, void*);
static aspose_pfn_CellsGoFunctoinZZIO aspose_ptr_CellsGoFunctoinZZIO = NULL;
typedef c_return_string_value* (*aspose_pfn_CellsGoFunctoinZZIP)(const char *, void*, void*);
static aspose_pfn_CellsGoFunctoinZZIP aspose_ptr_CellsGoFunctoinZZIP = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZIQ)(const char *, void*, bool, bool);
static aspose_pfn_CellsGoFunctoinZZIQ aspose_ptr_CellsGoFunctoinZZIQ = NULL;
typedef c_return_int_value* (*aspose_pfn_CellsGoFunctoinZZIR)(const char *, void*, int32_t, int32_t, char*);
static aspose_pfn_CellsGoFunctoinZZIR aspose_ptr_CellsGoFunctoinZZIR = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZIS)(const char *, void*, int, char*);
static aspose_pfn_CellsGoFunctoinZZIS aspose_ptr_CellsGoFunctoinZZIS = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZIT)(const char *, void*, bool, char*);
static aspose_pfn_CellsGoFunctoinZZIT aspose_ptr_CellsGoFunctoinZZIT = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZIU)(const char *, void*, char*, char*, bool);
static aspose_pfn_CellsGoFunctoinZZIU aspose_ptr_CellsGoFunctoinZZIU = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZIV)(const char *, void*, int, void*, void*);
static aspose_pfn_CellsGoFunctoinZZIV aspose_ptr_CellsGoFunctoinZZIV = NULL;
typedef c_return_bool_value* (*aspose_pfn_CellsGoFunctoinZZIW)(const char *, void*, int, int, void*);
static aspose_pfn_CellsGoFunctoinZZIW aspose_ptr_CellsGoFunctoinZZIW = NULL;
typedef c_return_bool_value* (*aspose_pfn_CellsGoFunctoinZZIX)(const char *, void*, int, int, void*);
static aspose_pfn_CellsGoFunctoinZZIX aspose_ptr_CellsGoFunctoinZZIX = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZIY)(const char *, void*, void*, void*, int, int32_t);
static aspose_pfn_CellsGoFunctoinZZIY aspose_ptr_CellsGoFunctoinZZIY = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZJA)(const char *, int, double);
static aspose_pfn_CellsGoFunctoinZZJA aspose_ptr_CellsGoFunctoinZZJA = NULL;
typedef c_return_int_value* (*aspose_pfn_CellsGoFunctoinZZJB)(const char *, void*, char*, char*, char*);
static aspose_pfn_CellsGoFunctoinZZJB aspose_ptr_CellsGoFunctoinZZJB = NULL;
typedef c_return_int_value* (*aspose_pfn_CellsGoFunctoinZZJC)(const char *, void*, char*, void*);
static aspose_pfn_CellsGoFunctoinZZJC aspose_ptr_CellsGoFunctoinZZJC = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZJD)(const char *, void*, void*, int, int32_t);
static aspose_pfn_CellsGoFunctoinZZJD aspose_ptr_CellsGoFunctoinZZJD = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZJE)(const char *, void*, void*, bool, bool);
static aspose_pfn_CellsGoFunctoinZZJE aspose_ptr_CellsGoFunctoinZZJE = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZJF)(const char *, void*, void*, int32_t, bool, bool);
static aspose_pfn_CellsGoFunctoinZZJF aspose_ptr_CellsGoFunctoinZZJF = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZJG)(const char *, char*, void*);
static aspose_pfn_CellsGoFunctoinZZJG aspose_ptr_CellsGoFunctoinZZJG = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZJH)(const char *, void*, int32_t, void*);
static aspose_pfn_CellsGoFunctoinZZJH aspose_ptr_CellsGoFunctoinZZJH = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZJI)(const char *, void*, int);
static aspose_pfn_CellsGoFunctoinZZJI aspose_ptr_CellsGoFunctoinZZJI = NULL;
typedef c_return_int_value* (*aspose_pfn_CellsGoFunctoinZZJJ)(const char *, void*, char*, char*);
static aspose_pfn_CellsGoFunctoinZZJJ aspose_ptr_CellsGoFunctoinZZJJ = NULL;
typedef c_return_int_value* (*aspose_pfn_CellsGoFunctoinZZJK)(const char *, void*, char*, double);
static aspose_pfn_CellsGoFunctoinZZJK aspose_ptr_CellsGoFunctoinZZJK = NULL;
typedef c_return_int_value* (*aspose_pfn_CellsGoFunctoinZZJL)(const char *, void*, char*, void*, int32_t, bool);
static aspose_pfn_CellsGoFunctoinZZJL aspose_ptr_CellsGoFunctoinZZJL = NULL;
typedef c_return_int_value* (*aspose_pfn_CellsGoFunctoinZZJM)(const char *, void*, bool, void*);
static aspose_pfn_CellsGoFunctoinZZJM aspose_ptr_CellsGoFunctoinZZJM = NULL;
typedef c_return_int_value* (*aspose_pfn_CellsGoFunctoinZZJN)(const char *, void*, int32_t, void*);
static aspose_pfn_CellsGoFunctoinZZJN aspose_ptr_CellsGoFunctoinZZJN = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZJO)(const char *, void*, void*, int32_t);
static aspose_pfn_CellsGoFunctoinZZJO aspose_ptr_CellsGoFunctoinZZJO = NULL;
typedef c_return_bool_value* (*aspose_pfn_CellsGoFunctoinZZJP)(const char *, void*, void*);
static aspose_pfn_CellsGoFunctoinZZJP aspose_ptr_CellsGoFunctoinZZJP = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZJQ)(const char *, void*, bool, void*);
static aspose_pfn_CellsGoFunctoinZZJQ aspose_ptr_CellsGoFunctoinZZJQ = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZJR)(const char *, void*, void*);
static aspose_pfn_CellsGoFunctoinZZJR aspose_ptr_CellsGoFunctoinZZJR = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZJS)(const char *, void*, int, int32_t);
static aspose_pfn_CellsGoFunctoinZZJS aspose_ptr_CellsGoFunctoinZZJS = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZJT)(const char *, void*, int);
static aspose_pfn_CellsGoFunctoinZZJT aspose_ptr_CellsGoFunctoinZZJT = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZJU)(const char *, void*, char*, char*, int32_t, int32_t);
static aspose_pfn_CellsGoFunctoinZZJU aspose_ptr_CellsGoFunctoinZZJU = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZJV)(const char *, void*, void*, int32_t, char*, int32_t, int32_t);
static aspose_pfn_CellsGoFunctoinZZJV aspose_ptr_CellsGoFunctoinZZJV = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZJW)(const char *, void*, char*);
static aspose_pfn_CellsGoFunctoinZZJW aspose_ptr_CellsGoFunctoinZZJW = NULL;
typedef c_return_bool_value* (*aspose_pfn_CellsGoFunctoinZZJX)(const char *, void*, int32_t*, int32_t*, int32_t*, int32_t*);
static aspose_pfn_CellsGoFunctoinZZJX aspose_ptr_CellsGoFunctoinZZJX = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZJY)(const char *, void*, int32_t, int32_t, int32_t, int32_t, void*);
static aspose_pfn_CellsGoFunctoinZZJY aspose_ptr_CellsGoFunctoinZZJY = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZKA)(const char *, void*, int32_t, int32_t, int32_t, void*);
static aspose_pfn_CellsGoFunctoinZZKA aspose_ptr_CellsGoFunctoinZZKA = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZKB)(const char *, void*, bool, char*, char*, char*, bool);
static aspose_pfn_CellsGoFunctoinZZKB aspose_ptr_CellsGoFunctoinZZKB = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZKC)(const char *, void*, bool, bool);
static aspose_pfn_CellsGoFunctoinZZKC aspose_ptr_CellsGoFunctoinZZKC = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZKD)(const char *, void*, int, char*, char*);
static aspose_pfn_CellsGoFunctoinZZKD aspose_ptr_CellsGoFunctoinZZKD = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZKE)(const char *, void*, void*);
static aspose_pfn_CellsGoFunctoinZZKE aspose_ptr_CellsGoFunctoinZZKE = NULL;
typedef c_return_string_value* (*aspose_pfn_CellsGoFunctoinZZKF)(const char *, void*, char*, bool, int32_t, int32_t);
static aspose_pfn_CellsGoFunctoinZZKF aspose_ptr_CellsGoFunctoinZZKF = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZKG)(const char *, void*, char*, void*);
static aspose_pfn_CellsGoFunctoinZZKG aspose_ptr_CellsGoFunctoinZZKG = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZKH)(const char *, void*, char*, void*, void*, int32_t, int32_t, void*);
static aspose_pfn_CellsGoFunctoinZZKH aspose_ptr_CellsGoFunctoinZZKH = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZKI)(const char *, void*, char*, void*);
static aspose_pfn_CellsGoFunctoinZZKI aspose_ptr_CellsGoFunctoinZZKI = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZKJ)(const char *, void*, char*, void*, int32_t, int32_t);
static aspose_pfn_CellsGoFunctoinZZKJ aspose_ptr_CellsGoFunctoinZZKJ = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZKK)(const char *, void*, char*, void*, void*, int32_t, int32_t, int32_t, int32_t, void*);
static aspose_pfn_CellsGoFunctoinZZKK aspose_ptr_CellsGoFunctoinZZKK = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZKL)(const char *, void*, char*, int32_t);
static aspose_pfn_CellsGoFunctoinZZKL aspose_ptr_CellsGoFunctoinZZKL = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZKM)(const char *, void*, int32_t, int);
static aspose_pfn_CellsGoFunctoinZZKM aspose_ptr_CellsGoFunctoinZZKM = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZKN)(const char *, void*, int32_t, int, char*);
static aspose_pfn_CellsGoFunctoinZZKN aspose_ptr_CellsGoFunctoinZZKN = NULL;
typedef c_return_string_value* (*aspose_pfn_CellsGoFunctoinZZKO)(const char *, void*, int32_t, char*);
static aspose_pfn_CellsGoFunctoinZZKO aspose_ptr_CellsGoFunctoinZZKO = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZKP)(const char *, void*, char*, int32_t, bool);
static aspose_pfn_CellsGoFunctoinZZKP aspose_ptr_CellsGoFunctoinZZKP = NULL;
typedef c_return_int_value* (*aspose_pfn_CellsGoFunctoinZZKQ)(const char *, void*, char*);
static aspose_pfn_CellsGoFunctoinZZKQ aspose_ptr_CellsGoFunctoinZZKQ = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZKR)(const char *, char*, char*);
static aspose_pfn_CellsGoFunctoinZZKR aspose_ptr_CellsGoFunctoinZZKR = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZKS)(const char *, char*, char*, char*, char*);
static aspose_pfn_CellsGoFunctoinZZKS aspose_ptr_CellsGoFunctoinZZKS = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZKT)(const char *, void*, void*, char*, char*);
static aspose_pfn_CellsGoFunctoinZZKT aspose_ptr_CellsGoFunctoinZZKT = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZKU)(const char *, void*, void*, char*, char*, char*, int);
static aspose_pfn_CellsGoFunctoinZZKU aspose_ptr_CellsGoFunctoinZZKU = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZKV)(const char *, void*, int32_t, char*);
static aspose_pfn_CellsGoFunctoinZZKV aspose_ptr_CellsGoFunctoinZZKV = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZKW)(const char *, int, void*, void*);
static aspose_pfn_CellsGoFunctoinZZKW aspose_ptr_CellsGoFunctoinZZKW = NULL;
typedef c_return_int_value* (*aspose_pfn_CellsGoFunctoinZZKX)(const char *, void*, int32_t, int32_t, int32_t, int32_t);
static aspose_pfn_CellsGoFunctoinZZKX aspose_ptr_CellsGoFunctoinZZKX = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZKY)(const char *, int32_t);
static aspose_pfn_CellsGoFunctoinZZKY aspose_ptr_CellsGoFunctoinZZKY = NULL;
typedef c_return_int_value* (*aspose_pfn_CellsGoFunctoinZZLA)(const char *, void*, void*);
static aspose_pfn_CellsGoFunctoinZZLA aspose_ptr_CellsGoFunctoinZZLA = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZLB)(const char *, void*, void*, double, int, int32_t);
static aspose_pfn_CellsGoFunctoinZZLB aspose_ptr_CellsGoFunctoinZZLB = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZLC)(const char *, void*, void*, double, void*, double, int, int32_t);
static aspose_pfn_CellsGoFunctoinZZLC aspose_ptr_CellsGoFunctoinZZLC = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZLD)(const char *, void*, int, int, int32_t);
static aspose_pfn_CellsGoFunctoinZZLD aspose_ptr_CellsGoFunctoinZZLD = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZLE)(const char *, void*, int, double, int);
static aspose_pfn_CellsGoFunctoinZZLE aspose_ptr_CellsGoFunctoinZZLE = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZLF)(const char *, void*, float);
static aspose_pfn_CellsGoFunctoinZZLF aspose_ptr_CellsGoFunctoinZZLF = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZLG)(const char *, void*, int, int);
static aspose_pfn_CellsGoFunctoinZZLG aspose_ptr_CellsGoFunctoinZZLG = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZLH)(const char *, void*, double, void*, int32_t);
static aspose_pfn_CellsGoFunctoinZZLH aspose_ptr_CellsGoFunctoinZZLH = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZLI)(const char *, void*, double, void*, int32_t);
static aspose_pfn_CellsGoFunctoinZZLI aspose_ptr_CellsGoFunctoinZZLI = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZLJ)(const char *, void*, bool, void*, int32_t, char*, bool, char*);
static aspose_pfn_CellsGoFunctoinZZLJ aspose_ptr_CellsGoFunctoinZZLJ = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZLK)(const char *, void*, bool, void*, int32_t, char*, bool, char*, bool);
static aspose_pfn_CellsGoFunctoinZZLK aspose_ptr_CellsGoFunctoinZZLK = NULL;
typedef c_return_int_value* (*aspose_pfn_CellsGoFunctoinZZLL)(const char *, void*, int32_t, int32_t, int32_t, int32_t, void*, int32_t);
static aspose_pfn_CellsGoFunctoinZZLL aspose_ptr_CellsGoFunctoinZZLL = NULL;
typedef c_return_int_value* (*aspose_pfn_CellsGoFunctoinZZLM)(const char *, void*, int32_t, int32_t, int32_t, int32_t, void*, int32_t, char*);
static aspose_pfn_CellsGoFunctoinZZLM aspose_ptr_CellsGoFunctoinZZLM = NULL;
typedef c_return_int_value* (*aspose_pfn_CellsGoFunctoinZZLN)(const char *, void*, int32_t, int32_t, void*, int32_t);
static aspose_pfn_CellsGoFunctoinZZLN aspose_ptr_CellsGoFunctoinZZLN = NULL;
typedef c_return_int_value* (*aspose_pfn_CellsGoFunctoinZZLO)(const char *, void*, int32_t, int32_t, void*, int32_t, int32_t, int32_t);
static aspose_pfn_CellsGoFunctoinZZLO aspose_ptr_CellsGoFunctoinZZLO = NULL;
typedef c_return_int_value* (*aspose_pfn_CellsGoFunctoinZZLP)(const char *, void*, int32_t, int32_t, char*, int32_t, int32_t);
static aspose_pfn_CellsGoFunctoinZZLP aspose_ptr_CellsGoFunctoinZZLP = NULL;
typedef c_return_int_value* (*aspose_pfn_CellsGoFunctoinZZLQ)(const char *, void*, char*, int32_t, void*);
static aspose_pfn_CellsGoFunctoinZZLQ aspose_ptr_CellsGoFunctoinZZLQ = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZLR)(const char *, void*, void*, int32_t, int32_t, int32_t, int32_t);
static aspose_pfn_CellsGoFunctoinZZLR aspose_ptr_CellsGoFunctoinZZLR = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZLS)(const char *, void*, void*, int32_t, int32_t, int32_t, int32_t, void*);
static aspose_pfn_CellsGoFunctoinZZLS aspose_ptr_CellsGoFunctoinZZLS = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZLT)(const char *, void*, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t);
static aspose_pfn_CellsGoFunctoinZZLT aspose_ptr_CellsGoFunctoinZZLT = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZLU)(const char *, void*, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t, char*);
static aspose_pfn_CellsGoFunctoinZZLU aspose_ptr_CellsGoFunctoinZZLU = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZLV)(const char *, void*, int, char*, char*, int32_t, bool, bool, int32_t, int32_t, int32_t, int32_t);
static aspose_pfn_CellsGoFunctoinZZLV aspose_ptr_CellsGoFunctoinZZLV = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZLW)(const char *, void*, int, char*, char*, int32_t, bool, bool, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t);
static aspose_pfn_CellsGoFunctoinZZLW aspose_ptr_CellsGoFunctoinZZLW = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZLX)(const char *, void*, int, char*, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t);
static aspose_pfn_CellsGoFunctoinZZLX aspose_ptr_CellsGoFunctoinZZLX = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZLY)(const char *, void*, int, int32_t, int32_t, int32_t, int32_t, void*, int32_t, bool);
static aspose_pfn_CellsGoFunctoinZZLY aspose_ptr_CellsGoFunctoinZZLY = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZMA)(const char *, void*, int, int, int32_t, int32_t, int32_t, int32_t, void*, int32_t);
static aspose_pfn_CellsGoFunctoinZZMA aspose_ptr_CellsGoFunctoinZZMA = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZMB)(const char *, void*, int, int, int32_t, int32_t, int32_t, int32_t);
static aspose_pfn_CellsGoFunctoinZZMB aspose_ptr_CellsGoFunctoinZZMB = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZMC)(const char *, void*, int, int, double, double, double, double);
static aspose_pfn_CellsGoFunctoinZZMC aspose_ptr_CellsGoFunctoinZZMC = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZMD)(const char *, void*, int, int, double, double, double, double, void*, int32_t);
static aspose_pfn_CellsGoFunctoinZZMD aspose_ptr_CellsGoFunctoinZZMD = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZME)(const char *, void*, int, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t);
static aspose_pfn_CellsGoFunctoinZZME aspose_ptr_CellsGoFunctoinZZME = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZMF)(const char *, void*, int, int32_t, int32_t, int32_t, int32_t);
static aspose_pfn_CellsGoFunctoinZZMF aspose_ptr_CellsGoFunctoinZZMF = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZMG)(const char *, void*, int32_t, int32_t, int32_t, int32_t, void*, int32_t);
static aspose_pfn_CellsGoFunctoinZZMG aspose_ptr_CellsGoFunctoinZZMG = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZMH)(const char *, void*, int32_t, int32_t, void*, int32_t, int32_t, int32_t);
static aspose_pfn_CellsGoFunctoinZZMH aspose_ptr_CellsGoFunctoinZZMH = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZMI)(const char *, void*, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t, void*, int32_t, void*, int32_t);
static aspose_pfn_CellsGoFunctoinZZMI aspose_ptr_CellsGoFunctoinZZMI = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZMJ)(const char *, void*, int32_t, int32_t, int32_t, int32_t, char*);
static aspose_pfn_CellsGoFunctoinZZMJ aspose_ptr_CellsGoFunctoinZZMJ = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZMK)(const char *, void*, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t, void*, int32_t);
static aspose_pfn_CellsGoFunctoinZZMK aspose_ptr_CellsGoFunctoinZZMK = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZML)(const char *, void*, void*, void*, int32_t, int32_t);
static aspose_pfn_CellsGoFunctoinZZML aspose_ptr_CellsGoFunctoinZZML = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZMM)(const char *, void*, void*, void*, int32_t, int32_t, bool);
static aspose_pfn_CellsGoFunctoinZZMM aspose_ptr_CellsGoFunctoinZZMM = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZMN)(const char *, void*, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t, void*, int32_t);
static aspose_pfn_CellsGoFunctoinZZMN aspose_ptr_CellsGoFunctoinZZMN = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZMO)(const char *, void*, int32_t, int32_t, void*);
static aspose_pfn_CellsGoFunctoinZZMO aspose_ptr_CellsGoFunctoinZZMO = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZMP)(const char *, void*, float, float);
static aspose_pfn_CellsGoFunctoinZZMP aspose_ptr_CellsGoFunctoinZZMP = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZMQ)(const char *, void*, float, float, float, float, float, float);
static aspose_pfn_CellsGoFunctoinZZMQ aspose_ptr_CellsGoFunctoinZZMQ = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZMR)(const char *, void*, float, float, float, float);
static aspose_pfn_CellsGoFunctoinZZMR aspose_ptr_CellsGoFunctoinZZMR = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZMS)(const char *, void*, int32_t, int32_t, char*);
static aspose_pfn_CellsGoFunctoinZZMS aspose_ptr_CellsGoFunctoinZZMS = NULL;
typedef c_return_int_value* (*aspose_pfn_CellsGoFunctoinZZMT)(const char *, void*, int, double);
static aspose_pfn_CellsGoFunctoinZZMT aspose_ptr_CellsGoFunctoinZZMT = NULL;
typedef c_return_bool_value* (*aspose_pfn_CellsGoFunctoinZZMU)(const char *, void*, int32_t, int32_t, int32_t);
static aspose_pfn_CellsGoFunctoinZZMU aspose_ptr_CellsGoFunctoinZZMU = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZMV)(const char *, void*, int16_t);
static aspose_pfn_CellsGoFunctoinZZMV aspose_ptr_CellsGoFunctoinZZMV = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZMW)(const char *, void*, int64_t);
static aspose_pfn_CellsGoFunctoinZZMW aspose_ptr_CellsGoFunctoinZZMW = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZMX)(const char *, void*, char*, float, float, int, int);
static aspose_pfn_CellsGoFunctoinZZMX aspose_ptr_CellsGoFunctoinZZMX = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZMY)(const char *, void*, float, float, int, int);
static aspose_pfn_CellsGoFunctoinZZMY aspose_ptr_CellsGoFunctoinZZMY = NULL;
typedef c_return_bool_value* (*aspose_pfn_CellsGoFunctoinZZNA)(const char *, void*, int, bool);
static aspose_pfn_CellsGoFunctoinZZNA aspose_ptr_CellsGoFunctoinZZNA = NULL;
typedef c_return_int_value* (*aspose_pfn_CellsGoFunctoinZZNB)(const char *, void*, int, int32_t, int32_t, int32_t, int32_t);
static aspose_pfn_CellsGoFunctoinZZNB aspose_ptr_CellsGoFunctoinZZNB = NULL;
typedef c_return_int_value* (*aspose_pfn_CellsGoFunctoinZZNC)(const char *, void*, void*, int32_t, char*, bool, int32_t, int32_t, int32_t, int32_t);
static aspose_pfn_CellsGoFunctoinZZNC aspose_ptr_CellsGoFunctoinZZNC = NULL;
typedef c_return_int_value* (*aspose_pfn_CellsGoFunctoinZZND)(const char *, void*, int, char*, bool, int32_t, int32_t, int32_t, int32_t);
static aspose_pfn_CellsGoFunctoinZZND aspose_ptr_CellsGoFunctoinZZND = NULL;
typedef c_return_float_value* (*aspose_pfn_CellsGoFunctoinZZNE)(const char *, void*, int32_t);
static aspose_pfn_CellsGoFunctoinZZNE aspose_ptr_CellsGoFunctoinZZNE = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZNF)(const char *, void*, int32_t, char*, bool);
static aspose_pfn_CellsGoFunctoinZZNF aspose_ptr_CellsGoFunctoinZZNF = NULL;
typedef c_return_int_value* (*aspose_pfn_CellsGoFunctoinZZNG)(const char *, void*, char*, bool);
static aspose_pfn_CellsGoFunctoinZZNG aspose_ptr_CellsGoFunctoinZZNG = NULL;
typedef c_return_int_value* (*aspose_pfn_CellsGoFunctoinZZNH)(const char *, void*, char*, bool, bool);
static aspose_pfn_CellsGoFunctoinZZNH aspose_ptr_CellsGoFunctoinZZNH = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZNI)(const char *, void*, char*, bool, void*);
static aspose_pfn_CellsGoFunctoinZZNI aspose_ptr_CellsGoFunctoinZZNI = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZNJ)(const char *, void*, int, double);
static aspose_pfn_CellsGoFunctoinZZNJ aspose_ptr_CellsGoFunctoinZZNJ = NULL;
typedef c_return_int_value* (*aspose_pfn_CellsGoFunctoinZZNK)(const char *, void*, int, char*, bool, void*);
static aspose_pfn_CellsGoFunctoinZZNK aspose_ptr_CellsGoFunctoinZZNK = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZNL)(const char *, void*, char*, void*);
static aspose_pfn_CellsGoFunctoinZZNL aspose_ptr_CellsGoFunctoinZZNL = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZNM)(const char *, void*, char*, bool);
static aspose_pfn_CellsGoFunctoinZZNM aspose_ptr_CellsGoFunctoinZZNM = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZNN)(const char *, void*, char*, double);
static aspose_pfn_CellsGoFunctoinZZNN aspose_ptr_CellsGoFunctoinZZNN = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZNO)(const char *, char*, void*, char*, void*);
static aspose_pfn_CellsGoFunctoinZZNO aspose_ptr_CellsGoFunctoinZZNO = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZNP)(const char *, char*, void*, int32_t, int32_t, void*);
static aspose_pfn_CellsGoFunctoinZZNP aspose_ptr_CellsGoFunctoinZZNP = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZNQ)(const char *, char*, void*, int32_t);
static aspose_pfn_CellsGoFunctoinZZNQ aspose_ptr_CellsGoFunctoinZZNQ = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZNR)(const char *, void*, int, int32_t, int);
static aspose_pfn_CellsGoFunctoinZZNR aspose_ptr_CellsGoFunctoinZZNR = NULL;
typedef c_return_int_value* (*aspose_pfn_CellsGoFunctoinZZNS)(const char *, void*, void*);
static aspose_pfn_CellsGoFunctoinZZNS aspose_ptr_CellsGoFunctoinZZNS = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZNT)(const char *, void*, int32_t, int32_t, int);
static aspose_pfn_CellsGoFunctoinZZNT aspose_ptr_CellsGoFunctoinZZNT = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZNU)(const char *, void*, int32_t, int, bool, int32_t);
static aspose_pfn_CellsGoFunctoinZZNU aspose_ptr_CellsGoFunctoinZZNU = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZNV)(const char *, void*, int32_t, int, double, double);
static aspose_pfn_CellsGoFunctoinZZNV aspose_ptr_CellsGoFunctoinZZNV = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZNW)(const char *, void*, int, char*, char*);
static aspose_pfn_CellsGoFunctoinZZNW aspose_ptr_CellsGoFunctoinZZNW = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZNX)(const char *, void*, int, void*, void*);
static aspose_pfn_CellsGoFunctoinZZNX aspose_ptr_CellsGoFunctoinZZNX = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZNY)(const char *, void*, bool, bool, int32_t, int32_t);
static aspose_pfn_CellsGoFunctoinZZNY aspose_ptr_CellsGoFunctoinZZNY = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZOA)(const char *, void*, int, int32_t, int32_t);
static aspose_pfn_CellsGoFunctoinZZOA aspose_ptr_CellsGoFunctoinZZOA = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZOB)(const char *, void*, int32_t, int32_t, int, bool, int32_t);
static aspose_pfn_CellsGoFunctoinZZOB aspose_ptr_CellsGoFunctoinZZOB = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZOC)(const char *, void*, int32_t, int32_t, int, double, double);
static aspose_pfn_CellsGoFunctoinZZOC aspose_ptr_CellsGoFunctoinZZOC = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZOD)(const char *, void*, int32_t, int, char*, char*);
static aspose_pfn_CellsGoFunctoinZZOD aspose_ptr_CellsGoFunctoinZZOD = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZOE)(const char *, void*, int32_t, int, void*, void*);
static aspose_pfn_CellsGoFunctoinZZOE aspose_ptr_CellsGoFunctoinZZOE = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZOF)(const char *, void*, int32_t, void*, int32_t);
static aspose_pfn_CellsGoFunctoinZZOF aspose_ptr_CellsGoFunctoinZZOF = NULL;
typedef c_return_int_value* (*aspose_pfn_CellsGoFunctoinZZOG)(const char *, void*, int, void*);
static aspose_pfn_CellsGoFunctoinZZOG aspose_ptr_CellsGoFunctoinZZOG = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZOH)(const char *, void*, int32_t, int32_t, bool, int32_t, int32_t);
static aspose_pfn_CellsGoFunctoinZZOH aspose_ptr_CellsGoFunctoinZZOH = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZOI)(const char *, void*, int, void*, int32_t, bool, int32_t);
static aspose_pfn_CellsGoFunctoinZZOI aspose_ptr_CellsGoFunctoinZZOI = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZOJ)(const char *, void*, char*, char*, void*);
static aspose_pfn_CellsGoFunctoinZZOJ aspose_ptr_CellsGoFunctoinZZOJ = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZOK)(const char *, void*, char*, int32_t, int32_t);
static aspose_pfn_CellsGoFunctoinZZOK aspose_ptr_CellsGoFunctoinZZOK = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZOL)(const char *, void*, char*, int32_t, int32_t, void*);
static aspose_pfn_CellsGoFunctoinZZOL aspose_ptr_CellsGoFunctoinZZOL = NULL;
typedef c_return_int_value* (*aspose_pfn_CellsGoFunctoinZZOM)(const char *, void*, void*, char*, char*);
static aspose_pfn_CellsGoFunctoinZZOM aspose_ptr_CellsGoFunctoinZZOM = NULL;
typedef c_return_int_value* (*aspose_pfn_CellsGoFunctoinZZON)(const char *, void*, void*, int32_t, int32_t, char*);
static aspose_pfn_CellsGoFunctoinZZON aspose_ptr_CellsGoFunctoinZZON = NULL;
typedef c_return_int_value* (*aspose_pfn_CellsGoFunctoinZZOO)(const char *, void*, void*, int32_t, bool, void*, char*, char*);
static aspose_pfn_CellsGoFunctoinZZOO aspose_ptr_CellsGoFunctoinZZOO = NULL;
typedef c_return_int_value* (*aspose_pfn_CellsGoFunctoinZZOP)(const char *, void*, void*, int32_t, bool, void*, int32_t, int32_t, char*);
static aspose_pfn_CellsGoFunctoinZZOP aspose_ptr_CellsGoFunctoinZZOP = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZOQ)(const char *, void*, int, int32_t, int, int, bool, bool, void*);
static aspose_pfn_CellsGoFunctoinZZOQ aspose_ptr_CellsGoFunctoinZZOQ = NULL;
typedef c_return_float_value* (*aspose_pfn_CellsGoFunctoinZZOR)(const char *, void*, int);
static aspose_pfn_CellsGoFunctoinZZOR aspose_ptr_CellsGoFunctoinZZOR = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZOS)(const char *, void*, void*, float, float, float, float);
static aspose_pfn_CellsGoFunctoinZZOS aspose_ptr_CellsGoFunctoinZZOS = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZOT)(const char *, char*, float);
static aspose_pfn_CellsGoFunctoinZZOT aspose_ptr_CellsGoFunctoinZZOT = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZOU)(const char *, void*, int32_t);
static aspose_pfn_CellsGoFunctoinZZOU aspose_ptr_CellsGoFunctoinZZOU = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZOV)(const char *, void*, int32_t);
static aspose_pfn_CellsGoFunctoinZZOV aspose_ptr_CellsGoFunctoinZZOV = NULL;
typedef c_return_int_value* (*aspose_pfn_CellsGoFunctoinZZOW)(const char *, void*, void*, int32_t, void*, int32_t);
static aspose_pfn_CellsGoFunctoinZZOW aspose_ptr_CellsGoFunctoinZZOW = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZOX)(const char *, void*, int32_t, char*, char*, void*);
static aspose_pfn_CellsGoFunctoinZZOX aspose_ptr_CellsGoFunctoinZZOX = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZOY)(const char *, char*, char*, char*, void*);
static aspose_pfn_CellsGoFunctoinZZOY aspose_ptr_CellsGoFunctoinZZOY = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZPA)(const char *, bool, bool);
static aspose_pfn_CellsGoFunctoinZZPA aspose_ptr_CellsGoFunctoinZZPA = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZPB)(const char *, void*, int32_t, int32_t, void*, bool);
static aspose_pfn_CellsGoFunctoinZZPB aspose_ptr_CellsGoFunctoinZZPB = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZPC)(const char *, void*, int32_t, int32_t, char*, bool);
static aspose_pfn_CellsGoFunctoinZZPC aspose_ptr_CellsGoFunctoinZZPC = NULL;
typedef c_return_int_value* (*aspose_pfn_CellsGoFunctoinZZPD)(const char *, void*, int32_t, int32_t, int32_t, int32_t, bool);
static aspose_pfn_CellsGoFunctoinZZPD aspose_ptr_CellsGoFunctoinZZPD = NULL;
typedef c_return_int_value* (*aspose_pfn_CellsGoFunctoinZZPE)(const char *, void*, int32_t, int32_t, int, char*);
static aspose_pfn_CellsGoFunctoinZZPE aspose_ptr_CellsGoFunctoinZZPE = NULL;
typedef c_return_string_value* (*aspose_pfn_CellsGoFunctoinZZPF)(const char *, void*, int, char*);
static aspose_pfn_CellsGoFunctoinZZPF aspose_ptr_CellsGoFunctoinZZPF = NULL;
typedef c_return_int_value* (*aspose_pfn_CellsGoFunctoinZZPG)(const char *, void*, char*, bool, int, char*, int);
static aspose_pfn_CellsGoFunctoinZZPG aspose_ptr_CellsGoFunctoinZZPG = NULL;
typedef c_return_int_value* (*aspose_pfn_CellsGoFunctoinZZPH)(const char *, void*, void*, int32_t, int32_t, int32_t);
static aspose_pfn_CellsGoFunctoinZZPH aspose_ptr_CellsGoFunctoinZZPH = NULL;
typedef c_return_int_value* (*aspose_pfn_CellsGoFunctoinZZPI)(const char *, void*, void*, char*, int32_t);
static aspose_pfn_CellsGoFunctoinZZPI aspose_ptr_CellsGoFunctoinZZPI = NULL;
typedef c_return_int_value* (*aspose_pfn_CellsGoFunctoinZZPJ)(const char *, void*, void*, int32_t, int32_t, void*);
static aspose_pfn_CellsGoFunctoinZZPJ aspose_ptr_CellsGoFunctoinZZPJ = NULL;
typedef c_return_int_value* (*aspose_pfn_CellsGoFunctoinZZPK)(const char *, void*, void*, char*, void*);
static aspose_pfn_CellsGoFunctoinZZPK aspose_ptr_CellsGoFunctoinZZPK = NULL;
typedef c_return_int_value* (*aspose_pfn_CellsGoFunctoinZZPL)(const char *, void*, void*, int32_t, char*);
static aspose_pfn_CellsGoFunctoinZZPL aspose_ptr_CellsGoFunctoinZZPL = NULL;
typedef c_return_int_value* (*aspose_pfn_CellsGoFunctoinZZPM)(const char *, void*, void*, void*, char*);
static aspose_pfn_CellsGoFunctoinZZPM aspose_ptr_CellsGoFunctoinZZPM = NULL;
typedef c_return_int_value* (*aspose_pfn_CellsGoFunctoinZZPN)(const char *, void*, void*, void*, int32_t, int32_t);
static aspose_pfn_CellsGoFunctoinZZPN aspose_ptr_CellsGoFunctoinZZPN = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZPO)(const char *, void*, void*, void*, bool);
static aspose_pfn_CellsGoFunctoinZZPO aspose_ptr_CellsGoFunctoinZZPO = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZPP)(const char *, void*, char*, void*, int32_t);
static aspose_pfn_CellsGoFunctoinZZPP aspose_ptr_CellsGoFunctoinZZPP = NULL;
typedef c_return_int_value* (*aspose_pfn_CellsGoFunctoinZZPQ)(const char *, void*, char*, char*, void*, int32_t);
static aspose_pfn_CellsGoFunctoinZZPQ aspose_ptr_CellsGoFunctoinZZPQ = NULL;
typedef c_return_int_value* (*aspose_pfn_CellsGoFunctoinZZPR)(const char *, void*, char*, char*, char*, char*);
static aspose_pfn_CellsGoFunctoinZZPR aspose_ptr_CellsGoFunctoinZZPR = NULL;
typedef c_return_int_value* (*aspose_pfn_CellsGoFunctoinZZPS)(const char *, void*, char*, bool, int32_t, int32_t);
static aspose_pfn_CellsGoFunctoinZZPS aspose_ptr_CellsGoFunctoinZZPS = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZPT)(const char *);
static aspose_pfn_CellsGoFunctoinZZPT aspose_ptr_CellsGoFunctoinZZPT = NULL;
typedef c_return_int_value* (*aspose_pfn_CellsGoFunctoinZZPU)(const char *, void*);
static aspose_pfn_CellsGoFunctoinZZPU aspose_ptr_CellsGoFunctoinZZPU = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZPV)(const char *, void*, uint8_t);
static aspose_pfn_CellsGoFunctoinZZPV aspose_ptr_CellsGoFunctoinZZPV = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZPW)(const char *, char*);
static aspose_pfn_CellsGoFunctoinZZPW aspose_ptr_CellsGoFunctoinZZPW = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZQA)(const char *, int64_t);
static aspose_pfn_CellsGoFunctoinZZQA aspose_ptr_CellsGoFunctoinZZQA = NULL;
typedef c_return_long_value* (*aspose_pfn_CellsGoFunctoinZZQC)(const char *, void*);
static aspose_pfn_CellsGoFunctoinZZQC aspose_ptr_CellsGoFunctoinZZQC = NULL;
typedef c_return_void_value* (*aspose_pfn_CellsGoFunctoinZZQD)(const char *, void*, int64_t);
static aspose_pfn_CellsGoFunctoinZZQD aspose_ptr_CellsGoFunctoinZZQD = NULL;
typedef c_return_ptr_value* (*aspose_pfn_CellsGoFunctoinZZQE)(const char *, double);
static aspose_pfn_CellsGoFunctoinZZQE aspose_ptr_CellsGoFunctoinZZQE = NULL;
typedef void (*aspose_pfn_Delete_CObject)(const char*, void*);
static aspose_pfn_Delete_CObject aspose_ptr_Delete_CObject = NULL;

static int aspose_resolve_all(void) {
    void* sym;
    char msg[256];
    sym = aspose_resolve_sym("Startup");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: Startup");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_Startup = (aspose_pfn_Startup)sym;
    sym = aspose_resolve_sym("Cleanup");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: Cleanup");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_Cleanup = (aspose_pfn_Cleanup)sym;
    sym = aspose_resolve_sym("Get_Date");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: Get_Date");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_Get_Date = (aspose_pfn_Get_Date)sym;
    sym = aspose_resolve_sym("Delete_GetDate");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: Delete_GetDate");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_Delete_GetDate = (aspose_pfn_Delete_GetDate)sym;
    sym = aspose_resolve_sym("New_Object_Null");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: New_Object_Null");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_New_Object_Null = (aspose_pfn_New_Object_Null)sym;
    sym = aspose_resolve_sym("ReferredAreaEnumerator_GetCurrent");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: ReferredAreaEnumerator_GetCurrent");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_ReferredAreaEnumerator_GetCurrent = (aspose_pfn_ReferredAreaEnumerator_GetCurrent)sym;
    sym = aspose_resolve_sym("ReferredAreaEnumerator_MoveNext");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: ReferredAreaEnumerator_MoveNext");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_ReferredAreaEnumerator_MoveNext = (aspose_pfn_ReferredAreaEnumerator_MoveNext)sym;
    sym = aspose_resolve_sym("ReferredAreaEnumerator_Reset");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: ReferredAreaEnumerator_Reset");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_ReferredAreaEnumerator_Reset = (aspose_pfn_ReferredAreaEnumerator_Reset)sym;
    sym = aspose_resolve_sym("Delete_ReferredAreaEnumerator");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: Delete_ReferredAreaEnumerator");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_Delete_ReferredAreaEnumerator = (aspose_pfn_Delete_ReferredAreaEnumerator)sym;
    sym = aspose_resolve_sym("CellEnumerator_GetCurrent");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellEnumerator_GetCurrent");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellEnumerator_GetCurrent = (aspose_pfn_CellEnumerator_GetCurrent)sym;
    sym = aspose_resolve_sym("CellEnumerator_MoveNext");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellEnumerator_MoveNext");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellEnumerator_MoveNext = (aspose_pfn_CellEnumerator_MoveNext)sym;
    sym = aspose_resolve_sym("CellEnumerator_Reset");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellEnumerator_Reset");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellEnumerator_Reset = (aspose_pfn_CellEnumerator_Reset)sym;
    sym = aspose_resolve_sym("Delete_CellEnumerator");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: Delete_CellEnumerator");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_Delete_CellEnumerator = (aspose_pfn_Delete_CellEnumerator)sym;
    sym = aspose_resolve_sym("ExternalLinkEnumerator_GetCurrent");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: ExternalLinkEnumerator_GetCurrent");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_ExternalLinkEnumerator_GetCurrent = (aspose_pfn_ExternalLinkEnumerator_GetCurrent)sym;
    sym = aspose_resolve_sym("ExternalLinkEnumerator_MoveNext");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: ExternalLinkEnumerator_MoveNext");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_ExternalLinkEnumerator_MoveNext = (aspose_pfn_ExternalLinkEnumerator_MoveNext)sym;
    sym = aspose_resolve_sym("ExternalLinkEnumerator_Reset");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: ExternalLinkEnumerator_Reset");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_ExternalLinkEnumerator_Reset = (aspose_pfn_ExternalLinkEnumerator_Reset)sym;
    sym = aspose_resolve_sym("Delete_ExternalLinkEnumerator");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: Delete_ExternalLinkEnumerator");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_Delete_ExternalLinkEnumerator = (aspose_pfn_Delete_ExternalLinkEnumerator)sym;
    sym = aspose_resolve_sym("FilterValueEnumerator_GetCurrent");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: FilterValueEnumerator_GetCurrent");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_FilterValueEnumerator_GetCurrent = (aspose_pfn_FilterValueEnumerator_GetCurrent)sym;
    sym = aspose_resolve_sym("FilterValueEnumerator_MoveNext");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: FilterValueEnumerator_MoveNext");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_FilterValueEnumerator_MoveNext = (aspose_pfn_FilterValueEnumerator_MoveNext)sym;
    sym = aspose_resolve_sym("FilterValueEnumerator_Reset");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: FilterValueEnumerator_Reset");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_FilterValueEnumerator_Reset = (aspose_pfn_FilterValueEnumerator_Reset)sym;
    sym = aspose_resolve_sym("Delete_FilterValueEnumerator");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: Delete_FilterValueEnumerator");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_Delete_FilterValueEnumerator = (aspose_pfn_Delete_FilterValueEnumerator)sym;
    sym = aspose_resolve_sym("RowEnumerator_GetCurrent");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: RowEnumerator_GetCurrent");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_RowEnumerator_GetCurrent = (aspose_pfn_RowEnumerator_GetCurrent)sym;
    sym = aspose_resolve_sym("RowEnumerator_MoveNext");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: RowEnumerator_MoveNext");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_RowEnumerator_MoveNext = (aspose_pfn_RowEnumerator_MoveNext)sym;
    sym = aspose_resolve_sym("RowEnumerator_Reset");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: RowEnumerator_Reset");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_RowEnumerator_Reset = (aspose_pfn_RowEnumerator_Reset)sym;
    sym = aspose_resolve_sym("Delete_RowEnumerator");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: Delete_RowEnumerator");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_Delete_RowEnumerator = (aspose_pfn_Delete_RowEnumerator)sym;
    sym = aspose_resolve_sym("TextParagraphEnumerator_GetCurrent");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: TextParagraphEnumerator_GetCurrent");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_TextParagraphEnumerator_GetCurrent = (aspose_pfn_TextParagraphEnumerator_GetCurrent)sym;
    sym = aspose_resolve_sym("TextParagraphEnumerator_MoveNext");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: TextParagraphEnumerator_MoveNext");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_TextParagraphEnumerator_MoveNext = (aspose_pfn_TextParagraphEnumerator_MoveNext)sym;
    sym = aspose_resolve_sym("TextParagraphEnumerator_Reset");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: TextParagraphEnumerator_Reset");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_TextParagraphEnumerator_Reset = (aspose_pfn_TextParagraphEnumerator_Reset)sym;
    sym = aspose_resolve_sym("Delete_TextParagraphEnumerator");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: Delete_TextParagraphEnumerator");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_Delete_TextParagraphEnumerator = (aspose_pfn_Delete_TextParagraphEnumerator)sym;
    sym = aspose_resolve_sym("ChartPointEnumerator_GetCurrent");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: ChartPointEnumerator_GetCurrent");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_ChartPointEnumerator_GetCurrent = (aspose_pfn_ChartPointEnumerator_GetCurrent)sym;
    sym = aspose_resolve_sym("ChartPointEnumerator_MoveNext");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: ChartPointEnumerator_MoveNext");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_ChartPointEnumerator_MoveNext = (aspose_pfn_ChartPointEnumerator_MoveNext)sym;
    sym = aspose_resolve_sym("ChartPointEnumerator_Reset");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: ChartPointEnumerator_Reset");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_ChartPointEnumerator_Reset = (aspose_pfn_ChartPointEnumerator_Reset)sym;
    sym = aspose_resolve_sym("Delete_ChartPointEnumerator");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: Delete_ChartPointEnumerator");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_Delete_ChartPointEnumerator = (aspose_pfn_Delete_ChartPointEnumerator)sym;
    sym = aspose_resolve_sym("DigitalSignatureEnumerator_GetCurrent");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: DigitalSignatureEnumerator_GetCurrent");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_DigitalSignatureEnumerator_GetCurrent = (aspose_pfn_DigitalSignatureEnumerator_GetCurrent)sym;
    sym = aspose_resolve_sym("DigitalSignatureEnumerator_MoveNext");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: DigitalSignatureEnumerator_MoveNext");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_DigitalSignatureEnumerator_MoveNext = (aspose_pfn_DigitalSignatureEnumerator_MoveNext)sym;
    sym = aspose_resolve_sym("DigitalSignatureEnumerator_Reset");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: DigitalSignatureEnumerator_Reset");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_DigitalSignatureEnumerator_Reset = (aspose_pfn_DigitalSignatureEnumerator_Reset)sym;
    sym = aspose_resolve_sym("Delete_DigitalSignatureEnumerator");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: Delete_DigitalSignatureEnumerator");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_Delete_DigitalSignatureEnumerator = (aspose_pfn_Delete_DigitalSignatureEnumerator)sym;
    sym = aspose_resolve_sym("Cell_PutValue_Null");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: Cell_PutValue_Null");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_Cell_PutValue_Null = (aspose_pfn_Cell_PutValue_Null)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZZA");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZZA");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZZA = (aspose_pfn_CellsGoFunctoinZZZA)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZZB");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZZB");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZZB = (aspose_pfn_CellsGoFunctoinZZZB)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZZC");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZZC");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZZC = (aspose_pfn_CellsGoFunctoinZZZC)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZZD");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZZD");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZZD = (aspose_pfn_CellsGoFunctoinZZZD)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZZE");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZZE");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZZE = (aspose_pfn_CellsGoFunctoinZZZE)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZZF");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZZF");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZZF = (aspose_pfn_CellsGoFunctoinZZZF)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZZG");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZZG");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZZG = (aspose_pfn_CellsGoFunctoinZZZG)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZZH");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZZH");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZZH = (aspose_pfn_CellsGoFunctoinZZZH)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZZI");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZZI");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZZI = (aspose_pfn_CellsGoFunctoinZZZI)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZZJ");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZZJ");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZZJ = (aspose_pfn_CellsGoFunctoinZZZJ)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZZK");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZZK");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZZK = (aspose_pfn_CellsGoFunctoinZZZK)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZZL");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZZL");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZZL = (aspose_pfn_CellsGoFunctoinZZZL)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZZM");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZZM");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZZM = (aspose_pfn_CellsGoFunctoinZZZM)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZZN");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZZN");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZZN = (aspose_pfn_CellsGoFunctoinZZZN)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZZO");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZZO");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZZO = (aspose_pfn_CellsGoFunctoinZZZO)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZZP");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZZP");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZZP = (aspose_pfn_CellsGoFunctoinZZZP)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZZQ");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZZQ");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZZQ = (aspose_pfn_CellsGoFunctoinZZZQ)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZZR");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZZR");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZZR = (aspose_pfn_CellsGoFunctoinZZZR)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZZS");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZZS");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZZS = (aspose_pfn_CellsGoFunctoinZZZS)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZZT");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZZT");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZZT = (aspose_pfn_CellsGoFunctoinZZZT)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZZU");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZZU");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZZU = (aspose_pfn_CellsGoFunctoinZZZU)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZZV");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZZV");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZZV = (aspose_pfn_CellsGoFunctoinZZZV)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZZW");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZZW");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZZW = (aspose_pfn_CellsGoFunctoinZZZW)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZZX");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZZX");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZZX = (aspose_pfn_CellsGoFunctoinZZZX)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZZY");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZZY");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZZY = (aspose_pfn_CellsGoFunctoinZZZY)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZAA");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZAA");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZAA = (aspose_pfn_CellsGoFunctoinZZAA)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZAB");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZAB");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZAB = (aspose_pfn_CellsGoFunctoinZZAB)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZAC");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZAC");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZAC = (aspose_pfn_CellsGoFunctoinZZAC)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZAD");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZAD");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZAD = (aspose_pfn_CellsGoFunctoinZZAD)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZAE");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZAE");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZAE = (aspose_pfn_CellsGoFunctoinZZAE)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZAF");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZAF");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZAF = (aspose_pfn_CellsGoFunctoinZZAF)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZAG");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZAG");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZAG = (aspose_pfn_CellsGoFunctoinZZAG)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZAH");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZAH");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZAH = (aspose_pfn_CellsGoFunctoinZZAH)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZAI");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZAI");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZAI = (aspose_pfn_CellsGoFunctoinZZAI)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZAJ");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZAJ");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZAJ = (aspose_pfn_CellsGoFunctoinZZAJ)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZAK");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZAK");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZAK = (aspose_pfn_CellsGoFunctoinZZAK)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZAL");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZAL");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZAL = (aspose_pfn_CellsGoFunctoinZZAL)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZAM");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZAM");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZAM = (aspose_pfn_CellsGoFunctoinZZAM)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZAN");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZAN");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZAN = (aspose_pfn_CellsGoFunctoinZZAN)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZAO");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZAO");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZAO = (aspose_pfn_CellsGoFunctoinZZAO)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZAP");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZAP");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZAP = (aspose_pfn_CellsGoFunctoinZZAP)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZAQ");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZAQ");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZAQ = (aspose_pfn_CellsGoFunctoinZZAQ)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZAR");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZAR");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZAR = (aspose_pfn_CellsGoFunctoinZZAR)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZAS");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZAS");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZAS = (aspose_pfn_CellsGoFunctoinZZAS)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZAT");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZAT");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZAT = (aspose_pfn_CellsGoFunctoinZZAT)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZAU");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZAU");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZAU = (aspose_pfn_CellsGoFunctoinZZAU)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZAV");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZAV");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZAV = (aspose_pfn_CellsGoFunctoinZZAV)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZAW");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZAW");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZAW = (aspose_pfn_CellsGoFunctoinZZAW)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZAX");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZAX");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZAX = (aspose_pfn_CellsGoFunctoinZZAX)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZAY");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZAY");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZAY = (aspose_pfn_CellsGoFunctoinZZAY)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZBA");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZBA");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZBA = (aspose_pfn_CellsGoFunctoinZZBA)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZBB");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZBB");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZBB = (aspose_pfn_CellsGoFunctoinZZBB)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZBC");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZBC");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZBC = (aspose_pfn_CellsGoFunctoinZZBC)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZBD");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZBD");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZBD = (aspose_pfn_CellsGoFunctoinZZBD)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZBE");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZBE");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZBE = (aspose_pfn_CellsGoFunctoinZZBE)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZBF");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZBF");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZBF = (aspose_pfn_CellsGoFunctoinZZBF)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZBG");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZBG");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZBG = (aspose_pfn_CellsGoFunctoinZZBG)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZBH");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZBH");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZBH = (aspose_pfn_CellsGoFunctoinZZBH)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZBI");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZBI");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZBI = (aspose_pfn_CellsGoFunctoinZZBI)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZBJ");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZBJ");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZBJ = (aspose_pfn_CellsGoFunctoinZZBJ)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZBK");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZBK");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZBK = (aspose_pfn_CellsGoFunctoinZZBK)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZBL");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZBL");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZBL = (aspose_pfn_CellsGoFunctoinZZBL)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZBM");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZBM");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZBM = (aspose_pfn_CellsGoFunctoinZZBM)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZBN");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZBN");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZBN = (aspose_pfn_CellsGoFunctoinZZBN)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZBO");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZBO");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZBO = (aspose_pfn_CellsGoFunctoinZZBO)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZBP");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZBP");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZBP = (aspose_pfn_CellsGoFunctoinZZBP)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZBQ");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZBQ");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZBQ = (aspose_pfn_CellsGoFunctoinZZBQ)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZBR");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZBR");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZBR = (aspose_pfn_CellsGoFunctoinZZBR)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZBS");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZBS");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZBS = (aspose_pfn_CellsGoFunctoinZZBS)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZBT");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZBT");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZBT = (aspose_pfn_CellsGoFunctoinZZBT)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZBU");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZBU");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZBU = (aspose_pfn_CellsGoFunctoinZZBU)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZBV");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZBV");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZBV = (aspose_pfn_CellsGoFunctoinZZBV)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZBW");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZBW");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZBW = (aspose_pfn_CellsGoFunctoinZZBW)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZBX");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZBX");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZBX = (aspose_pfn_CellsGoFunctoinZZBX)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZBY");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZBY");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZBY = (aspose_pfn_CellsGoFunctoinZZBY)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZCA");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZCA");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZCA = (aspose_pfn_CellsGoFunctoinZZCA)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZCB");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZCB");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZCB = (aspose_pfn_CellsGoFunctoinZZCB)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZCC");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZCC");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZCC = (aspose_pfn_CellsGoFunctoinZZCC)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZCD");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZCD");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZCD = (aspose_pfn_CellsGoFunctoinZZCD)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZCE");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZCE");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZCE = (aspose_pfn_CellsGoFunctoinZZCE)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZCF");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZCF");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZCF = (aspose_pfn_CellsGoFunctoinZZCF)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZCG");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZCG");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZCG = (aspose_pfn_CellsGoFunctoinZZCG)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZCH");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZCH");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZCH = (aspose_pfn_CellsGoFunctoinZZCH)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZCI");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZCI");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZCI = (aspose_pfn_CellsGoFunctoinZZCI)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZCJ");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZCJ");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZCJ = (aspose_pfn_CellsGoFunctoinZZCJ)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZCK");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZCK");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZCK = (aspose_pfn_CellsGoFunctoinZZCK)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZCL");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZCL");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZCL = (aspose_pfn_CellsGoFunctoinZZCL)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZCM");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZCM");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZCM = (aspose_pfn_CellsGoFunctoinZZCM)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZCN");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZCN");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZCN = (aspose_pfn_CellsGoFunctoinZZCN)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZCO");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZCO");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZCO = (aspose_pfn_CellsGoFunctoinZZCO)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZCP");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZCP");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZCP = (aspose_pfn_CellsGoFunctoinZZCP)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZCQ");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZCQ");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZCQ = (aspose_pfn_CellsGoFunctoinZZCQ)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZCR");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZCR");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZCR = (aspose_pfn_CellsGoFunctoinZZCR)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZCS");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZCS");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZCS = (aspose_pfn_CellsGoFunctoinZZCS)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZCT");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZCT");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZCT = (aspose_pfn_CellsGoFunctoinZZCT)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZCU");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZCU");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZCU = (aspose_pfn_CellsGoFunctoinZZCU)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZCV");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZCV");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZCV = (aspose_pfn_CellsGoFunctoinZZCV)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZCW");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZCW");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZCW = (aspose_pfn_CellsGoFunctoinZZCW)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZCX");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZCX");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZCX = (aspose_pfn_CellsGoFunctoinZZCX)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZCY");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZCY");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZCY = (aspose_pfn_CellsGoFunctoinZZCY)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZDA");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZDA");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZDA = (aspose_pfn_CellsGoFunctoinZZDA)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZDB");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZDB");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZDB = (aspose_pfn_CellsGoFunctoinZZDB)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZDC");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZDC");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZDC = (aspose_pfn_CellsGoFunctoinZZDC)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZDD");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZDD");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZDD = (aspose_pfn_CellsGoFunctoinZZDD)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZDE");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZDE");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZDE = (aspose_pfn_CellsGoFunctoinZZDE)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZDF");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZDF");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZDF = (aspose_pfn_CellsGoFunctoinZZDF)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZDG");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZDG");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZDG = (aspose_pfn_CellsGoFunctoinZZDG)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZDH");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZDH");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZDH = (aspose_pfn_CellsGoFunctoinZZDH)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZDI");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZDI");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZDI = (aspose_pfn_CellsGoFunctoinZZDI)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZDJ");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZDJ");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZDJ = (aspose_pfn_CellsGoFunctoinZZDJ)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZDK");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZDK");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZDK = (aspose_pfn_CellsGoFunctoinZZDK)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZDL");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZDL");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZDL = (aspose_pfn_CellsGoFunctoinZZDL)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZDM");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZDM");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZDM = (aspose_pfn_CellsGoFunctoinZZDM)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZDN");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZDN");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZDN = (aspose_pfn_CellsGoFunctoinZZDN)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZDO");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZDO");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZDO = (aspose_pfn_CellsGoFunctoinZZDO)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZDP");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZDP");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZDP = (aspose_pfn_CellsGoFunctoinZZDP)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZDQ");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZDQ");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZDQ = (aspose_pfn_CellsGoFunctoinZZDQ)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZDR");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZDR");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZDR = (aspose_pfn_CellsGoFunctoinZZDR)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZDS");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZDS");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZDS = (aspose_pfn_CellsGoFunctoinZZDS)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZDT");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZDT");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZDT = (aspose_pfn_CellsGoFunctoinZZDT)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZDU");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZDU");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZDU = (aspose_pfn_CellsGoFunctoinZZDU)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZDV");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZDV");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZDV = (aspose_pfn_CellsGoFunctoinZZDV)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZDW");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZDW");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZDW = (aspose_pfn_CellsGoFunctoinZZDW)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZDX");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZDX");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZDX = (aspose_pfn_CellsGoFunctoinZZDX)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZDY");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZDY");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZDY = (aspose_pfn_CellsGoFunctoinZZDY)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZEA");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZEA");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZEA = (aspose_pfn_CellsGoFunctoinZZEA)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZEB");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZEB");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZEB = (aspose_pfn_CellsGoFunctoinZZEB)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZEC");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZEC");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZEC = (aspose_pfn_CellsGoFunctoinZZEC)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZED");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZED");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZED = (aspose_pfn_CellsGoFunctoinZZED)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZEE");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZEE");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZEE = (aspose_pfn_CellsGoFunctoinZZEE)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZEF");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZEF");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZEF = (aspose_pfn_CellsGoFunctoinZZEF)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZEG");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZEG");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZEG = (aspose_pfn_CellsGoFunctoinZZEG)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZEH");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZEH");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZEH = (aspose_pfn_CellsGoFunctoinZZEH)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZEI");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZEI");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZEI = (aspose_pfn_CellsGoFunctoinZZEI)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZEJ");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZEJ");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZEJ = (aspose_pfn_CellsGoFunctoinZZEJ)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZEK");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZEK");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZEK = (aspose_pfn_CellsGoFunctoinZZEK)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZEL");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZEL");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZEL = (aspose_pfn_CellsGoFunctoinZZEL)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZEM");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZEM");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZEM = (aspose_pfn_CellsGoFunctoinZZEM)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZEN");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZEN");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZEN = (aspose_pfn_CellsGoFunctoinZZEN)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZEO");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZEO");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZEO = (aspose_pfn_CellsGoFunctoinZZEO)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZEP");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZEP");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZEP = (aspose_pfn_CellsGoFunctoinZZEP)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZEQ");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZEQ");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZEQ = (aspose_pfn_CellsGoFunctoinZZEQ)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZER");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZER");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZER = (aspose_pfn_CellsGoFunctoinZZER)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZES");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZES");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZES = (aspose_pfn_CellsGoFunctoinZZES)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZET");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZET");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZET = (aspose_pfn_CellsGoFunctoinZZET)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZEU");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZEU");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZEU = (aspose_pfn_CellsGoFunctoinZZEU)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZEV");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZEV");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZEV = (aspose_pfn_CellsGoFunctoinZZEV)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZEW");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZEW");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZEW = (aspose_pfn_CellsGoFunctoinZZEW)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZEX");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZEX");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZEX = (aspose_pfn_CellsGoFunctoinZZEX)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZEY");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZEY");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZEY = (aspose_pfn_CellsGoFunctoinZZEY)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZFA");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZFA");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZFA = (aspose_pfn_CellsGoFunctoinZZFA)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZFB");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZFB");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZFB = (aspose_pfn_CellsGoFunctoinZZFB)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZFC");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZFC");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZFC = (aspose_pfn_CellsGoFunctoinZZFC)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZFD");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZFD");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZFD = (aspose_pfn_CellsGoFunctoinZZFD)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZFE");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZFE");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZFE = (aspose_pfn_CellsGoFunctoinZZFE)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZFF");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZFF");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZFF = (aspose_pfn_CellsGoFunctoinZZFF)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZFG");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZFG");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZFG = (aspose_pfn_CellsGoFunctoinZZFG)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZFH");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZFH");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZFH = (aspose_pfn_CellsGoFunctoinZZFH)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZFI");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZFI");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZFI = (aspose_pfn_CellsGoFunctoinZZFI)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZFJ");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZFJ");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZFJ = (aspose_pfn_CellsGoFunctoinZZFJ)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZFK");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZFK");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZFK = (aspose_pfn_CellsGoFunctoinZZFK)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZFL");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZFL");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZFL = (aspose_pfn_CellsGoFunctoinZZFL)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZFM");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZFM");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZFM = (aspose_pfn_CellsGoFunctoinZZFM)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZFN");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZFN");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZFN = (aspose_pfn_CellsGoFunctoinZZFN)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZFO");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZFO");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZFO = (aspose_pfn_CellsGoFunctoinZZFO)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZFP");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZFP");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZFP = (aspose_pfn_CellsGoFunctoinZZFP)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZFQ");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZFQ");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZFQ = (aspose_pfn_CellsGoFunctoinZZFQ)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZFR");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZFR");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZFR = (aspose_pfn_CellsGoFunctoinZZFR)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZFS");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZFS");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZFS = (aspose_pfn_CellsGoFunctoinZZFS)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZFT");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZFT");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZFT = (aspose_pfn_CellsGoFunctoinZZFT)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZFU");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZFU");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZFU = (aspose_pfn_CellsGoFunctoinZZFU)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZFV");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZFV");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZFV = (aspose_pfn_CellsGoFunctoinZZFV)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZFW");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZFW");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZFW = (aspose_pfn_CellsGoFunctoinZZFW)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZFX");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZFX");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZFX = (aspose_pfn_CellsGoFunctoinZZFX)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZFY");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZFY");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZFY = (aspose_pfn_CellsGoFunctoinZZFY)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZGA");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZGA");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZGA = (aspose_pfn_CellsGoFunctoinZZGA)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZGB");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZGB");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZGB = (aspose_pfn_CellsGoFunctoinZZGB)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZGC");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZGC");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZGC = (aspose_pfn_CellsGoFunctoinZZGC)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZGD");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZGD");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZGD = (aspose_pfn_CellsGoFunctoinZZGD)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZGE");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZGE");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZGE = (aspose_pfn_CellsGoFunctoinZZGE)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZGF");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZGF");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZGF = (aspose_pfn_CellsGoFunctoinZZGF)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZGG");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZGG");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZGG = (aspose_pfn_CellsGoFunctoinZZGG)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZGH");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZGH");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZGH = (aspose_pfn_CellsGoFunctoinZZGH)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZGI");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZGI");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZGI = (aspose_pfn_CellsGoFunctoinZZGI)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZGJ");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZGJ");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZGJ = (aspose_pfn_CellsGoFunctoinZZGJ)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZGK");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZGK");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZGK = (aspose_pfn_CellsGoFunctoinZZGK)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZGL");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZGL");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZGL = (aspose_pfn_CellsGoFunctoinZZGL)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZGM");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZGM");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZGM = (aspose_pfn_CellsGoFunctoinZZGM)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZGN");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZGN");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZGN = (aspose_pfn_CellsGoFunctoinZZGN)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZGO");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZGO");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZGO = (aspose_pfn_CellsGoFunctoinZZGO)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZGP");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZGP");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZGP = (aspose_pfn_CellsGoFunctoinZZGP)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZGQ");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZGQ");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZGQ = (aspose_pfn_CellsGoFunctoinZZGQ)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZGR");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZGR");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZGR = (aspose_pfn_CellsGoFunctoinZZGR)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZGS");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZGS");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZGS = (aspose_pfn_CellsGoFunctoinZZGS)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZGT");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZGT");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZGT = (aspose_pfn_CellsGoFunctoinZZGT)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZGU");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZGU");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZGU = (aspose_pfn_CellsGoFunctoinZZGU)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZGV");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZGV");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZGV = (aspose_pfn_CellsGoFunctoinZZGV)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZGW");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZGW");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZGW = (aspose_pfn_CellsGoFunctoinZZGW)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZGX");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZGX");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZGX = (aspose_pfn_CellsGoFunctoinZZGX)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZGY");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZGY");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZGY = (aspose_pfn_CellsGoFunctoinZZGY)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZHA");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZHA");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZHA = (aspose_pfn_CellsGoFunctoinZZHA)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZHB");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZHB");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZHB = (aspose_pfn_CellsGoFunctoinZZHB)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZHC");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZHC");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZHC = (aspose_pfn_CellsGoFunctoinZZHC)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZHD");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZHD");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZHD = (aspose_pfn_CellsGoFunctoinZZHD)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZHE");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZHE");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZHE = (aspose_pfn_CellsGoFunctoinZZHE)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZHF");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZHF");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZHF = (aspose_pfn_CellsGoFunctoinZZHF)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZHG");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZHG");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZHG = (aspose_pfn_CellsGoFunctoinZZHG)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZHH");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZHH");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZHH = (aspose_pfn_CellsGoFunctoinZZHH)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZHI");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZHI");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZHI = (aspose_pfn_CellsGoFunctoinZZHI)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZHJ");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZHJ");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZHJ = (aspose_pfn_CellsGoFunctoinZZHJ)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZHK");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZHK");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZHK = (aspose_pfn_CellsGoFunctoinZZHK)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZHL");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZHL");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZHL = (aspose_pfn_CellsGoFunctoinZZHL)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZHM");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZHM");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZHM = (aspose_pfn_CellsGoFunctoinZZHM)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZHN");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZHN");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZHN = (aspose_pfn_CellsGoFunctoinZZHN)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZHO");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZHO");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZHO = (aspose_pfn_CellsGoFunctoinZZHO)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZHP");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZHP");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZHP = (aspose_pfn_CellsGoFunctoinZZHP)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZHQ");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZHQ");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZHQ = (aspose_pfn_CellsGoFunctoinZZHQ)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZHR");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZHR");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZHR = (aspose_pfn_CellsGoFunctoinZZHR)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZHS");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZHS");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZHS = (aspose_pfn_CellsGoFunctoinZZHS)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZHT");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZHT");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZHT = (aspose_pfn_CellsGoFunctoinZZHT)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZHU");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZHU");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZHU = (aspose_pfn_CellsGoFunctoinZZHU)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZHV");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZHV");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZHV = (aspose_pfn_CellsGoFunctoinZZHV)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZHW");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZHW");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZHW = (aspose_pfn_CellsGoFunctoinZZHW)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZHX");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZHX");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZHX = (aspose_pfn_CellsGoFunctoinZZHX)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZHY");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZHY");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZHY = (aspose_pfn_CellsGoFunctoinZZHY)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZIA");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZIA");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZIA = (aspose_pfn_CellsGoFunctoinZZIA)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZIB");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZIB");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZIB = (aspose_pfn_CellsGoFunctoinZZIB)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZIC");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZIC");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZIC = (aspose_pfn_CellsGoFunctoinZZIC)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZID");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZID");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZID = (aspose_pfn_CellsGoFunctoinZZID)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZIE");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZIE");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZIE = (aspose_pfn_CellsGoFunctoinZZIE)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZIF");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZIF");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZIF = (aspose_pfn_CellsGoFunctoinZZIF)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZIG");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZIG");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZIG = (aspose_pfn_CellsGoFunctoinZZIG)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZIH");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZIH");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZIH = (aspose_pfn_CellsGoFunctoinZZIH)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZII");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZII");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZII = (aspose_pfn_CellsGoFunctoinZZII)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZIJ");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZIJ");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZIJ = (aspose_pfn_CellsGoFunctoinZZIJ)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZIK");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZIK");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZIK = (aspose_pfn_CellsGoFunctoinZZIK)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZIL");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZIL");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZIL = (aspose_pfn_CellsGoFunctoinZZIL)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZIM");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZIM");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZIM = (aspose_pfn_CellsGoFunctoinZZIM)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZIN");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZIN");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZIN = (aspose_pfn_CellsGoFunctoinZZIN)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZIO");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZIO");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZIO = (aspose_pfn_CellsGoFunctoinZZIO)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZIP");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZIP");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZIP = (aspose_pfn_CellsGoFunctoinZZIP)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZIQ");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZIQ");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZIQ = (aspose_pfn_CellsGoFunctoinZZIQ)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZIR");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZIR");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZIR = (aspose_pfn_CellsGoFunctoinZZIR)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZIS");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZIS");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZIS = (aspose_pfn_CellsGoFunctoinZZIS)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZIT");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZIT");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZIT = (aspose_pfn_CellsGoFunctoinZZIT)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZIU");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZIU");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZIU = (aspose_pfn_CellsGoFunctoinZZIU)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZIV");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZIV");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZIV = (aspose_pfn_CellsGoFunctoinZZIV)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZIW");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZIW");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZIW = (aspose_pfn_CellsGoFunctoinZZIW)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZIX");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZIX");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZIX = (aspose_pfn_CellsGoFunctoinZZIX)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZIY");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZIY");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZIY = (aspose_pfn_CellsGoFunctoinZZIY)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZJA");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZJA");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZJA = (aspose_pfn_CellsGoFunctoinZZJA)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZJB");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZJB");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZJB = (aspose_pfn_CellsGoFunctoinZZJB)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZJC");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZJC");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZJC = (aspose_pfn_CellsGoFunctoinZZJC)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZJD");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZJD");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZJD = (aspose_pfn_CellsGoFunctoinZZJD)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZJE");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZJE");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZJE = (aspose_pfn_CellsGoFunctoinZZJE)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZJF");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZJF");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZJF = (aspose_pfn_CellsGoFunctoinZZJF)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZJG");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZJG");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZJG = (aspose_pfn_CellsGoFunctoinZZJG)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZJH");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZJH");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZJH = (aspose_pfn_CellsGoFunctoinZZJH)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZJI");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZJI");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZJI = (aspose_pfn_CellsGoFunctoinZZJI)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZJJ");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZJJ");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZJJ = (aspose_pfn_CellsGoFunctoinZZJJ)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZJK");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZJK");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZJK = (aspose_pfn_CellsGoFunctoinZZJK)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZJL");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZJL");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZJL = (aspose_pfn_CellsGoFunctoinZZJL)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZJM");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZJM");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZJM = (aspose_pfn_CellsGoFunctoinZZJM)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZJN");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZJN");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZJN = (aspose_pfn_CellsGoFunctoinZZJN)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZJO");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZJO");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZJO = (aspose_pfn_CellsGoFunctoinZZJO)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZJP");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZJP");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZJP = (aspose_pfn_CellsGoFunctoinZZJP)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZJQ");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZJQ");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZJQ = (aspose_pfn_CellsGoFunctoinZZJQ)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZJR");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZJR");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZJR = (aspose_pfn_CellsGoFunctoinZZJR)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZJS");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZJS");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZJS = (aspose_pfn_CellsGoFunctoinZZJS)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZJT");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZJT");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZJT = (aspose_pfn_CellsGoFunctoinZZJT)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZJU");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZJU");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZJU = (aspose_pfn_CellsGoFunctoinZZJU)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZJV");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZJV");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZJV = (aspose_pfn_CellsGoFunctoinZZJV)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZJW");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZJW");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZJW = (aspose_pfn_CellsGoFunctoinZZJW)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZJX");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZJX");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZJX = (aspose_pfn_CellsGoFunctoinZZJX)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZJY");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZJY");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZJY = (aspose_pfn_CellsGoFunctoinZZJY)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZKA");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZKA");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZKA = (aspose_pfn_CellsGoFunctoinZZKA)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZKB");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZKB");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZKB = (aspose_pfn_CellsGoFunctoinZZKB)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZKC");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZKC");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZKC = (aspose_pfn_CellsGoFunctoinZZKC)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZKD");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZKD");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZKD = (aspose_pfn_CellsGoFunctoinZZKD)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZKE");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZKE");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZKE = (aspose_pfn_CellsGoFunctoinZZKE)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZKF");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZKF");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZKF = (aspose_pfn_CellsGoFunctoinZZKF)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZKG");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZKG");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZKG = (aspose_pfn_CellsGoFunctoinZZKG)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZKH");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZKH");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZKH = (aspose_pfn_CellsGoFunctoinZZKH)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZKI");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZKI");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZKI = (aspose_pfn_CellsGoFunctoinZZKI)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZKJ");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZKJ");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZKJ = (aspose_pfn_CellsGoFunctoinZZKJ)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZKK");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZKK");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZKK = (aspose_pfn_CellsGoFunctoinZZKK)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZKL");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZKL");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZKL = (aspose_pfn_CellsGoFunctoinZZKL)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZKM");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZKM");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZKM = (aspose_pfn_CellsGoFunctoinZZKM)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZKN");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZKN");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZKN = (aspose_pfn_CellsGoFunctoinZZKN)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZKO");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZKO");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZKO = (aspose_pfn_CellsGoFunctoinZZKO)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZKP");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZKP");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZKP = (aspose_pfn_CellsGoFunctoinZZKP)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZKQ");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZKQ");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZKQ = (aspose_pfn_CellsGoFunctoinZZKQ)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZKR");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZKR");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZKR = (aspose_pfn_CellsGoFunctoinZZKR)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZKS");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZKS");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZKS = (aspose_pfn_CellsGoFunctoinZZKS)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZKT");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZKT");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZKT = (aspose_pfn_CellsGoFunctoinZZKT)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZKU");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZKU");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZKU = (aspose_pfn_CellsGoFunctoinZZKU)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZKV");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZKV");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZKV = (aspose_pfn_CellsGoFunctoinZZKV)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZKW");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZKW");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZKW = (aspose_pfn_CellsGoFunctoinZZKW)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZKX");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZKX");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZKX = (aspose_pfn_CellsGoFunctoinZZKX)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZKY");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZKY");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZKY = (aspose_pfn_CellsGoFunctoinZZKY)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZLA");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZLA");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZLA = (aspose_pfn_CellsGoFunctoinZZLA)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZLB");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZLB");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZLB = (aspose_pfn_CellsGoFunctoinZZLB)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZLC");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZLC");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZLC = (aspose_pfn_CellsGoFunctoinZZLC)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZLD");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZLD");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZLD = (aspose_pfn_CellsGoFunctoinZZLD)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZLE");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZLE");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZLE = (aspose_pfn_CellsGoFunctoinZZLE)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZLF");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZLF");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZLF = (aspose_pfn_CellsGoFunctoinZZLF)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZLG");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZLG");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZLG = (aspose_pfn_CellsGoFunctoinZZLG)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZLH");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZLH");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZLH = (aspose_pfn_CellsGoFunctoinZZLH)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZLI");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZLI");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZLI = (aspose_pfn_CellsGoFunctoinZZLI)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZLJ");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZLJ");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZLJ = (aspose_pfn_CellsGoFunctoinZZLJ)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZLK");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZLK");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZLK = (aspose_pfn_CellsGoFunctoinZZLK)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZLL");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZLL");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZLL = (aspose_pfn_CellsGoFunctoinZZLL)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZLM");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZLM");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZLM = (aspose_pfn_CellsGoFunctoinZZLM)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZLN");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZLN");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZLN = (aspose_pfn_CellsGoFunctoinZZLN)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZLO");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZLO");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZLO = (aspose_pfn_CellsGoFunctoinZZLO)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZLP");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZLP");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZLP = (aspose_pfn_CellsGoFunctoinZZLP)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZLQ");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZLQ");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZLQ = (aspose_pfn_CellsGoFunctoinZZLQ)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZLR");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZLR");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZLR = (aspose_pfn_CellsGoFunctoinZZLR)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZLS");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZLS");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZLS = (aspose_pfn_CellsGoFunctoinZZLS)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZLT");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZLT");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZLT = (aspose_pfn_CellsGoFunctoinZZLT)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZLU");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZLU");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZLU = (aspose_pfn_CellsGoFunctoinZZLU)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZLV");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZLV");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZLV = (aspose_pfn_CellsGoFunctoinZZLV)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZLW");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZLW");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZLW = (aspose_pfn_CellsGoFunctoinZZLW)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZLX");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZLX");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZLX = (aspose_pfn_CellsGoFunctoinZZLX)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZLY");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZLY");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZLY = (aspose_pfn_CellsGoFunctoinZZLY)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZMA");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZMA");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZMA = (aspose_pfn_CellsGoFunctoinZZMA)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZMB");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZMB");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZMB = (aspose_pfn_CellsGoFunctoinZZMB)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZMC");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZMC");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZMC = (aspose_pfn_CellsGoFunctoinZZMC)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZMD");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZMD");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZMD = (aspose_pfn_CellsGoFunctoinZZMD)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZME");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZME");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZME = (aspose_pfn_CellsGoFunctoinZZME)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZMF");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZMF");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZMF = (aspose_pfn_CellsGoFunctoinZZMF)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZMG");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZMG");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZMG = (aspose_pfn_CellsGoFunctoinZZMG)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZMH");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZMH");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZMH = (aspose_pfn_CellsGoFunctoinZZMH)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZMI");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZMI");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZMI = (aspose_pfn_CellsGoFunctoinZZMI)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZMJ");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZMJ");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZMJ = (aspose_pfn_CellsGoFunctoinZZMJ)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZMK");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZMK");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZMK = (aspose_pfn_CellsGoFunctoinZZMK)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZML");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZML");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZML = (aspose_pfn_CellsGoFunctoinZZML)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZMM");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZMM");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZMM = (aspose_pfn_CellsGoFunctoinZZMM)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZMN");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZMN");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZMN = (aspose_pfn_CellsGoFunctoinZZMN)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZMO");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZMO");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZMO = (aspose_pfn_CellsGoFunctoinZZMO)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZMP");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZMP");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZMP = (aspose_pfn_CellsGoFunctoinZZMP)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZMQ");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZMQ");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZMQ = (aspose_pfn_CellsGoFunctoinZZMQ)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZMR");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZMR");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZMR = (aspose_pfn_CellsGoFunctoinZZMR)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZMS");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZMS");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZMS = (aspose_pfn_CellsGoFunctoinZZMS)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZMT");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZMT");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZMT = (aspose_pfn_CellsGoFunctoinZZMT)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZMU");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZMU");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZMU = (aspose_pfn_CellsGoFunctoinZZMU)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZMV");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZMV");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZMV = (aspose_pfn_CellsGoFunctoinZZMV)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZMW");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZMW");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZMW = (aspose_pfn_CellsGoFunctoinZZMW)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZMX");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZMX");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZMX = (aspose_pfn_CellsGoFunctoinZZMX)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZMY");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZMY");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZMY = (aspose_pfn_CellsGoFunctoinZZMY)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZNA");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZNA");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZNA = (aspose_pfn_CellsGoFunctoinZZNA)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZNB");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZNB");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZNB = (aspose_pfn_CellsGoFunctoinZZNB)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZNC");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZNC");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZNC = (aspose_pfn_CellsGoFunctoinZZNC)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZND");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZND");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZND = (aspose_pfn_CellsGoFunctoinZZND)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZNE");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZNE");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZNE = (aspose_pfn_CellsGoFunctoinZZNE)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZNF");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZNF");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZNF = (aspose_pfn_CellsGoFunctoinZZNF)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZNG");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZNG");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZNG = (aspose_pfn_CellsGoFunctoinZZNG)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZNH");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZNH");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZNH = (aspose_pfn_CellsGoFunctoinZZNH)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZNI");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZNI");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZNI = (aspose_pfn_CellsGoFunctoinZZNI)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZNJ");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZNJ");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZNJ = (aspose_pfn_CellsGoFunctoinZZNJ)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZNK");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZNK");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZNK = (aspose_pfn_CellsGoFunctoinZZNK)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZNL");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZNL");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZNL = (aspose_pfn_CellsGoFunctoinZZNL)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZNM");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZNM");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZNM = (aspose_pfn_CellsGoFunctoinZZNM)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZNN");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZNN");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZNN = (aspose_pfn_CellsGoFunctoinZZNN)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZNO");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZNO");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZNO = (aspose_pfn_CellsGoFunctoinZZNO)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZNP");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZNP");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZNP = (aspose_pfn_CellsGoFunctoinZZNP)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZNQ");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZNQ");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZNQ = (aspose_pfn_CellsGoFunctoinZZNQ)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZNR");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZNR");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZNR = (aspose_pfn_CellsGoFunctoinZZNR)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZNS");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZNS");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZNS = (aspose_pfn_CellsGoFunctoinZZNS)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZNT");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZNT");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZNT = (aspose_pfn_CellsGoFunctoinZZNT)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZNU");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZNU");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZNU = (aspose_pfn_CellsGoFunctoinZZNU)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZNV");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZNV");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZNV = (aspose_pfn_CellsGoFunctoinZZNV)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZNW");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZNW");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZNW = (aspose_pfn_CellsGoFunctoinZZNW)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZNX");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZNX");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZNX = (aspose_pfn_CellsGoFunctoinZZNX)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZNY");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZNY");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZNY = (aspose_pfn_CellsGoFunctoinZZNY)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZOA");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZOA");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZOA = (aspose_pfn_CellsGoFunctoinZZOA)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZOB");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZOB");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZOB = (aspose_pfn_CellsGoFunctoinZZOB)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZOC");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZOC");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZOC = (aspose_pfn_CellsGoFunctoinZZOC)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZOD");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZOD");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZOD = (aspose_pfn_CellsGoFunctoinZZOD)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZOE");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZOE");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZOE = (aspose_pfn_CellsGoFunctoinZZOE)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZOF");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZOF");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZOF = (aspose_pfn_CellsGoFunctoinZZOF)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZOG");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZOG");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZOG = (aspose_pfn_CellsGoFunctoinZZOG)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZOH");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZOH");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZOH = (aspose_pfn_CellsGoFunctoinZZOH)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZOI");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZOI");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZOI = (aspose_pfn_CellsGoFunctoinZZOI)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZOJ");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZOJ");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZOJ = (aspose_pfn_CellsGoFunctoinZZOJ)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZOK");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZOK");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZOK = (aspose_pfn_CellsGoFunctoinZZOK)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZOL");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZOL");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZOL = (aspose_pfn_CellsGoFunctoinZZOL)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZOM");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZOM");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZOM = (aspose_pfn_CellsGoFunctoinZZOM)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZON");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZON");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZON = (aspose_pfn_CellsGoFunctoinZZON)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZOO");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZOO");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZOO = (aspose_pfn_CellsGoFunctoinZZOO)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZOP");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZOP");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZOP = (aspose_pfn_CellsGoFunctoinZZOP)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZOQ");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZOQ");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZOQ = (aspose_pfn_CellsGoFunctoinZZOQ)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZOR");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZOR");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZOR = (aspose_pfn_CellsGoFunctoinZZOR)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZOS");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZOS");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZOS = (aspose_pfn_CellsGoFunctoinZZOS)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZOT");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZOT");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZOT = (aspose_pfn_CellsGoFunctoinZZOT)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZOU");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZOU");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZOU = (aspose_pfn_CellsGoFunctoinZZOU)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZOV");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZOV");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZOV = (aspose_pfn_CellsGoFunctoinZZOV)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZOW");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZOW");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZOW = (aspose_pfn_CellsGoFunctoinZZOW)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZOX");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZOX");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZOX = (aspose_pfn_CellsGoFunctoinZZOX)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZOY");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZOY");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZOY = (aspose_pfn_CellsGoFunctoinZZOY)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZPA");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZPA");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZPA = (aspose_pfn_CellsGoFunctoinZZPA)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZPB");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZPB");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZPB = (aspose_pfn_CellsGoFunctoinZZPB)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZPC");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZPC");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZPC = (aspose_pfn_CellsGoFunctoinZZPC)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZPD");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZPD");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZPD = (aspose_pfn_CellsGoFunctoinZZPD)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZPE");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZPE");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZPE = (aspose_pfn_CellsGoFunctoinZZPE)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZPF");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZPF");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZPF = (aspose_pfn_CellsGoFunctoinZZPF)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZPG");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZPG");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZPG = (aspose_pfn_CellsGoFunctoinZZPG)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZPH");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZPH");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZPH = (aspose_pfn_CellsGoFunctoinZZPH)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZPI");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZPI");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZPI = (aspose_pfn_CellsGoFunctoinZZPI)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZPJ");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZPJ");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZPJ = (aspose_pfn_CellsGoFunctoinZZPJ)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZPK");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZPK");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZPK = (aspose_pfn_CellsGoFunctoinZZPK)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZPL");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZPL");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZPL = (aspose_pfn_CellsGoFunctoinZZPL)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZPM");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZPM");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZPM = (aspose_pfn_CellsGoFunctoinZZPM)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZPN");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZPN");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZPN = (aspose_pfn_CellsGoFunctoinZZPN)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZPO");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZPO");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZPO = (aspose_pfn_CellsGoFunctoinZZPO)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZPP");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZPP");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZPP = (aspose_pfn_CellsGoFunctoinZZPP)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZPQ");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZPQ");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZPQ = (aspose_pfn_CellsGoFunctoinZZPQ)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZPR");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZPR");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZPR = (aspose_pfn_CellsGoFunctoinZZPR)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZPS");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZPS");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZPS = (aspose_pfn_CellsGoFunctoinZZPS)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZPT");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZPT");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZPT = (aspose_pfn_CellsGoFunctoinZZPT)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZPU");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZPU");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZPU = (aspose_pfn_CellsGoFunctoinZZPU)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZPV");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZPV");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZPV = (aspose_pfn_CellsGoFunctoinZZPV)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZPW");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZPW");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZPW = (aspose_pfn_CellsGoFunctoinZZPW)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZQA");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZQA");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZQA = (aspose_pfn_CellsGoFunctoinZZQA)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZQC");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZQC");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZQC = (aspose_pfn_CellsGoFunctoinZZQC)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZQD");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZQD");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZQD = (aspose_pfn_CellsGoFunctoinZZQD)sym;
    sym = aspose_resolve_sym("CellsGoFunctoinZZQE");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: CellsGoFunctoinZZQE");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_CellsGoFunctoinZZQE = (aspose_pfn_CellsGoFunctoinZZQE)sym;
    sym = aspose_resolve_sym("Delete_CObject");
    if (!sym) {
        snprintf(msg, sizeof(msg), "missing exported symbol: Delete_CObject");
        aspose_set_error(msg);
        return 0;
    }
    aspose_ptr_Delete_CObject = (aspose_pfn_Delete_CObject)sym;
    return 1;
}

int aspose_load_libs(const char* dir_utf8) {
    if (aspose_platform_load(dir_utf8) != 0) return 1;
    if (!aspose_resolve_all()) return 1;
    return 0;
}

/* Forwarding stubs. */
void Startup(void) {
    if (!aspose_ptr_Startup) {
        aspose_set_error("native function not initialized: Startup");
        return;
    }
    aspose_ptr_Startup();
}

void Cleanup(void) {
    if (!aspose_ptr_Cleanup) {
        aspose_set_error("native function not initialized: Cleanup");
        return;
    }
    aspose_ptr_Cleanup();
}

void* Get_Date(int year, int month, int day, int hour, int minute, int second) {
    if (!aspose_ptr_Get_Date) {
        aspose_set_error("native function not initialized: Get_Date");
        return (void*)0;
    }
    return aspose_ptr_Get_Date(year, month, day, hour, minute, second);
}

void Delete_GetDate(void* date) {
    if (!aspose_ptr_Delete_GetDate) {
        aspose_set_error("native function not initialized: Delete_GetDate");
        return;
    }
    aspose_ptr_Delete_GetDate(date);
}

c_return_ptr_value* New_Object_Null(void) {
    if (!aspose_ptr_New_Object_Null) {
        aspose_set_error("native function not initialized: New_Object_Null");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_New_Object_Null();
}

c_return_ptr_value* ReferredAreaEnumerator_GetCurrent(void* instance_ptr) {
    if (!aspose_ptr_ReferredAreaEnumerator_GetCurrent) {
        aspose_set_error("native function not initialized: ReferredAreaEnumerator_GetCurrent");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_ReferredAreaEnumerator_GetCurrent(instance_ptr);
}

c_return_bool_value* ReferredAreaEnumerator_MoveNext(void* instance_ptr) {
    if (!aspose_ptr_ReferredAreaEnumerator_MoveNext) {
        aspose_set_error("native function not initialized: ReferredAreaEnumerator_MoveNext");
        return (c_return_bool_value*)0;
    }
    return aspose_ptr_ReferredAreaEnumerator_MoveNext(instance_ptr);
}

c_return_void_value* ReferredAreaEnumerator_Reset(void* instance_ptr) {
    if (!aspose_ptr_ReferredAreaEnumerator_Reset) {
        aspose_set_error("native function not initialized: ReferredAreaEnumerator_Reset");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_ReferredAreaEnumerator_Reset(instance_ptr);
}

void Delete_ReferredAreaEnumerator(void* instance_ptr) {
    if (!aspose_ptr_Delete_ReferredAreaEnumerator) {
        aspose_set_error("native function not initialized: Delete_ReferredAreaEnumerator");
        return;
    }
    aspose_ptr_Delete_ReferredAreaEnumerator(instance_ptr);
}

c_return_ptr_value* CellEnumerator_GetCurrent(void* instance_ptr) {
    if (!aspose_ptr_CellEnumerator_GetCurrent) {
        aspose_set_error("native function not initialized: CellEnumerator_GetCurrent");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellEnumerator_GetCurrent(instance_ptr);
}

c_return_bool_value* CellEnumerator_MoveNext(void* instance_ptr) {
    if (!aspose_ptr_CellEnumerator_MoveNext) {
        aspose_set_error("native function not initialized: CellEnumerator_MoveNext");
        return (c_return_bool_value*)0;
    }
    return aspose_ptr_CellEnumerator_MoveNext(instance_ptr);
}

c_return_void_value* CellEnumerator_Reset(void* instance_ptr) {
    if (!aspose_ptr_CellEnumerator_Reset) {
        aspose_set_error("native function not initialized: CellEnumerator_Reset");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellEnumerator_Reset(instance_ptr);
}

void Delete_CellEnumerator(void* instance_ptr) {
    if (!aspose_ptr_Delete_CellEnumerator) {
        aspose_set_error("native function not initialized: Delete_CellEnumerator");
        return;
    }
    aspose_ptr_Delete_CellEnumerator(instance_ptr);
}

c_return_ptr_value* ExternalLinkEnumerator_GetCurrent(void* instance_ptr) {
    if (!aspose_ptr_ExternalLinkEnumerator_GetCurrent) {
        aspose_set_error("native function not initialized: ExternalLinkEnumerator_GetCurrent");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_ExternalLinkEnumerator_GetCurrent(instance_ptr);
}

c_return_bool_value* ExternalLinkEnumerator_MoveNext(void* instance_ptr) {
    if (!aspose_ptr_ExternalLinkEnumerator_MoveNext) {
        aspose_set_error("native function not initialized: ExternalLinkEnumerator_MoveNext");
        return (c_return_bool_value*)0;
    }
    return aspose_ptr_ExternalLinkEnumerator_MoveNext(instance_ptr);
}

c_return_void_value* ExternalLinkEnumerator_Reset(void* instance_ptr) {
    if (!aspose_ptr_ExternalLinkEnumerator_Reset) {
        aspose_set_error("native function not initialized: ExternalLinkEnumerator_Reset");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_ExternalLinkEnumerator_Reset(instance_ptr);
}

void Delete_ExternalLinkEnumerator(void* instance_ptr) {
    if (!aspose_ptr_Delete_ExternalLinkEnumerator) {
        aspose_set_error("native function not initialized: Delete_ExternalLinkEnumerator");
        return;
    }
    aspose_ptr_Delete_ExternalLinkEnumerator(instance_ptr);
}

c_return_ptr_value* FilterValueEnumerator_GetCurrent(void* instance_ptr) {
    if (!aspose_ptr_FilterValueEnumerator_GetCurrent) {
        aspose_set_error("native function not initialized: FilterValueEnumerator_GetCurrent");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_FilterValueEnumerator_GetCurrent(instance_ptr);
}

c_return_bool_value* FilterValueEnumerator_MoveNext(void* instance_ptr) {
    if (!aspose_ptr_FilterValueEnumerator_MoveNext) {
        aspose_set_error("native function not initialized: FilterValueEnumerator_MoveNext");
        return (c_return_bool_value*)0;
    }
    return aspose_ptr_FilterValueEnumerator_MoveNext(instance_ptr);
}

c_return_void_value* FilterValueEnumerator_Reset(void* instance_ptr) {
    if (!aspose_ptr_FilterValueEnumerator_Reset) {
        aspose_set_error("native function not initialized: FilterValueEnumerator_Reset");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_FilterValueEnumerator_Reset(instance_ptr);
}

void Delete_FilterValueEnumerator(void* instance_ptr) {
    if (!aspose_ptr_Delete_FilterValueEnumerator) {
        aspose_set_error("native function not initialized: Delete_FilterValueEnumerator");
        return;
    }
    aspose_ptr_Delete_FilterValueEnumerator(instance_ptr);
}

c_return_ptr_value* RowEnumerator_GetCurrent(void* instance_ptr) {
    if (!aspose_ptr_RowEnumerator_GetCurrent) {
        aspose_set_error("native function not initialized: RowEnumerator_GetCurrent");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_RowEnumerator_GetCurrent(instance_ptr);
}

c_return_bool_value* RowEnumerator_MoveNext(void* instance_ptr) {
    if (!aspose_ptr_RowEnumerator_MoveNext) {
        aspose_set_error("native function not initialized: RowEnumerator_MoveNext");
        return (c_return_bool_value*)0;
    }
    return aspose_ptr_RowEnumerator_MoveNext(instance_ptr);
}

c_return_void_value* RowEnumerator_Reset(void* instance_ptr) {
    if (!aspose_ptr_RowEnumerator_Reset) {
        aspose_set_error("native function not initialized: RowEnumerator_Reset");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_RowEnumerator_Reset(instance_ptr);
}

void Delete_RowEnumerator(void* instance_ptr) {
    if (!aspose_ptr_Delete_RowEnumerator) {
        aspose_set_error("native function not initialized: Delete_RowEnumerator");
        return;
    }
    aspose_ptr_Delete_RowEnumerator(instance_ptr);
}

c_return_ptr_value* TextParagraphEnumerator_GetCurrent(void* instance_ptr) {
    if (!aspose_ptr_TextParagraphEnumerator_GetCurrent) {
        aspose_set_error("native function not initialized: TextParagraphEnumerator_GetCurrent");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_TextParagraphEnumerator_GetCurrent(instance_ptr);
}

c_return_bool_value* TextParagraphEnumerator_MoveNext(void* instance_ptr) {
    if (!aspose_ptr_TextParagraphEnumerator_MoveNext) {
        aspose_set_error("native function not initialized: TextParagraphEnumerator_MoveNext");
        return (c_return_bool_value*)0;
    }
    return aspose_ptr_TextParagraphEnumerator_MoveNext(instance_ptr);
}

c_return_void_value* TextParagraphEnumerator_Reset(void* instance_ptr) {
    if (!aspose_ptr_TextParagraphEnumerator_Reset) {
        aspose_set_error("native function not initialized: TextParagraphEnumerator_Reset");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_TextParagraphEnumerator_Reset(instance_ptr);
}

void Delete_TextParagraphEnumerator(void* instance_ptr) {
    if (!aspose_ptr_Delete_TextParagraphEnumerator) {
        aspose_set_error("native function not initialized: Delete_TextParagraphEnumerator");
        return;
    }
    aspose_ptr_Delete_TextParagraphEnumerator(instance_ptr);
}

c_return_ptr_value* ChartPointEnumerator_GetCurrent(void* instance_ptr) {
    if (!aspose_ptr_ChartPointEnumerator_GetCurrent) {
        aspose_set_error("native function not initialized: ChartPointEnumerator_GetCurrent");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_ChartPointEnumerator_GetCurrent(instance_ptr);
}

c_return_bool_value* ChartPointEnumerator_MoveNext(void* instance_ptr) {
    if (!aspose_ptr_ChartPointEnumerator_MoveNext) {
        aspose_set_error("native function not initialized: ChartPointEnumerator_MoveNext");
        return (c_return_bool_value*)0;
    }
    return aspose_ptr_ChartPointEnumerator_MoveNext(instance_ptr);
}

c_return_void_value* ChartPointEnumerator_Reset(void* instance_ptr) {
    if (!aspose_ptr_ChartPointEnumerator_Reset) {
        aspose_set_error("native function not initialized: ChartPointEnumerator_Reset");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_ChartPointEnumerator_Reset(instance_ptr);
}

void Delete_ChartPointEnumerator(void* instance_ptr) {
    if (!aspose_ptr_Delete_ChartPointEnumerator) {
        aspose_set_error("native function not initialized: Delete_ChartPointEnumerator");
        return;
    }
    aspose_ptr_Delete_ChartPointEnumerator(instance_ptr);
}

c_return_ptr_value* DigitalSignatureEnumerator_GetCurrent(void* instance_ptr) {
    if (!aspose_ptr_DigitalSignatureEnumerator_GetCurrent) {
        aspose_set_error("native function not initialized: DigitalSignatureEnumerator_GetCurrent");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_DigitalSignatureEnumerator_GetCurrent(instance_ptr);
}

c_return_bool_value* DigitalSignatureEnumerator_MoveNext(void* instance_ptr) {
    if (!aspose_ptr_DigitalSignatureEnumerator_MoveNext) {
        aspose_set_error("native function not initialized: DigitalSignatureEnumerator_MoveNext");
        return (c_return_bool_value*)0;
    }
    return aspose_ptr_DigitalSignatureEnumerator_MoveNext(instance_ptr);
}

c_return_void_value* DigitalSignatureEnumerator_Reset(void* instance_ptr) {
    if (!aspose_ptr_DigitalSignatureEnumerator_Reset) {
        aspose_set_error("native function not initialized: DigitalSignatureEnumerator_Reset");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_DigitalSignatureEnumerator_Reset(instance_ptr);
}

void Delete_DigitalSignatureEnumerator(void* instance_ptr) {
    if (!aspose_ptr_Delete_DigitalSignatureEnumerator) {
        aspose_set_error("native function not initialized: Delete_DigitalSignatureEnumerator");
        return;
    }
    aspose_ptr_Delete_DigitalSignatureEnumerator(instance_ptr);
}

c_return_void_value* Cell_PutValue_Null(void* instance_ptr) {
    if (!aspose_ptr_Cell_PutValue_Null) {
        aspose_set_error("native function not initialized: Cell_PutValue_Null");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_Cell_PutValue_Null(instance_ptr);
}

c_return_bool_value* CellsGoFunctoinZZZA(const char * name, void* param1) {
    if (!aspose_ptr_CellsGoFunctoinZZZA) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZZA");
        return (c_return_bool_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZZA(name, param1);
}

c_return_void_value* CellsGoFunctoinZZZB(const char * name, void* param1, bool param2) {
    if (!aspose_ptr_CellsGoFunctoinZZZB) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZZB");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZZB(name, param1, param2);
}

c_return_int_value* CellsGoFunctoinZZZC(const char * name, void* param1) {
    if (!aspose_ptr_CellsGoFunctoinZZZC) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZZC");
        return (c_return_int_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZZC(name, param1);
}

c_return_void_value* CellsGoFunctoinZZZD(const char * name, void* param1, int32_t param2) {
    if (!aspose_ptr_CellsGoFunctoinZZZD) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZZD");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZZD(name, param1, param2);
}

c_return_void_value* CellsGoFunctoinZZZE(const char * name, void* param1) {
    if (!aspose_ptr_CellsGoFunctoinZZZE) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZZE");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZZE(name, param1);
}

c_return_bool_value* CellsGoFunctoinZZZF(const char * name, void* param1, char* param2) {
    if (!aspose_ptr_CellsGoFunctoinZZZF) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZZF");
        return (c_return_bool_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZZF(name, param1, param2);
}

c_return_void_value* CellsGoFunctoinZZZG(const char * name, void* param1, int32_t param2, int32_t param3, int32_t param4) {
    if (!aspose_ptr_CellsGoFunctoinZZZG) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZZG");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZZG(name, param1, param2, param3, param4);
}

c_return_void_value* CellsGoFunctoinZZZH(const char * name, void* param1, void* param2) {
    if (!aspose_ptr_CellsGoFunctoinZZZH) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZZH");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZZH(name, param1, param2);
}

c_return_ptr_value* CellsGoFunctoinZZZI(const char * name, void* param1) {
    if (!aspose_ptr_CellsGoFunctoinZZZI) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZZI");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZZI(name, param1);
}

c_return_int_value* CellsGoFunctoinZZZJ(const char * name, void* param1) {
    if (!aspose_ptr_CellsGoFunctoinZZZJ) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZZJ");
        return (c_return_int_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZZJ(name, param1);
}

c_return_void_value* CellsGoFunctoinZZZK(const char * name, void* param1, int param2) {
    if (!aspose_ptr_CellsGoFunctoinZZZK) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZZK");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZZK(name, param1, param2);
}

c_return_string_value* CellsGoFunctoinZZZL(const char * name, void* param1) {
    if (!aspose_ptr_CellsGoFunctoinZZZL) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZZL");
        return (c_return_string_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZZL(name, param1);
}

c_return_void_value* CellsGoFunctoinZZZM(const char * name, void* param1, char* param2) {
    if (!aspose_ptr_CellsGoFunctoinZZZM) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZZM");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZZM(name, param1, param2);
}

c_return_ptr_value* CellsGoFunctoinZZZN(const char * name, void* param1, bool param2) {
    if (!aspose_ptr_CellsGoFunctoinZZZN) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZZN");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZZN(name, param1, param2);
}

c_return_void_value* CellsGoFunctoinZZZO(const char * name, void* param1, int32_t param2, char* param3) {
    if (!aspose_ptr_CellsGoFunctoinZZZO) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZZO");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZZO(name, param1, param2, param3);
}

c_return_void_value* CellsGoFunctoinZZZP(const char * name, void* param1, int32_t param2, int param3, int32_t param4, int32_t param5, int32_t param6, int32_t param7, int32_t param8, int32_t param9) {
    if (!aspose_ptr_CellsGoFunctoinZZZP) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZZP");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZZP(name, param1, param2, param3, param4, param5, param6, param7, param8, param9);
}

c_return_void_value* CellsGoFunctoinZZZQ(const char * name, void* param1, int32_t param2, bool param3, bool param4, int32_t param5) {
    if (!aspose_ptr_CellsGoFunctoinZZZQ) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZZQ");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZZQ(name, param1, param2, param3, param4, param5);
}

c_return_void_value* CellsGoFunctoinZZZR(const char * name, void* param1, int32_t param2, int param3) {
    if (!aspose_ptr_CellsGoFunctoinZZZR) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZZR");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZZR(name, param1, param2, param3);
}

c_return_void_value* CellsGoFunctoinZZZS(const char * name, void* param1, int32_t param2, void* param3) {
    if (!aspose_ptr_CellsGoFunctoinZZZS) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZZS");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZZS(name, param1, param2, param3);
}

c_return_void_value* CellsGoFunctoinZZZT(const char * name, void* param1, int32_t param2, int param3, void* param4, void* param5) {
    if (!aspose_ptr_CellsGoFunctoinZZZT) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZZT");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZZT(name, param1, param2, param3, param4, param5);
}

c_return_void_value* CellsGoFunctoinZZZU(const char * name, void* param1, int32_t param2, int param3, int32_t param4) {
    if (!aspose_ptr_CellsGoFunctoinZZZU) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZZU");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZZU(name, param1, param2, param3, param4);
}

c_return_void_value* CellsGoFunctoinZZZV(const char * name, void* param1, int32_t param2, int param3, void* param4) {
    if (!aspose_ptr_CellsGoFunctoinZZZV) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZZV");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZZV(name, param1, param2, param3, param4);
}

c_return_void_value* CellsGoFunctoinZZZW(const char * name, void* param1, int32_t param2, int param3, void* param4, bool param5, int param6, void* param7) {
    if (!aspose_ptr_CellsGoFunctoinZZZW) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZZW");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZZW(name, param1, param2, param3, param4, param5, param6, param7);
}

c_return_ptr_value* CellsGoFunctoinZZZX(const char * name, void* param1) {
    if (!aspose_ptr_CellsGoFunctoinZZZX) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZZX");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZZX(name, param1);
}

c_return_ptr_value* CellsGoFunctoinZZZY(const char * name, void* param1, bool param2) {
    if (!aspose_ptr_CellsGoFunctoinZZZY) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZZY");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZZY(name, param1, param2);
}

c_return_ptr_value* CellsGoFunctoinZZAA(const char * name) {
    if (!aspose_ptr_CellsGoFunctoinZZAA) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZAA");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZAA(name);
}

c_return_double_value* CellsGoFunctoinZZAB(const char * name, void* param1) {
    if (!aspose_ptr_CellsGoFunctoinZZAB) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZAB");
        return (c_return_double_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZAB(name, param1);
}

c_return_void_value* CellsGoFunctoinZZAC(const char * name, void* param1, double param2) {
    if (!aspose_ptr_CellsGoFunctoinZZAC) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZAC");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZAC(name, param1, param2);
}

c_return_ptr_value* CellsGoFunctoinZZAD(const char * name, void* param1) {
    if (!aspose_ptr_CellsGoFunctoinZZAD) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZAD");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZAD(name, param1);
}

c_return_void_value* CellsGoFunctoinZZAE(const char * name, void* param1, void* param2) {
    if (!aspose_ptr_CellsGoFunctoinZZAE) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZAE");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZAE(name, param1, param2);
}

c_return_ptr_value* CellsGoFunctoinZZAF(const char * name, void* param1, int param2) {
    if (!aspose_ptr_CellsGoFunctoinZZAF) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZAF");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZAF(name, param1, param2);
}

c_return_ptr_value* CellsGoFunctoinZZAG(const char * name, void* param1, int32_t param2) {
    if (!aspose_ptr_CellsGoFunctoinZZAG) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZAG");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZAG(name, param1, param2);
}

c_return_ptr_value* CellsGoFunctoinZZAH(const char * name, void* param1, int32_t param2, int32_t param3, int32_t param4) {
    if (!aspose_ptr_CellsGoFunctoinZZAH) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZAH");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZAH(name, param1, param2, param3, param4);
}

c_return_string_value* CellsGoFunctoinZZAI(const char * name, void* param1, int32_t param2) {
    if (!aspose_ptr_CellsGoFunctoinZZAI) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZAI");
        return (c_return_string_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZAI(name, param1, param2);
}

c_return_void_value* CellsGoFunctoinZZAJ(const char * name, void* param1, void* param2, int32_t param3) {
    if (!aspose_ptr_CellsGoFunctoinZZAJ) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZAJ");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZAJ(name, param1, param2, param3);
}

c_return_bool_value* CellsGoFunctoinZZAK(const char * name, void* param1, void* param2) {
    if (!aspose_ptr_CellsGoFunctoinZZAK) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZAK");
        return (c_return_bool_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZAK(name, param1, param2);
}

c_return_void_value* CellsGoFunctoinZZAL(const char * name, void* param1, char* param2, bool param3, bool param4) {
    if (!aspose_ptr_CellsGoFunctoinZZAL) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZAL");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZAL(name, param1, param2, param3, param4);
}

c_return_void_value* CellsGoFunctoinZZAM(const char * name, void* param1, char* param2, bool param3) {
    if (!aspose_ptr_CellsGoFunctoinZZAM) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZAM");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZAM(name, param1, param2, param3);
}

c_return_string_value* CellsGoFunctoinZZAN(const char * name, void* param1, int param2) {
    if (!aspose_ptr_CellsGoFunctoinZZAN) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZAN");
        return (c_return_string_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZAN(name, param1, param2);
}

c_return_float_value* CellsGoFunctoinZZAO(const char * name, void* param1) {
    if (!aspose_ptr_CellsGoFunctoinZZAO) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZAO");
        return (c_return_float_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZAO(name, param1);
}

c_return_void_value* CellsGoFunctoinZZAP(const char * name, void* param1, void* param2, bool param3) {
    if (!aspose_ptr_CellsGoFunctoinZZAP) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZAP");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZAP(name, param1, param2, param3);
}

c_return_void_value* CellsGoFunctoinZZAQ(const char * name, void* param1, void* param2, void* param3) {
    if (!aspose_ptr_CellsGoFunctoinZZAQ) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZAQ");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZAQ(name, param1, param2, param3);
}

c_return_void_value* CellsGoFunctoinZZAR(const char * name, void* param1, char* param2, void* param3) {
    if (!aspose_ptr_CellsGoFunctoinZZAR) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZAR");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZAR(name, param1, param2, param3);
}

c_return_string_value* CellsGoFunctoinZZAS(const char * name, void* param1, bool param2, bool param3) {
    if (!aspose_ptr_CellsGoFunctoinZZAS) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZAS");
        return (c_return_string_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZAS(name, param1, param2, param3);
}

c_return_void_value* CellsGoFunctoinZZAT(const char * name, void* param1, char* param2, void* param3, void* param4) {
    if (!aspose_ptr_CellsGoFunctoinZZAT) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZAT");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZAT(name, param1, param2, param3, param4);
}

c_return_void_value* CellsGoFunctoinZZAU(const char * name, void* param1, char* param2, int32_t param3, int32_t param4) {
    if (!aspose_ptr_CellsGoFunctoinZZAU) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZAU");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZAU(name, param1, param2, param3, param4);
}

c_return_void_value* CellsGoFunctoinZZAV(const char * name, void* param1, char* param2, int32_t param3, int32_t param4, void* param5) {
    if (!aspose_ptr_CellsGoFunctoinZZAV) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZAV");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZAV(name, param1, param2, param3, param4, param5);
}

c_return_void_value* CellsGoFunctoinZZAW(const char * name, void* param1, char* param2, int32_t param3, int32_t param4, void* param5, void* param6, int32_t param7, int32_t param8) {
    if (!aspose_ptr_CellsGoFunctoinZZAW) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZAW");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZAW(name, param1, param2, param3, param4, param5, param6, param7, param8);
}

c_return_ptr_value* CellsGoFunctoinZZAX(const char * name, void* param1) {
    if (!aspose_ptr_CellsGoFunctoinZZAX) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZAX");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZAX(name, param1);
}

c_return_ptr_value* CellsGoFunctoinZZAY(const char * name, void* param1, bool param2) {
    if (!aspose_ptr_CellsGoFunctoinZZAY) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZAY");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZAY(name, param1, param2);
}

c_return_ptr_value* CellsGoFunctoinZZBA(const char * name, void* param1, char* param2, void* param3, bool param4) {
    if (!aspose_ptr_CellsGoFunctoinZZBA) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZBA");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZBA(name, param1, param2, param3, param4);
}

c_return_ptr_value* CellsGoFunctoinZZBB(const char * name, void* param1, char* param2, void* param3, void* param4, int32_t param5, int32_t param6, bool param7, bool param8) {
    if (!aspose_ptr_CellsGoFunctoinZZBB) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZBB");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZBB(name, param1, param2, param3, param4, param5, param6, param7, param8);
}

c_return_ptr_value* CellsGoFunctoinZZBC(const char * name, void* param1, char* param2, void* param3, void* param4, int32_t param5, int32_t param6, bool param7, bool param8, void* param9) {
    if (!aspose_ptr_CellsGoFunctoinZZBC) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZBC");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZBC(name, param1, param2, param3, param4, param5, param6, param7, param8, param9);
}

c_return_void_value* CellsGoFunctoinZZBD(const char * name, void* param1, int32_t param2, int32_t param3, char* param4, char* param5, void* param6, int32_t param7, int32_t param8) {
    if (!aspose_ptr_CellsGoFunctoinZZBD) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZBD");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZBD(name, param1, param2, param3, param4, param5, param6, param7, param8);
}

c_return_void_value* CellsGoFunctoinZZBE(const char * name, void* param1, int32_t param2, int32_t param3, char* param4, bool param5, void* param6, int32_t param7, int32_t param8) {
    if (!aspose_ptr_CellsGoFunctoinZZBE) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZBE");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZBE(name, param1, param2, param3, param4, param5, param6, param7, param8);
}

c_return_void_value* CellsGoFunctoinZZBF(const char * name, void* param1, int32_t param2, int32_t param3, int32_t param4, int32_t param5, int32_t param6, int32_t param7, void* param8, int32_t param9, int32_t param10) {
    if (!aspose_ptr_CellsGoFunctoinZZBF) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZBF");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZBF(name, param1, param2, param3, param4, param5, param6, param7, param8, param9, param10);
}

c_return_void_value* CellsGoFunctoinZZBG(const char * name, void* param1, int32_t param2, int32_t param3, int32_t param4, int32_t param5, bool param6, void* param7, int32_t param8, int32_t param9) {
    if (!aspose_ptr_CellsGoFunctoinZZBG) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZBG");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZBG(name, param1, param2, param3, param4, param5, param6, param7, param8, param9);
}

c_return_ptr_value* CellsGoFunctoinZZBH(const char * name, void* param1, int32_t param2, int32_t param3) {
    if (!aspose_ptr_CellsGoFunctoinZZBH) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZBH");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZBH(name, param1, param2, param3);
}

c_return_void_value* CellsGoFunctoinZZBI(const char * name, void* param1, char* param2, char* param3, void* param4) {
    if (!aspose_ptr_CellsGoFunctoinZZBI) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZBI");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZBI(name, param1, param2, param3, param4);
}

c_return_string_value* CellsGoFunctoinZZBJ(const char * name, void* param1, bool param2) {
    if (!aspose_ptr_CellsGoFunctoinZZBJ) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZBJ");
        return (c_return_string_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZBJ(name, param1, param2);
}

c_return_ptr_value* CellsGoFunctoinZZBK(const char * name, void* param1) {
    if (!aspose_ptr_CellsGoFunctoinZZBK) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZBK");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZBK(name, param1);
}

c_return_void_value* CellsGoFunctoinZZBL(const char * name, void* param1, void* param2, int32_t param3) {
    if (!aspose_ptr_CellsGoFunctoinZZBL) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZBL");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZBL(name, param1, param2, param3);
}

c_return_ptr_value* CellsGoFunctoinZZBM(const char * name, int32_t param1, int32_t param2, int32_t param3, int32_t param4) {
    if (!aspose_ptr_CellsGoFunctoinZZBM) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZBM");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZBM(name, param1, param2, param3, param4);
}

c_return_ptr_value* CellsGoFunctoinZZBN(const char * name, char* param1, char* param2) {
    if (!aspose_ptr_CellsGoFunctoinZZBN) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZBN");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZBN(name, param1, param2);
}

c_return_int_value* CellsGoFunctoinZZBO(const char * name, void* param1) {
    if (!aspose_ptr_CellsGoFunctoinZZBO) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZBO");
        return (c_return_int_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZBO(name, param1);
}

c_return_void_value* CellsGoFunctoinZZBP(const char * name, void* param1, int32_t param2) {
    if (!aspose_ptr_CellsGoFunctoinZZBP) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZBP");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZBP(name, param1, param2);
}

c_return_long_value* CellsGoFunctoinZZBQ(const char * name, void* param1) {
    if (!aspose_ptr_CellsGoFunctoinZZBQ) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZBQ");
        return (c_return_long_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZBQ(name, param1);
}

c_return_bool_value* CellsGoFunctoinZZBR(const char * name, void* param1, int32_t param2) {
    if (!aspose_ptr_CellsGoFunctoinZZBR) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZBR");
        return (c_return_bool_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZBR(name, param1, param2);
}

c_return_ptr_value* CellsGoFunctoinZZBS(const char * name, void* param1, char* param2, char* param3) {
    if (!aspose_ptr_CellsGoFunctoinZZBS) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZBS");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZBS(name, param1, param2, param3);
}

c_return_ptr_value* CellsGoFunctoinZZBT(const char * name, void* param1, int32_t param2, int32_t param3, int32_t param4, int32_t param5) {
    if (!aspose_ptr_CellsGoFunctoinZZBT) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZBT");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZBT(name, param1, param2, param3, param4, param5);
}

c_return_ptr_value* CellsGoFunctoinZZBU(const char * name, void* param1, char* param2) {
    if (!aspose_ptr_CellsGoFunctoinZZBU) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZBU");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZBU(name, param1, param2);
}

c_return_ptr_value* CellsGoFunctoinZZBV(const char * name, void* param1, int32_t param2, int32_t param3, bool param4) {
    if (!aspose_ptr_CellsGoFunctoinZZBV) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZBV");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZBV(name, param1, param2, param3, param4);
}

c_return_void_value* CellsGoFunctoinZZBW(const char * name, void* param1, void* param2, int32_t param3, int32_t param4, int32_t param5, bool param6) {
    if (!aspose_ptr_CellsGoFunctoinZZBW) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZBW");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZBW(name, param1, param2, param3, param4, param5, param6);
}

c_return_int_value* CellsGoFunctoinZZBX(const char * name, void* param1, int32_t param2, int32_t param3, int32_t param4, void* param5) {
    if (!aspose_ptr_CellsGoFunctoinZZBX) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZBX");
        return (c_return_int_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZBX(name, param1, param2, param3, param4, param5);
}

c_return_void_value* CellsGoFunctoinZZBY(const char * name, void* param1, char* param2, char* param3, bool param4, int32_t param5, int32_t param6) {
    if (!aspose_ptr_CellsGoFunctoinZZBY) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZBY");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZBY(name, param1, param2, param3, param4, param5, param6);
}

c_return_void_value* CellsGoFunctoinZZCA(const char * name, void* param1, void* param2, int32_t param3, char* param4, bool param5, int32_t param6, int32_t param7) {
    if (!aspose_ptr_CellsGoFunctoinZZCA) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZCA");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZCA(name, param1, param2, param3, param4, param5, param6, param7);
}

c_return_void_value* CellsGoFunctoinZZCB(const char * name, void* param1, char* param2, void* param3, int32_t param4, int32_t param5) {
    if (!aspose_ptr_CellsGoFunctoinZZCB) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZCB");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZCB(name, param1, param2, param3, param4, param5);
}

c_return_void_value* CellsGoFunctoinZZCC(const char * name, void* param1, void* param2, int32_t param3, void* param4, int32_t param5, int32_t param6) {
    if (!aspose_ptr_CellsGoFunctoinZZCC) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZCC");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZCC(name, param1, param2, param3, param4, param5, param6);
}

c_return_void_value* CellsGoFunctoinZZCD(const char * name, void* param1, int32_t param2, int32_t param3, int32_t param4, int32_t param5) {
    if (!aspose_ptr_CellsGoFunctoinZZCD) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZCD");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZCD(name, param1, param2, param3, param4, param5);
}

c_return_void_value* CellsGoFunctoinZZCE(const char * name, void* param1, int32_t param2, int32_t param3, int32_t param4, int32_t param5, bool param6) {
    if (!aspose_ptr_CellsGoFunctoinZZCE) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZCE");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZCE(name, param1, param2, param3, param4, param5, param6);
}

c_return_void_value* CellsGoFunctoinZZCF(const char * name, void* param1, int32_t param2, int32_t param3, int32_t param4, int32_t param5, bool param6, bool param7) {
    if (!aspose_ptr_CellsGoFunctoinZZCF) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZCF");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZCF(name, param1, param2, param3, param4, param5, param6, param7);
}

c_return_void_value* CellsGoFunctoinZZCG(const char * name, void* param1, int32_t param2, double param3) {
    if (!aspose_ptr_CellsGoFunctoinZZCG) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZCG");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZCG(name, param1, param2, param3);
}

c_return_void_value* CellsGoFunctoinZZCH(const char * name, void* param1, int32_t param2, int32_t param3) {
    if (!aspose_ptr_CellsGoFunctoinZZCH) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZCH");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZCH(name, param1, param2, param3);
}

c_return_void_value* CellsGoFunctoinZZCI(const char * name, void* param1, int32_t param2, int32_t param3, double param4) {
    if (!aspose_ptr_CellsGoFunctoinZZCI) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZCI");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZCI(name, param1, param2, param3, param4);
}

c_return_double_value* CellsGoFunctoinZZCJ(const char * name, void* param1, int32_t param2, bool param3, int param4) {
    if (!aspose_ptr_CellsGoFunctoinZZCJ) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZCJ");
        return (c_return_double_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZCJ(name, param1, param2, param3, param4);
}

c_return_double_value* CellsGoFunctoinZZCK(const char * name, void* param1, int32_t param2) {
    if (!aspose_ptr_CellsGoFunctoinZZCK) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZCK");
        return (c_return_double_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZCK(name, param1, param2);
}

c_return_int_value* CellsGoFunctoinZZCL(const char * name, void* param1, int32_t param2) {
    if (!aspose_ptr_CellsGoFunctoinZZCL) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZCL");
        return (c_return_int_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZCL(name, param1, param2);
}

c_return_void_value* CellsGoFunctoinZZCM(const char * name, void* param1, int32_t param2, void* param3, void* param4) {
    if (!aspose_ptr_CellsGoFunctoinZZCM) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZCM");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZCM(name, param1, param2, param3, param4);
}

c_return_void_value* CellsGoFunctoinZZCN(const char * name, void* param1, void* param2, int32_t param3, int32_t param4, int32_t param5, void* param6) {
    if (!aspose_ptr_CellsGoFunctoinZZCN) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZCN");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZCN(name, param1, param2, param3, param4, param5, param6);
}

c_return_void_value* CellsGoFunctoinZZCO(const char * name, void* param1, void* param2, int32_t param3, int32_t param4) {
    if (!aspose_ptr_CellsGoFunctoinZZCO) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZCO");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZCO(name, param1, param2, param3, param4);
}

c_return_void_value* CellsGoFunctoinZZCP(const char * name, void* param1, void* param2, int32_t param3, int32_t param4, int32_t param5) {
    if (!aspose_ptr_CellsGoFunctoinZZCP) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZCP");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZCP(name, param1, param2, param3, param4, param5);
}

c_return_void_value* CellsGoFunctoinZZCQ(const char * name, void* param1, void* param2, int32_t param3, int32_t param4, int32_t param5, int32_t param6) {
    if (!aspose_ptr_CellsGoFunctoinZZCQ) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZCQ");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZCQ(name, param1, param2, param3, param4, param5, param6);
}

c_return_void_value* CellsGoFunctoinZZCR(const char * name, void* param1, void* param2, int32_t param3, int32_t param4, int32_t param5, void* param6, void* param7) {
    if (!aspose_ptr_CellsGoFunctoinZZCR) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZCR");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZCR(name, param1, param2, param3, param4, param5, param6, param7);
}

c_return_void_value* CellsGoFunctoinZZCS(const char * name, void* param1, bool param2, int32_t param3) {
    if (!aspose_ptr_CellsGoFunctoinZZCS) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZCS");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZCS(name, param1, param2, param3);
}

c_return_void_value* CellsGoFunctoinZZCT(const char * name, void* param1, int32_t param2, int32_t param3, bool param4) {
    if (!aspose_ptr_CellsGoFunctoinZZCT) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZCT");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZCT(name, param1, param2, param3, param4);
}

c_return_void_value* CellsGoFunctoinZZCU(const char * name, void* param1, int32_t param2, bool param3) {
    if (!aspose_ptr_CellsGoFunctoinZZCU) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZCU");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZCU(name, param1, param2, param3);
}

c_return_void_value* CellsGoFunctoinZZCV(const char * name, void* param1, int32_t param2, int32_t param3, void* param4) {
    if (!aspose_ptr_CellsGoFunctoinZZCV) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZCV");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZCV(name, param1, param2, param3, param4);
}

c_return_bool_value* CellsGoFunctoinZZCW(const char * name, void* param1, int32_t param2, int32_t param3, int32_t param4, int32_t param5) {
    if (!aspose_ptr_CellsGoFunctoinZZCW) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZCW");
        return (c_return_bool_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZCW(name, param1, param2, param3, param4, param5);
}

c_return_bool_value* CellsGoFunctoinZZCX(const char * name, void* param1, int32_t param2, int32_t param3) {
    if (!aspose_ptr_CellsGoFunctoinZZCX) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZCX");
        return (c_return_bool_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZCX(name, param1, param2, param3);
}

c_return_bool_value* CellsGoFunctoinZZCY(const char * name, void* param1, int32_t param2, int32_t param3, bool param4) {
    if (!aspose_ptr_CellsGoFunctoinZZCY) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZCY");
        return (c_return_bool_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZCY(name, param1, param2, param3, param4);
}

c_return_bool_value* CellsGoFunctoinZZDA(const char * name, void* param1, int32_t param2, int32_t param3, void* param4) {
    if (!aspose_ptr_CellsGoFunctoinZZDA) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZDA");
        return (c_return_bool_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZDA(name, param1, param2, param3, param4);
}

c_return_void_value* CellsGoFunctoinZZDB(const char * name, void* param1, char* param2, int32_t param3, int32_t param4, char* param5) {
    if (!aspose_ptr_CellsGoFunctoinZZDB) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZDB");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZDB(name, param1, param2, param3, param4, param5);
}

c_return_ptr_value* CellsGoFunctoinZZDC(const char * name, void* param1, void* param2, void* param3) {
    if (!aspose_ptr_CellsGoFunctoinZZDC) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZDC");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZDC(name, param1, param2, param3);
}

c_return_ptr_value* CellsGoFunctoinZZDD(const char * name, void* param1, void* param2, void* param3, void* param4) {
    if (!aspose_ptr_CellsGoFunctoinZZDD) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZDD");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZDD(name, param1, param2, param3, param4);
}

c_return_void_value* CellsGoFunctoinZZDE(const char * name, void* param1, void* param2, int32_t param3, int32_t param4, int param5) {
    if (!aspose_ptr_CellsGoFunctoinZZDE) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZDE");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZDE(name, param1, param2, param3, param4, param5);
}

c_return_void_value* CellsGoFunctoinZZDF(const char * name, void* param1, void* param2, int32_t param3, int param4, bool param5) {
    if (!aspose_ptr_CellsGoFunctoinZZDF) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZDF");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZDF(name, param1, param2, param3, param4, param5);
}

c_return_void_value* CellsGoFunctoinZZDG(const char * name, void* param1, void* param2, int param3) {
    if (!aspose_ptr_CellsGoFunctoinZZDG) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZDG");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZDG(name, param1, param2, param3);
}

c_return_void_value* CellsGoFunctoinZZDH(const char * name, void* param1, void* param2, int32_t param3, int param4) {
    if (!aspose_ptr_CellsGoFunctoinZZDH) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZDH");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZDH(name, param1, param2, param3, param4);
}

c_return_void_value* CellsGoFunctoinZZDI(const char * name, void* param1, int32_t param2, int32_t param3, int32_t param4, int32_t param5, int param6) {
    if (!aspose_ptr_CellsGoFunctoinZZDI) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZDI");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZDI(name, param1, param2, param3, param4, param5, param6);
}

c_return_ptr_value* CellsGoFunctoinZZDJ(const char * name, void* param1, int32_t param2, int32_t param3, int32_t param4, int32_t param5) {
    if (!aspose_ptr_CellsGoFunctoinZZDJ) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZDJ");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZDJ(name, param1, param2, param3, param4, param5);
}

c_return_ptr_value* CellsGoFunctoinZZDK(const char * name, void* param1, void* param2) {
    if (!aspose_ptr_CellsGoFunctoinZZDK) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZDK");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZDK(name, param1, param2);
}

c_return_void_value* CellsGoFunctoinZZDL(const char * name, void* param1, void* param2, int32_t param3, int param4, void* param5, int32_t param6) {
    if (!aspose_ptr_CellsGoFunctoinZZDL) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZDL");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZDL(name, param1, param2, param3, param4, param5, param6);
}

c_return_void_value* CellsGoFunctoinZZDM(const char * name, void* param1, void* param2, int32_t param3, int param4, void* param5, int32_t param6, bool param7, bool param8, bool param9) {
    if (!aspose_ptr_CellsGoFunctoinZZDM) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZDM");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZDM(name, param1, param2, param3, param4, param5, param6, param7, param8, param9);
}

c_return_void_value* CellsGoFunctoinZZDN(const char * name, void* param1, int32_t param2, int32_t param3, int32_t param4, int32_t param5, bool param6, void* param7, int32_t param8) {
    if (!aspose_ptr_CellsGoFunctoinZZDN) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZDN");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZDN(name, param1, param2, param3, param4, param5, param6, param7, param8);
}

c_return_ptr_value* CellsGoFunctoinZZDO(const char * name, void* param1, bool param2, int32_t param3, int32_t param4) {
    if (!aspose_ptr_CellsGoFunctoinZZDO) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZDO");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZDO(name, param1, param2, param3, param4);
}

c_return_ptr_value* CellsGoFunctoinZZDP(const char * name, void* param1, int32_t param2, int32_t param3, bool param4) {
    if (!aspose_ptr_CellsGoFunctoinZZDP) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZDP");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZDP(name, param1, param2, param3, param4);
}

c_return_ptr_value* CellsGoFunctoinZZDQ(const char * name, void* param1, int32_t param2, int32_t param3, int param4) {
    if (!aspose_ptr_CellsGoFunctoinZZDQ) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZDQ");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZDQ(name, param1, param2, param3, param4);
}

c_return_int_value* CellsGoFunctoinZZDR(const char * name) {
    if (!aspose_ptr_CellsGoFunctoinZZDR) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZDR");
        return (c_return_int_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZDR(name);
}

c_return_void_value* CellsGoFunctoinZZDS(const char * name, int param1) {
    if (!aspose_ptr_CellsGoFunctoinZZDS) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZDS");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZDS(name, param1);
}

c_return_double_value* CellsGoFunctoinZZDT(const char * name) {
    if (!aspose_ptr_CellsGoFunctoinZZDT) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZDT");
        return (c_return_double_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZDT(name);
}

c_return_void_value* CellsGoFunctoinZZDU(const char * name, double param1) {
    if (!aspose_ptr_CellsGoFunctoinZZDU) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZDU");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZDU(name, param1);
}

c_return_double_value* CellsGoFunctoinZZDV(const char * name, char* param1, void* param2, double param3) {
    if (!aspose_ptr_CellsGoFunctoinZZDV) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZDV");
        return (c_return_double_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZDV(name, param1, param2, param3);
}

c_return_string_value* CellsGoFunctoinZZDW(const char * name) {
    if (!aspose_ptr_CellsGoFunctoinZZDW) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZDW");
        return (c_return_string_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZDW(name);
}

c_return_void_value* CellsGoFunctoinZZDX(const char * name, char* param1, int32_t* param2, int32_t* param3) {
    if (!aspose_ptr_CellsGoFunctoinZZDX) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZDX");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZDX(name, param1, param2, param3);
}

c_return_string_value* CellsGoFunctoinZZDY(const char * name, int32_t param1, int32_t param2) {
    if (!aspose_ptr_CellsGoFunctoinZZDY) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZDY");
        return (c_return_string_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZDY(name, param1, param2);
}

c_return_string_value* CellsGoFunctoinZZEA(const char * name, int32_t param1) {
    if (!aspose_ptr_CellsGoFunctoinZZEA) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZEA");
        return (c_return_string_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZEA(name, param1);
}

c_return_int_value* CellsGoFunctoinZZEB(const char * name, char* param1) {
    if (!aspose_ptr_CellsGoFunctoinZZEB) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZEB");
        return (c_return_int_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZEB(name, param1);
}

c_return_ptr_value* CellsGoFunctoinZZEC(const char * name, double param1, bool param2) {
    if (!aspose_ptr_CellsGoFunctoinZZEC) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZEC");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZEC(name, param1, param2);
}

c_return_double_value* CellsGoFunctoinZZED(const char * name, void* param1, bool param2) {
    if (!aspose_ptr_CellsGoFunctoinZZED) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZED");
        return (c_return_double_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZED(name, param1, param2);
}

c_return_void_value* CellsGoFunctoinZZEE(const char * name, char* param1) {
    if (!aspose_ptr_CellsGoFunctoinZZEE) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZEE");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZEE(name, param1);
}

c_return_void_value* CellsGoFunctoinZZEF(const char * name, void* param1, int32_t param2, char* param3, char* param4) {
    if (!aspose_ptr_CellsGoFunctoinZZEF) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZEF");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZEF(name, param1, param2, param3, param4);
}

c_return_string_value* CellsGoFunctoinZZEG(const char * name, char* param1) {
    if (!aspose_ptr_CellsGoFunctoinZZEG) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZEG");
        return (c_return_string_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZEG(name, param1);
}

c_return_string_value* CellsGoFunctoinZZEH(const char * name, char* param1, char param2) {
    if (!aspose_ptr_CellsGoFunctoinZZEH) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZEH");
        return (c_return_string_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZEH(name, param1, param2);
}

c_return_bool_value* CellsGoFunctoinZZEI(const char * name, char* param1) {
    if (!aspose_ptr_CellsGoFunctoinZZEI) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZEI");
        return (c_return_bool_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZEI(name, param1);
}

c_return_bool_value* CellsGoFunctoinZZEJ(const char * name) {
    if (!aspose_ptr_CellsGoFunctoinZZEJ) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZEJ");
        return (c_return_bool_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZEJ(name);
}

c_return_void_value* CellsGoFunctoinZZEK(const char * name, bool param1) {
    if (!aspose_ptr_CellsGoFunctoinZZEK) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZEK");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZEK(name, param1);
}

c_return_int_value* CellsGoFunctoinZZEL(const char * name, void* param1, int32_t param2, int32_t param3) {
    if (!aspose_ptr_CellsGoFunctoinZZEL) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZEL");
        return (c_return_int_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZEL(name, param1, param2, param3);
}

c_return_int_value* CellsGoFunctoinZZEM(const char * name, void* param1, char* param2) {
    if (!aspose_ptr_CellsGoFunctoinZZEM) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZEM");
        return (c_return_int_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZEM(name, param1, param2);
}

c_return_ptr_value* CellsGoFunctoinZZEN(const char * name, void* param1, void* param2) {
    if (!aspose_ptr_CellsGoFunctoinZZEN) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZEN");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZEN(name, param1, param2);
}

c_return_int_value* CellsGoFunctoinZZEO(const char * name, void* param1) {
    if (!aspose_ptr_CellsGoFunctoinZZEO) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZEO");
        return (c_return_int_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZEO(name, param1);
}

c_return_void_value* CellsGoFunctoinZZEP(const char * name, void* param1, uint8_t param2) {
    if (!aspose_ptr_CellsGoFunctoinZZEP) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZEP");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZEP(name, param1, param2);
}

c_return_void_value* CellsGoFunctoinZZEQ(const char * name, void* param1, int32_t param2, int32_t param3, void* param4, void* param5) {
    if (!aspose_ptr_CellsGoFunctoinZZEQ) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZEQ");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZEQ(name, param1, param2, param3, param4, param5);
}

c_return_int_value* CellsGoFunctoinZZER(const char * name, void* param1, int32_t param2, int32_t param3, char* param4, void* param5) {
    if (!aspose_ptr_CellsGoFunctoinZZER) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZER");
        return (c_return_int_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZER(name, param1, param2, param3, param4, param5);
}

c_return_int_value* CellsGoFunctoinZZES(const char * name, void* param1, char* param2, char* param3, void* param4) {
    if (!aspose_ptr_CellsGoFunctoinZZES) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZES");
        return (c_return_int_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZES(name, param1, param2, param3, param4);
}

c_return_ptr_value* CellsGoFunctoinZZET(const char * name, void* param1, void* param2) {
    if (!aspose_ptr_CellsGoFunctoinZZET) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZET");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZET(name, param1, param2);
}

c_return_ptr_value* CellsGoFunctoinZZEU(const char * name, int param1, int32_t param2) {
    if (!aspose_ptr_CellsGoFunctoinZZEU) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZEU");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZEU(name, param1, param2);
}

c_return_int_value* CellsGoFunctoinZZEV(const char * name, void* param1, int param2, int32_t param3) {
    if (!aspose_ptr_CellsGoFunctoinZZEV) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZEV");
        return (c_return_int_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZEV(name, param1, param2, param3);
}

c_return_int_value* CellsGoFunctoinZZEW(const char * name, void* param1, int param2, char* param3) {
    if (!aspose_ptr_CellsGoFunctoinZZEW) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZEW");
        return (c_return_int_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZEW(name, param1, param2, param3);
}

c_return_void_value* CellsGoFunctoinZZEX(const char * name, void* param1, int param2, void* param3) {
    if (!aspose_ptr_CellsGoFunctoinZZEX) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZEX");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZEX(name, param1, param2, param3);
}

c_return_void_value* CellsGoFunctoinZZEY(const char * name, void* param1, int param2, void* param3, bool param4, int param5, void* param6) {
    if (!aspose_ptr_CellsGoFunctoinZZEY) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZEY");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZEY(name, param1, param2, param3, param4, param5, param6);
}

c_return_ptr_value* CellsGoFunctoinZZFA(const char * name, void* param1, char* param2) {
    if (!aspose_ptr_CellsGoFunctoinZZFA) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZFA");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZFA(name, param1, param2);
}

c_return_ptr_value* CellsGoFunctoinZZFB(const char * name, void* param1, void* param2, void* param3) {
    if (!aspose_ptr_CellsGoFunctoinZZFB) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZFB");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZFB(name, param1, param2, param3);
}

c_return_void_value* CellsGoFunctoinZZFC(const char * name, void* param1, int32_t param2, int param3, char* param4) {
    if (!aspose_ptr_CellsGoFunctoinZZFC) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZFC");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZFC(name, param1, param2, param3, param4);
}

c_return_void_value* CellsGoFunctoinZZFD(const char * name, void* param1, int32_t param2, int param3, int param4, void* param5) {
    if (!aspose_ptr_CellsGoFunctoinZZFD) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZFD");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZFD(name, param1, param2, param3, param4, param5);
}

c_return_void_value* CellsGoFunctoinZZFE(const char * name, void* param1, int32_t param2, int param3, int param4, void* param5) {
    if (!aspose_ptr_CellsGoFunctoinZZFE) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZFE");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZFE(name, param1, param2, param3, param4, param5);
}

c_return_void_value* CellsGoFunctoinZZFF(const char * name, void* param1, int32_t param2, int param3, void* param4, int32_t param5) {
    if (!aspose_ptr_CellsGoFunctoinZZFF) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZFF");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZFF(name, param1, param2, param3, param4, param5);
}

c_return_ptr_value* CellsGoFunctoinZZFG(const char * name, void* param1, void* param2, int32_t param3, int32_t param4, int32_t param5, int32_t param6) {
    if (!aspose_ptr_CellsGoFunctoinZZFG) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZFG");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZFG(name, param1, param2, param3, param4, param5, param6);
}

c_return_ptr_value* CellsGoFunctoinZZFH(const char * name, void* param1, void* param2, void* param3) {
    if (!aspose_ptr_CellsGoFunctoinZZFH) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZFH");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZFH(name, param1, param2, param3);
}

c_return_ptr_value* CellsGoFunctoinZZFI(const char * name, int param1, int32_t param2, int32_t param3, int32_t param4, int32_t param5, int32_t param6, int32_t param7) {
    if (!aspose_ptr_CellsGoFunctoinZZFI) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZFI");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZFI(name, param1, param2, param3, param4, param5, param6, param7);
}

c_return_ptr_value* CellsGoFunctoinZZFJ(const char * name, bool param1) {
    if (!aspose_ptr_CellsGoFunctoinZZFJ) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZFJ");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZFJ(name, param1);
}

c_return_ptr_value* CellsGoFunctoinZZFK(const char * name, int param1) {
    if (!aspose_ptr_CellsGoFunctoinZZFK) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZFK");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZFK(name, param1);
}

c_return_bool_value* CellsGoFunctoinZZFL(const char * name, void* param1, int param2) {
    if (!aspose_ptr_CellsGoFunctoinZZFL) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZFL");
        return (c_return_bool_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZFL(name, param1, param2);
}

c_return_void_value* CellsGoFunctoinZZFM(const char * name, void* param1, int param2, bool param3) {
    if (!aspose_ptr_CellsGoFunctoinZZFM) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZFM");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZFM(name, param1, param2, param3);
}

c_return_int_value* CellsGoFunctoinZZFN(const char * name, void* param1, void* param2) {
    if (!aspose_ptr_CellsGoFunctoinZZFN) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZFN");
        return (c_return_int_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZFN(name, param1, param2);
}

c_return_void_value* CellsGoFunctoinZZFO(const char * name, void* param1, char* param2, char* param3) {
    if (!aspose_ptr_CellsGoFunctoinZZFO) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZFO");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZFO(name, param1, param2, param3);
}

c_return_int_value* CellsGoFunctoinZZFP(const char * name, void* param1, char* param2, void* param3, int32_t param4) {
    if (!aspose_ptr_CellsGoFunctoinZZFP) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZFP");
        return (c_return_int_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZFP(name, param1, param2, param3, param4);
}

c_return_int_value* CellsGoFunctoinZZFQ(const char * name, void* param1, int param2, char* param3, void* param4, int32_t param5) {
    if (!aspose_ptr_CellsGoFunctoinZZFQ) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZFQ");
        return (c_return_int_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZFQ(name, param1, param2, param3, param4, param5);
}

c_return_ptr_value* CellsGoFunctoinZZFR(const char * name, char* param1) {
    if (!aspose_ptr_CellsGoFunctoinZZFR) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZFR");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZFR(name, param1);
}

c_return_ptr_value* CellsGoFunctoinZZFS(const char * name, void* param1, int32_t param2) {
    if (!aspose_ptr_CellsGoFunctoinZZFS) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZFS");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZFS(name, param1, param2);
}

c_return_ptr_value* CellsGoFunctoinZZFT(const char * name, void* param1, int32_t param2, char* param3) {
    if (!aspose_ptr_CellsGoFunctoinZZFT) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZFT");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZFT(name, param1, param2, param3);
}

c_return_bool_value* CellsGoFunctoinZZFU(const char * name, void* param1, int32_t param2, char* param3) {
    if (!aspose_ptr_CellsGoFunctoinZZFU) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZFU");
        return (c_return_bool_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZFU(name, param1, param2, param3);
}

c_return_int_value* CellsGoFunctoinZZFV(const char * name, int param1) {
    if (!aspose_ptr_CellsGoFunctoinZZFV) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZFV");
        return (c_return_int_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZFV(name, param1);
}

c_return_int_value* CellsGoFunctoinZZFW(const char * name, char* param1) {
    if (!aspose_ptr_CellsGoFunctoinZZFW) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZFW");
        return (c_return_int_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZFW(name, param1);
}

c_return_string_value* CellsGoFunctoinZZFX(const char * name, int param1) {
    if (!aspose_ptr_CellsGoFunctoinZZFX) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZFX");
        return (c_return_string_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZFX(name, param1);
}

c_return_void_value* CellsGoFunctoinZZFY(const char * name, void* param1, int param2, int32_t param3, int32_t param4, int32_t param5) {
    if (!aspose_ptr_CellsGoFunctoinZZFY) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZFY");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZFY(name, param1, param2, param3, param4, param5);
}

c_return_void_value* CellsGoFunctoinZZGA(const char * name, void* param1, int param2, int32_t param3, int32_t param4, int32_t param5, int32_t param6, int32_t param7, int32_t param8) {
    if (!aspose_ptr_CellsGoFunctoinZZGA) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZGA");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZGA(name, param1, param2, param3, param4, param5, param6, param7, param8);
}

c_return_ptr_value* CellsGoFunctoinZZGB(const char * name, char* param1, bool param2) {
    if (!aspose_ptr_CellsGoFunctoinZZGB) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZGB");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZGB(name, param1, param2);
}

c_return_void_value* CellsGoFunctoinZZGC(const char * name, void* param1, char* param2, int param3) {
    if (!aspose_ptr_CellsGoFunctoinZZGC) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZGC");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZGC(name, param1, param2, param3);
}

c_return_ptr_value* CellsGoFunctoinZZGD(const char * name, char* param1, bool param2, bool param3, bool param4) {
    if (!aspose_ptr_CellsGoFunctoinZZGD) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZGD");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZGD(name, param1, param2, param3, param4);
}

c_return_void_value* CellsGoFunctoinZZGE(const char * name, char* param1, void* param2, int32_t param3) {
    if (!aspose_ptr_CellsGoFunctoinZZGE) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZGE");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZGE(name, param1, param2, param3);
}

c_return_ptr_value* CellsGoFunctoinZZGF(const char * name, char* param1) {
    if (!aspose_ptr_CellsGoFunctoinZZGF) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZGF");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZGF(name, param1);
}

c_return_void_value* CellsGoFunctoinZZGG(const char * name, char* param1, bool param2) {
    if (!aspose_ptr_CellsGoFunctoinZZGG) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZGG");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZGG(name, param1, param2);
}

c_return_void_value* CellsGoFunctoinZZGH(const char * name, void* param1, int32_t param2, bool param3) {
    if (!aspose_ptr_CellsGoFunctoinZZGH) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZGH");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZGH(name, param1, param2, param3);
}

c_return_void_value* CellsGoFunctoinZZGI(const char * name, void* param1, int32_t param2) {
    if (!aspose_ptr_CellsGoFunctoinZZGI) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZGI");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZGI(name, param1, param2);
}

c_return_ptr_value* CellsGoFunctoinZZGJ(const char * name) {
    if (!aspose_ptr_CellsGoFunctoinZZGJ) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZGJ");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZGJ(name);
}

c_return_ptr_value* CellsGoFunctoinZZGK(const char * name, int32_t param1, int32_t param2, void* param3) {
    if (!aspose_ptr_CellsGoFunctoinZZGK) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZGK");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZGK(name, param1, param2, param3);
}

c_return_string_value* CellsGoFunctoinZZGL(const char * name, void* param1, bool param2, bool param3, int32_t param4, int32_t param5) {
    if (!aspose_ptr_CellsGoFunctoinZZGL) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZGL");
        return (c_return_string_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZGL(name, param1, param2, param3, param4, param5);
}

c_return_void_value* CellsGoFunctoinZZGM(const char * name, void* param1, char* param2, char* param3, bool param4, bool param5) {
    if (!aspose_ptr_CellsGoFunctoinZZGM) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZGM");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZGM(name, param1, param2, param3, param4, param5);
}

c_return_string_value* CellsGoFunctoinZZGN(const char * name, void* param1, int32_t param2, int32_t param3) {
    if (!aspose_ptr_CellsGoFunctoinZZGN) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZGN");
        return (c_return_string_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZGN(name, param1, param2, param3);
}

c_return_ptr_value* CellsGoFunctoinZZGO(const char * name, void* param1, void* param2, int param3, int param4, char* param5, char* param6) {
    if (!aspose_ptr_CellsGoFunctoinZZGO) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZGO");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZGO(name, param1, param2, param3, param4, param5, param6);
}

c_return_int_value* CellsGoFunctoinZZGP(const char * name, void* param1, int param2, int param3, char* param4, char* param5) {
    if (!aspose_ptr_CellsGoFunctoinZZGP) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZGP");
        return (c_return_int_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZGP(name, param1, param2, param3, param4, param5);
}

c_return_int_value* CellsGoFunctoinZZGQ(const char * name, void* param1, int param2) {
    if (!aspose_ptr_CellsGoFunctoinZZGQ) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZGQ");
        return (c_return_int_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZGQ(name, param1, param2);
}

c_return_string_value* CellsGoFunctoinZZGR(const char * name, void* param1, char* param2) {
    if (!aspose_ptr_CellsGoFunctoinZZGR) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZGR");
        return (c_return_string_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZGR(name, param1, param2);
}

c_return_char_value* CellsGoFunctoinZZGS(const char * name, void* param1) {
    if (!aspose_ptr_CellsGoFunctoinZZGS) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZGS");
        return (c_return_char_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZGS(name, param1);
}

c_return_int_value* CellsGoFunctoinZZGT(const char * name, void* param1, char* param2, char* param3, bool param4) {
    if (!aspose_ptr_CellsGoFunctoinZZGT) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZGT");
        return (c_return_int_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZGT(name, param1, param2, param3, param4);
}

c_return_int_value* CellsGoFunctoinZZGU(const char * name, void* param1, int32_t param2, int32_t param3, int32_t param4) {
    if (!aspose_ptr_CellsGoFunctoinZZGU) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZGU");
        return (c_return_int_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZGU(name, param1, param2, param3, param4);
}

c_return_int_value* CellsGoFunctoinZZGV(const char * name, void* param1, char* param2, int32_t param3) {
    if (!aspose_ptr_CellsGoFunctoinZZGV) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZGV");
        return (c_return_int_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZGV(name, param1, param2, param3);
}

c_return_int_value* CellsGoFunctoinZZGW(const char * name, void* param1, char* param2, int32_t param3, int32_t param4) {
    if (!aspose_ptr_CellsGoFunctoinZZGW) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZGW");
        return (c_return_int_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZGW(name, param1, param2, param3, param4);
}

c_return_int_value* CellsGoFunctoinZZGX(const char * name, void* param1, int32_t param2, int32_t param3, int32_t param4, int32_t param5, char* param6) {
    if (!aspose_ptr_CellsGoFunctoinZZGX) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZGX");
        return (c_return_int_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZGX(name, param1, param2, param3, param4, param5, param6);
}

c_return_int_value* CellsGoFunctoinZZGY(const char * name, void* param1, char* param2, int32_t param3, int32_t param4, char* param5) {
    if (!aspose_ptr_CellsGoFunctoinZZGY) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZGY");
        return (c_return_int_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZGY(name, param1, param2, param3, param4, param5);
}

c_return_int_value* CellsGoFunctoinZZHA(const char * name, void* param1, char* param2, char* param3, char* param4, char* param5, char* param6) {
    if (!aspose_ptr_CellsGoFunctoinZZHA) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZHA");
        return (c_return_int_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZHA(name, param1, param2, param3, param4, param5, param6);
}

c_return_void_value* CellsGoFunctoinZZHB(const char * name, void* param1, char* param2, void* param3, int32_t param4) {
    if (!aspose_ptr_CellsGoFunctoinZZHB) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZHB");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZHB(name, param1, param2, param3, param4);
}

c_return_void_value* CellsGoFunctoinZZHC(const char * name, void* param1, void* param2, int32_t param3, bool param4) {
    if (!aspose_ptr_CellsGoFunctoinZZHC) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZHC");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZHC(name, param1, param2, param3, param4);
}

c_return_int_value* CellsGoFunctoinZZHD(const char * name, void* param1) {
    if (!aspose_ptr_CellsGoFunctoinZZHD) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZHD");
        return (c_return_int_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZHD(name, param1);
}

c_return_void_value* CellsGoFunctoinZZHE(const char * name, void* param1, int param2) {
    if (!aspose_ptr_CellsGoFunctoinZZHE) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZHE");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZHE(name, param1, param2);
}

c_return_void_value* CellsGoFunctoinZZHF(const char * name, void* param1, char param2) {
    if (!aspose_ptr_CellsGoFunctoinZZHF) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZHF");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZHF(name, param1, param2);
}

c_return_ptr_value* CellsGoFunctoinZZHG(const char * name, void* param1, int32_t param2, int32_t param3, int32_t param4) {
    if (!aspose_ptr_CellsGoFunctoinZZHG) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZHG");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZHG(name, param1, param2, param3, param4);
}

c_return_ptr_value* CellsGoFunctoinZZHH(const char * name, void* param1, int param2, int32_t param3) {
    if (!aspose_ptr_CellsGoFunctoinZZHH) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZHH");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZHH(name, param1, param2, param3);
}

c_return_ptr_value* CellsGoFunctoinZZHI(const char * name, int8_t param1) {
    if (!aspose_ptr_CellsGoFunctoinZZHI) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZHI");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZHI(name, param1);
}

c_return_ptr_value* CellsGoFunctoinZZHJ(const char * name, uint8_t param1) {
    if (!aspose_ptr_CellsGoFunctoinZZHJ) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZHJ");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZHJ(name, param1);
}

c_return_ptr_value* CellsGoFunctoinZZHK(const char * name, int16_t param1) {
    if (!aspose_ptr_CellsGoFunctoinZZHK) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZHK");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZHK(name, param1);
}

c_return_ptr_value* CellsGoFunctoinZZHL(const char * name, uint16_t param1) {
    if (!aspose_ptr_CellsGoFunctoinZZHL) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZHL");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZHL(name, param1);
}

c_return_ptr_value* CellsGoFunctoinZZHM(const char * name, int32_t param1) {
    if (!aspose_ptr_CellsGoFunctoinZZHM) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZHM");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZHM(name, param1);
}

c_return_ptr_value* CellsGoFunctoinZZHN(const char * name, uint32_t param1) {
    if (!aspose_ptr_CellsGoFunctoinZZHN) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZHN");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZHN(name, param1);
}

c_return_ptr_value* CellsGoFunctoinZZHO(const char * name, int64_t param1) {
    if (!aspose_ptr_CellsGoFunctoinZZHO) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZHO");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZHO(name, param1);
}

c_return_ptr_value* CellsGoFunctoinZZHP(const char * name, uint64_t param1) {
    if (!aspose_ptr_CellsGoFunctoinZZHP) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZHP");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZHP(name, param1);
}

c_return_ptr_value* CellsGoFunctoinZZHQ(const char * name, float param1) {
    if (!aspose_ptr_CellsGoFunctoinZZHQ) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZHQ");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZHQ(name, param1);
}

c_return_ptr_value* CellsGoFunctoinZZHR(const char * name, double param1) {
    if (!aspose_ptr_CellsGoFunctoinZZHR) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZHR");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZHR(name, param1);
}

c_return_ptr_value* CellsGoFunctoinZZHS(const char * name, void* param1) {
    if (!aspose_ptr_CellsGoFunctoinZZHS) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZHS");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZHS(name, param1);
}

c_return_ptr_value* CellsGoFunctoinZZHT(const char * name, void* param1, int32_t param2) {
    if (!aspose_ptr_CellsGoFunctoinZZHT) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZHT");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZHT(name, param1, param2);
}

c_return_ptr_value* CellsGoFunctoinZZHU(const char * name, void* param1, int32_t param2, int32_t param3) {
    if (!aspose_ptr_CellsGoFunctoinZZHU) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZHU");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZHU(name, param1, param2, param3);
}

c_return_int8_value* CellsGoFunctoinZZHV(const char * name, void* param1) {
    if (!aspose_ptr_CellsGoFunctoinZZHV) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZHV");
        return (c_return_int8_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZHV(name, param1);
}

c_return_int16_value* CellsGoFunctoinZZHW(const char * name, void* param1) {
    if (!aspose_ptr_CellsGoFunctoinZZHW) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZHW");
        return (c_return_int16_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZHW(name, param1);
}

c_return_uint16_value* CellsGoFunctoinZZHX(const char * name, void* param1) {
    if (!aspose_ptr_CellsGoFunctoinZZHX) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZHX");
        return (c_return_uint16_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZHX(name, param1);
}

c_return_uint_value* CellsGoFunctoinZZHY(const char * name, void* param1) {
    if (!aspose_ptr_CellsGoFunctoinZZHY) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZHY");
        return (c_return_uint_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZHY(name, param1);
}

c_return_ulong_value* CellsGoFunctoinZZIA(const char * name, void* param1) {
    if (!aspose_ptr_CellsGoFunctoinZZIA) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZIA");
        return (c_return_ulong_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZIA(name, param1);
}

c_return_void_value* CellsGoFunctoinZZIB(const char * name, void* param1, double param2, double param3) {
    if (!aspose_ptr_CellsGoFunctoinZZIB) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZIB");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZIB(name, param1, param2, param3);
}

c_return_void_value* CellsGoFunctoinZZIC(const char * name, void* param1, int param2, int32_t param3, char* param4) {
    if (!aspose_ptr_CellsGoFunctoinZZIC) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZIC");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZIC(name, param1, param2, param3, param4);
}

c_return_ptr_value* CellsGoFunctoinZZID(const char * name, void* param1, int32_t param2, void* param3, int32_t param4) {
    if (!aspose_ptr_CellsGoFunctoinZZID) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZID");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZID(name, param1, param2, param3, param4);
}

c_return_ptr_value* CellsGoFunctoinZZIE(const char * name, void* param1, bool param2, bool param3, bool param4, int32_t param5, void* param6, int32_t param7) {
    if (!aspose_ptr_CellsGoFunctoinZZIE) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZIE");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZIE(name, param1, param2, param3, param4, param5, param6, param7);
}

c_return_ptr_value* CellsGoFunctoinZZIF(const char * name, void* param1, bool param2, int32_t param3) {
    if (!aspose_ptr_CellsGoFunctoinZZIF) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZIF");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZIF(name, param1, param2, param3);
}

c_return_ptr_value* CellsGoFunctoinZZIG(const char * name, void* param1, bool param2, bool param3, bool param4, int32_t param5) {
    if (!aspose_ptr_CellsGoFunctoinZZIG) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZIG");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZIG(name, param1, param2, param3, param4, param5);
}

c_return_int_value* CellsGoFunctoinZZIH(const char * name, void* param1, char* param2, int32_t param3, int32_t param4, int32_t param5, int32_t param6) {
    if (!aspose_ptr_CellsGoFunctoinZZIH) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZIH");
        return (c_return_int_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZIH(name, param1, param2, param3, param4, param5, param6);
}

c_return_ptr_value* CellsGoFunctoinZZII(const char * name, int32_t param1, int32_t param2, int32_t param3, int32_t param4, void* param5) {
    if (!aspose_ptr_CellsGoFunctoinZZII) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZII");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZII(name, param1, param2, param3, param4, param5);
}

c_return_ptr_value* CellsGoFunctoinZZIJ(const char * name, void* param1, char* param2, char* param3, char* param4) {
    if (!aspose_ptr_CellsGoFunctoinZZIJ) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZIJ");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZIJ(name, param1, param2, param3, param4);
}

c_return_ptr_value* CellsGoFunctoinZZIK(const char * name, void* param1, void* param2, int32_t param3) {
    if (!aspose_ptr_CellsGoFunctoinZZIK) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZIK");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZIK(name, param1, param2, param3);
}

c_return_void_value* CellsGoFunctoinZZIL(const char * name, void* param1, int param2, void* param3) {
    if (!aspose_ptr_CellsGoFunctoinZZIL) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZIL");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZIL(name, param1, param2, param3);
}

c_return_void_value* CellsGoFunctoinZZIM(const char * name, void* param1, void* param2, int32_t param3, void* param4, int32_t param5) {
    if (!aspose_ptr_CellsGoFunctoinZZIM) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZIM");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZIM(name, param1, param2, param3, param4, param5);
}

c_return_void_value* CellsGoFunctoinZZIN(const char * name, void* param1, int param2, int param3, void* param4) {
    if (!aspose_ptr_CellsGoFunctoinZZIN) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZIN");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZIN(name, param1, param2, param3, param4);
}

c_return_void_value* CellsGoFunctoinZZIO(const char * name, void* param1, int param2, int param3, void* param4) {
    if (!aspose_ptr_CellsGoFunctoinZZIO) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZIO");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZIO(name, param1, param2, param3, param4);
}

c_return_string_value* CellsGoFunctoinZZIP(const char * name, void* param1, void* param2) {
    if (!aspose_ptr_CellsGoFunctoinZZIP) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZIP");
        return (c_return_string_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZIP(name, param1, param2);
}

c_return_ptr_value* CellsGoFunctoinZZIQ(const char * name, void* param1, bool param2, bool param3) {
    if (!aspose_ptr_CellsGoFunctoinZZIQ) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZIQ");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZIQ(name, param1, param2, param3);
}

c_return_int_value* CellsGoFunctoinZZIR(const char * name, void* param1, int32_t param2, int32_t param3, char* param4) {
    if (!aspose_ptr_CellsGoFunctoinZZIR) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZIR");
        return (c_return_int_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZIR(name, param1, param2, param3, param4);
}

c_return_void_value* CellsGoFunctoinZZIS(const char * name, void* param1, int param2, char* param3) {
    if (!aspose_ptr_CellsGoFunctoinZZIS) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZIS");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZIS(name, param1, param2, param3);
}

c_return_void_value* CellsGoFunctoinZZIT(const char * name, void* param1, bool param2, char* param3) {
    if (!aspose_ptr_CellsGoFunctoinZZIT) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZIT");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZIT(name, param1, param2, param3);
}

c_return_void_value* CellsGoFunctoinZZIU(const char * name, void* param1, char* param2, char* param3, bool param4) {
    if (!aspose_ptr_CellsGoFunctoinZZIU) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZIU");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZIU(name, param1, param2, param3, param4);
}

c_return_void_value* CellsGoFunctoinZZIV(const char * name, void* param1, int param2, void* param3, void* param4) {
    if (!aspose_ptr_CellsGoFunctoinZZIV) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZIV");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZIV(name, param1, param2, param3, param4);
}

c_return_bool_value* CellsGoFunctoinZZIW(const char * name, void* param1, int param2, int param3, void* param4) {
    if (!aspose_ptr_CellsGoFunctoinZZIW) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZIW");
        return (c_return_bool_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZIW(name, param1, param2, param3, param4);
}

c_return_bool_value* CellsGoFunctoinZZIX(const char * name, void* param1, int param2, int param3, void* param4) {
    if (!aspose_ptr_CellsGoFunctoinZZIX) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZIX");
        return (c_return_bool_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZIX(name, param1, param2, param3, param4);
}

c_return_void_value* CellsGoFunctoinZZIY(const char * name, void* param1, void* param2, void* param3, int param4, int32_t param5) {
    if (!aspose_ptr_CellsGoFunctoinZZIY) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZIY");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZIY(name, param1, param2, param3, param4, param5);
}

c_return_ptr_value* CellsGoFunctoinZZJA(const char * name, int param1, double param2) {
    if (!aspose_ptr_CellsGoFunctoinZZJA) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZJA");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZJA(name, param1, param2);
}

c_return_int_value* CellsGoFunctoinZZJB(const char * name, void* param1, char* param2, char* param3, char* param4) {
    if (!aspose_ptr_CellsGoFunctoinZZJB) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZJB");
        return (c_return_int_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZJB(name, param1, param2, param3, param4);
}

c_return_int_value* CellsGoFunctoinZZJC(const char * name, void* param1, char* param2, void* param3) {
    if (!aspose_ptr_CellsGoFunctoinZZJC) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZJC");
        return (c_return_int_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZJC(name, param1, param2, param3);
}

c_return_ptr_value* CellsGoFunctoinZZJD(const char * name, void* param1, void* param2, int param3, int32_t param4) {
    if (!aspose_ptr_CellsGoFunctoinZZJD) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZJD");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZJD(name, param1, param2, param3, param4);
}

c_return_void_value* CellsGoFunctoinZZJE(const char * name, void* param1, void* param2, bool param3, bool param4) {
    if (!aspose_ptr_CellsGoFunctoinZZJE) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZJE");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZJE(name, param1, param2, param3, param4);
}

c_return_void_value* CellsGoFunctoinZZJF(const char * name, void* param1, void* param2, int32_t param3, bool param4, bool param5) {
    if (!aspose_ptr_CellsGoFunctoinZZJF) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZJF");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZJF(name, param1, param2, param3, param4, param5);
}

c_return_ptr_value* CellsGoFunctoinZZJG(const char * name, char* param1, void* param2) {
    if (!aspose_ptr_CellsGoFunctoinZZJG) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZJG");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZJG(name, param1, param2);
}

c_return_ptr_value* CellsGoFunctoinZZJH(const char * name, void* param1, int32_t param2, void* param3) {
    if (!aspose_ptr_CellsGoFunctoinZZJH) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZJH");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZJH(name, param1, param2, param3);
}

c_return_ptr_value* CellsGoFunctoinZZJI(const char * name, void* param1, int param2) {
    if (!aspose_ptr_CellsGoFunctoinZZJI) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZJI");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZJI(name, param1, param2);
}

c_return_int_value* CellsGoFunctoinZZJJ(const char * name, void* param1, char* param2, char* param3) {
    if (!aspose_ptr_CellsGoFunctoinZZJJ) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZJJ");
        return (c_return_int_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZJJ(name, param1, param2, param3);
}

c_return_int_value* CellsGoFunctoinZZJK(const char * name, void* param1, char* param2, double param3) {
    if (!aspose_ptr_CellsGoFunctoinZZJK) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZJK");
        return (c_return_int_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZJK(name, param1, param2, param3);
}

c_return_int_value* CellsGoFunctoinZZJL(const char * name, void* param1, char* param2, void* param3, int32_t param4, bool param5) {
    if (!aspose_ptr_CellsGoFunctoinZZJL) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZJL");
        return (c_return_int_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZJL(name, param1, param2, param3, param4, param5);
}

c_return_int_value* CellsGoFunctoinZZJM(const char * name, void* param1, bool param2, void* param3) {
    if (!aspose_ptr_CellsGoFunctoinZZJM) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZJM");
        return (c_return_int_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZJM(name, param1, param2, param3);
}

c_return_int_value* CellsGoFunctoinZZJN(const char * name, void* param1, int32_t param2, void* param3) {
    if (!aspose_ptr_CellsGoFunctoinZZJN) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZJN");
        return (c_return_int_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZJN(name, param1, param2, param3);
}

c_return_void_value* CellsGoFunctoinZZJO(const char * name, void* param1, void* param2, int32_t param3) {
    if (!aspose_ptr_CellsGoFunctoinZZJO) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZJO");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZJO(name, param1, param2, param3);
}

c_return_bool_value* CellsGoFunctoinZZJP(const char * name, void* param1, void* param2) {
    if (!aspose_ptr_CellsGoFunctoinZZJP) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZJP");
        return (c_return_bool_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZJP(name, param1, param2);
}

c_return_void_value* CellsGoFunctoinZZJQ(const char * name, void* param1, bool param2, void* param3) {
    if (!aspose_ptr_CellsGoFunctoinZZJQ) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZJQ");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZJQ(name, param1, param2, param3);
}

c_return_ptr_value* CellsGoFunctoinZZJR(const char * name, void* param1, void* param2) {
    if (!aspose_ptr_CellsGoFunctoinZZJR) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZJR");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZJR(name, param1, param2);
}

c_return_void_value* CellsGoFunctoinZZJS(const char * name, void* param1, int param2, int32_t param3) {
    if (!aspose_ptr_CellsGoFunctoinZZJS) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZJS");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZJS(name, param1, param2, param3);
}

c_return_ptr_value* CellsGoFunctoinZZJT(const char * name, void* param1, int param2) {
    if (!aspose_ptr_CellsGoFunctoinZZJT) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZJT");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZJT(name, param1, param2);
}

c_return_void_value* CellsGoFunctoinZZJU(const char * name, void* param1, char* param2, char* param3, int32_t param4, int32_t param5) {
    if (!aspose_ptr_CellsGoFunctoinZZJU) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZJU");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZJU(name, param1, param2, param3, param4, param5);
}

c_return_void_value* CellsGoFunctoinZZJV(const char * name, void* param1, void* param2, int32_t param3, char* param4, int32_t param5, int32_t param6) {
    if (!aspose_ptr_CellsGoFunctoinZZJV) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZJV");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZJV(name, param1, param2, param3, param4, param5, param6);
}

c_return_ptr_value* CellsGoFunctoinZZJW(const char * name, void* param1, char* param2) {
    if (!aspose_ptr_CellsGoFunctoinZZJW) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZJW");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZJW(name, param1, param2);
}

c_return_bool_value* CellsGoFunctoinZZJX(const char * name, void* param1, int32_t* param2, int32_t* param3, int32_t* param4, int32_t* param5) {
    if (!aspose_ptr_CellsGoFunctoinZZJX) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZJX");
        return (c_return_bool_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZJX(name, param1, param2, param3, param4, param5);
}

c_return_void_value* CellsGoFunctoinZZJY(const char * name, void* param1, int32_t param2, int32_t param3, int32_t param4, int32_t param5, void* param6) {
    if (!aspose_ptr_CellsGoFunctoinZZJY) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZJY");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZJY(name, param1, param2, param3, param4, param5, param6);
}

c_return_void_value* CellsGoFunctoinZZKA(const char * name, void* param1, int32_t param2, int32_t param3, int32_t param4, void* param5) {
    if (!aspose_ptr_CellsGoFunctoinZZKA) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZKA");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZKA(name, param1, param2, param3, param4, param5);
}

c_return_void_value* CellsGoFunctoinZZKB(const char * name, void* param1, bool param2, char* param3, char* param4, char* param5, bool param6) {
    if (!aspose_ptr_CellsGoFunctoinZZKB) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZKB");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZKB(name, param1, param2, param3, param4, param5, param6);
}

c_return_void_value* CellsGoFunctoinZZKC(const char * name, void* param1, bool param2, bool param3) {
    if (!aspose_ptr_CellsGoFunctoinZZKC) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZKC");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZKC(name, param1, param2, param3);
}

c_return_void_value* CellsGoFunctoinZZKD(const char * name, void* param1, int param2, char* param3, char* param4) {
    if (!aspose_ptr_CellsGoFunctoinZZKD) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZKD");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZKD(name, param1, param2, param3, param4);
}

c_return_ptr_value* CellsGoFunctoinZZKE(const char * name, void* param1, void* param2) {
    if (!aspose_ptr_CellsGoFunctoinZZKE) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZKE");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZKE(name, param1, param2);
}

c_return_string_value* CellsGoFunctoinZZKF(const char * name, void* param1, char* param2, bool param3, int32_t param4, int32_t param5) {
    if (!aspose_ptr_CellsGoFunctoinZZKF) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZKF");
        return (c_return_string_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZKF(name, param1, param2, param3, param4, param5);
}

c_return_ptr_value* CellsGoFunctoinZZKG(const char * name, void* param1, char* param2, void* param3) {
    if (!aspose_ptr_CellsGoFunctoinZZKG) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZKG");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZKG(name, param1, param2, param3);
}

c_return_ptr_value* CellsGoFunctoinZZKH(const char * name, void* param1, char* param2, void* param3, void* param4, int32_t param5, int32_t param6, void* param7) {
    if (!aspose_ptr_CellsGoFunctoinZZKH) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZKH");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZKH(name, param1, param2, param3, param4, param5, param6, param7);
}

c_return_ptr_value* CellsGoFunctoinZZKI(const char * name, void* param1, char* param2, void* param3) {
    if (!aspose_ptr_CellsGoFunctoinZZKI) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZKI");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZKI(name, param1, param2, param3);
}

c_return_ptr_value* CellsGoFunctoinZZKJ(const char * name, void* param1, char* param2, void* param3, int32_t param4, int32_t param5) {
    if (!aspose_ptr_CellsGoFunctoinZZKJ) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZKJ");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZKJ(name, param1, param2, param3, param4, param5);
}

c_return_ptr_value* CellsGoFunctoinZZKK(const char * name, void* param1, char* param2, void* param3, void* param4, int32_t param5, int32_t param6, int32_t param7, int32_t param8, void* param9) {
    if (!aspose_ptr_CellsGoFunctoinZZKK) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZKK");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZKK(name, param1, param2, param3, param4, param5, param6, param7, param8, param9);
}

c_return_ptr_value* CellsGoFunctoinZZKL(const char * name, void* param1, char* param2, int32_t param3) {
    if (!aspose_ptr_CellsGoFunctoinZZKL) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZKL");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZKL(name, param1, param2, param3);
}

c_return_ptr_value* CellsGoFunctoinZZKM(const char * name, void* param1, int32_t param2, int param3) {
    if (!aspose_ptr_CellsGoFunctoinZZKM) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZKM");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZKM(name, param1, param2, param3);
}

c_return_ptr_value* CellsGoFunctoinZZKN(const char * name, void* param1, int32_t param2, int param3, char* param4) {
    if (!aspose_ptr_CellsGoFunctoinZZKN) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZKN");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZKN(name, param1, param2, param3, param4);
}

c_return_string_value* CellsGoFunctoinZZKO(const char * name, void* param1, int32_t param2, char* param3) {
    if (!aspose_ptr_CellsGoFunctoinZZKO) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZKO");
        return (c_return_string_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZKO(name, param1, param2, param3);
}

c_return_ptr_value* CellsGoFunctoinZZKP(const char * name, void* param1, char* param2, int32_t param3, bool param4) {
    if (!aspose_ptr_CellsGoFunctoinZZKP) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZKP");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZKP(name, param1, param2, param3, param4);
}

c_return_int_value* CellsGoFunctoinZZKQ(const char * name, void* param1, char* param2) {
    if (!aspose_ptr_CellsGoFunctoinZZKQ) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZKQ");
        return (c_return_int_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZKQ(name, param1, param2);
}

c_return_void_value* CellsGoFunctoinZZKR(const char * name, char* param1, char* param2) {
    if (!aspose_ptr_CellsGoFunctoinZZKR) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZKR");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZKR(name, param1, param2);
}

c_return_void_value* CellsGoFunctoinZZKS(const char * name, char* param1, char* param2, char* param3, char* param4) {
    if (!aspose_ptr_CellsGoFunctoinZZKS) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZKS");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZKS(name, param1, param2, param3, param4);
}

c_return_void_value* CellsGoFunctoinZZKT(const char * name, void* param1, void* param2, char* param3, char* param4) {
    if (!aspose_ptr_CellsGoFunctoinZZKT) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZKT");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZKT(name, param1, param2, param3, param4);
}

c_return_void_value* CellsGoFunctoinZZKU(const char * name, void* param1, void* param2, char* param3, char* param4, char* param5, int param6) {
    if (!aspose_ptr_CellsGoFunctoinZZKU) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZKU");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZKU(name, param1, param2, param3, param4, param5, param6);
}

c_return_void_value* CellsGoFunctoinZZKV(const char * name, void* param1, int32_t param2, char* param3) {
    if (!aspose_ptr_CellsGoFunctoinZZKV) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZKV");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZKV(name, param1, param2, param3);
}

c_return_ptr_value* CellsGoFunctoinZZKW(const char * name, int param1, void* param2, void* param3) {
    if (!aspose_ptr_CellsGoFunctoinZZKW) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZKW");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZKW(name, param1, param2, param3);
}

c_return_int_value* CellsGoFunctoinZZKX(const char * name, void* param1, int32_t param2, int32_t param3, int32_t param4, int32_t param5) {
    if (!aspose_ptr_CellsGoFunctoinZZKX) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZKX");
        return (c_return_int_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZKX(name, param1, param2, param3, param4, param5);
}

c_return_ptr_value* CellsGoFunctoinZZKY(const char * name, int32_t param1) {
    if (!aspose_ptr_CellsGoFunctoinZZKY) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZKY");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZKY(name, param1);
}

c_return_int_value* CellsGoFunctoinZZLA(const char * name, void* param1, void* param2) {
    if (!aspose_ptr_CellsGoFunctoinZZLA) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZLA");
        return (c_return_int_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZLA(name, param1, param2);
}

c_return_void_value* CellsGoFunctoinZZLB(const char * name, void* param1, void* param2, double param3, int param4, int32_t param5) {
    if (!aspose_ptr_CellsGoFunctoinZZLB) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZLB");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZLB(name, param1, param2, param3, param4, param5);
}

c_return_void_value* CellsGoFunctoinZZLC(const char * name, void* param1, void* param2, double param3, void* param4, double param5, int param6, int32_t param7) {
    if (!aspose_ptr_CellsGoFunctoinZZLC) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZLC");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZLC(name, param1, param2, param3, param4, param5, param6, param7);
}

c_return_void_value* CellsGoFunctoinZZLD(const char * name, void* param1, int param2, int param3, int32_t param4) {
    if (!aspose_ptr_CellsGoFunctoinZZLD) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZLD");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZLD(name, param1, param2, param3, param4);
}

c_return_void_value* CellsGoFunctoinZZLE(const char * name, void* param1, int param2, double param3, int param4) {
    if (!aspose_ptr_CellsGoFunctoinZZLE) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZLE");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZLE(name, param1, param2, param3, param4);
}

c_return_void_value* CellsGoFunctoinZZLF(const char * name, void* param1, float param2) {
    if (!aspose_ptr_CellsGoFunctoinZZLF) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZLF");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZLF(name, param1, param2);
}

c_return_void_value* CellsGoFunctoinZZLG(const char * name, void* param1, int param2, int param3) {
    if (!aspose_ptr_CellsGoFunctoinZZLG) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZLG");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZLG(name, param1, param2, param3);
}

c_return_void_value* CellsGoFunctoinZZLH(const char * name, void* param1, double param2, void* param3, int32_t param4) {
    if (!aspose_ptr_CellsGoFunctoinZZLH) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZLH");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZLH(name, param1, param2, param3, param4);
}

c_return_void_value* CellsGoFunctoinZZLI(const char * name, void* param1, double param2, void* param3, int32_t param4) {
    if (!aspose_ptr_CellsGoFunctoinZZLI) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZLI");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZLI(name, param1, param2, param3, param4);
}

c_return_void_value* CellsGoFunctoinZZLJ(const char * name, void* param1, bool param2, void* param3, int32_t param4, char* param5, bool param6, char* param7) {
    if (!aspose_ptr_CellsGoFunctoinZZLJ) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZLJ");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZLJ(name, param1, param2, param3, param4, param5, param6, param7);
}

c_return_void_value* CellsGoFunctoinZZLK(const char * name, void* param1, bool param2, void* param3, int32_t param4, char* param5, bool param6, char* param7, bool param8) {
    if (!aspose_ptr_CellsGoFunctoinZZLK) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZLK");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZLK(name, param1, param2, param3, param4, param5, param6, param7, param8);
}

c_return_int_value* CellsGoFunctoinZZLL(const char * name, void* param1, int32_t param2, int32_t param3, int32_t param4, int32_t param5, void* param6, int32_t param7) {
    if (!aspose_ptr_CellsGoFunctoinZZLL) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZLL");
        return (c_return_int_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZLL(name, param1, param2, param3, param4, param5, param6, param7);
}

c_return_int_value* CellsGoFunctoinZZLM(const char * name, void* param1, int32_t param2, int32_t param3, int32_t param4, int32_t param5, void* param6, int32_t param7, char* param8) {
    if (!aspose_ptr_CellsGoFunctoinZZLM) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZLM");
        return (c_return_int_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZLM(name, param1, param2, param3, param4, param5, param6, param7, param8);
}

c_return_int_value* CellsGoFunctoinZZLN(const char * name, void* param1, int32_t param2, int32_t param3, void* param4, int32_t param5) {
    if (!aspose_ptr_CellsGoFunctoinZZLN) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZLN");
        return (c_return_int_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZLN(name, param1, param2, param3, param4, param5);
}

c_return_int_value* CellsGoFunctoinZZLO(const char * name, void* param1, int32_t param2, int32_t param3, void* param4, int32_t param5, int32_t param6, int32_t param7) {
    if (!aspose_ptr_CellsGoFunctoinZZLO) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZLO");
        return (c_return_int_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZLO(name, param1, param2, param3, param4, param5, param6, param7);
}

c_return_int_value* CellsGoFunctoinZZLP(const char * name, void* param1, int32_t param2, int32_t param3, char* param4, int32_t param5, int32_t param6) {
    if (!aspose_ptr_CellsGoFunctoinZZLP) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZLP");
        return (c_return_int_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZLP(name, param1, param2, param3, param4, param5, param6);
}

c_return_int_value* CellsGoFunctoinZZLQ(const char * name, void* param1, char* param2, int32_t param3, void* param4) {
    if (!aspose_ptr_CellsGoFunctoinZZLQ) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZLQ");
        return (c_return_int_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZLQ(name, param1, param2, param3, param4);
}

c_return_ptr_value* CellsGoFunctoinZZLR(const char * name, void* param1, void* param2, int32_t param3, int32_t param4, int32_t param5, int32_t param6) {
    if (!aspose_ptr_CellsGoFunctoinZZLR) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZLR");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZLR(name, param1, param2, param3, param4, param5, param6);
}

c_return_ptr_value* CellsGoFunctoinZZLS(const char * name, void* param1, void* param2, int32_t param3, int32_t param4, int32_t param5, int32_t param6, void* param7) {
    if (!aspose_ptr_CellsGoFunctoinZZLS) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZLS");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZLS(name, param1, param2, param3, param4, param5, param6, param7);
}

c_return_ptr_value* CellsGoFunctoinZZLT(const char * name, void* param1, int32_t param2, int32_t param3, int32_t param4, int32_t param5, int32_t param6, int32_t param7) {
    if (!aspose_ptr_CellsGoFunctoinZZLT) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZLT");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZLT(name, param1, param2, param3, param4, param5, param6, param7);
}

c_return_ptr_value* CellsGoFunctoinZZLU(const char * name, void* param1, int32_t param2, int32_t param3, int32_t param4, int32_t param5, int32_t param6, int32_t param7, char* param8) {
    if (!aspose_ptr_CellsGoFunctoinZZLU) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZLU");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZLU(name, param1, param2, param3, param4, param5, param6, param7, param8);
}

c_return_ptr_value* CellsGoFunctoinZZLV(const char * name, void* param1, int param2, char* param3, char* param4, int32_t param5, bool param6, bool param7, int32_t param8, int32_t param9, int32_t param10, int32_t param11) {
    if (!aspose_ptr_CellsGoFunctoinZZLV) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZLV");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZLV(name, param1, param2, param3, param4, param5, param6, param7, param8, param9, param10, param11);
}

c_return_ptr_value* CellsGoFunctoinZZLW(const char * name, void* param1, int param2, char* param3, char* param4, int32_t param5, bool param6, bool param7, int32_t param8, int32_t param9, int32_t param10, int32_t param11, int32_t param12, int32_t param13) {
    if (!aspose_ptr_CellsGoFunctoinZZLW) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZLW");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZLW(name, param1, param2, param3, param4, param5, param6, param7, param8, param9, param10, param11, param12, param13);
}

c_return_ptr_value* CellsGoFunctoinZZLX(const char * name, void* param1, int param2, char* param3, int32_t param4, int32_t param5, int32_t param6, int32_t param7, int32_t param8, int32_t param9) {
    if (!aspose_ptr_CellsGoFunctoinZZLX) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZLX");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZLX(name, param1, param2, param3, param4, param5, param6, param7, param8, param9);
}

c_return_ptr_value* CellsGoFunctoinZZLY(const char * name, void* param1, int param2, int32_t param3, int32_t param4, int32_t param5, int32_t param6, void* param7, int32_t param8, bool param9) {
    if (!aspose_ptr_CellsGoFunctoinZZLY) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZLY");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZLY(name, param1, param2, param3, param4, param5, param6, param7, param8, param9);
}

c_return_ptr_value* CellsGoFunctoinZZMA(const char * name, void* param1, int param2, int param3, int32_t param4, int32_t param5, int32_t param6, int32_t param7, void* param8, int32_t param9) {
    if (!aspose_ptr_CellsGoFunctoinZZMA) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZMA");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZMA(name, param1, param2, param3, param4, param5, param6, param7, param8, param9);
}

c_return_ptr_value* CellsGoFunctoinZZMB(const char * name, void* param1, int param2, int param3, int32_t param4, int32_t param5, int32_t param6, int32_t param7) {
    if (!aspose_ptr_CellsGoFunctoinZZMB) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZMB");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZMB(name, param1, param2, param3, param4, param5, param6, param7);
}

c_return_ptr_value* CellsGoFunctoinZZMC(const char * name, void* param1, int param2, int param3, double param4, double param5, double param6, double param7) {
    if (!aspose_ptr_CellsGoFunctoinZZMC) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZMC");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZMC(name, param1, param2, param3, param4, param5, param6, param7);
}

c_return_ptr_value* CellsGoFunctoinZZMD(const char * name, void* param1, int param2, int param3, double param4, double param5, double param6, double param7, void* param8, int32_t param9) {
    if (!aspose_ptr_CellsGoFunctoinZZMD) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZMD");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZMD(name, param1, param2, param3, param4, param5, param6, param7, param8, param9);
}

c_return_ptr_value* CellsGoFunctoinZZME(const char * name, void* param1, int param2, int32_t param3, int32_t param4, int32_t param5, int32_t param6, int32_t param7, int32_t param8) {
    if (!aspose_ptr_CellsGoFunctoinZZME) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZME");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZME(name, param1, param2, param3, param4, param5, param6, param7, param8);
}

c_return_ptr_value* CellsGoFunctoinZZMF(const char * name, void* param1, int param2, int32_t param3, int32_t param4, int32_t param5, int32_t param6) {
    if (!aspose_ptr_CellsGoFunctoinZZMF) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZMF");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZMF(name, param1, param2, param3, param4, param5, param6);
}

c_return_ptr_value* CellsGoFunctoinZZMG(const char * name, void* param1, int32_t param2, int32_t param3, int32_t param4, int32_t param5, void* param6, int32_t param7) {
    if (!aspose_ptr_CellsGoFunctoinZZMG) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZMG");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZMG(name, param1, param2, param3, param4, param5, param6, param7);
}

c_return_ptr_value* CellsGoFunctoinZZMH(const char * name, void* param1, int32_t param2, int32_t param3, void* param4, int32_t param5, int32_t param6, int32_t param7) {
    if (!aspose_ptr_CellsGoFunctoinZZMH) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZMH");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZMH(name, param1, param2, param3, param4, param5, param6, param7);
}

c_return_ptr_value* CellsGoFunctoinZZMI(const char * name, void* param1, int32_t param2, int32_t param3, int32_t param4, int32_t param5, int32_t param6, int32_t param7, void* param8, int32_t param9, void* param10, int32_t param11) {
    if (!aspose_ptr_CellsGoFunctoinZZMI) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZMI");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZMI(name, param1, param2, param3, param4, param5, param6, param7, param8, param9, param10, param11);
}

c_return_ptr_value* CellsGoFunctoinZZMJ(const char * name, void* param1, int32_t param2, int32_t param3, int32_t param4, int32_t param5, char* param6) {
    if (!aspose_ptr_CellsGoFunctoinZZMJ) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZMJ");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZMJ(name, param1, param2, param3, param4, param5, param6);
}

c_return_ptr_value* CellsGoFunctoinZZMK(const char * name, void* param1, int32_t param2, int32_t param3, int32_t param4, int32_t param5, int32_t param6, int32_t param7, void* param8, int32_t param9) {
    if (!aspose_ptr_CellsGoFunctoinZZMK) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZMK");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZMK(name, param1, param2, param3, param4, param5, param6, param7, param8, param9);
}

c_return_void_value* CellsGoFunctoinZZML(const char * name, void* param1, void* param2, void* param3, int32_t param4, int32_t param5) {
    if (!aspose_ptr_CellsGoFunctoinZZML) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZML");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZML(name, param1, param2, param3, param4, param5);
}

c_return_void_value* CellsGoFunctoinZZMM(const char * name, void* param1, void* param2, void* param3, int32_t param4, int32_t param5, bool param6) {
    if (!aspose_ptr_CellsGoFunctoinZZMM) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZMM");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZMM(name, param1, param2, param3, param4, param5, param6);
}

c_return_ptr_value* CellsGoFunctoinZZMN(const char * name, void* param1, int32_t param2, int32_t param3, int32_t param4, int32_t param5, int32_t param6, int32_t param7, void* param8, int32_t param9) {
    if (!aspose_ptr_CellsGoFunctoinZZMN) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZMN");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZMN(name, param1, param2, param3, param4, param5, param6, param7, param8, param9);
}

c_return_ptr_value* CellsGoFunctoinZZMO(const char * name, void* param1, int32_t param2, int32_t param3, void* param4) {
    if (!aspose_ptr_CellsGoFunctoinZZMO) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZMO");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZMO(name, param1, param2, param3, param4);
}

c_return_void_value* CellsGoFunctoinZZMP(const char * name, void* param1, float param2, float param3) {
    if (!aspose_ptr_CellsGoFunctoinZZMP) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZMP");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZMP(name, param1, param2, param3);
}

c_return_void_value* CellsGoFunctoinZZMQ(const char * name, void* param1, float param2, float param3, float param4, float param5, float param6, float param7) {
    if (!aspose_ptr_CellsGoFunctoinZZMQ) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZMQ");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZMQ(name, param1, param2, param3, param4, param5, param6, param7);
}

c_return_void_value* CellsGoFunctoinZZMR(const char * name, void* param1, float param2, float param3, float param4, float param5) {
    if (!aspose_ptr_CellsGoFunctoinZZMR) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZMR");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZMR(name, param1, param2, param3, param4, param5);
}

c_return_void_value* CellsGoFunctoinZZMS(const char * name, void* param1, int32_t param2, int32_t param3, char* param4) {
    if (!aspose_ptr_CellsGoFunctoinZZMS) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZMS");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZMS(name, param1, param2, param3, param4);
}

c_return_int_value* CellsGoFunctoinZZMT(const char * name, void* param1, int param2, double param3) {
    if (!aspose_ptr_CellsGoFunctoinZZMT) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZMT");
        return (c_return_int_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZMT(name, param1, param2, param3);
}

c_return_bool_value* CellsGoFunctoinZZMU(const char * name, void* param1, int32_t param2, int32_t param3, int32_t param4) {
    if (!aspose_ptr_CellsGoFunctoinZZMU) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZMU");
        return (c_return_bool_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZMU(name, param1, param2, param3, param4);
}

c_return_void_value* CellsGoFunctoinZZMV(const char * name, void* param1, int16_t param2) {
    if (!aspose_ptr_CellsGoFunctoinZZMV) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZMV");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZMV(name, param1, param2);
}

c_return_ptr_value* CellsGoFunctoinZZMW(const char * name, void* param1, int64_t param2) {
    if (!aspose_ptr_CellsGoFunctoinZZMW) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZMW");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZMW(name, param1, param2);
}

c_return_void_value* CellsGoFunctoinZZMX(const char * name, void* param1, char* param2, float param3, float param4, int param5, int param6) {
    if (!aspose_ptr_CellsGoFunctoinZZMX) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZMX");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZMX(name, param1, param2, param3, param4, param5, param6);
}

c_return_ptr_value* CellsGoFunctoinZZMY(const char * name, void* param1, float param2, float param3, int param4, int param5) {
    if (!aspose_ptr_CellsGoFunctoinZZMY) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZMY");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZMY(name, param1, param2, param3, param4, param5);
}

c_return_bool_value* CellsGoFunctoinZZNA(const char * name, void* param1, int param2, bool param3) {
    if (!aspose_ptr_CellsGoFunctoinZZNA) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZNA");
        return (c_return_bool_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZNA(name, param1, param2, param3);
}

c_return_int_value* CellsGoFunctoinZZNB(const char * name, void* param1, int param2, int32_t param3, int32_t param4, int32_t param5, int32_t param6) {
    if (!aspose_ptr_CellsGoFunctoinZZNB) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZNB");
        return (c_return_int_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZNB(name, param1, param2, param3, param4, param5, param6);
}

c_return_int_value* CellsGoFunctoinZZNC(const char * name, void* param1, void* param2, int32_t param3, char* param4, bool param5, int32_t param6, int32_t param7, int32_t param8, int32_t param9) {
    if (!aspose_ptr_CellsGoFunctoinZZNC) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZNC");
        return (c_return_int_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZNC(name, param1, param2, param3, param4, param5, param6, param7, param8, param9);
}

c_return_int_value* CellsGoFunctoinZZND(const char * name, void* param1, int param2, char* param3, bool param4, int32_t param5, int32_t param6, int32_t param7, int32_t param8) {
    if (!aspose_ptr_CellsGoFunctoinZZND) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZND");
        return (c_return_int_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZND(name, param1, param2, param3, param4, param5, param6, param7, param8);
}

c_return_float_value* CellsGoFunctoinZZNE(const char * name, void* param1, int32_t param2) {
    if (!aspose_ptr_CellsGoFunctoinZZNE) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZNE");
        return (c_return_float_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZNE(name, param1, param2);
}

c_return_void_value* CellsGoFunctoinZZNF(const char * name, void* param1, int32_t param2, char* param3, bool param4) {
    if (!aspose_ptr_CellsGoFunctoinZZNF) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZNF");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZNF(name, param1, param2, param3, param4);
}

c_return_int_value* CellsGoFunctoinZZNG(const char * name, void* param1, char* param2, bool param3) {
    if (!aspose_ptr_CellsGoFunctoinZZNG) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZNG");
        return (c_return_int_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZNG(name, param1, param2, param3);
}

c_return_int_value* CellsGoFunctoinZZNH(const char * name, void* param1, char* param2, bool param3, bool param4) {
    if (!aspose_ptr_CellsGoFunctoinZZNH) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZNH");
        return (c_return_int_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZNH(name, param1, param2, param3, param4);
}

c_return_void_value* CellsGoFunctoinZZNI(const char * name, void* param1, char* param2, bool param3, void* param4) {
    if (!aspose_ptr_CellsGoFunctoinZZNI) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZNI");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZNI(name, param1, param2, param3, param4);
}

c_return_void_value* CellsGoFunctoinZZNJ(const char * name, void* param1, int param2, double param3) {
    if (!aspose_ptr_CellsGoFunctoinZZNJ) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZNJ");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZNJ(name, param1, param2, param3);
}

c_return_int_value* CellsGoFunctoinZZNK(const char * name, void* param1, int param2, char* param3, bool param4, void* param5) {
    if (!aspose_ptr_CellsGoFunctoinZZNK) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZNK");
        return (c_return_int_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZNK(name, param1, param2, param3, param4, param5);
}

c_return_ptr_value* CellsGoFunctoinZZNL(const char * name, void* param1, char* param2, void* param3) {
    if (!aspose_ptr_CellsGoFunctoinZZNL) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZNL");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZNL(name, param1, param2, param3);
}

c_return_ptr_value* CellsGoFunctoinZZNM(const char * name, void* param1, char* param2, bool param3) {
    if (!aspose_ptr_CellsGoFunctoinZZNM) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZNM");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZNM(name, param1, param2, param3);
}

c_return_ptr_value* CellsGoFunctoinZZNN(const char * name, void* param1, char* param2, double param3) {
    if (!aspose_ptr_CellsGoFunctoinZZNN) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZNN");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZNN(name, param1, param2, param3);
}

c_return_void_value* CellsGoFunctoinZZNO(const char * name, char* param1, void* param2, char* param3, void* param4) {
    if (!aspose_ptr_CellsGoFunctoinZZNO) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZNO");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZNO(name, param1, param2, param3, param4);
}

c_return_ptr_value* CellsGoFunctoinZZNP(const char * name, char* param1, void* param2, int32_t param3, int32_t param4, void* param5) {
    if (!aspose_ptr_CellsGoFunctoinZZNP) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZNP");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZNP(name, param1, param2, param3, param4, param5);
}

c_return_ptr_value* CellsGoFunctoinZZNQ(const char * name, char* param1, void* param2, int32_t param3) {
    if (!aspose_ptr_CellsGoFunctoinZZNQ) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZNQ");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZNQ(name, param1, param2, param3);
}

c_return_void_value* CellsGoFunctoinZZNR(const char * name, void* param1, int param2, int32_t param3, int param4) {
    if (!aspose_ptr_CellsGoFunctoinZZNR) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZNR");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZNR(name, param1, param2, param3, param4);
}

c_return_int_value* CellsGoFunctoinZZNS(const char * name, void* param1, void* param2) {
    if (!aspose_ptr_CellsGoFunctoinZZNS) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZNS");
        return (c_return_int_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZNS(name, param1, param2);
}

c_return_void_value* CellsGoFunctoinZZNT(const char * name, void* param1, int32_t param2, int32_t param3, int param4) {
    if (!aspose_ptr_CellsGoFunctoinZZNT) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZNT");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZNT(name, param1, param2, param3, param4);
}

c_return_ptr_value* CellsGoFunctoinZZNU(const char * name, void* param1, int32_t param2, int param3, bool param4, int32_t param5) {
    if (!aspose_ptr_CellsGoFunctoinZZNU) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZNU");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZNU(name, param1, param2, param3, param4, param5);
}

c_return_ptr_value* CellsGoFunctoinZZNV(const char * name, void* param1, int32_t param2, int param3, double param4, double param5) {
    if (!aspose_ptr_CellsGoFunctoinZZNV) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZNV");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZNV(name, param1, param2, param3, param4, param5);
}

c_return_ptr_value* CellsGoFunctoinZZNW(const char * name, void* param1, int param2, char* param3, char* param4) {
    if (!aspose_ptr_CellsGoFunctoinZZNW) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZNW");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZNW(name, param1, param2, param3, param4);
}

c_return_ptr_value* CellsGoFunctoinZZNX(const char * name, void* param1, int param2, void* param3, void* param4) {
    if (!aspose_ptr_CellsGoFunctoinZZNX) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZNX");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZNX(name, param1, param2, param3, param4);
}

c_return_void_value* CellsGoFunctoinZZNY(const char * name, void* param1, bool param2, bool param3, int32_t param4, int32_t param5) {
    if (!aspose_ptr_CellsGoFunctoinZZNY) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZNY");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZNY(name, param1, param2, param3, param4, param5);
}

c_return_void_value* CellsGoFunctoinZZOA(const char * name, void* param1, int param2, int32_t param3, int32_t param4) {
    if (!aspose_ptr_CellsGoFunctoinZZOA) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZOA");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZOA(name, param1, param2, param3, param4);
}

c_return_ptr_value* CellsGoFunctoinZZOB(const char * name, void* param1, int32_t param2, int32_t param3, int param4, bool param5, int32_t param6) {
    if (!aspose_ptr_CellsGoFunctoinZZOB) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZOB");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZOB(name, param1, param2, param3, param4, param5, param6);
}

c_return_ptr_value* CellsGoFunctoinZZOC(const char * name, void* param1, int32_t param2, int32_t param3, int param4, double param5, double param6) {
    if (!aspose_ptr_CellsGoFunctoinZZOC) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZOC");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZOC(name, param1, param2, param3, param4, param5, param6);
}

c_return_ptr_value* CellsGoFunctoinZZOD(const char * name, void* param1, int32_t param2, int param3, char* param4, char* param5) {
    if (!aspose_ptr_CellsGoFunctoinZZOD) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZOD");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZOD(name, param1, param2, param3, param4, param5);
}

c_return_ptr_value* CellsGoFunctoinZZOE(const char * name, void* param1, int32_t param2, int param3, void* param4, void* param5) {
    if (!aspose_ptr_CellsGoFunctoinZZOE) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZOE");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZOE(name, param1, param2, param3, param4, param5);
}

c_return_void_value* CellsGoFunctoinZZOF(const char * name, void* param1, int32_t param2, void* param3, int32_t param4) {
    if (!aspose_ptr_CellsGoFunctoinZZOF) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZOF");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZOF(name, param1, param2, param3, param4);
}

c_return_int_value* CellsGoFunctoinZZOG(const char * name, void* param1, int param2, void* param3) {
    if (!aspose_ptr_CellsGoFunctoinZZOG) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZOG");
        return (c_return_int_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZOG(name, param1, param2, param3);
}

c_return_void_value* CellsGoFunctoinZZOH(const char * name, void* param1, int32_t param2, int32_t param3, bool param4, int32_t param5, int32_t param6) {
    if (!aspose_ptr_CellsGoFunctoinZZOH) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZOH");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZOH(name, param1, param2, param3, param4, param5, param6);
}

c_return_void_value* CellsGoFunctoinZZOI(const char * name, void* param1, int param2, void* param3, int32_t param4, bool param5, int32_t param6) {
    if (!aspose_ptr_CellsGoFunctoinZZOI) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZOI");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZOI(name, param1, param2, param3, param4, param5, param6);
}

c_return_ptr_value* CellsGoFunctoinZZOJ(const char * name, void* param1, char* param2, char* param3, void* param4) {
    if (!aspose_ptr_CellsGoFunctoinZZOJ) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZOJ");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZOJ(name, param1, param2, param3, param4);
}

c_return_ptr_value* CellsGoFunctoinZZOK(const char * name, void* param1, char* param2, int32_t param3, int32_t param4) {
    if (!aspose_ptr_CellsGoFunctoinZZOK) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZOK");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZOK(name, param1, param2, param3, param4);
}

c_return_ptr_value* CellsGoFunctoinZZOL(const char * name, void* param1, char* param2, int32_t param3, int32_t param4, void* param5) {
    if (!aspose_ptr_CellsGoFunctoinZZOL) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZOL");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZOL(name, param1, param2, param3, param4, param5);
}

c_return_int_value* CellsGoFunctoinZZOM(const char * name, void* param1, void* param2, char* param3, char* param4) {
    if (!aspose_ptr_CellsGoFunctoinZZOM) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZOM");
        return (c_return_int_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZOM(name, param1, param2, param3, param4);
}

c_return_int_value* CellsGoFunctoinZZON(const char * name, void* param1, void* param2, int32_t param3, int32_t param4, char* param5) {
    if (!aspose_ptr_CellsGoFunctoinZZON) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZON");
        return (c_return_int_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZON(name, param1, param2, param3, param4, param5);
}

c_return_int_value* CellsGoFunctoinZZOO(const char * name, void* param1, void* param2, int32_t param3, bool param4, void* param5, char* param6, char* param7) {
    if (!aspose_ptr_CellsGoFunctoinZZOO) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZOO");
        return (c_return_int_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZOO(name, param1, param2, param3, param4, param5, param6, param7);
}

c_return_int_value* CellsGoFunctoinZZOP(const char * name, void* param1, void* param2, int32_t param3, bool param4, void* param5, int32_t param6, int32_t param7, char* param8) {
    if (!aspose_ptr_CellsGoFunctoinZZOP) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZOP");
        return (c_return_int_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZOP(name, param1, param2, param3, param4, param5, param6, param7, param8);
}

c_return_ptr_value* CellsGoFunctoinZZOQ(const char * name, void* param1, int param2, int32_t param3, int param4, int param5, bool param6, bool param7, void* param8) {
    if (!aspose_ptr_CellsGoFunctoinZZOQ) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZOQ");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZOQ(name, param1, param2, param3, param4, param5, param6, param7, param8);
}

c_return_float_value* CellsGoFunctoinZZOR(const char * name, void* param1, int param2) {
    if (!aspose_ptr_CellsGoFunctoinZZOR) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZOR");
        return (c_return_float_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZOR(name, param1, param2);
}

c_return_void_value* CellsGoFunctoinZZOS(const char * name, void* param1, void* param2, float param3, float param4, float param5, float param6) {
    if (!aspose_ptr_CellsGoFunctoinZZOS) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZOS");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZOS(name, param1, param2, param3, param4, param5, param6);
}

c_return_ptr_value* CellsGoFunctoinZZOT(const char * name, char* param1, float param2) {
    if (!aspose_ptr_CellsGoFunctoinZZOT) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZOT");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZOT(name, param1, param2);
}

c_return_ptr_value* CellsGoFunctoinZZOU(const char * name, void* param1, int32_t param2) {
    if (!aspose_ptr_CellsGoFunctoinZZOU) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZOU");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZOU(name, param1, param2);
}

c_return_ptr_value* CellsGoFunctoinZZOV(const char * name, void* param1, int32_t param2) {
    if (!aspose_ptr_CellsGoFunctoinZZOV) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZOV");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZOV(name, param1, param2);
}

c_return_int_value* CellsGoFunctoinZZOW(const char * name, void* param1, void* param2, int32_t param3, void* param4, int32_t param5) {
    if (!aspose_ptr_CellsGoFunctoinZZOW) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZOW");
        return (c_return_int_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZOW(name, param1, param2, param3, param4, param5);
}

c_return_ptr_value* CellsGoFunctoinZZOX(const char * name, void* param1, int32_t param2, char* param3, char* param4, void* param5) {
    if (!aspose_ptr_CellsGoFunctoinZZOX) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZOX");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZOX(name, param1, param2, param3, param4, param5);
}

c_return_ptr_value* CellsGoFunctoinZZOY(const char * name, char* param1, char* param2, char* param3, void* param4) {
    if (!aspose_ptr_CellsGoFunctoinZZOY) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZOY");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZOY(name, param1, param2, param3, param4);
}

c_return_ptr_value* CellsGoFunctoinZZPA(const char * name, bool param1, bool param2) {
    if (!aspose_ptr_CellsGoFunctoinZZPA) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZPA");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZPA(name, param1, param2);
}

c_return_void_value* CellsGoFunctoinZZPB(const char * name, void* param1, int32_t param2, int32_t param3, void* param4, bool param5) {
    if (!aspose_ptr_CellsGoFunctoinZZPB) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZPB");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZPB(name, param1, param2, param3, param4, param5);
}

c_return_void_value* CellsGoFunctoinZZPC(const char * name, void* param1, int32_t param2, int32_t param3, char* param4, bool param5) {
    if (!aspose_ptr_CellsGoFunctoinZZPC) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZPC");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZPC(name, param1, param2, param3, param4, param5);
}

c_return_int_value* CellsGoFunctoinZZPD(const char * name, void* param1, int32_t param2, int32_t param3, int32_t param4, int32_t param5, bool param6) {
    if (!aspose_ptr_CellsGoFunctoinZZPD) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZPD");
        return (c_return_int_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZPD(name, param1, param2, param3, param4, param5, param6);
}

c_return_int_value* CellsGoFunctoinZZPE(const char * name, void* param1, int32_t param2, int32_t param3, int param4, char* param5) {
    if (!aspose_ptr_CellsGoFunctoinZZPE) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZPE");
        return (c_return_int_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZPE(name, param1, param2, param3, param4, param5);
}

c_return_string_value* CellsGoFunctoinZZPF(const char * name, void* param1, int param2, char* param3) {
    if (!aspose_ptr_CellsGoFunctoinZZPF) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZPF");
        return (c_return_string_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZPF(name, param1, param2, param3);
}

c_return_int_value* CellsGoFunctoinZZPG(const char * name, void* param1, char* param2, bool param3, int param4, char* param5, int param6) {
    if (!aspose_ptr_CellsGoFunctoinZZPG) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZPG");
        return (c_return_int_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZPG(name, param1, param2, param3, param4, param5, param6);
}

c_return_int_value* CellsGoFunctoinZZPH(const char * name, void* param1, void* param2, int32_t param3, int32_t param4, int32_t param5) {
    if (!aspose_ptr_CellsGoFunctoinZZPH) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZPH");
        return (c_return_int_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZPH(name, param1, param2, param3, param4, param5);
}

c_return_int_value* CellsGoFunctoinZZPI(const char * name, void* param1, void* param2, char* param3, int32_t param4) {
    if (!aspose_ptr_CellsGoFunctoinZZPI) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZPI");
        return (c_return_int_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZPI(name, param1, param2, param3, param4);
}

c_return_int_value* CellsGoFunctoinZZPJ(const char * name, void* param1, void* param2, int32_t param3, int32_t param4, void* param5) {
    if (!aspose_ptr_CellsGoFunctoinZZPJ) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZPJ");
        return (c_return_int_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZPJ(name, param1, param2, param3, param4, param5);
}

c_return_int_value* CellsGoFunctoinZZPK(const char * name, void* param1, void* param2, char* param3, void* param4) {
    if (!aspose_ptr_CellsGoFunctoinZZPK) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZPK");
        return (c_return_int_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZPK(name, param1, param2, param3, param4);
}

c_return_int_value* CellsGoFunctoinZZPL(const char * name, void* param1, void* param2, int32_t param3, char* param4) {
    if (!aspose_ptr_CellsGoFunctoinZZPL) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZPL");
        return (c_return_int_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZPL(name, param1, param2, param3, param4);
}

c_return_int_value* CellsGoFunctoinZZPM(const char * name, void* param1, void* param2, void* param3, char* param4) {
    if (!aspose_ptr_CellsGoFunctoinZZPM) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZPM");
        return (c_return_int_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZPM(name, param1, param2, param3, param4);
}

c_return_int_value* CellsGoFunctoinZZPN(const char * name, void* param1, void* param2, void* param3, int32_t param4, int32_t param5) {
    if (!aspose_ptr_CellsGoFunctoinZZPN) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZPN");
        return (c_return_int_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZPN(name, param1, param2, param3, param4, param5);
}

c_return_void_value* CellsGoFunctoinZZPO(const char * name, void* param1, void* param2, void* param3, bool param4) {
    if (!aspose_ptr_CellsGoFunctoinZZPO) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZPO");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZPO(name, param1, param2, param3, param4);
}

c_return_void_value* CellsGoFunctoinZZPP(const char * name, void* param1, char* param2, void* param3, int32_t param4) {
    if (!aspose_ptr_CellsGoFunctoinZZPP) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZPP");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZPP(name, param1, param2, param3, param4);
}

c_return_int_value* CellsGoFunctoinZZPQ(const char * name, void* param1, char* param2, char* param3, void* param4, int32_t param5) {
    if (!aspose_ptr_CellsGoFunctoinZZPQ) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZPQ");
        return (c_return_int_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZPQ(name, param1, param2, param3, param4, param5);
}

c_return_int_value* CellsGoFunctoinZZPR(const char * name, void* param1, char* param2, char* param3, char* param4, char* param5) {
    if (!aspose_ptr_CellsGoFunctoinZZPR) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZPR");
        return (c_return_int_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZPR(name, param1, param2, param3, param4, param5);
}

c_return_int_value* CellsGoFunctoinZZPS(const char * name, void* param1, char* param2, bool param3, int32_t param4, int32_t param5) {
    if (!aspose_ptr_CellsGoFunctoinZZPS) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZPS");
        return (c_return_int_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZPS(name, param1, param2, param3, param4, param5);
}

c_return_ptr_value* CellsGoFunctoinZZPT(const char * name) {
    if (!aspose_ptr_CellsGoFunctoinZZPT) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZPT");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZPT(name);
}

c_return_int_value* CellsGoFunctoinZZPU(const char * name, void* param1) {
    if (!aspose_ptr_CellsGoFunctoinZZPU) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZPU");
        return (c_return_int_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZPU(name, param1);
}

c_return_void_value* CellsGoFunctoinZZPV(const char * name, void* param1, uint8_t param2) {
    if (!aspose_ptr_CellsGoFunctoinZZPV) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZPV");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZPV(name, param1, param2);
}

c_return_ptr_value* CellsGoFunctoinZZPW(const char * name, char* param1) {
    if (!aspose_ptr_CellsGoFunctoinZZPW) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZPW");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZPW(name, param1);
}

c_return_ptr_value* CellsGoFunctoinZZQA(const char * name, int64_t param1) {
    if (!aspose_ptr_CellsGoFunctoinZZQA) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZQA");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZQA(name, param1);
}

c_return_long_value* CellsGoFunctoinZZQC(const char * name, void* param1) {
    if (!aspose_ptr_CellsGoFunctoinZZQC) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZQC");
        return (c_return_long_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZQC(name, param1);
}

c_return_void_value* CellsGoFunctoinZZQD(const char * name, void* param1, int64_t param2) {
    if (!aspose_ptr_CellsGoFunctoinZZQD) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZQD");
        return (c_return_void_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZQD(name, param1, param2);
}

c_return_ptr_value* CellsGoFunctoinZZQE(const char * name, double param1) {
    if (!aspose_ptr_CellsGoFunctoinZZQE) {
        aspose_set_error("native function not initialized: CellsGoFunctoinZZQE");
        return (c_return_ptr_value*)0;
    }
    return aspose_ptr_CellsGoFunctoinZZQE(name, param1);
}

void Delete_CObject(const char* name, void* instance_ptr) {
    if (!aspose_ptr_Delete_CObject) {
        aspose_set_error("native function not initialized: Delete_CObject");
        return;
    }
    aspose_ptr_Delete_CObject(name, instance_ptr);
}

