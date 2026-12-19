#pragma once

typedef struct {
    unsigned int low_date_time;
    unsigned int high_date_time;
} FileTime;

/**
 * -1: First file time is earlier than second file time.
 *  0: First file time is equal to second file time.
 *  1: First file time is later than second file time.
 */
int compare_file_time(FileTime* file_time_1, FileTime* file_time_2);

typedef struct {
    unsigned long long size;
    FileTime creation_time;
    FileTime last_write_time;
    FileTime last_access_time;
} FileAttributes;

int get_file_attributes(char* path, FileAttributes* attributes);
