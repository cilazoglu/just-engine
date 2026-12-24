
#include "justcstd.h"
#include "memory/memory.h"

#include "memory/juststring.h"

// char

bool char_is_eof(char ch) {
    return ch == '\0';
}

bool char_is_whitespace(char ch) {
    return ch == ' '
        || ch == '\t'
        || ch == '\r'
        || ch == '\n'
        || ch == '\v'
        || ch == '\f';
}

bool char_is_word(char ch) {
    return (ch >= 'a' && ch <= 'z')
        || (ch >= 'A' && ch <= 'Z')
        || (ch >= '0' && ch <= '9')
        || ch == '_';
}

// cstr

usize cstr_length(const char* cstr) {
    usize i = 0;
    while (cstr[i] != '\0') i++;
    return i;
}

char* cstr_nclone(const char* cstr, usize count) {
    char* cstr_clone = std_malloc(count + 1);
    std_memcpy(cstr_clone, cstr, count);
    cstr_clone[count] = '\0';
    return cstr_clone;
}

char* cstr_clone(const char* cstr) {
    return cstr_nclone(cstr, cstr_length(cstr));
}

char* cstr_nclone_in(Allocator allocator, const char* cstr, usize count) {
    char* cstr_clone = just_alloc_array(allocator, char, count + 1);
    std_memcpy(cstr_clone, cstr, count);
    cstr_clone[count] = '\0';
    return cstr_clone;
}

char* cstr_clone_in(Allocator allocator, const char* cstr) {
    return cstr_nclone_in(allocator, cstr, cstr_length(cstr));
}

bool cstr_equals(const char* cstr1, const char* cstr2) {
    return std_strcmp(cstr1, cstr2) == 0;
}

// String

String string_new() {
    return (String) {0};
}

String string_with_capacity(usize capacity) {
    String s = string_new();
    dynarray_reserve(s, .str, capacity);
    return s;
}

String string_from_cstr(const char* cstr) {
    if (cstr == NULL) {
        return string_new();
    }
    usize count = cstr_length(cstr);
    return (String) {
        .count = count,
        .capacity = count,
        .str = cstr_nclone(cstr, count),
    };
}

String string_from_view(StringView string_view) {
    if (string_view.count == 0) {
        return string_new();
    }
    String string = string_with_capacity(string_view.count + 1);
    std_memcpy(string.str, string_view.str, string_view.count);
    string.count = string_view.count;
    string.str[string.count] = '\0';
    return string;
}

String clone_string(String string) {
    return (String) {
        .count = string.count,
        .capacity = string.count,
        .str = cstr_nclone(string.cstr, string.count),
    };
}

String string_new_in(Allocator allocator) {
    String s = {0};
    s.allocator = allocator;
    return s;
}

String string_with_capacity_in(Allocator allocator, usize capacity) {
    String s = string_new_in(allocator);
    dynarray_reserve_in(s, .str, capacity);
    return s;
}

String string_from_cstr_in(Allocator allocator, const char* cstr) {
    if (cstr == NULL) {
        return string_new_in(allocator);
    }
    usize count = cstr_length(cstr);
    return (String) {
        .allocator = allocator,
        .count = count,
        .capacity = count,
        .str = cstr_nclone_in(allocator, cstr, count),
    };
}

String string_from_view_in(Allocator allocator, StringView string_view) {
    if (string_view.count == 0) {
        return string_new_in(allocator);
    }
    String string = string_with_capacity_in(allocator, string_view.count + 1);
    std_memcpy(string.str, string_view.str, string_view.count);
    string.count = string_view.count;
    string.str[string.count] = '\0';
    return string;
}

String clone_string_in(Allocator allocator, String string) {
    return (String) {
        .allocator = allocator,
        .count = string.count,
        .capacity = string.count,
        .str = cstr_nclone_in(allocator, string.cstr, string.count),
    };
}

void string_reserve(String* string, usize reserve_count) {
    if (string->allocator.vtable_ptr) {
        dynarray_reserve_in(*string, .str, reserve_count);
    }
    else {
        dynarray_reserve(*string, .str, reserve_count);
    }
}

void clear_string(String* string) {
    if (string->count > 0) {
        string->str[0] = '\0';
        string->count = 0;
    }
}

void free_string(String string) {
    if (string.allocator.vtable_ptr) {
        just_free(string.allocator, string.str);
    }
    else {
        std_free(string.str);
    }
}

StringView cstrn_as_view(char* cstr, usize count) {
    return (StringView) {
        .count = count,
        .str = cstr,
    };
}

StringView cstr_as_view(char* cstr) {
    return cstrn_as_view(cstr, cstr_length(cstr));
}

bool ss_equals(String s1, String s2) {
    if (s1.count != s2.count) {
        return false;
    }
    return std_memcmp(s1.str, s2.str, s1.count) == 0;
}
bool scs_equals(String s, char* cs) {
    usize cs_count = cstr_length(cs);
    if (s.count != cs_count) {
        return false;
    }
    return std_memcmp(s.str, cs, s.count) == 0;
}
bool ssv_equals(String s, StringView sv) {
    if (s.count != sv.count) {
        return false;
    }
    return std_memcmp(s.str, sv.str, s.count) == 0;
}
bool svsv_equals(StringView sv1, StringView sv2) {
    if (sv1.count != sv2.count) {
        return false;
    }
    return std_memcmp(sv1.str, sv2.str, sv1.count) == 0;
}
bool svcs_equals(StringView sv, char* cs) {
    usize cs_count = cstr_length(cs);
    if (sv.count != cs_count) {
        return false;
    }
    return std_memcmp(sv.str, cs, sv.count) == 0;
}

bool sv_parse_uint64(StringView sv, uint64* out) {
    uint64 num = 0;
    uint64 factor = 1;
    for (int64 i = sv.count-1; i >= 0; i--) {
        uint64 digit = sv.str[i] - '0';
        if (digit < 0 || 9 < digit) {
            return false;
        }
        num += digit * factor;
        factor *= 10;
    }
    *out = num;
    return true;
}

bool sv_parse_int64(StringView sv, int64* out) {
    int64 neg_factor = 1;
    int64 num = 0;
    uint64 factor = 1;

    int64 i;
    for (i = sv.count-1; i >= 0; i--) {
        if (sv.str[i] == '-') {
            neg_factor *= -1;
        }
        else {
            break;
        }
    }
    for (; i >= 0; i--) {
        uint64 digit = sv.str[i] - '0';
        if (digit < 0 || 9 < digit) {
            return false;
        }
        num += digit * factor;
        factor *= 10;
    }
    *out = num;
    return true;
}

void string_push_char(String* string, char ch) {
    string_reserve(string, 1+1);
    string->str[string->count] = ch;
    string->count++;
    string->str[string->count] = '\0';
}

static inline void string_nappend_cstr_capacity_unchecked(String* string, char* cstr, usize count) {
    std_memcpy(string->str + string->count, cstr, count);
    string->count += count;
    string->str[string->count] = '\0';
}

void string_nappend_cstr(String* string, char* cstr, usize count) {
    string_reserve(string, count+1);
    string_nappend_cstr_capacity_unchecked(string, cstr, count);
}

void string_append_cstr(String* string, char* cstr) {
    string_nappend_cstr(string, cstr, cstr_length(cstr));
}

void string_append_sv(String* string, StringView sv) {
    string_nappend_cstr(string, sv.str, sv.count);
}

String new_string_merged(String s1, String s2) {
    String s = string_with_capacity(s1.count + s2.count + 1);
    string_nappend_cstr_capacity_unchecked(&s, s1.str, s1.count);
    string_nappend_cstr_capacity_unchecked(&s, s2.str, s2.count);
    return s;
}

StringView string_as_view(String string) {
    return (StringView) {
        .count = string.count,
        .str = string.str,
    };
}

StringView string_slice_view(String string, usize start, usize count) {
    return (StringView) {
        .count = count,
        .str = string.str + start,
    };
}

StringView string_view_slice_view(StringView string_view, usize start, usize count) {
    return (StringView) {
        .count = count,
        .str = string_view.str + start,
    };
}

StringView string_view_chop_start(StringView string_view, usize count) {
    return (StringView) {
        .count = (count <= string_view.count) ? string_view.count - count : 0,
        .str = string_view.str + count,
    };
}

StringView string_view_chop_end(StringView string_view, usize count) {
    return (StringView) {
        .count = (count <= string_view.count) ? string_view.count - count : 0,
        .str = string_view.str,
    };
}

bool string_find_first(String string, char ch, usize* index) {
    for (usize i = 0; i < string.count; i++) {
        if (string.str[i] == ch) {
            *index = i;
            return true;
        }
    }
    return false;
}

bool string_find_last(String string, char ch, usize* index) {
    for (usize i = string.count - 1; i >= 1; i--) {
        if (string.str[i] == ch) {
            *index = i;
            return true;
        }
    }
    if (string.str[0] == ch) {
        *index = 0;
        return false;
    }
    return false;
}

bool string_view_find_first(StringView string_view, char ch, usize* index) {
    for (usize i = 0; i < string_view.count; i++) {
        if (string_view.str[i] == ch) {
            *index = i;
            return true;
        }
    }
    return false;
}

bool string_view_find_last(StringView string_view, char ch, usize* index) {
    for (usize i = string_view.count - 1; i >= 1; i--) {
        if (string_view.str[i] == ch) {
            *index = i;
            return true;
        }
    }
    if (string_view.str[0] == ch) {
        *index = 0;
        return false;
    }
    return false;
}

StringViewPair string_split_at(String string, usize index) {
    return (StringViewPair) {
        .first = string_slice_view(string, 0, index),
        .second = string_slice_view(string, index, string.count - index),
    };
}

StringViewPair string_split_on_first(String string, char ch) {
    usize index;
    if (string_find_first(string, ch, &index)) {
        StringViewPair split = string_split_at(string, index);
        printf("split.second before: ");
        println_string_view(split.second);
        split.second = string_view_chop_start(split.second, 1);
        printf("split.second after: ");
        println_string_view(split.second);
        return split;
    }
    else {
        return string_split_at(string, string.count);
    }
}

StringViewPair string_split_on_last(String string, char ch) {
    usize index;
    if (string_find_last(string, ch, &index)) {
        StringViewPair split = string_split_at(string, index);
        split.second = string_view_chop_start(split.second, 1);
        return split;
    }
    else {
        return string_split_at(string, string.count);
    }
}

StringViewPair string_view_split_at(StringView string_view, usize index) {
    return (StringViewPair) {
        .first = string_view_slice_view(string_view, 0, index),
        .second = string_view_slice_view(string_view, index, string_view.count - index),
    };
}

StringViewPair string_view_split_on_first(StringView string_view, char ch) {
    usize index;
    if (string_view_find_first(string_view, ch, &index)) {
        StringViewPair split = string_view_split_at(string_view, index);
        split.second = string_view_chop_start(split.second, 1);
        return split;
    }
    else {
        return string_view_split_at(string_view, string_view.count);
    }
}

StringViewPair string_view_split_on_last(StringView string_view, char ch) {
    usize index;
    if (string_view_find_last(string_view, ch, &index)) {
        StringViewPair split = string_view_split_at(string_view, index);
        split.second = string_view_chop_start(split.second, 1);
        return split;
    }
    else {
        return string_view_split_at(string_view, string_view.count);
    }
}

bool string_contains_sv(String string, StringView string_view) {
    return string_view_contains_sv(string_as_view(string), string_view);
}
bool string_contains_cstr(String string, char* cstr) {
    return string_view_contains_cstr(string_as_view(string), cstr);
}
bool string_view_contains_sv(StringView sv_base, StringView sv_check) {
    for (usize i = 0; i < sv_base.count; i++) {
        if (sv_base.count - i < sv_check.count) {
            return false;
        }
        StringView check = string_view_slice_view(sv_base, i, sv_check.count);
        if (svsv_equals(sv_check, check)) {
            return true;
        }
    }
    return false;
}
bool string_view_contains_cstr(StringView string_view, char* cstr) {
    StringView cstr_view = cstr_as_view(cstr);
    return string_view_contains_sv(string_view, cstr_view);
}

bool string_starts_with_sv(String string, StringView string_view) {
    return string_view_starts_with_sv(string_as_view(string), string_view);
}
bool string_starts_with_cstr(String string, char* cstr) {
    return string_view_starts_with_cstr(string_as_view(string), cstr);
}
bool string_view_starts_with_sv(StringView sv_base, StringView sv_check) {
    if (sv_base.count < sv_check.count) {
        return false;
    }
    StringView check = string_view_slice_view(sv_base, 0, sv_check.count);
    return svsv_equals(sv_check, check);
}
bool string_view_starts_with_cstr(StringView string_view, char* cstr) {
    StringView cstr_view = cstr_as_view(cstr);
    return string_view_starts_with_sv(string_view, cstr_view);
}

bool string_ends_with_sv(String string, StringView string_view) {
    return string_view_ends_with_sv(string_as_view(string), string_view);
}
bool string_ends_with_cstr(String string, char* cstr) {
    return string_view_ends_with_cstr(string_as_view(string), cstr);
}
bool string_view_ends_with_sv(StringView sv_base, StringView sv_check) {
    if (sv_base.count < sv_check.count) {
        return false;
    }
    usize start = sv_base.count - sv_check.count;
    StringView check = string_view_slice_view(sv_base, start, sv_check.count);
    return svsv_equals(sv_check, check);
}
bool string_view_ends_with_cstr(StringView string_view, char* cstr) {
    StringView cstr_view = cstr_as_view(cstr);
    return string_view_ends_with_sv(string_view, cstr_view);
}

StringView string_view_trimmed(StringView string_view) {
    int64 start = 0;
    for (int64 i = 0; i < string_view.count; i++) {
        if (!char_is_whitespace(string_view.str[i])) {
            start = i;
            break;
        }
    }

    int64 end = -1;
    for (int64 i = string_view.count - 1; i >= 0; i--) {
        if (!char_is_whitespace(string_view.str[i])) {
            end = i;
            break;
        }
    }

    return string_view_slice_view(string_view, start, end - start + 1);
}

void string_view_replace_all(StringView string_view, char find, char replace) {
    for (usize i = 0; i < string_view.count; i++) {
        char* sv_ch = &string_view.str[i];
        if (*sv_ch == find) {
            *sv_ch = replace;
        }
    }
}

void string_replace_all(String string, char find, char replace) {
    string_view_replace_all(string_as_view(string), find, replace);
}

// TODO: handle allocator
void string_replace_substring_all(String* string, StringView find_str, StringView replace_str) {
    if (!string || !string->str || find_str.count == 0 || find_str.count > string->count) {
        return;
    }

    // 1. Count non-overlapping left-to-right occurrences
    usize occurrences = 0;
    usize i = 0;
    while (i <= string->count - find_str.count) {
        if (std_memcmp(string->str + i, find_str.str, find_str.count) == 0) {
            occurrences++;
            i += find_str.count;
        } else {
            i++;
        }
    }

    if (occurrences == 0) {
        return;
    }

    // 2. Same length: overwrite in-place (count and trailing '\0' remain unchanged)
    if (find_str.count == replace_str.count) {
        usize pos = 0;
        while (pos <= string->count - find_str.count) {
            if (std_memcmp(string->str + pos, find_str.str, find_str.count) == 0) {
                if (replace_str.count > 0) {
                    std_memcpy(string->str + pos, replace_str.str, replace_str.count);
                }
                pos += find_str.count;
            } else {
                pos++;
            }
        }
        return;
    }

    // 3. Replacement is shorter: single forward pass in-place
    if (replace_str.count < find_str.count) {
        usize read_pos = 0;
        usize write_pos = 0;

        while (read_pos <= string->count - find_str.count) {
            if (std_memcmp(string->str + read_pos, find_str.str, find_str.count) == 0) {
                if (replace_str.count > 0) {
                    std_memcpy(string->str + write_pos, replace_str.str, replace_str.count);
                }
                write_pos += replace_str.count;
                read_pos += find_str.count;
            } else {
                string->str[write_pos++] = string->str[read_pos++];
            }
        }

        usize tail = string->count - read_pos;
        if (tail > 0) {
            std_memmove(string->str + write_pos, string->str + read_pos, tail);
            write_pos += tail;
        }

        string->count = write_pos;
        string->str[string->count] = '\0';
        return;
    }

    // 4. Replacement is longer: ensure capacity for new_count + 1 ('\0')
    usize diff = replace_str.count - find_str.count;
    usize new_count = string->count + occurrences * diff;
    usize required_cap = new_count + 1;

    if (required_cap > string->capacity) {
        usize new_cap = string->capacity ? string->capacity : 16;
        while (new_cap < required_cap) {
            new_cap *= 2;
        }
        char* new_buf = std_realloc(string->str, new_cap);
        if (!new_buf) {
            return; // Allocation failed; original string and its '\0' remain intact
        }
        string->str = new_buf;
        string->capacity = new_cap;
    }

    // Build expanded string cleanly from left to right
    char* out = std_malloc(new_count);
    if (!out) {
        return;
    }

    usize read_pos = 0;
    usize write_pos = 0;
    while (read_pos <= string->count - find_str.count) {
        if (std_memcmp(string->str + read_pos, find_str.str, find_str.count) == 0) {
            std_memcpy(out + write_pos, replace_str.str, replace_str.count);
            write_pos += replace_str.count;
            read_pos += find_str.count;
        } else {
            out[write_pos++] = string->str[read_pos++];
        }
    }

    usize tail = string->count - read_pos;
    if (tail > 0) {
        std_memcpy(out + write_pos, string->str + read_pos, tail);
    }

    std_memcpy(string->str, out, new_count);
    std_free(out);

    string->count = new_count;
    string->str[string->count] = '\0';
}

void print_string_view(StringView string_view) {
    for (usize i = 0; i < string_view.count; i++) {
        printf("%c", string_view.str[i]);
    }
}

void println_string_view(StringView string_view) {
    print_string_view(string_view);
    printf("\n");
}

void print_string(String string) {
    print_string_view(string_as_view(string));
}

void println_string(String string) {
    println_string_view(string_as_view(string));
}

// String Iterators

StringWordsIter string_view_iter_words(StringView string_view) {
    return (StringWordsIter) {
        .cursor = string_view,
    };
}

StringWordsIter string_iter_words(String string) {
    return string_view_iter_words(string_as_view(string));
}

bool next_word(StringWordsIter* words_iter, StringView* word_out) {
    for (
        ;
        words_iter->cursor.count > 0 && char_is_whitespace(words_iter->cursor.str[0]);
        words_iter->cursor.count--, words_iter->cursor.str++
    );

    if (words_iter->cursor.count == 0) {
        return false;
    }

    usize i;
    for (
        i = 0;
        i < words_iter->cursor.count && !char_is_whitespace(words_iter->cursor.str[i]);
        i++
    );

    *word_out = string_view_slice_view(words_iter->cursor, 0, i);

    return true;
}

StringDelimIter string_view_iter_delim(StringView string_view, char delim) {
    return (StringDelimIter) {
        .delim = delim,
        .cursor = string_view,
    };
}

StringDelimIter string_iter_delim(String string, char delim) {
    return string_view_iter_delim(string_as_view(string), delim);
}

bool delim_iter_next_item(StringDelimIter* delim_iter, StringView* item_out) {
    if (delim_iter->cursor.count == 0) {
        return false;
    }

    char delim = delim_iter->delim;
    usize i;
    for (
        i = 0;
        i < delim_iter->cursor.count && delim_iter->cursor.str[i] != delim;
        i++
    );

    *item_out = string_view_slice_view(delim_iter->cursor, 0, i);
    delim_iter->cursor = string_view_chop_start(delim_iter->cursor, i);

    return true;
}

StringVarDelimIter string_view_iter_delim_var(StringView string_view) {
    return (StringVarDelimIter) {
        .cursor = string_view,
    };
}

StringVarDelimIter string_iter_delim_var(String string) {
    return string_view_iter_delim_var(string_as_view(string));
}

bool next_item_until_delim(StringVarDelimIter* delim_iter, char delim, StringView* item_out) {
    if (delim_iter->cursor.count == 0) {
        return false;
    }

    usize i;
    for (
        i = 0;
        i < delim_iter->cursor.count && delim_iter->cursor.str[i] != delim;
        i++
    );

    *item_out = string_view_slice_view(delim_iter->cursor, 0, i);
    delim_iter->cursor = string_view_chop_start(delim_iter->cursor, i);

    return true;
}

StringToken* string_tokens_from_static(StaticStringToken* static_tokens, usize count) {
    StringToken* tokens = std_malloc(sizeof(StringToken) * count);
    for (usize i = 0; i < count; i++) {
        tokens[i] = (StringToken) {
            .id = static_tokens[i].id,
            .token = string_from_cstr(static_tokens[i].token),
        };
    }
    return tokens;
}

StringTokensIter string_view_iter_tokens(StringView string_view, StringToken* tokens, usize token_count) {
    return (StringTokensIter) {
        .original = string_view,
        .cursor = string_view,
        .token_count = token_count,
        .tokens = tokens,
    };
}

StringTokensIter string_iter_tokens(String string, StringToken* tokens, usize token_count) {
    return string_view_iter_tokens(string_as_view(string), tokens, token_count);
}

void free_tokens_iter(StringTokensIter* tokens_iter) {
    for (usize i = 0; i < tokens_iter->token_count; i++) {
        free_string(tokens_iter->tokens[i].token);
    }
}

static bool respects_word_boundaries(StringView original, StringView cursor, StringView candidate) {
    if (candidate.count == 0) {
        return false;
    }

    /* Left boundary: if the token starts with a word char, the preceding char
     * in the original input cannot also be a word char. */
    if (char_is_word(candidate.str[0]) && cursor.str > original.str) {
        char prev = cursor.str[-1];
        if (char_is_word(prev)) {
            return false;
        }
    }

    /* Right boundary: if the token ends with a word char, the following char
     * cannot also be a word char. */
    if (char_is_word(candidate.str[candidate.count - 1]) && cursor.count > candidate.count) {
        char next = cursor.str[candidate.count];
        if (char_is_word(next)) {
            return false;
        }
    }

    return true;
}

bool next_token_peekable(StringTokensIter* tokens_iter, StringTokenOut* token_out, bool peek) {
    if (!tokens_iter || !token_out) {
        return false;
    }

    StringView cursor = tokens_iter->cursor;

    // skip whitespace
    while (cursor.count > 0 && cursor.str && char_is_whitespace(cursor.str[0])) {
        cursor.str += 1;
        cursor.count -= 1;
    }

    if (!peek) {
        tokens_iter->cursor = cursor;
    }

    if (cursor.count == 0 || !cursor.str) {
        return false;
    }

    const StringToken* best_match = NULL;

    for (usize i = 0; i < tokens_iter->token_count; i++) {
        const StringToken* candidate = &tokens_iter->tokens[i];
        StringView candidate_token_sv = string_as_view(candidate->token);
        if (!string_view_starts_with_sv(cursor, candidate_token_sv)) {
            continue;
        }
        if (!respects_word_boundaries(tokens_iter->original, cursor, candidate_token_sv)) {
            continue;
        }

        if (!best_match || candidate->token.count > best_match->token.count) {
            best_match = candidate;
        }
    }

    if (best_match) {
        usize len = best_match->token.count;
        token_out->id = (int64)best_match->id;
        token_out->free_word = false;
        token_out->token = (StringView){
            .count = len,
            .str = cursor.str,
        };

        if (!peek) {
            tokens_iter->cursor.str += len;
            tokens_iter->cursor.count -= len;
        }
        return true;
    }

    /* Fallback: consume a contiguous word/field name if present, else 1 byte */
    usize len = 1;
    if (char_is_word(cursor.str[0])) {
        while (len < cursor.count && char_is_word(cursor.str[len])) {
            len++;
        }
    }

    token_out->id = -1;
    token_out->free_word = true;
    token_out->token = (StringView){
        .count = len,
        .str = cursor.str,
    };

    if (!peek) {
        tokens_iter->cursor.str += len;
        tokens_iter->cursor.count -= len;
    }
    return true;
}

bool old__next_token_peekable(StringTokensIter* tokens_iter, StringTokenOut* token_out, bool peek) {
    StringView start = tokens_iter->cursor;

    usize word_start_inc = 0;
    usize word_end_exc = 0;
    bool in_word = false;
    bool word_found = false;
    
    while (tokens_iter->cursor.count > 0) {
        char ch = *tokens_iter->cursor.str;
        // printf("%c", ch);
        usize i = (usize)tokens_iter->cursor.str - (usize)start.str;
        if (in_word) {
            if (char_is_whitespace(ch)) {
                word_end_exc = i;
                in_word = false;
                *token_out = (StringTokenOut) {
                    .id = -1,
                    .free_word = true,
                    .token = string_view_slice_view(start, word_start_inc, word_end_exc - word_start_inc),
                };
                // JUST_DEV_MARK();
                // JUST_LOG_INFO("%p [%llu (%llu)]\n", start, word_start_inc, word_end_exc - word_start_inc);
                // JUST_LOG_INFO("%d: <%p><%llu> \n", token_out->id, token_out->token.str, token_out->token.count);
                // print_string_view(token_out->token);
                // printf("\n");
                goto END_FOUND;
            }
        }
        else { // if (!in_word) {
            if (!char_is_whitespace(ch)) {
                word_start_inc = i;
                in_word = true;
            }
        }

        for (uint32 token_i = 0; token_i < tokens_iter->token_count; token_i++) {
            StringToken token = tokens_iter->tokens[token_i];
            usize token_len = token.token.count;
            if (token_len <= tokens_iter->cursor.count) {
                StringViewPair split = string_view_split_at(tokens_iter->cursor, token_len);
                // printf("check: ");
                // print_string(token.token);
                // printf(" - ");
                // print_string_view(split.first);
                // printf("\n");
                if (ssv_equals(token.token, split.first)) {
                    StringView prefix = string_view_slice_view(start, 0, start.count - tokens_iter->cursor.count);
                    StringView trimmed = string_view_trimmed(prefix);
                    // print_string(token.token);
                    // printf("\n");
                    // print_string_view(prefix);
                    // printf("\n");
                    // print_string_view(trimmed);
                    // printf("\n");
                    if (trimmed.count > 0) {
                        *token_out = (StringTokenOut) {
                            .id = -1,
                            .free_word = true,
                            .token = trimmed,
                        };
                        // JUST_DEV_MARK();
                        goto END_FOUND;
                    }

                    tokens_iter->cursor = split.second;
                    *token_out = (StringTokenOut) {
                        .id = token.id,
                        .free_word = false,
                        .token = string_as_view(token.token),
                    };
                    // JUST_DEV_MARK();
                    goto END_FOUND;
                }
            }
        }

        tokens_iter->cursor.count--;
        tokens_iter->cursor.str++;
    }

    usize i = (usize)tokens_iter->cursor.str - (usize)start.str;
    if (in_word) {
        word_end_exc = i;
        *token_out = (StringTokenOut) {
            .id = -1,
            .free_word = true,
            .token = string_view_slice_view(start, word_start_inc, word_end_exc - word_start_inc),
        };
        // JUST_DEV_MARK();
        goto END_FOUND;
    }

    if (peek) {
        tokens_iter->cursor = start;
    }
    return false;

    END_FOUND:
    if (peek) {
        tokens_iter->cursor = start;
    }
    return true;
}

bool next_token(StringTokensIter* tokens_iter, StringTokenOut* token_out) {
    return next_token_peekable(tokens_iter, token_out, false);
}

bool peek_token(StringTokensIter* tokens_iter, StringTokenOut* token_out) {
    return next_token_peekable(tokens_iter, token_out, true);
}

// StringBuilder

StringBuilder string_builder_new() {
    return (StringBuilder) {0};
}

StringBuilder string_builder_new_in(Allocator allocator) {
    StringBuilder sb = string_builder_new();
    sb.allocator = allocator;
    return sb;
}

String build_string(StringBuilder* builder) {
    usize total_count = builder->total_count;

    char* str;
    if (ALLOCATOR_IS_NULL(builder->allocator)) {
        str = std_malloc(total_count + 1);
    }
    else {
        str = just_alloc_array(builder->allocator, char, total_count+1);
    }
    str[total_count] = '\0';

    char* str_cursor = str;
    StringBuilderNode* node = builder->head;
    StringBuilderNode* next;
    while(node != NULL) {
        std_memcpy(str_cursor, node->str, node->count);
        if (node->auto_free) {
            if (ALLOCATOR_IS_NULL(node->allocator)) {
                std_free(node->str);
            }
            else {
                just_free(node->allocator, node->str);
            }
        }
        str_cursor += node->count;
        next = node->next;
        std_free(node);
        node = next;
    }

    *builder = string_builder_new();

    return (String) {
        .count = total_count,
        .capacity = total_count,
        .str = str,
    };
}

void string_builder_nappend_cstr_in(StringBuilder* builder, Allocator allocator, char* cstr, usize count) {
    struct StringBuilderNode* node = std_malloc(sizeof(StringBuilderNode));
    node->next = NULL;
    node->auto_free = false;
    node->allocator = allocator;
    node->count = count;
    node->str = cstr;

    builder->total_count += count;
    if (builder->head != NULL) {
        builder->tail->next = node;
    }
    else {
        builder->head = node;
    }
    builder->tail = node;
}

void string_builder_nappend_cstr_in_owned(StringBuilder* builder, Allocator allocator, char* cstr, usize count) {
    string_builder_nappend_cstr_in(builder, allocator, cstr, count);
    builder->tail->auto_free = true;
}

void string_builder_nappend_cstr(StringBuilder* builder, char* cstr, usize count) {
    string_builder_nappend_cstr_in(builder, NO_ALLOCATOR, cstr, count);
}

void string_builder_nappend_cstr_owned(StringBuilder* builder, char* cstr, usize count) {
    string_builder_nappend_cstr(builder, cstr, count);
    builder->tail->auto_free = true;
}

void string_builder_append_cstr(StringBuilder* builder, char* cstr) {
    string_builder_nappend_cstr(builder, cstr, cstr_length(cstr));
}

void string_builder_append_cstr_owned(StringBuilder* builder, char* cstr) {
    string_builder_nappend_cstr_owned(builder, cstr, cstr_length(cstr));
}

void string_builder_append_string(StringBuilder* builder, String string) {
    string_builder_nappend_cstr_in(builder, string.allocator, string.str, string.count);
}

void string_builder_append_string_owned(StringBuilder* builder, String string) {
    string_builder_nappend_cstr_in_owned(builder, string.allocator, string.str, string.count);
}

