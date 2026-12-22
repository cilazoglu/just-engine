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

bool watched_file_content_refresh(WatchedFile* watched_file) {
    if (!file_watcher_poll_changes(&watched_file->watcher, &watched_file->is_changed)) {
        return false;
    }

    if (watched_file->is_changed) {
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
    }

    return true;
}

bool watched_file_is_changed(WatchedFile* watched_file) {
    bool is_changed = watched_file->is_changed;
    watched_file->is_changed = false;
    return is_changed;
}
