#include <windows.h>
#include <stdio.h>

#include "justfilestat.h"

static unsigned long long get_file_size(unsigned long size_high, unsigned long size_low) {
    return ((unsigned long long)size_high << 32) | ((unsigned long long)size_low);
}

static FileTime into_file_time(FILETIME w_file_time) {
    return (FileTime) {
        .low_date_time = w_file_time.dwLowDateTime,
        .high_date_time = w_file_time.dwHighDateTime,
    };
}

/**
 * -1: First file time is earlier than second file time.
 *  0: First file time is equal to second file time.
 *  1: First file time is later than second file time.
 */
int compare_file_time(FileTime* file_time_1, FileTime* file_time_2) {
    return CompareFileTime((FILETIME*)file_time_1, (FILETIME*)file_time_2);
}

int get_file_attributes(char* path, FileAttributes* set_attributes) {
    WIN32_FILE_ATTRIBUTE_DATA data;
    BOOL success = GetFileAttributesExA(path, GetFileExInfoStandard, &data);
    printf("GetFileAttributesExA: %d\n", success);
    if (!success) {
        printf("Error: GetFileAttributesExA: %lu\n", GetLastError());
        return 0;
    }
    *set_attributes = (FileAttributes) {
        .size = get_file_size(data.nFileSizeHigh, data.nFileSizeLow),
        .creation_time = into_file_time(data.ftCreationTime),
        .last_access_time = into_file_time(data.ftLastAccessTime),
        .last_write_time = into_file_time(data.ftLastWriteTime),
    };
    return 1;
}
