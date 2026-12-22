#pragma once

#include "core.h"
#include "memory/juststring.h"

#include "justfilestat.h"

typedef struct {
    String path;
    FileAttributes file_attributes;
} FileWatcher;

bool file_watcher_poll_changes(FileWatcher* file_watcher, bool* set_changed);

typedef struct {
    usize count;
    usize capacity;
    byte* bytes;
} FileContent;

typedef struct {
    FileWatcher watcher;
    FileContent content;
} WatchedFile;

WatchedFile watched_file_new(String path);
bool watched_file_init(WatchedFile* watched_file);

bool watched_file_poll_changes(WatchedFile* watched_file, bool* is_changed);
bool watched_file_refresh_content(WatchedFile* watched_file);

