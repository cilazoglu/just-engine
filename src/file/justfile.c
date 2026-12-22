#include <stdio.h>

#include "memory/memory.h"

#include "justfile.h"

bool file_watcher_poll_changes(FileWatcher* file_watcher, bool* set_changed) {
    FileAttributes new_file_attributes;
    if (!get_file_attributes(file_watcher->path.cstr, &new_file_attributes)) {
        return false;
    }

    *set_changed =
        new_file_attributes.size != file_watcher->file_attributes.size
        || 1 == compare_file_time(&new_file_attributes.last_write_time, &file_watcher->file_attributes.last_write_time);

    file_watcher->file_attributes = new_file_attributes;
    return true;
}

WatchedFile watched_file_new(String path) {
    WatchedFile wfile = {0};
    wfile.watcher.path = path;
    return wfile;
}

bool watched_file_init(WatchedFile* watched_file) {
    bool is_changed = false;
    bool success =
        watched_file_poll_changes(watched_file, &is_changed)
        & watched_file_refresh_content(watched_file);
    return success;
}

bool watched_file_poll_changes(WatchedFile* watched_file, bool* is_changed) {
    return file_watcher_poll_changes(&watched_file->watcher, is_changed);
}

bool watched_file_refresh_content(WatchedFile* watched_file) {
    FILE* file = fopen(watched_file->watcher.path.cstr, "rb");
    if (file == NULL) {
        return false;
    }

    usize file_size = watched_file->watcher.file_attributes.size;
    dynarray_reserve(watched_file->content, .bytes, file_size);
    watched_file->content.count = 0;
    
    size_t read_count = fread(watched_file->content.bytes, sizeof(byte), file_size, file);
    if (read_count < file_size) {
        if (feof(file)) {
            // OK: file end
        }
        else if (ferror(file)) {
            return false;
        }
    }

    watched_file->content.count = read_count;
    fclose(file);

    return true;
}
