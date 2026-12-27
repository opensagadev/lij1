// nu2api/platform_files.cpp: from saga-pc's file of that name (tools/mapping/port.py).
#include "nu2api/pc_options.h"
#include <shlobj.h>
#include <stdio.h>
#include <string.h>
// GLOBAL: LEGOINDY 0x009cc870
char PcUserFolder[260] = {};

// FUNCTION: LEGOINDY 0x0051f740
extern "C" char *PcGetUserFolder(const char *unused_company, const char *unused_product) {
    i32 folder = CSIDL_LOCAL_APPDATA;
    if (PcUsePersonalFolder) {
        folder = CSIDL_PERSONAL;
    }
    HRESULT result = SHGetFolderPathA(NULL, folder, NULL, 0, PcUserFolder);
    if (FAILED(result)) {
        return NULL;
    }
    return PcUserFolder;
}

// GLOBAL: LEGOINDY 0x00921b08
const char *PcCompanyName = "TTales";
// GLOBAL: LEGOINDY 0x00921b0c
const char *PcProductName = "GameTitle";

// FUNCTION: LEGOINDY 0x0051f780
extern "C" i32 PcReadUserFile(const char *name, const char *prefix, i32 use_user_folder, void *buffer, i32 size) {
    char path[256];
    if (use_user_folder == 1) {
        strcpy(path, PcGetUserFolder(PcCompanyName, PcProductName));
        strcat(path, "\\");
        strcat(path, PcCompanyName);
        strcat(path, "\\");
        strcat(path, PcProductName);
        strcat(path, "\\");
        strcat(path, prefix);
    } else {
        strcpy(path, prefix);
    }
    strcat(path, name);
    FILE *file = fopen(path, "rb");
    if (!file) {
        return 0;
    }
    fread(buffer, size, 1, file);
    fclose(file);
    return 1;
}

// FUNCTION: LEGOINDY 0x0051f9b0
extern "C" i32 PcWriteUserFile(const char *name, const char *prefix, i32 use_user_folder, const void *buffer, i32 size) {
    char path[256];
    if (use_user_folder == 1) {
        strcpy(path, PcGetUserFolder(PcCompanyName, PcProductName));
        strcat(path, "\\");
        strcat(path, PcCompanyName);
        strcat(path, "\\");
        strcat(path, PcProductName);
        strcat(path, "\\");
        strcat(path, prefix);
    } else {
        strcpy(path, prefix);
    }
    strcat(path, name);
    FILE *file = fopen(path, "wb");
    if (!file) {
        return 0;
    }
    fwrite(buffer, size, 1, file);
    fclose(file);
    return 1;
}

// GLOBAL: LEGOINDY 0x009cca78
char PcFileDirectory[128] = {};
// GLOBAL: LEGOINDY 0x009cc978
char PcFilePath[128] = {};

// FUNCTION: LEGOINDY 0x0051fbe0
extern "C" void PCOptionsBuildFolder(char *destination) {
    i32 folder = CSIDL_LOCAL_APPDATA;
    if (PcUsePersonalFolder != 0) {
        folder = CSIDL_PERSONAL;
    }
    HRESULT result = SHGetFolderPathA(NULL, folder, NULL, 0, PcUserFolder);
    const char *source = result < 0 ? NULL : PcUserFolder;
    // MATCH-EXCEPTION: copied by hand; the original walks both pointers, which the strcpy intrinsic never emits
    char *target = destination;
    char c;
    do {
        c = *source++;
        *target++ = c;
    } while (c != 0);
    strcat(destination, "\\");
    strcat(destination, PcCompanyName);
    strcat(destination, "\\");
    strcat(destination, PcProductName);
    DWORD attributes = GetFileAttributesA(destination);
    strcat(destination, "\\");
    if (attributes == INVALID_FILE_ATTRIBUTES) {
        SHCreateDirectoryExA(NULL, destination, NULL);
    }
}

// FUNCTION: LEGOINDY 0x0051fd00
extern "C" FILE *PcOpenPlatformFile(const char *name, const char *prefix, i32 use_user_folder, const char *mode) {
    if (use_user_folder == 1) {
        strcpy(PcFileDirectory, PcGetUserFolder(PcCompanyName, PcProductName));
        strcat(PcFileDirectory, "\\");
        strcat(PcFileDirectory, PcCompanyName);
        strcat(PcFileDirectory, "\\");
        strcat(PcFileDirectory, PcProductName);
        strcat(PcFileDirectory, "\\");
        strcat(PcFileDirectory, prefix);
    } else {
        strcpy(PcFileDirectory, prefix);
    }
    strcpy(PcFilePath, PcFileDirectory);
    strcat(PcFilePath, name);
    FILE *file = fopen(PcFilePath, mode);
    if (!file) {
        strcpy(PcFileDirectory, PcGetUserFolder(PcCompanyName, PcProductName));
        strcat(PcFileDirectory, "\\");
        strcat(PcFileDirectory, PcCompanyName);
        CreateDirectoryA(PcFileDirectory, NULL);
        strcat(PcFileDirectory, "\\");
        strcat(PcFileDirectory, PcProductName);
        CreateDirectoryA(PcFileDirectory, NULL);
        strcat(PcFileDirectory, "\\");
        strcat(PcFileDirectory, prefix);
        CreateDirectoryA(PcFileDirectory, NULL);
        file = fopen(PcFilePath, mode);
    }
    return file;
}
