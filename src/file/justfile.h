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
    bool is_changed;
} WatchedFile;

bool watched_file_content_refresh(WatchedFile* watched_file);
bool watched_file_is_changed(WatchedFile* watched_file);
