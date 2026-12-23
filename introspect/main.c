#include <process.h>

#include "justengine.h"

// run preprocessor only with PRE_INTROSPECT_PASS defined
// run introspect generator
// run normal compilation without PRE_INTROSPECT_PASS defined

typedef enum {
    // --
    Token_typedef,
    Token_struct,
    Token_union,
    Token_enum,
    // --
    Token_const,
    // --
    Token_unsigned_char,
    Token_unsigned_int,
    // --
    Token_unsigned_short,
    Token_unsigned_long,
    Token_unsigned_long_long,
    // --
    Token_unsigned_short_int,
    Token_unsigned_long_int,
    Token_unsigned_long_long_int,
    // --
    Token_short,
    Token_long,
    Token_long_long,
    // --
    Token_short_int,
    Token_long_int,
    Token_long_long_int,
    // --
    Token_star,
    Token_comma,
    Token_colon,
    Token_semicolon,
    Token_equals,
    // --
    Token_paren_open,
    Token_paren_close,
    Token_sq_paren_open,
    Token_sq_paren_close,
    Token_cr_paren_open,
    Token_cr_paren_close,
    // --
    Token__startblock__extension,
    Token_introspect_extension_ignore,
    Token_introspect_extension_alias,
    Token_introspect_extension_union_header,
    Token_introspect_extension_mode_discriminated_union,
    Token_introspect_extension_mode_cstr,
    Token_introspect_extension_mode_dynarray,
    Token_introspect_extension_mode_string,
    // Token_introspect_extension_key_count,
    // Token_introspect_extension_key_discriminant,
    Token_introspect_extension_defines_invalid,
    Token__endblock__extension,
    // --
} FieldParseTokens;

StaticStringToken field_parse_tokens__static[] = {
    (StaticStringToken) { .id = Token_typedef, .token = "typedef" },
    (StaticStringToken) { .id = Token_struct, .token = "struct" },
    (StaticStringToken) { .id = Token_union, .token = "union" },
    (StaticStringToken) { .id = Token_enum, .token = "enum" },

    (StaticStringToken) { .id = Token_const, .token = "const" },

    (StaticStringToken) { .id = Token_unsigned_char, .token = "unsigned char" },
    (StaticStringToken) { .id = Token_unsigned_int, .token = "unsigned int" },

    (StaticStringToken) { .id = Token_unsigned_short, .token = "unsigned short" },
    (StaticStringToken) { .id = Token_unsigned_long, .token = "unsigned long" },
    (StaticStringToken) { .id = Token_unsigned_long_long, .token = "unsigned long long" },

    (StaticStringToken) { .id = Token_unsigned_short_int, .token = "unsigned short int" },
    (StaticStringToken) { .id = Token_unsigned_long_int, .token = "unsigned long int" },
    (StaticStringToken) { .id = Token_unsigned_long_long_int, .token = "unsigned long long int" },

    (StaticStringToken) { .id = Token_short, .token = "short" },
    (StaticStringToken) { .id = Token_long, .token = "long" },
    (StaticStringToken) { .id = Token_long_long, .token = "long long" },

    (StaticStringToken) { .id = Token_short_int, .token = "short int" },
    (StaticStringToken) { .id = Token_long_int, .token = "long int" },
    (StaticStringToken) { .id = Token_long_long_int, .token = "long long int" },

    (StaticStringToken) { .id = Token_star, .token = "*" },
    (StaticStringToken) { .id = Token_comma, .token = "," },
    (StaticStringToken) { .id = Token_colon, .token = ":" },
    (StaticStringToken) { .id = Token_semicolon, .token = ";" },
    (StaticStringToken) { .id = Token_equals, .token = "=" },

    (StaticStringToken) { .id = Token_paren_open, .token = "(" },
    (StaticStringToken) { .id = Token_paren_close, .token = ")" },
    (StaticStringToken) { .id = Token_sq_paren_open, .token = "[" },
    (StaticStringToken) { .id = Token_sq_paren_close, .token = "]" },
    (StaticStringToken) { .id = Token_cr_paren_open, .token = "{" },
    (StaticStringToken) { .id = Token_cr_paren_close, .token = "}" },

    (StaticStringToken) { .id = Token_introspect_extension_ignore, .token = "_ignore__just_to_make_sure_no_token_overlap__" },
    (StaticStringToken) { .id = Token_introspect_extension_alias, .token = "_alias__just_to_make_sure_no_token_overlap__" },
    (StaticStringToken) { .id = Token_introspect_extension_union_header, .token = "_union_header__just_to_make_sure_no_token_overlap__" },
    (StaticStringToken) { .id = Token_introspect_extension_mode_discriminated_union, .token = "_mode_discriminated_union__just_to_make_sure_no_token_overlap__" },
    (StaticStringToken) { .id = Token_introspect_extension_mode_cstr, .token = "_mode_cstr__just_to_make_sure_no_token_overlap__" },
    (StaticStringToken) { .id = Token_introspect_extension_mode_dynarray, .token = "_mode_dynarray__just_to_make_sure_no_token_overlap__" },
    (StaticStringToken) { .id = Token_introspect_extension_mode_string, .token = "_mode_string__just_to_make_sure_no_token_overlap__" },
    (StaticStringToken) { .id = Token_introspect_extension_defines_invalid, .token = "_defines_invalid__just_to_make_sure_no_token_overlap__" },
    // (StaticStringToken) { .id = Token_introspect_extension_key_count, .token = "count" },
    // (StaticStringToken) { .id = Token_introspect_extension_key_discriminant, .token = "discriminant" },
};

typedef enum {
    FieldParse_Begin,
    FieldParse_AfterType,
    FieldParse_AfterName,
    FieldParse_End,
} FieldParseState;

typedef enum {
    FieldExtensionNone,
    FieldExtension_ignore,
    FieldExtension_alias,
    FieldExtension_union_header,
    FieldExtension_mode_cstr,
    FieldExtension_mode_dynarray,
    FieldExtension_mode_string,
    FieldExtension_head,
} FieldExtensionType;

typedef struct {
    // --
    bool ext_ignore;
    // --
    bool ext_alias;
    char* type_alias;
    // --
    bool union_header;
    // --
    bool ext_discriminated_union;
    char* discriminant_field;
    // --
    bool ext_mode_cstr;
    // --
    bool ext_mode_dynarray;
    char* dynarray_count_field;
    // --
    bool ext_mode_string;
    char* string_count_field;
    // --
} FieldExtensions;

struct FieldInfoExt_s;

typedef struct {
    // FieldInfo self_info;
    char* type_str;
    usize count;
    usize capacity;
    struct FieldInfoExt_s* variants;
} UnionInfo;

typedef struct FieldInfoExt_s {
    bool is_union;
    UnionInfo union_info;
    FieldInfo field_info;
    FieldExtensions field_ext;
} FieldInfoExt;

typedef struct {
    String type_name;
    usize count;
    usize capacity;
    FieldInfoExt* fields;
    bool computed;
    MemoryLayout layout;
} StructInfo;

typedef struct {
    char* name;
    char* proxy_name;
    char* value;
    bool iota;
    // --
    bool defines_invalid;
    // --
} EnumMemberInfo;

typedef struct {
    String type_name;
    String proxy_type_name;
    usize count;
    usize capacity;
    EnumMemberInfo* members;
} EnumInfo;

typedef struct {
    usize count;
    usize capacity;
    StructInfo* structs;
} IntrospectedStructs;

typedef struct {
    usize count;
    usize capacity;
    EnumInfo* enums;
} IntrospectedEnums;

IntrospectedStructs INTROSPECTED_STRUCTS = {0};
IntrospectedEnums INTROSPECTED_ENUMS = {0};

bool get_struct_by_type(String type_name, StructInfo** set_struct) {
    for (usize i = 0; i < INTROSPECTED_STRUCTS.count; i++) {
        if (ss_equals(INTROSPECTED_STRUCTS.structs[i].type_name, type_name)) {
            *set_struct = &INTROSPECTED_STRUCTS.structs[i];
            return true;
        }
    }
    return false;
}

bool already_introspected(String type_name) {
    for (usize i = 0; i < INTROSPECTED_STRUCTS.count; i++) {
        if (ss_equals(INTROSPECTED_STRUCTS.structs[i].type_name, type_name)) {
            return true;
        }
    }
    for (usize i = 0; i < INTROSPECTED_ENUMS.count; i++) {
        if (ss_equals(INTROSPECTED_ENUMS.enums[i].type_name, type_name)) {
            return true;
        }
    }
    return false;
}

typedef struct {
    String typename;
    MemoryLayout layout;
} IntrospectStructRecord;

typedef struct {
    usize count;
    usize capacity;
    IntrospectStructRecord* struct_records;
} IntrospectStructDatabase;

typedef struct {
    String typename;
} IntrospectEnumRecord;

typedef struct {
    usize count;
    usize capacity;
    IntrospectEnumRecord* enum_records;
} IntrospectEnumDatabase;

typedef struct {
    StringList libnames;
} IntrospectDatabaseMetadata;

typedef struct {
    IntrospectDatabaseMetadata metadata;
    IntrospectStructDatabase struct_database;
    IntrospectEnumDatabase enum_database;
} IntrospectDatabase;

IntrospectDatabase INTROSPECT_DATABASE = {0};

bool parse_introspect_database(String content, IntrospectDatabase* set_db) {
    StructTypeInfo db_type_info;
    IntrospectDatabase db = {0};

    StringView section_name;
    StructTypeInfo config_section_type_info;
    void* config_section = NULL;
    
    StringView lines = string_view_trimmed(string_as_view(content));
    // printf("-- parse_introspect_database --\n");
    // printf("-- start --\n");
    while (lines.count != 0) {
        StringViewPair split = string_view_split_on_first(lines, '\n');
        StringView this_line = split.first;
        lines = string_view_trimmed(split.second);
        
        // printf("-\n");
        // println_string_view(this_line);
        // printf("(left: %llu)\n", lines.count);
        // printf("-\n");

        StringView this_line_trimmed = string_view_trimmed(this_line);
        if (this_line_trimmed.count == 0) {
            continue;
        }
        if (this_line_trimmed.str[0] == '#') {
            // section identifier
            section_name = string_view_trimmed(string_view_chop_start(this_line_trimmed, 1));
            config_section = (void*)1;

            // FieldInfo* field_info = find_field(&db_type_info, section_name);
            // if (field_info == NULL) {
            //     // field not found
            //     continue;
            // }

            // if (field_info->type == TYPE_struct) {
            //     // cannot be section
            //     return false;
            // }

            // config_section_type_info = *field_info->struct_type_info;
            // void* section_field_ptr = (void*)((usize)(&db) + field_info->offset);
            // config_section = section_field_ptr;
        }
        else {
            // if (config_section == NULL) {
            //     //  no defined config section found yet
            //     continue;
            // }

            if (svcs_equals(section_name, "metadata")) {
                String libname = string_from_view(this_line_trimmed);
                dynarray_push_back(db.metadata.libnames, .items, libname);
            }
            else if (svcs_equals(section_name, "struct_database")) {
                StringViewPair this_line_split = string_view_split_on_first(this_line_trimmed, ':');
                StringView field_name = string_view_trimmed(this_line_split.first);
                StringView field_value = string_view_trimmed(this_line_split.second);

                StringViewPair field_value_split = string_view_split_on_first(field_value, ',');
                StringView field_value_size = string_view_trimmed(field_value_split.first);
                StringView field_value_alignment = string_view_trimmed(field_value_split.second);

                IntrospectStructRecord record = {0};
                record.typename = string_from_view(field_name);

                // printf("=\n");
                // println_string_view(field_name);
                // println_string_view(field_value);
                // println_string_view(field_value_size);
                // println_string_view(field_value_alignment);
                // printf("=\n");
                
                bool success = false;
                string_view_use_as_cstr(field_value_size, char* size_str, ({
                    success = (1 == sscanf(size_str, "%llu", &record.layout.size));
                }));
                if (!success) {
                    PANIC("Fail: in parse_introspect_database\n");
                    return false;
                }

                string_view_use_as_cstr(field_value_alignment, char* alignment_str, ({
                    success = (1 == sscanf(alignment_str, "%llu", &record.layout.alignment));
                }));
                if (!success) {
                    PANIC("Fail: in parse_introspect_database\n");
                    return false;
                }

                dynarray_push_back(db.struct_database, .struct_records, record);
            }
        }
    }
    // printf("-- end --\n");

    *set_db = db;
    return true;
}

bool add_introspect_database(String path) {
    WatchedFile wfile = watched_file_new(path);
    bool s = watched_file_init(&wfile);

    String content = string_new();
    string_nappend_cstr(&content, (char*)wfile.content.bytes, wfile.content.count);

    // printf("(%hhd) content bytes: %llu (<0x%p>)\n", s, wfile.content.count, wfile.content.bytes);
    // println_string(content);

    IntrospectDatabase db = {0};
    // printf("start parse\n");
    bool success = parse_introspect_database(content, &db);
    std_free(wfile.content.bytes);

    // printf("(%d) db: %llu, %llu, <0x%p>\n", success, db.struct_database.count, db.struct_database.capacity, db.struct_database.struct_records);
    if (success) {
        // merge introspect database
        for (usize i = 0; i < db.metadata.libnames.count; i++) {
            String db_libname = db.metadata.libnames.items[i];
            dynarray_push_back(INTROSPECT_DATABASE.metadata.libnames, .items, db_libname);
        }
        for (usize i = 0; i < db.struct_database.count; i++) {
            IntrospectStructRecord record = db.struct_database.struct_records[i];
            dynarray_push_back(INTROSPECT_DATABASE.struct_database, .struct_records, record);
        }
    }
    else {
        PANIC("Fail: parse_introspect_database\n");
    }

    return success;
}

bool db_get_struct_by_type(String typename, IntrospectStructRecord** set_record) {
    for (usize i = 0; i < INTROSPECT_DATABASE.struct_database.count; i++) {
        IntrospectStructRecord* record = &INTROSPECT_DATABASE.struct_database.struct_records[i];
        // println_string(record->typename);
        if (ss_equals(record->typename, typename)) {
            *set_record = record;
            return true;
        }
    }
    return false;
}

typedef struct {
    char* name;
    Type type;
} TypeNameMapping;

Type type_of_field(FieldInfoExt* field) {
    if (field->is_union) {
        return TYPE_union;
    }

    char* type_name_cs = field->field_info.typename;
    if (field->field_ext.ext_alias) {
        type_name_cs = field->field_ext.type_alias;
    }
    String type_name = string_from_cstr(type_name_cs);

    TypeNameMapping type_map[] = {
        { .name = "void",       .type = TYPE_void},
        { .name = "char",       .type = TYPE_char},
        { .name = "byte",       .type = TYPE_byte},
        { .name = "bool",       .type = TYPE_bool},
        { .name = "_Bool",      .type = TYPE_bool},
        { .name = "uint8",      .type = TYPE_uint8},
        { .name = "uint16",     .type = TYPE_uint16},
        { .name = "uint32",     .type = TYPE_uint32},
        { .name = "uint64",     .type = TYPE_uint64},
        { .name = "int8",       .type = TYPE_int8},
        { .name = "int16",      .type = TYPE_int16},
        { .name = "int32",      .type = TYPE_int32},
        { .name = "int64",      .type = TYPE_int64},
        { .name = "usize",      .type = TYPE_usize},
        { .name = "float32",    .type = TYPE_float32},
        { .name = "float64",    .type = TYPE_float64},
        // TYPE_struct
        // --
        { .name = "int",      .type = TYPE_int32},
        { .name = "float",     .type = TYPE_float32},
        { .name = "double",     .type = TYPE_float64},
        // --
        { .name = "unsigned char",      .type = TYPE_byte},
        { .name = "unsigned int",     .type = TYPE_uint32},
        // --
        { .name = "unsigned short",     .type = TYPE_uint16},
        { .name = "unsigned long",     .type = TYPE_uint32},
        { .name = "unsigned long long",     .type = TYPE_uint64},
        // --
        { .name = "unsigned short int",     .type = TYPE_uint16},
        { .name = "unsigned long int",     .type = TYPE_uint32},
        { .name = "unsigned long long int",     .type = TYPE_uint64},
        // --
        { .name = "short",     .type = TYPE_int16},
        { .name = "long",     .type = TYPE_int32},
        { .name = "long long",     .type = TYPE_int64},
        // --
        { .name = "short int",     .type = TYPE_int16},
        { .name = "long int",     .type = TYPE_int32},
        { .name = "long long int",     .type = TYPE_int64},
        // --
    };

    for (uint32 i = 0; i < ARRAY_LENGTH(type_map); i++) {
        if (scs_equals(type_name, type_map[i].name)) {
            return type_map[i].type;
        }
    }
    return TYPE_struct;
}

char* type_to_type_str(Type type) {
    switch (type) {
    case TYPE_void:
        return "TYPE_void";
    case TYPE_char:
        return "TYPE_char";
    case TYPE_byte:
        return "TYPE_byte";
    case TYPE_bool:
        return "TYPE_bool";
    case TYPE_uint8:
        return "TYPE_uint8";
    case TYPE_uint16:
        return "TYPE_uint16";
    case TYPE_uint32:
        return "TYPE_uint32";
    case TYPE_uint64:
        return "TYPE_uint64";
    case TYPE_int8:
        return "TYPE_int8";
    case TYPE_int16:
        return "TYPE_int16";
    case TYPE_int32:
        return "TYPE_int32";
    case TYPE_int64:
        return "TYPE_int64";
    case TYPE_usize:
        return "TYPE_usize";
    case TYPE_float32:
        return "TYPE_float32";
    case TYPE_float64:
        return "TYPE_float64";
    case TYPE_struct:
        return "TYPE_struct";
    case TYPE_union:
        return "TYPE_union";
    }
    PANIC("Unknown Type\n");
    return "";
}

// def compute_union_layout(fields):
//     max_size = 0
//     max_alignment = 1

//     for field in fields:
//         # 1. All fields in a union start at byte 0
//         field.offset = 0

//         # 2. Track the largest member size (accounting for arrays)
//         field_total_size = field.size * field.array_count
//         if field_total_size > max_size:
//             max_size = field_total_size

//         # 3. Track the strictest alignment requirement
//         if field.alignment > max_alignment:
//             max_alignment = field.alignment

//     # 4. Pad the largest size up to a multiple of max_alignment
//     total_size = align_up(max_size, max_alignment)
//     return total_size, max_alignment

MemoryLayout get_field_layout(FieldInfoExt* field_info_ext);
void computefill_struct_layout(StructInfo* struct_info);

MemoryLayout get_union_layout(FieldInfoExt* field_info_ext) {
    ASSERT(field_info_ext->is_union);
    ASSERT(field_info_ext->field_info.type == TYPE_union);

    UnionInfo* union_info = &field_info_ext->union_info;

    usize max_size = 0;
    usize max_alignment = 1;

    for (usize i = 0; i < union_info->count; i++) {
        FieldInfoExt* this_field_info_ext = &union_info->variants[i];
        FieldInfo* field_info = &this_field_info_ext->field_info;

        field_info->layout = get_field_layout(this_field_info_ext);
        JUST_LOG_INFO("[variant] (%s) .%s layout: { %llu, %llu }\n", field_info->typename, field_info->fieldname, field_info->layout.size, field_info->layout.alignment);

        field_info->offset = 0;

        usize field_total_size = field_info->layout.size * (field_info->is_array ? field_info->array_count : 1);
        max_size = MAX(field_total_size, max_size);

        max_alignment = MAX(field_info->layout.alignment, max_alignment);
    }

    usize total_size = addr_align_up(max_size, max_alignment);
    field_info_ext->field_info.layout = (MemoryLayout) { .size = total_size, .alignment = max_alignment };
    return field_info_ext->field_info.layout;
}

MemoryLayout get_struct_layout(FieldInfoExt* field_info_ext) {
    ASSERT(!field_info_ext->is_union);
    ASSERT(field_info_ext->field_info.type == TYPE_struct);

    FieldInfo* field_info = &field_info_ext->field_info;
    String typename = string_from_cstr(field_info->typename);

    StructInfo* referenced_struct = NULL;
    bool found = get_struct_by_type(typename, &referenced_struct);

    if (!found) {
        IntrospectStructRecord* struct_record = NULL;
        bool db_found = db_get_struct_by_type(typename, &struct_record);
        if (!db_found) {
            PANIC("Struct definition not found: %s\n", field_info->typename);
        }
        return struct_record->layout;
    }
    if (!referenced_struct->computed) {
        computefill_struct_layout(referenced_struct);
    }

    return referenced_struct->layout;
}

MemoryLayout get_field_layout(FieldInfoExt* field_info_ext) {
    FieldInfo* field_info = &field_info_ext->field_info;

    if (field_info->is_ptr) {
        return layoutof(char*);
    }
    
    MemoryLayout layout;
    switch (field_info->type) {
    // case TYPE_void:
    case TYPE_char:
    case TYPE_byte:
        layout = layoutof(char);
        break;
    case TYPE_bool: // just to be safe
        layout = layoutof(bool);
        break;
    case TYPE_int8:
    case TYPE_uint8:
        layout = layoutof(int8);
        break;
    case TYPE_int16:
    case TYPE_uint16:
        layout = layoutof(int16);
        break;
    case TYPE_int32:
    case TYPE_uint32:
    case TYPE_float32:
        layout = layoutof(int32);
        break;
    case TYPE_int64:
    case TYPE_uint64:
    case TYPE_usize:
    case TYPE_float64:
        layout = layoutof(int64);
        break;
    case TYPE_struct:
        layout = get_struct_layout(field_info_ext);
        break;
    case TYPE_union:
        layout = get_union_layout(field_info_ext);
        break;
    case TYPE_void: // should be pointer
        PANIC("Should be pointer cannot be TYPE_void without pointer: %s, %d\n", field_info->fieldname, field_info->type);
        break;
    default:
        PANIC("Unknown Type for: %s\n", field_info->fieldname);
        break;
    }

    if (field_info->is_array){
        layout.size *= field_info->array_count;
    }

    return layout;
}

void computefill_struct_layout(StructInfo* struct_info) {
    usize current_offset = 0;
    usize max_alignment = 1;

    for (usize i = 0; i < struct_info->count; i++) {
        FieldInfoExt* field_info_ext = &struct_info->fields[i];
        FieldInfo* field_info = &field_info_ext->field_info;

        field_info->layout = get_field_layout(field_info_ext);

        current_offset = addr_align_up(current_offset, field_info->layout.alignment);
        field_info->offset = current_offset;

        current_offset += field_info->layout.size * (field_info->is_array ? field_info->array_count : 1);

        max_alignment = MAX(field_info->layout.alignment, max_alignment);
    }

    usize total_size = addr_align_up(current_offset, max_alignment);
    struct_info->layout = (MemoryLayout) { .size = total_size, .alignment = max_alignment };
    struct_info->computed = true;
}

void compute_field_type(FieldInfoExt* field) {
    field->field_info.type = type_of_field(field);
    if (field->is_union) {
        for (usize v = 0; v < field->union_info.count; v++) {
            FieldInfoExt* variant = &field->union_info.variants[v];
            compute_field_type(variant);
        }
    }
}

void set_reference_offsets(StructInfo* struct_info, FieldInfoExt* field) {
    if (cstr_equals(field->field_info.fieldname, "cstr")) {
        // printf("mode_string(%hhu): [%s]\n", field->field_ext.ext_mode_string, field->field_ext.string_count_field);
    }
    char* find_field =
        field->field_ext.ext_mode_dynarray ? field->field_ext.dynarray_count_field
        : field->field_ext.ext_mode_string ? field->field_ext.string_count_field
        : field->field_ext.ext_discriminated_union ? field->field_ext.discriminant_field
        : NULL;
    if (find_field != NULL) {
        usize* set_ref_offset =
            field->field_ext.ext_mode_dynarray ? &field->field_info.count_field_offset
            : field->field_ext.ext_mode_string ? &field->field_info.count_field_offset
            : field->field_ext.ext_discriminated_union ? &field->field_info.discriminant_field_offset
            : NULL;
        ASSERT(set_ref_offset != NULL);
        for (usize rf = 0; rf < struct_info->count; rf++) {
            FieldInfoExt* ref_field = &struct_info->fields[rf];
            if (cstr_equals(ref_field->field_info.fieldname, find_field)) {
                *set_ref_offset = ref_field->field_info.offset;
                break;
            }
        }
    }
    if (field->is_union) {
        UnionInfo* field_union_info = &field->union_info;
        for (usize v = 0; v < field_union_info->count; v++) {
            FieldInfoExt* variant = &field_union_info->variants[v];
            JUST_LOG_INFO("-- setref union: %s.%s\n", struct_info->type_name.cstr, variant->field_info.fieldname);
            set_reference_offsets(struct_info, variant);
        }
    }
}

void compute_structs() {
    // compute type
    for (usize i = 0; i < INTROSPECTED_STRUCTS.count; i++) {
        StructInfo* struct_info = &INTROSPECTED_STRUCTS.structs[i];
        for (usize f = 0; f < struct_info->count; f++) {
            FieldInfoExt* field = &struct_info->fields[f];
            compute_field_type(field);

            char* type_str = type_to_type_str(field->field_info.type);
            JUST_LOG_INFO("%s.%s: %s\n", struct_info->type_name.cstr, field->field_info.fieldname, type_str);
        }
    }

    // compute layout, offset
    for (usize i = 0; i < INTROSPECTED_STRUCTS.count; i++) {
        StructInfo* struct_info = &INTROSPECTED_STRUCTS.structs[i];
        if (!struct_info->computed) {
            JUST_LOG_INFO("compute struct: %s\n", struct_info->type_name.cstr);
            computefill_struct_layout(struct_info);
            JUST_LOG_INFO("layout: { %llu, %llu }\n", struct_info->layout.size, struct_info->layout.alignment);
            for (usize f = 0; f < struct_info->count; f++) {
                FieldInfoExt* field = &struct_info->fields[f];
                JUST_LOG_INFO("(%s) .%s layout: { %llu, %llu }\n", field->field_info.typename, field->field_info.fieldname, field->field_info.layout.size, field->field_info.layout.alignment);
            }
        }
    }

    // set reference field offset
    for (usize i = 0; i < INTROSPECTED_STRUCTS.count; i++) {
        StructInfo* struct_info = &INTROSPECTED_STRUCTS.structs[i];
        for (usize f = 0; f < struct_info->count; f++) {
            FieldInfoExt* field = &struct_info->fields[f];
            JUST_LOG_INFO("- setref struct: %s.%s\n", struct_info->type_name.cstr, field->field_info.fieldname);
            set_reference_offsets(struct_info, field);

            // char* find_field =
            //     field->field_ext.ext_mode_dynarray ? field->field_ext.dynarray_count_field
            //     : field->field_ext.ext_mode_string ? field->field_ext.string_count_field
            //     : field->field_ext.ext_discriminated_union ? field->field_ext.discriminant_field
            //     : NULL;
            // if (find_field != NULL) {
            //     usize* set_ref_offset =
            //         field->field_ext.ext_mode_dynarray ? &field->field_info.count_field_offset
            //         : field->field_ext.ext_mode_string ? &field->field_info.count_field_offset
            //         : field->field_ext.ext_discriminated_union ? &field->field_info.discriminant_field_offset
            //         : NULL;
            //     ASSERT(set_ref_offset != NULL);
            //     for (usize rf = 0; rf < struct_info->count; rf++) {
            //         FieldInfoExt* ref_field = &struct_info->fields[rf];
            //         if (cstr_equals(ref_field->field_info.fieldname, find_field)) {
            //             *set_ref_offset = ref_field->field_info.offset;
            //             break;
            //         }
            //     }
            // }
        }
    }
}

// TODO: make word find better
void replace_enum_ident_from_all(char* name) {
    String replace_str = string_new();
    for (usize i = 0; i < INTROSPECTED_ENUMS.count; i++) {
        EnumInfo* enum_info = &INTROSPECTED_ENUMS.enums[i];
        for (usize m = 0; m < enum_info->count; m++) {
            EnumMemberInfo* enum_member_info = &enum_info->members[m];
            String value = string_from_cstr(enum_member_info->value);

            StringView find_str = string_as_view(string_from_cstr(name));

            clear_string(&replace_str);
            string_append_cstr(&replace_str, "IntrospectProxy__");
            string_append_cstr(&replace_str, name);

            string_replace_substring_all(&value, find_str, string_as_view(replace_str));
            enum_member_info->value = value.cstr;
        }
    }
    free_string(replace_str);
}

void compute_enums() {
    for (usize i = 0; i < INTROSPECTED_ENUMS.count; i++) {
        EnumInfo* enum_info = &INTROSPECTED_ENUMS.enums[i];
        for (usize m = 0; m < enum_info->count; m++) {
            EnumMemberInfo* enum_member_info = &enum_info->members[m];
            replace_enum_ident_from_all(enum_member_info->name);

            String name = string_new();
            string_append_cstr(&name, "IntrospectProxy__");
            string_append_cstr(&name, enum_member_info->name);
            enum_member_info->proxy_name = name.cstr;
        }
        
        String type_name = string_new();
        string_append_cstr(&type_name, "IntrospectProxy__");
        string_append_cstr(&type_name, enum_info->type_name.cstr);
        enum_info->proxy_type_name = type_name;
    }

    for (usize i = 0; i < INTROSPECTED_ENUMS.count; i++) {
        EnumInfo* enum_info = &INTROSPECTED_ENUMS.enums[i];
        // printf("enum: [%s] -> [%s]\n", enum_info->type_name.cstr, enum_info->proxy_type_name.cstr);
        for (usize m = 0; m < enum_info->count; m++) {
            EnumMemberInfo* enum_member_info = &enum_info->members[m];
            // printf("member: [%s] -> [%s] = [%s]\n", enum_member_info->name, enum_member_info->proxy_name, enum_member_info->value);
        }
        // printf("-----\n");
    }
}

void write_union_introspect(StringBuilder* GEN, StructInfo* struct_info, UnionInfo* union_info, usize union_index) {
    // TODO
}

void write_introspect_fieldinfo_array(StringBuilder* GEN, String name, String base_struct_type_name, StructInfo* struct_info, bool is_union) {
    string_builder_append_format(GEN, "FieldInfo %s[] = {\n", name.cstr);

    usize union_i = 0;
    for (usize i = 0; i < struct_info->count; i++) {
        FieldInfoExt* field = &struct_info->fields[i];
        Type field_type_enum = type_of_field(field);
        char* field_type = type_to_type_str(field_type_enum);
        
        FieldInfo* field_info = &field->field_info;

        // String field_offset_str = string_new();
        // if (is_union) {
        //     field_offset_str = string_from_cstr("0");
        // }
        // else {
        //     string_hinted_append_format(field_offset_str, 50,
        //         "&(((%s*)(0))->%s)",
        //         struct_info->type_name.cstr,
        //         field->field_info.fieldname
        //     );
        // }

        string_builder_append_format(GEN,
            "\t{\n\t\t.type = %s, .typename = \"%s\", .fieldname = \"%s\",\n",
            field_type,
            field_info->typename,
            field_info->fieldname,
            field_info->offset
        );
        string_builder_append_format(GEN,
            "\t\t.layout = { .size = %llu, .alignment = %llu }, .offset = %llu,\n",
            field_info->layout.size,
            field_info->layout.alignment,
            field_info->offset
        );

        if (field->field_ext.ext_ignore) {
            string_builder_append_cstr(GEN,
                "\t\t.ignore = true,\n"
            );
        }

        if (field->field_info.is_ptr) {
            string_builder_append_format(GEN,
                "\t\t.is_ptr = true, .ptr_depth = %u,\n",
                field->field_info.ptr_depth
            );
        }

        if (field->field_info.is_array) {
            string_builder_append_format(GEN,
                "\t\t.is_array = true, .array_count = %llu, .array_dimentions = %llu, .array_each_dimention_count = {",
                field->field_info.array_count,
                field->field_info.array_dimentions
            );
            for (usize dim_i = 0; dim_i < field->field_info.array_dimentions; dim_i++) {
                string_builder_append_format(GEN,
                    "%llu%s",
                    field->field_info.array_each_dimention_count[dim_i],
                    (dim_i != field->field_info.array_dimentions - 1) ? ", " : ""
                );
            }
            string_builder_append_cstr(GEN, "},\n");
        }

        if (field->field_ext.ext_mode_cstr) {
            string_builder_append_cstr(GEN, "\t\t.is_cstr = true,\n");
        }

        if (field->field_ext.ext_mode_dynarray) {
            string_builder_append_format(GEN,
                "\t\t.is_dynarray = true, .count_field_offset = %llu,\n",
                field_info->count_field_offset
            );
        }

        if (field->field_ext.ext_mode_string) {
            string_builder_append_format(GEN,
                "\t\t.is_string = true, .count_field_offset = %llu,\n",
                field_info->count_field_offset
            );
        }

        if (field_type_enum == TYPE_struct) {
            string_builder_append_format(GEN,
                "\t\t.struct_type_info = &StructTypeInfo__%s, .field_count = ARRAY_LENGTH(%s__fields), .fields = %s__fields,\n",
                field->field_info.typename,
                field->field_info.typename,
                field->field_info.typename
            );
        }

        if (field_type_enum == TYPE_union) {
            if (field->field_info.is_named_union) {
                string_builder_append_format(GEN,
                    "\t\t.is_named_union = true, .union_name = \"%s\", .union_header_variant = %u,\n",
                    field->field_info.union_name,
                    field->field_info.union_header_variant
                );
            }
            else {
                string_builder_append_format(GEN,
                    "\t\t.is_named_union = false, .union_name = NULL, .union_header_variant = %u,\n",
                    field->field_info.union_header_variant
                );
            }
            if (field->field_ext.ext_discriminated_union) {
                string_builder_append_format(GEN,
                    "\t\t.is_discriminated_union = true, .discriminant_field_offset = %llu,\n",
                    field_info->discriminant_field_offset
                );
            }
            string_builder_append_format(GEN,
                "\t\t.variant_count = ARRAY_LENGTH(%s__union_%d__variants), .variants = %s__union_%d__variants,\n",
                struct_info->type_name.cstr,
                union_i,
                struct_info->type_name.cstr,
                union_i
            );
            union_i++;
        }

        string_builder_append_cstr(GEN, "\t},\n");
    }
    string_builder_append_cstr(GEN, "};\n\n");
}

void write_introspect_structfields_header(StringBuilder* GEN, StructInfo* struct_info, bool is_header) {
    string_builder_append_format(GEN,
        "%sFieldInfo %s__fields[%llu];\n",
        (is_header ? "extern " : ""),
        struct_info->type_name.cstr, struct_info->count
    );
}

void write_introspect_structfields_impl(StringBuilder* GEN, StructInfo* struct_info) {
    String array_name = string_new();
    usize union_i = 0;
    for (usize i = 0; i < struct_info->count; i++) {
        FieldInfoExt* field = &struct_info->fields[i];
        if (field->is_union) {
            UnionInfo* union_info = &field->union_info;
            StructInfo union_as_struct_info = {
                .type_name = NULL,
                .count = union_info->count,
                .capacity = union_info->capacity,
                .fields = union_info->variants,
                .computed = true,
                .layout = field->field_info.layout,
            };
            string_hinted_append_format(array_name, 50, "%s__union_%d__variants", struct_info->type_name.cstr, union_i);
            write_introspect_fieldinfo_array(GEN, array_name, struct_info->type_name, &union_as_struct_info, true);
            clear_string(&array_name);
            union_i++;
        }
    }

    string_hinted_append_format(array_name, 50, "%s__fields", struct_info->type_name.cstr);
    write_introspect_fieldinfo_array(GEN, array_name, struct_info->type_name, struct_info, false);
    return;

    // string_builder_append_format(GEN, "static FieldInfo %s__fields[] = {\n", struct_info->type_name.cstr);

    // for (usize i = 0; i < struct_info->count; i++) {
    //     FieldInfoExt* field = &struct_info->fields[i];
    //     Type field_type_enum = type_of_field(field);
    //     char* field_type = type_to_type_str(field_type_enum);

    //     string_builder_append_format(GEN,
    //         "\t{\n\t\t.type = %s, .name = \"%s\", .ptr = &(((%s*)(0))->%s),\n",
    //         field_type,
    //         field->field_info.name,
    //         struct_info->type_name.cstr,
    //         field->field_info.name
    //     );

    //     if (field->field_info.is_ptr) {
    //         string_builder_append_format(GEN,
    //             "\t\t.is_ptr = true, .ptr_depth = %u,\n",
    //             field->field_info.ptr_depth
    //         );
    //     }

    //     if (field->field_info.is_array) {
    //         string_builder_append_format(GEN,
    //             "\t\t.is_array = true, .count = %llu, .array_dim = %llu, .array_dim_counts = {",
    //             field->field_info.count,
    //             field->field_info.array_dim
    //         );
    //         for (usize dim_i = 0; dim_i < field->field_info.array_dim; dim_i++) {
    //             string_builder_append_format(GEN,
    //                 "%llu%s",
    //                 field->field_info.array_dim_counts[dim_i],
    //                 (dim_i != field->field_info.array_dim - 1) ? ", " : ""
    //             );
    //         }
    //         string_builder_append_cstr(GEN, "},\n");
    //     }

    //     if (field->field_ext.ext_mode_cstr) {
    //         string_builder_append_cstr(GEN, "\t\t.is_cstr = true,\n");
    //     }

    //     if (field->field_ext.ext_mode_dynarray) {
    //         string_builder_append_format(GEN,
    //             "\t\t.is_dynarray = true, .count_ptr = &(((%s*)(0))->%s),\n",
    //             struct_info->type_name.cstr,
    //             field->field_ext.dynarray_count_field
    //         );
    //     }

    //     if (field->field_ext.ext_mode_string) {
    //         string_builder_append_format(GEN,
    //             "\t\t.is_string = true, .count_ptr = &(((%s*)(0))->%s),\n",
    //             struct_info->type_name.cstr,
    //             field->field_ext.string_count_field
    //         );
    //     }

    //     if (field_type_enum == TYPE_struct) {
    //         string_builder_append_format(GEN,
    //             "\t\t.struct_size = sizeof(%s), .field_count = ARRAY_LENGTH(%s__fields), .fields = %s__fields,\n",
    //             field->field_info.type_str,
    //             field->field_info.type_str,
    //             field->field_info.type_str
    //         );
    //     }

    //     string_builder_append_cstr(GEN, "\t},\n");
    // }
    // string_builder_append_cstr(GEN, "};\n\n");
}


/*
StructTypeInfo StructTypeInfo__TYPE = {
    .typename = "TYPE",
    .struct_size = // TODO
    .field_count = ARRAY_LENGTH(TYPE__fields),
    .fields = TYPE__fields,
};

char* typename;
usize struct_size;
usize field_count;
FieldInfo* fields;
*/
void write_introspect_structtypeinfo_header(StringBuilder* GEN, StructInfo* struct_info, bool is_header) {
    string_builder_append_format(GEN,
        "%sStructTypeInfo StructTypeInfo__%s;\n",
        (is_header ? "extern " : ""),
        struct_info->type_name.cstr
    );
}

void write_introspect_structtypeinfo_impl(StringBuilder* GEN, StructInfo* struct_info) {
    string_builder_append_format(GEN, "StructTypeInfo StructTypeInfo__%s = {\n", struct_info->type_name.cstr);
    string_builder_append_format(GEN, "\t.typename = \"%s\",\n", struct_info->type_name.cstr);
    string_builder_append_format(GEN, "\t.layout = { .size = %llu, .alignment = %llu },\n", struct_info->layout.size, struct_info->layout.alignment);
    string_builder_append_format(GEN, "\t.field_count = ARRAY_LENGTH(%s__fields),\n", struct_info->type_name.cstr);
    string_builder_append_format(GEN, "\t.fields = %s__fields,\n", struct_info->type_name.cstr);
    string_builder_append_cstr(GEN, "};\n\n");
}

void write_intropsect_structtypeinfo_general_header(StringBuilder* GEN, String libname) {
    string_builder_append_format(GEN,
        "bool %s__get_structtypeinfo(char* typename, StructTypeInfo* set_type_info);\n",
        libname.cstr
    );
    string_builder_append_cstr(GEN, "\n");
}

void write_intropsect_structtypeinfo_general_impl(StringBuilder* GEN, String libname) {
    string_builder_append_format(GEN,
        "bool %s__get_structtypeinfo(char* typename, StructTypeInfo* set_type_info) {\n",
        libname.cstr
    );
    for (usize i = 0; i < INTROSPECTED_STRUCTS.count; i++) {
        StructInfo* struct_info = &INTROSPECTED_STRUCTS.structs[i];
        string_builder_append_format(GEN,
            "\tif (cstr_equals(typename, \"%s\")) { *set_type_info = structtypeinfo(%s); return true; }\n",
            struct_info->type_name.cstr, struct_info->type_name.cstr
        );
    }
    string_builder_append_cstr(GEN,
        "\treturn false;\n"
    );
    string_builder_append_cstr(GEN, "}\n\n");
}

// #define ENUM_INVALID__HeroStance -1
// #define ENUM_COUNT__HeroStance 3
// const char* ENUM_NAME__HeroStance(HeroStance val) {
//     switch (val) {
//         case HERO_STANCE__INVALID: return "HERO_STANCE__INVALID";
//         case HERO_STANCE__MID: return "HERO_STANCE__MID";
//         case HERO_STANCE__HIGH: return "HERO_STANCE__HIGH";
//         case HERO_STANCE__LOW: return "HERO_STANCE__LOW";
//         default: PANIC("[" "HeroStance" "] Unknown Enum Value: %d\n", val);
//     }
// }
// HeroStance ENUM_VALUE__HeroStance(char* name) {
//     if (cstr_equals(name, "HERO_STANCE__INVALID")) return HERO_STANCE__INVALID;
//     if (cstr_equals(name, "HERO_STANCE__MID")) return HERO_STANCE__MID;
//     if (cstr_equals(name, "HERO_STANCE__HIGH")) return HERO_STANCE__HIGH;
//     if (cstr_equals(name, "HERO_STANCE__LOW")) return HERO_STANCE__LOW;
//     PANIC("[" "HeroStance" "] Unknown Enum Name: %s\n", name);
// }

// #define ENUM_INVALID(Enum) ENUM_INVALID__##Enum
// #define ENUM_COUNT(Enum) ENUM_COUNT__##Enum
// #define ENUM_NAME(Enum) ENUM_NAME__##Enum
// #define ENUM_VALUE(Enum) ENUM_VALUE__##Enum

void write_introspect_enum_header(StringBuilder* GEN, EnumInfo* enum_info) {
    bool has_invalid_member = false;
    char* invalid_enum_member_name;
    for (usize i = 0; i < enum_info->count; i++) {
        if (enum_info->members[i].defines_invalid) {
            has_invalid_member = true;
            invalid_enum_member_name = enum_info->members[i].name;
        }
    }

    if (has_invalid_member) {
        string_builder_append_format(GEN, "#define ENUM_INVALID__%s %s\n", enum_info->type_name.cstr, invalid_enum_member_name);
        string_builder_append_format(GEN, "#define ENUM_VALID_COUNT__%s %d\n", enum_info->type_name.cstr, enum_info->count - 1);
    }
    else {
        string_builder_append_format(GEN, "#define ENUM_VALID_COUNT__%s %d\n", enum_info->type_name.cstr, enum_info->count);
    }
    string_builder_append_format(GEN, "#define ENUM_COUNT__%s %d\n", enum_info->type_name.cstr, enum_info->count);

    string_builder_append_format(GEN, "const char* ENUM_NAME__%s(uint32 val);\n", enum_info->type_name.cstr);
    string_builder_append_format(GEN, "uint32 ENUM_VALUE__%s(char* name);\n", enum_info->type_name.cstr);
    string_builder_append_cstr(GEN, "\n");
}

void write_introspect_enum_impl(StringBuilder* GEN, EnumInfo* enum_info) {
    string_builder_append_cstr(GEN,
        "typedef enum {\n"
    );
    for (usize i = 0; i < enum_info->count; i++) {
        EnumMemberInfo enum_member_info = enum_info->members[i];
        if (enum_member_info.value == NULL) {
            string_builder_append_format(GEN,
                "\t%s,\n",
                enum_member_info.proxy_name
            );
        }
        else {
            string_builder_append_format(GEN,
                "\t%s = %s,\n",
                enum_member_info.proxy_name,
                enum_member_info.value
            );
        }
    }
    string_builder_append_format(GEN,
        "} %s;\n",
        enum_info->proxy_type_name.cstr
    );

    string_builder_append_cstr(GEN,
        "\n"
    );

    string_builder_append_format(GEN,
        "const char* ENUM_NAME__%s(uint32 val) {\n",
        enum_info->type_name.cstr
    );
    string_builder_append_cstr(GEN,
        "\tswitch (val) {\n"
    );
    for (usize i = 0; i < enum_info->count; i++) {
        EnumMemberInfo enum_member_info = enum_info->members[i];
        string_builder_append_format(GEN,
            "\t\tcase %s: return \"%s\";\n",
            enum_member_info.proxy_name, enum_member_info.name
        );
    }
    string_builder_append_format(GEN,
        "\t\tdefault: PANIC(\"[%s] Unknown Enum Value: %%d\\n\", val);\n",
        enum_info->type_name.cstr
    );
    string_builder_append_cstr(GEN,
        "\t}\n}\n"
    );

    string_builder_append_format(GEN,
        "uint32 ENUM_VALUE__%s(char* name) {\n",
        enum_info->type_name.cstr
    );
    for (usize i = 0; i < enum_info->count; i++) {
        EnumMemberInfo enum_member_info = enum_info->members[i];
        string_builder_append_format(GEN,
            "\tif (cstr_equals(name, \"%s\")) return %s;\n",
            enum_member_info.name, enum_member_info.proxy_name
        );
    }
    string_builder_append_format(GEN,
        "\tPANIC(\"[%s] Unknown Enum Name: %%s\\n\", name);\n",
        enum_info->type_name.cstr
    );
    string_builder_append_cstr(GEN,
        "}\n"
    );
    
    string_builder_append_cstr(GEN,
        "\n"
    );
}

// const char* get_enum_name(char* typename, uint32 val) {
// 	if (cstr_equals(typename, "HeroStance")) return ENUM_NAME(HeroStance)(val);
// 	if (cstr_equals(typename, "HeroAction")) return ENUM_NAME(HeroAction)(val);
// 	if (cstr_equals(typename, "HeroColliderType")) return ENUM_NAME(HeroColliderType)(val);
// 	PANIC("Unknown Enum Type: %s\n", typename);
// }
// uint32 get_enum_value(char* typename, char* name) {
// 	if (cstr_equals(typename, "HeroStance")) return ENUM_VALUE(HeroStance)(name);
// 	if (cstr_equals(typename, "HeroAction")) return ENUM_VALUE(HeroAction)(name);
// 	if (cstr_equals(typename, "HeroColliderType")) return ENUM_VALUE(HeroColliderType)(name);
// 	PANIC("Unknown Enum Type: %s\n", typename);
// }

// bool game__get_enum_name(char* typename, uint32 val, char* set_name) {
// 	if (cstr_equals(typename, "HeroStance")) { *set_name = ENUM_NAME(HeroStance)(val); return true; }

void write_intropsect_enum_general_header(StringBuilder* GEN, String libname) {
    string_builder_append_format(GEN,
        "bool %s__get_enum_name(char* typename, uint32 val, char** set_name);\n",
        libname.cstr
    );
    string_builder_append_format(GEN,
        "bool %s__get_enum_value(char* typename, char* name, uint32* set_val);\n",
        libname.cstr
    );
    string_builder_append_cstr(GEN, "\n");
}

void write_intropsect_enum_general_impl(StringBuilder* GEN, String libname) {
    string_builder_append_format(GEN,
        "bool %s__get_enum_name(char* typename, uint32 val, char** set_name) {\n",
        libname.cstr
    );
    for (usize i = 0; i < INTROSPECTED_ENUMS.count; i++) {
        EnumInfo* enum_info = &INTROSPECTED_ENUMS.enums[i];
        string_builder_append_format(GEN,
            "\tif (cstr_equals(typename, \"%s\")) { *set_name = (char*)ENUM_NAME(%s)(val); return true; }\n",
            enum_info->type_name.cstr, enum_info->type_name.cstr
        );
    }
    string_builder_append_cstr(GEN,
        "\treturn false;\n"
    );
    string_builder_append_cstr(GEN, "}\n\n");

    string_builder_append_format(GEN,
        "bool %s__get_enum_value(char* typename, char* name, uint32* set_val) {\n",
        libname.cstr
    );
    for (usize i = 0; i < INTROSPECTED_ENUMS.count; i++) {
        EnumInfo* enum_info = &INTROSPECTED_ENUMS.enums[i];
        string_builder_append_format(GEN,
            "\tif (cstr_equals(typename, \"%s\")) { *set_val = ENUM_VALUE(%s)(name); return true; }\n",
            enum_info->type_name.cstr, enum_info->type_name.cstr
        );
    }
    string_builder_append_cstr(GEN,
        "\treturn false;\n"
    );
    string_builder_append_cstr(GEN, "}\n\n");
}

typedef struct {
    StringBuilder header;
    StringBuilder impl;
} IntrospectGenPair;

IntrospectGenPair gen_introspect_file(String libname) {
    StringBuilder GEN_HEADER = string_builder_new();
    StringBuilder GEN_IMPL = string_builder_new();

    // -- HEADER --
    {
        StringBuilder* GEN = &GEN_HEADER;

        string_builder_append_cstr(GEN, "#pragma once\n\n");
        string_builder_append_cstr(GEN, "#ifndef PRE_INTROSPECT_PASS\n\n");
        string_builder_append_cstr(GEN, "#include \"justengine.h\"\n");

        for (usize i = 0; i < INTROSPECT_DATABASE.metadata.libnames.count; i++) {
            String db_libname = INTROSPECT_DATABASE.metadata.libnames.items[i];
            string_builder_append_format(GEN, "#include \"introspect_gen__%s.h\"\n", db_libname.cstr);
        }
        string_builder_append_cstr(GEN, "\n");
    
        for (usize i = 0; i < INTROSPECTED_STRUCTS.count; i++) {
            StructInfo* struct_info = &INTROSPECTED_STRUCTS.structs[i];
            write_introspect_structfields_header(GEN, struct_info, true);
        }
        string_builder_append_cstr(GEN, "\n");
    
        for (usize i = 0; i < INTROSPECTED_STRUCTS.count; i++) {
            StructInfo* struct_info = &INTROSPECTED_STRUCTS.structs[i];
            write_introspect_structtypeinfo_header(GEN, struct_info, true);
        }
        string_builder_append_cstr(GEN, "\n");

        write_intropsect_structtypeinfo_general_header(GEN, libname);
        string_builder_append_cstr(GEN, "\n");

        for (usize i = 0; i < INTROSPECTED_ENUMS.count; i++) {
            EnumInfo* enum_info = &INTROSPECTED_ENUMS.enums[i];
            write_introspect_enum_header(GEN, enum_info);
        }
        string_builder_append_cstr(GEN, "\n");
        
        write_intropsect_enum_general_header(GEN, libname);
        string_builder_append_cstr(GEN, "\n");
    
        string_builder_append_cstr(GEN, "#endif\n\n");
    }
    // ------------

    // -- IMPL ----
    {
        StringBuilder* GEN = &GEN_IMPL;

        string_builder_append_cstr(GEN, "#include \"justengine.h\"\n\n");

        for (usize i = 0; i < INTROSPECT_DATABASE.metadata.libnames.count; i++) {
            String db_libname = INTROSPECT_DATABASE.metadata.libnames.items[i];
            string_builder_append_format(GEN, "#include \"introspect_gen__%s.h\"\n", db_libname.cstr);
        }
        string_builder_append_cstr(GEN, "\n");
    
        // header

        for (usize i = 0; i < INTROSPECTED_STRUCTS.count; i++) {
            StructInfo* struct_info = &INTROSPECTED_STRUCTS.structs[i];
            write_introspect_structfields_header(GEN, struct_info, false);
        }
        string_builder_append_cstr(GEN, "\n");
    
        for (usize i = 0; i < INTROSPECTED_STRUCTS.count; i++) {
            StructInfo* struct_info = &INTROSPECTED_STRUCTS.structs[i];
            write_introspect_structtypeinfo_header(GEN, struct_info, false);
        }
        string_builder_append_cstr(GEN, "\n");

        write_intropsect_structtypeinfo_general_header(GEN, libname);
        string_builder_append_cstr(GEN, "\n");

        for (usize i = 0; i < INTROSPECTED_ENUMS.count; i++) {
            EnumInfo* enum_info = &INTROSPECTED_ENUMS.enums[i];
            write_introspect_enum_header(GEN, enum_info);
        }
        string_builder_append_cstr(GEN, "\n");
        
        write_intropsect_enum_general_header(GEN, libname);
        string_builder_append_cstr(GEN, "\n");

        // impl

        for (usize i = 0; i < INTROSPECTED_STRUCTS.count; i++) {
            StructInfo* struct_info = &INTROSPECTED_STRUCTS.structs[i];
            write_introspect_structfields_impl(GEN, struct_info);
        }
        string_builder_append_cstr(GEN, "\n");
    
        for (usize i = 0; i < INTROSPECTED_STRUCTS.count; i++) {
            StructInfo* struct_info = &INTROSPECTED_STRUCTS.structs[i];
            write_introspect_structtypeinfo_impl(GEN, struct_info);
        }
        string_builder_append_cstr(GEN, "\n");

        write_intropsect_structtypeinfo_general_impl(GEN, libname);
        string_builder_append_cstr(GEN, "\n");

        for (usize i = 0; i < INTROSPECTED_ENUMS.count; i++) {
            EnumInfo* enum_info = &INTROSPECTED_ENUMS.enums[i];
            write_introspect_enum_impl(GEN, enum_info);
        }
        string_builder_append_cstr(GEN, "\n");
        
        write_intropsect_enum_general_impl(GEN, libname);
        string_builder_append_cstr(GEN, "\n");
    }
    // ------------

    return (IntrospectGenPair) {
        .header = GEN_HEADER,
        .impl = GEN_IMPL,
    };
}

StringBuilder gen_introspect_database(String libname) {
    StringBuilder GEN_DB = string_builder_new();

    {
        StringBuilder* GEN = &GEN_DB;

        string_builder_append_cstr(GEN, "# metadata\n");
        string_builder_append_format(GEN, "%s\n", libname.cstr);
        for (usize i = 0; i < INTROSPECT_DATABASE.metadata.libnames.count; i++) {
            String db_libname = INTROSPECT_DATABASE.metadata.libnames.items[i];
            string_builder_append_format(GEN, "%s\n", db_libname.cstr);
        }
        string_builder_append_cstr(GEN, "\n");

        string_builder_append_cstr(GEN, "# struct_database\n");
        for (usize i = 0; i < INTROSPECTED_STRUCTS.count; i++) {
            StructInfo* struct_info = &INTROSPECTED_STRUCTS.structs[i];
            string_builder_append_format(GEN,
                "%s:%llu,%llu\n",
                struct_info->type_name.cstr, struct_info->layout.size, struct_info->layout.alignment
            );
        }
        string_builder_append_cstr(GEN, "\n");
    }

    return GEN_DB;
}

// typedef struct {
//     bool a;
//     union {
//         bool b;
//         union {
//             bool c;
//             int d;
//         };
//     } union(lead: b);
// } asd;

// void f(asd sd) {
//     sd.d;
// }

// FieldInfoExt parse_field_from_state_2(StringTokensIter* tokens_iter, StringTokenOut token, FieldParseState start_state);
FieldInfoExt parse_field_2(StringTokensIter* tokens_iter, StringTokenOut token);
UnionInfo parse_union_2(StringTokensIter* tokens_iter, StringTokenOut token);
StructInfo parse_struct_2(StringTokensIter* tokens_iter, StringTokenOut token);

void generate_introspect_for_struct(StringView struct_def) {
    usize curly_paren_open;
    usize curly_paren_close;
    for (usize i = 0; i < struct_def.count; i++) {
        if (struct_def.str[i] == '{') {
            curly_paren_open = i;
            break;
        }
    }
    for (int64 i = struct_def.count-1; i >= 0; i--) {
        if (struct_def.str[i] == '}') {
            curly_paren_close = i;
            break;
        }
    }

    if (curly_paren_open >= curly_paren_close) {
        PANIC("Syntax error: curly paren\n");
    }

    StructInfo struct_info = {0};
    struct_info.type_name = string_from_view(string_view_trimmed(string_view_slice_view(struct_def, curly_paren_close + 1, struct_def.count-1 - curly_paren_close - 1)));

    if (already_introspected(struct_info.type_name)) {
        JUST_LOG_INFO("Introspection already generated for type: %s.\n", struct_info.type_name.cstr);
        return;
    }

    // StringView struct_fields = string_slice_view(struct_def, curly_paren_open + 1, curly_paren_close - curly_paren_open - 1);

    usize tokens_count = ARRAY_LENGTH(field_parse_tokens__static);
    StringToken* field_parse_tokens = string_tokens_from_static(field_parse_tokens__static, tokens_count);
    StringTokensIter tokens_iter = string_view_iter_tokens(struct_def, field_parse_tokens, tokens_count);
    StringTokenOut token;
    
    peek_token(&tokens_iter, &token);
    // println_string_view(token.token);
    expect_token(&tokens_iter, Token_typedef);
    if (next_token(&tokens_iter, &token)) {
        StructInfo struct_info = parse_struct_2(&tokens_iter, token);
        dynarray_push_back(INTROSPECTED_STRUCTS, .structs, struct_info);
    }
    else {
        PANIC("Typedef parse error.\n");
    }
}

struct s {
    union us {
        const bool a;
        int i;
    };
};
void _f() {
    struct s sv;
    union us usv;
    sizeof(struct s);
    sizeof(union us);
}

FieldInfoExt parse_field_2(StringTokensIter* tokens_iter, StringTokenOut token) {
    bool is_union = false;
    UnionInfo union_info = {0};
    FieldInfo field_info = {0};
    FieldExtensions field_ext = {0};

    FieldParseState state = FieldParse_Begin;
    bool in_array_def = false;

    do {
        switch (state) {
        case FieldParse_Begin:
            switch (token.id) {
                case Token_const:
                    break;
                // case Token_struct: // TODO:
                case Token_union:
                    is_union = true;
                    union_info = parse_union_2(tokens_iter, token);

                    field_info.typename = cstr_clone(union_info.type_str);

                    usize union_header = 0;
                    for (usize i = 0; i < union_info.count; i++) {
                        FieldInfoExt* variant = &union_info.variants[i];
                        if (variant->field_ext.union_header) {
                            union_header = i;
                        }
                    }
                    field_info.union_header_variant = union_header;
                    field_info.fieldname = cstr_clone(union_info.variants[union_header].field_info.fieldname);

                    state = FieldParse_AfterType;
                    break;
                case Token_unsigned_short:
                case Token_unsigned_long:
                case Token_unsigned_long_long:
                case Token_unsigned_short_int:
                case Token_unsigned_long_int:
                case Token_unsigned_long_long_int:
                case Token_short:
                case Token_long:
                case Token_long_long:
                case Token_short_int:
                case Token_long_int:
                case Token_long_long_int:
                default:
                    field_info.typename = cstr_nclone(token.token.str, token.token.count);
                    state = FieldParse_AfterType;
                    break;
                }
            break;
        case FieldParse_AfterType:
            switch (token.id) {
            case Token_star:
                field_info.is_ptr = true;
                field_info.ptr_depth++;
                break;
            default:
                if (token.free_word) {
                    if (is_union) {
                        field_info.is_named_union = true;

                        String fname = string_new();
                        string_nappend_cstr(&fname, token.token.str, token.token.count);
                        string_push_char(&fname, '.');

                        string_append_cstr(&fname, field_info.fieldname);
                        std_free(field_info.fieldname);
                        // println_string(fname);
                        field_info.fieldname = fname.cstr;

                        field_info.union_name = cstr_nclone(token.token.str, token.token.count);
                    }
                    else {
                        field_info.fieldname = cstr_nclone(token.token.str, token.token.count);
                    }

                    state = FieldParse_AfterName;
                }
                else if (is_union) {
                    state = FieldParse_AfterName;
                    goto CASE_FieldParse_AfterName;
                }
                // else if (Token__startblock__extension < token.id && token.id < Token__endblock__extension) {
                //     field_info.name = cstr_nclone(token.token.str, token.token.count);
                //     state = FieldParse_AfterName;
                // }
                else {
                    JUST_LOG_DEBUG("token.id: %d\n", token.id);
                    JUST_LOG_DEBUG("token.free_word: %d\n", token.free_word);
                    JUST_LOG_DEBUG("token.token: "); println_string_view(token.token);
                    PANIC("Field parse error.\n");
                }
                break;
            }
            break;
        case FieldParse_AfterName:
            CASE_FieldParse_AfterName:
            if (in_array_def) {
                if (field_info.array_count == 0){
                    field_info.array_count = 1;
                }
                uint64 dim;
                if (!sv_parse_uint64(token.token, &dim)) {
                    PANIC("Array dim syntax error\n");
                }
                field_info.array_count *= dim;
                field_info.array_each_dimention_count[field_info.array_dimentions++] = dim;

                in_array_def = false;
            }
            switch (token.id) {
            case Token_sq_paren_open:
                in_array_def = true;
                field_info.is_array = true;
                break;
            case Token_sq_paren_close:
                in_array_def = false;
                break;
            case Token_semicolon:
                goto END_FIELD_PARSE;
                // FieldInfoExt field_info_ext = {
                //     .field_info = field_info,
                //     .field_ext = field_ext,
                // };
                // return field_info_ext;
                // dynarray_push_back(struct_info, .fields, field_info_ext);
                
                // state = FieldParse_Begin;
                // field_info = (FieldInfo) {0};
                // field_ext = (FieldExtensions) {0};
                // in_array_def = false;

                // break;
            // -- extensions --
            case Token_introspect_extension_ignore:
                field_ext.ext_ignore = true;
                expect_token(tokens_iter, Token_paren_open);
                expect_token(tokens_iter, Token_paren_close);
                break;
            case Token_introspect_extension_alias:
                field_ext.ext_alias = true;
                expect_token(tokens_iter, Token_paren_open);
                if (next_token(tokens_iter, &token)) {
                    if (token.free_word) {
                        field_ext.type_alias = string_from_view(token.token).cstr;
                    }
                    else {
                        PANIC("Extension syntax error.\n");
                    }
                }
                else {
                    PANIC("Extension syntax error.\n");
                }
                expect_token(tokens_iter, Token_paren_close);
                break;
            case Token_introspect_extension_union_header:
                field_ext.union_header = true;
                expect_token(tokens_iter, Token_paren_open);
                expect_token(tokens_iter, Token_paren_close);
                break;
            case Token_introspect_extension_mode_discriminated_union:
                field_ext.ext_discriminated_union = true;
                expect_token(tokens_iter, Token_paren_open);
                // expect_token_cstr(tokens_iter, "discriminant");
                // expect_token(tokens_iter, Token_colon);
                if (next_token(tokens_iter, &token)) {
                    field_ext.discriminant_field = string_from_view(token.token).cstr;
                }
                else {
                    PANIC("Extension syntax error.\n");
                }
                expect_token(tokens_iter, Token_paren_close);
                break;
            case Token_introspect_extension_mode_cstr:
                field_ext.ext_mode_cstr = true;
                expect_token(tokens_iter, Token_paren_open);
                expect_token(tokens_iter, Token_paren_close);
                break;
            case Token_introspect_extension_mode_dynarray:
                field_ext.ext_mode_dynarray = true;
                expect_token(tokens_iter, Token_paren_open);
                // expect_token_cstr(tokens_iter, "count");
                // expect_token(tokens_iter, Token_colon);
                if (next_token(tokens_iter, &token)) {
                    field_ext.dynarray_count_field = string_from_view(token.token).cstr;
                }
                else {
                    PANIC("Extension syntax error.\n");
                }
                expect_token(tokens_iter, Token_paren_close);
                break;
            case Token_introspect_extension_mode_string:
                field_ext.ext_mode_string = true;
                expect_token(tokens_iter, Token_paren_open);
                // expect_token_cstr(tokens_iter, "count");
                // expect_token(tokens_iter, Token_colon);
                if (next_token(tokens_iter, &token)) {
                    field_ext.string_count_field = string_from_view(token.token).cstr;
                }
                else {
                    PANIC("Extension syntax error.\n");
                }
                expect_token(tokens_iter, Token_paren_close);
                break;
            }
        }
    } while (next_token(tokens_iter, &token));
    END_FIELD_PARSE:

    FieldInfoExt field = {
        .is_union = is_union,
        .union_info = union_info,
        .field_info = field_info,
        .field_ext = field_ext,
    };
    // if (is_union) {
    //     union_info.self_info = field_info;
    //     field.union_info = union_info;
    // }
    // else {
    //     field.field_info = field_info;
    // }

    return field;
}

// TODO: handle union within union
UnionInfo parse_union_2(StringTokensIter* tokens_iter, StringTokenOut token) {
    UnionInfo union_info = {0};

    StringView start = tokens_iter->cursor;

    ASSERT(token.id == Token_union);
    while (next_token(tokens_iter, &token)) {
        if (token.free_word) {
            // union struct name
            continue;
        }
        switch (token.id) {
        case Token_cr_paren_open:
            goto START_PARSE_UNION_FIELDS;
        default:
            PANIC("Union parse error.\n");
        }
    }

    START_PARSE_UNION_FIELDS:
    while(next_token(tokens_iter, &token)) {
        switch (token.id) {
        case Token_cr_paren_close:
            goto END_PARSE_UNION_FIELDS;

        // -- Field Start
        // case Token_struct: // TODO:
        // case Token_union: // TODO:
        case Token_const:
        case Token_unsigned_short:
        case Token_unsigned_long:
        case Token_unsigned_long_long:
        case Token_unsigned_short_int:
        case Token_unsigned_long_int:
        case Token_unsigned_long_long_int:
        case Token_short:
        case Token_long:
        case Token_long_long:
        case Token_short_int:
        case Token_long_int:
        case Token_long_long_int:
            FieldInfoExt field = parse_field_2(tokens_iter, token);
            dynarray_push_back(union_info, .variants, field);
            break;
        default:
            if (token.free_word) {
                FieldInfoExt field = parse_field_2(tokens_iter, token);
                dynarray_push_back(union_info, .variants, field);
            }
            else {
                string_view_use_as_cstr(token.token, char* token_cstr, ({
                    PANIC("Union parse error. Unexpected token: %d, %s\n", token.id, token_cstr);
                }));
            }
            break;
        }
        // -- Field End
    };
    END_PARSE_UNION_FIELDS:

    StringView end = tokens_iter->cursor;
    StringView traversed = string_view_slice_view(start, 0, start.count - end.count);

    String type_str = string_from_cstr("union");

    bool in_whitespace = false;
    for (usize i = 0; i < traversed.count; i++) {
        char ch = traversed.str[i];
        bool ch_is_whitespace = char_is_whitespace(ch);

        if (!in_whitespace && !ch_is_whitespace) {
            string_push_char(&type_str, ch);
        }
        else if (!in_whitespace && ch_is_whitespace) {
            string_push_char(&type_str, ' ');
            in_whitespace = true;
        }
        else if (in_whitespace && !ch_is_whitespace) {
            string_push_char(&type_str, ch);
            in_whitespace = false;
        }
        else { // if (in_whitespace && ch_is_whitespace)
            continue;
        }
    }
    JUST_LOG_INFO("union type_str: %s\n", type_str.cstr);
    StringView s1 = string_as_view(type_str);
    StringView s2 = string_view_trimmed(s1);
    String s3 = string_from_view(s2);
    // println_string_view(s1);
    // println_string_view(s2);
    // println_string(s3);
    String type_str_trimmed = string_from_view(string_view_trimmed(string_as_view(type_str)));
    free_string(type_str);

    JUST_LOG_INFO("union type_str: %s\n", type_str_trimmed.cstr);

    union_info.type_str = type_str_trimmed.cstr;

    return union_info;
}

StructInfo parse_struct_2(StringTokensIter* tokens_iter, StringTokenOut token) {
    StructInfo struct_info = {0};

    JUST_LOG_DEBUG("token.id: %d\n", token.id);
    ASSERT(token.id == Token_struct);
    while (next_token(tokens_iter, &token)) {
        if (token.free_word) {
            // struct name
            struct_info.type_name = string_from_view(token.token);
            continue;
        }
        switch (token.id) {
        case Token_cr_paren_open:
            goto START_PARSE_STRUCT_FIELDS;
        default:
            PANIC("Struct parse error.\n");
        }
    }

    START_PARSE_STRUCT_FIELDS:
    while(next_token(tokens_iter, &token)) {
        switch (token.id) {
        case Token_cr_paren_close:
            goto END_PARSE_STRUCT_FIELDS;

        // -- Field Start
        // case Token_struct: // TODO:
        case Token_union:
            // FieldInfoExt union_field = parse_union_2(tokens_iter, token);
            // dynarray_push_back(struct_info, .fields, union_field);
            // break;
        case Token_const:
        case Token_unsigned_short:
        case Token_unsigned_long:
        case Token_unsigned_long_long:
        case Token_unsigned_short_int:
        case Token_unsigned_long_int:
        case Token_unsigned_long_long_int:
        case Token_short:
        case Token_long:
        case Token_long_long:
        case Token_short_int:
        case Token_long_int:
        case Token_long_long_int:
            FieldInfoExt field = parse_field_2(tokens_iter, token);
            dynarray_push_back(struct_info, .fields, field);
            break;
        default:
            if (token.free_word) {
                FieldInfoExt field = parse_field_2(tokens_iter, token);
                dynarray_push_back(struct_info, .fields, field);
            }
            else {
                string_view_use_as_cstr(token.token, char* token_cstr, ({
                    PANIC("Struct parse error. Unexpected token: %d, %s\n", token.id, token_cstr);
                }));
            }
            break;
        }
        // -- Field End
    };
    END_PARSE_STRUCT_FIELDS:

    while (next_token(tokens_iter, &token)) {
        if (token.free_word) {
            // type name
            struct_info.type_name = string_from_view(token.token);
            continue;
        }
        switch (token.id) {
        case Token_semicolon:
            if (struct_info.type_name.count == 0) {
                PANIC("Struct parse error. No name defined.\n");
            }
            goto END_PARSE_STRUCT;
        default:
            PANIC("Struct parse error.\n");
        }
    }

    END_PARSE_STRUCT:
    return struct_info;
}

// typedef enum {
//     EnumMemberParse_Begin,
//     EnumMemberParse_AfterName,
//     EnumMemberParse_AfterEquals,
//     EnumMemberParse_AfterValue,
//     EnumMemberParse_End,
// } EnumMemberParseState;

EnumMemberInfo parse_enum_member(StringTokensIter* tokens_iter, StringTokenOut token) {
    EnumMemberInfo enum_member_info = {0};

    // EnumMemberParseState state = EnumMemberParse_Begin;

    enum_member_info.name = cstr_nclone(token.token.str, token.token.count);
    // state = EnumMemberParse_AfterName;
    JUST_LOG_INFO("enum member: %s\n", enum_member_info.name);

    while(next_token(tokens_iter, &token)) {
        JUST_LOG_INFO("token: %d\n", token.id);
        switch (token.id) {
        // case Token_cr_paren_close: // TODO: handle last member no comma at the end 
        case Token_comma:
            enum_member_info.value = NULL;
            enum_member_info.iota = true;
            goto ENUM_MEMBER_PARSE_END;
        case Token_introspect_extension_defines_invalid:
            enum_member_info.defines_invalid = true;
            expect_token(tokens_iter, Token_paren_open);
            expect_token(tokens_iter, Token_paren_close);
            break;
        case Token_equals:
            // TODO: handle last member no comma at the end 
            StringViewPair svp = string_view_split_on_first(tokens_iter->cursor, ',');
            JUST_LOG_INFO("value: [");
            // print_string_view(svp.first);
            // printf("]\n");
            tokens_iter->cursor = svp.second;
            StringView enum_value = string_view_trimmed(svp.first);
            JUST_LOG_INFO("enum_value: [");
            // print_string_view(enum_value);
            // printf("]\n");
            if (enum_value.count != 0) {
                enum_member_info.value = string_from_view(enum_value).cstr;
                enum_member_info.iota = false;
                // expect_token(tokens_iter, Token_comma);
                goto ENUM_MEMBER_PARSE_END;
            }
            break;
        default:
            PANIC("Enum parse error.\n");
        }

        // switch (state) {
        // case EnumMemberParse_AfterName:
        //     switch (token.id) {
        //     // case Token_cr_paren_close: // TODO: handle last member no comma at the end 
        //     case Token_comma:
        //         enum_member_info.value = NULL;
        //         enum_member_info.iota = true;
        //         goto ENUM_MEMBER_PARSE_END;
        //     case Token_equals:
        //         StringViewPair svp = string_view_split_on_first(tokens_iter->cursor, ',');
        //         StringView enum_value = string_view_trimmed(svp.first);
        //         if (enum_value.count != 0) {
        //             enum_member_info.value = string_from_view(enum_value).cstr;
        //             enum_member_info.iota = false;
        //         }
        //         tokens_iter->cursor = svp.second;
        //         break;
        //     }
        //     break;
        // case EnumMemberParse_AfterEquals:
        //     if (token.free_word) {
        //         enum_member_info.value = cstr_nclone(token.token.str, token.token.count);
        //         enum_member_info.iota = false;
        //         state = EnumMemberParse_AfterValue;
        //     }
        //     else {
        //         PANIC("Enum parse error.\n");
        //     }
        //     break;
        // case EnumMemberParse_AfterValue:
        //     switch (token.id) {
        //     case Token_comma:
        //         goto ENUM_MEMBER_PARSE_END;
        //     case Token_introspect_extension_defines_invalid:
        //         enum_member_info.defines_invalid = true;
        //         expect_token(tokens_iter, Token_paren_open);
        //         expect_token(tokens_iter, Token_paren_close);
        //         break;
        //     }
        //     break;
        // default:
        //     PANIC("Enum parse error.\n");
        // }
    };

    ENUM_MEMBER_PARSE_END:
    return enum_member_info;
}

EnumInfo parse_enum(StringTokensIter* tokens_iter, StringTokenOut token) {
    EnumInfo enum_info = {0};

    JUST_LOG_DEBUG("token.id: %d\n", token.id);
    ASSERT(token.id == Token_enum);
    while (next_token(tokens_iter, &token)) {
        if (token.free_word) {
            // struct name
            enum_info.type_name = string_from_view(token.token);
            continue;
        }
        switch (token.id) {
        case Token_cr_paren_open:
            goto START_PARSE_ENUM_MEMBERS;
        default:
            PANIC("Enum parse error.\n");
        }
    }

    START_PARSE_ENUM_MEMBERS:
    while(next_token(tokens_iter, &token)) {
        if (token.free_word) {
            EnumMemberInfo member = parse_enum_member(tokens_iter, token);
            dynarray_push_back(enum_info, .members, member);
        }
        else if (token.id == Token_cr_paren_close) {
            goto END_PARSE_ENUM_MEMBERS;
        }
        else {
            string_view_use_as_cstr(token.token, char* token_cstr, ({
                PANIC("Enum parse error. Unexpected token: %d, %s\n", token.id, token_cstr);
            }));
        }
    }
    
    END_PARSE_ENUM_MEMBERS:
    while (next_token(tokens_iter, &token)) {
        if (token.free_word) {
            // type name
            enum_info.type_name = string_from_view(token.token);
            continue;
        }
        switch (token.id) {
        case Token_semicolon:
            if (enum_info.type_name.count == 0) {
                PANIC("Enum parse error. No name defined.\n");
            }
            goto END_PARSE_ENUM;
        default:
            PANIC("Enum parse error.\n");
        }
    }

    END_PARSE_ENUM:
    return enum_info;
}

void generate_introspect_for_enum(StringView enum_def) {
    usize curly_paren_open;
    usize curly_paren_close;
    for (usize i = 0; i < enum_def.count; i++) {
        if (enum_def.str[i] == '{') {
            curly_paren_open = i;
            break;
        }
    }
    for (int64 i = enum_def.count-1; i >= 0; i--) {
        if (enum_def.str[i] == '}') {
            curly_paren_close = i;
            break;
        }
    }

    if (curly_paren_open >= curly_paren_close) {
        PANIC("Syntax error: curly paren\n");
    }

    EnumInfo enum_info = {0};
    enum_info.type_name = string_from_view(string_view_trimmed(string_view_slice_view(enum_def, curly_paren_close + 1, enum_def.count-1 - curly_paren_close - 1)));

    if (already_introspected(enum_info.type_name)) {
        JUST_LOG_INFO("Introspection already generated for type: %s.\n", enum_info.type_name.cstr);
        return;
    }

    usize tokens_count = ARRAY_LENGTH(field_parse_tokens__static);
    StringToken* field_parse_tokens = string_tokens_from_static(field_parse_tokens__static, tokens_count);
    StringTokensIter tokens_iter = string_view_iter_tokens(enum_def, field_parse_tokens, tokens_count);
    StringTokenOut token;
    
    peek_token(&tokens_iter, &token);
    // println_string_view(token.token);
    expect_token(&tokens_iter, Token_typedef);
    if (next_token(&tokens_iter, &token)) {
        EnumInfo enum_info = parse_enum(&tokens_iter, token);
        dynarray_push_back(INTROSPECTED_ENUMS, .enums, enum_info);
    }
    else {
        PANIC("Typedef parse error.\n");
    }
}

// FieldInfoExt parse_field(StringTokensIter* tokens_iter, FieldParseState start_state);
// FieldInfoExt parse_union(StringTokensIter* tokens_iter);

// FieldInfoExt parse_field(StringTokensIter* tokens_iter, FieldParseState start_state) {
//     FieldParseState state = start_state; // FieldParse_Begin
//     StringTokenOut token;

//     bool is_union = false;
//     FieldInfo field_info = {0};
//     UnionInfo union_info = {0};
//     FieldExtensions field_ext = {0};
//     bool in_array_def = false;

//     FieldInfoExt field_info_ext;

//     while (next_token(tokens_iter, &token)) {
//         if (Token__startblock__extension < token.id && token.id < Token__endblock__extension) {
//             state = FieldParse_AfterName;
//         }
//         switch (state) {
//         case FieldParse_Begin:
//             switch (token.id) {
//                 case Token_const:
//                     break;
//                 case Token_union:
//                     field_info_ext = parse_union(tokens_iter);
//                     goto END_FIELD_RETURN;
//                 case Token_unsigned_short:
//                 case Token_unsigned_long:
//                 case Token_unsigned_long_long:
//                 case Token_unsigned_short_int:
//                 case Token_unsigned_long_int:
//                 case Token_unsigned_long_long_int:
//                 case Token_short:
//                 case Token_long:
//                 case Token_long_long:
//                 case Token_short_int:
//                 case Token_long_int:
//                 case Token_long_long_int:
//                 default:
//                     field_info.type_str = cstr_nclone(token.token.str, token.token.count);
//                     state = FieldParse_AfterType;
//                     break;
//                 }
//             break;
//         case FieldParse_AfterType:
//             switch (token.id) {
//             case Token_star:
//                 field_info.is_ptr = true;
//                 field_info.ptr_depth++;
//                 break;
//             default:
//                 field_info.name = cstr_nclone(token.token.str, token.token.count);
//                 state = FieldParse_AfterName;
//                 break;
//             }
//             break;
//         case FieldParse_AfterName:
//             if (in_array_def) {
//                 if (field_info.count == 0){
//                     field_info.count = 1;
//                 }
//                 uint64 dim;
//                 bool success = sv_parse_uint64(token.token, &dim);
//                 if (!success) {
//                     PANIC("Array dim syntax error\n");
//                 }
//                 field_info.count *= dim;
//                 field_info.array_dim_counts[field_info.array_dim++] = dim;

//                 in_array_def = false;
//             }
//             switch (token.id) {
//             case Token_sq_paren_open:
//                 in_array_def = true;
//                 field_info.is_array = true;
//                 break;
//             case Token_sq_paren_close:
//                 in_array_def = false;
//                 break;
//             case Token_semicolon:
//                 goto END_FIELD;
//                 // FieldInfoExt field_info_ext = {
//                 //     .field_info = field_info,
//                 //     .field_ext = field_ext,
//                 // };
//                 // return field_info_ext;
//                 // dynarray_push_back(struct_info, .fields, field_info_ext);
                
//                 // state = FieldParse_Begin;
//                 // field_info = (FieldInfo) {0};
//                 // field_ext = (FieldExtensions) {0};
//                 // in_array_def = false;

//                 // break;
//             // -- extensions --
//             case Token_introspect_extension_alias:
//                 field_ext.ext_alias = true;
//                 expect_token(tokens_iter, Token_paren_open);
//                 if (next_token(tokens_iter, &token)) {
//                     if (token.free_word) {
//                         field_ext.type_alias = string_from_view(token.token).cstr;
//                     }
//                     else {
//                         PANIC("Extension syntax error.\n");
//                     }
//                 }
//                 else {
//                     PANIC("Extension syntax error.\n");
//                 }
//                 expect_token(tokens_iter, Token_paren_close);
//                 break;
//             case Token_introspect_extension_union_header:
//                 field_ext.union_header = true;
//                 expect_token(tokens_iter, Token_paren_open);
//                 expect_token(tokens_iter, Token_paren_close);
//                 break;
//             case Token_introspect_extension_mode_discriminated_union:
//                 field_ext.ext_discriminated_union = true;
//                 expect_token(tokens_iter, Token_paren_open);
//                 expect_token(tokens_iter, Token_introspect_extension_key_discriminant);
//                 expect_token(tokens_iter, Token_colon);
//                 if (next_token(tokens_iter, &token)) {
//                     field_ext.discriminant_field = string_from_view(token.token).cstr;
//                 }
//                 else {
//                     PANIC("Extension syntax error.\n");
//                 }
//                 expect_token(tokens_iter, Token_paren_close);
//                 break;
//             case Token_introspect_extension_mode_cstr:
//                 field_ext.ext_mode_cstr = true;
//                 expect_token(tokens_iter, Token_paren_open);
//                 expect_token(tokens_iter, Token_paren_close);
//                 break;
//             case Token_introspect_extension_mode_dynarray:
//                 field_ext.ext_mode_dynarray = true;
//                 expect_token(tokens_iter, Token_paren_open);
//                 expect_token(tokens_iter, Token_introspect_extension_key_count);
//                 expect_token(tokens_iter, Token_colon);
//                 if (next_token(tokens_iter, &token)) {
//                     field_ext.dynarray_count_field = string_from_view(token.token).cstr;
//                 }
//                 else {
//                     PANIC("Extension syntax error.\n");
//                 }
//                 expect_token(tokens_iter, Token_paren_close);
//                 break;
//             case Token_introspect_extension_mode_string:
//                 field_ext.ext_mode_string = true;
//                 expect_token(tokens_iter, Token_paren_open);
//                 expect_token(tokens_iter, Token_introspect_extension_key_count);
//                 expect_token(tokens_iter, Token_colon);
//                 if (next_token(tokens_iter, &token)) {
//                     field_ext.string_count_field = string_from_view(token.token).cstr;
//                 }
//                 else {
//                     PANIC("Extension syntax error.\n");
//                 }
//                 expect_token(tokens_iter, Token_paren_close);
//                 break;
//             }
//         }
//     }

//     END_FIELD:
//     field_info_ext.is_union = is_union;
//     field_info_ext.field_ext = field_ext;
//     if (is_union) {
//         field_info_ext.union_info = union_info;
//     }
//     else {
//         field_info_ext.field_info = field_info;
//     }

//     END_FIELD_RETURN:
//     return field_info_ext;
// }

// FieldInfoExt parse_union(StringTokensIter* tokens_iter) {
//     UnionInfo union_info = {0};
//     FieldExtensions field_ext = {0};

//     StringTokenOut token;

//     expect_token(tokens_iter, Token_cr_paren_open);
//     while (peek_token(tokens_iter, &token)) {
//         if (token.id == Token_cr_paren_close) {
//             break;
//         }
//         else {
//             FieldInfoExt field_info_ext = parse_field(tokens_iter, FieldParse_Begin);
//             dynarray_push_back(union_info, .variants, field_info_ext);
//         }
//     }
//     expect_token(tokens_iter, Token_cr_paren_close);

//     if (!peek_token(tokens_iter, &token)) {
//         PANIC("Union parse error\n");
//     }
//     if (token.id == Token_semicolon) {
//         // return union_info;
//     }
//     else {
//         FieldInfoExt self_info_ext = parse_field(tokens_iter, FieldParse_AfterType);
//         union_info.self_info = self_info_ext.field_info;
//         field_ext = self_info_ext.field_ext;
//     }

//     return (FieldInfoExt) {
//         .is_union = true,
//         .union_info = union_info,
//         .field_ext = field_ext,
//     };
// }

// void generate_introspect_for_struct(String struct_def) {
//     usize curly_paren_open;
//     usize curly_paren_close;
//     for (usize i = 0; i < struct_def.count; i++) {
//         if (struct_def.str[i] == '{') {
//             curly_paren_open = i;
//             break;
//         }
//     }
//     for (int64 i = struct_def.count-1; i >= 0; i--) {
//         if (struct_def.str[i] == '}') {
//             curly_paren_close = i;
//             break;
//         }
//     }

//     if (curly_paren_open >= curly_paren_close) {
//         PANIC("Syntax error: curly paren\n");
//     }
    
//     StructInfo struct_info = {0};
//     struct_info.type_name = string_from_view(string_view_trimmed(string_slice_view(struct_def, curly_paren_close + 1, struct_def.count-1 - curly_paren_close - 1)));

//     if (already_introspected(struct_info.type_name)) {
//         JUST_LOG_INFO("Introspection already generated for type: %s.\n", struct_info.type_name.cstr);
//         return;
//     }

//     StringView struct_fields = string_slice_view(struct_def, curly_paren_open + 1, curly_paren_close - curly_paren_open - 1);

//     usize tokens_count = ARRAY_LENGTH(field_parse_tokens__static);
//     StringToken* field_parse_tokens = string_tokens_from_static(field_parse_tokens__static, tokens_count);
//     StringTokensIter tokens_iter = string_view_iter_tokens(struct_fields, field_parse_tokens, tokens_count);
//     StringTokenOut token;

//     FieldParseState state = FieldParse_Begin;
//     FieldInfo field_info = {0};
//     FieldExtensions field_ext = {0};
//     bool in_array_def = false;

//     // usize i = 0;
//     while (next_token(&tokens_iter, &token)) {
//         switch (state) {
//         case FieldParse_Begin:
//             switch (token.id) {
//                 case Token_const:
//                     break;
//                 case Token_unsigned_short:
//                 case Token_unsigned_long:
//                 case Token_unsigned_long_long:
//                 case Token_unsigned_short_int:
//                 case Token_unsigned_long_int:
//                 case Token_unsigned_long_long_int:
//                 case Token_short:
//                 case Token_long:
//                 case Token_long_long:
//                 case Token_short_int:
//                 case Token_long_int:
//                 case Token_long_long_int:
//                 default:
//                     field_info.type_str = cstr_nclone(token.token.str, token.token.count);
//                     state = FieldParse_AfterType;
//                     break;
//                 }
//             break;
//         case FieldParse_AfterType:
//             switch (token.id) {
//             case Token_star:
//                 field_info.is_ptr = true;
//                 field_info.ptr_depth++;
//                 break;
//             default:
//                 field_info.name = cstr_nclone(token.token.str, token.token.count);
//                 state = FieldParse_AfterName;
//                 break;
//             }
//             break;
//         case FieldParse_AfterName:
//             if (in_array_def) {
//                 if (field_info.count == 0){
//                     field_info.count = 1;
//                 }
//                 uint64 dim;
//                 bool success = sv_parse_uint64(token.token, &dim);
//                 if (!success) {
//                     PANIC("Array dim syntax error\n");
//                 }
//                 field_info.count *= dim;
//                 field_info.array_dim_counts[field_info.array_dim++] = dim;

//                 in_array_def = false;
//             }
//             switch (token.id) {
//             case Token_sq_paren_open:
//                 in_array_def = true;
//                 field_info.is_array = true;
//                 break;
//             case Token_sq_paren_close:
//                 in_array_def = false;
//                 break;
//             case Token_semicolon:
//                 FieldInfoExt field_info_ext = {
//                     .field_info = field_info,
//                     .field_ext = field_ext,
//                 };
//                 dynarray_push_back(struct_info, .fields, field_info_ext);
                
//                 state = FieldParse_Begin;
//                 field_info = (FieldInfo) {0};
//                 field_ext = (FieldExtensions) {0};
//                 in_array_def = false;

//                 break;
//             // -- extensions --
//             case Token_introspect_extension_alias:
//                 field_ext.ext_alias = true;
//                 expect_token(&tokens_iter, Token_paren_open);
//                 if (next_token(&tokens_iter, &token)) {
//                     if (token.free_word) {
//                         field_ext.type_alias = string_from_view(token.token).cstr;
//                     }
//                     else {
//                         PANIC("Extension syntax error.\n");
//                     }
//                 }
//                 else {
//                     PANIC("Extension syntax error.\n");
//                 }
//                 expect_token(&tokens_iter, Token_paren_close);
//                 break;
//             case Token_introspect_extension_mode_cstr:
//                 field_ext.ext_mode_cstr = true;
//                 expect_token(&tokens_iter, Token_paren_open);
//                 expect_token(&tokens_iter, Token_paren_close);
//                 break;
//             case Token_introspect_extension_mode_dynarray:
//                 field_ext.ext_mode_dynarray = true;
//                 expect_token(&tokens_iter, Token_paren_open);
//                 expect_token(&tokens_iter, Token_introspect_extension_key_count);
//                 expect_token(&tokens_iter, Token_colon);
//                 if (next_token(&tokens_iter, &token)) {
//                     field_ext.dynarray_count_field = string_from_view(token.token).cstr;
//                 }
//                 else {
//                     PANIC("Extension syntax error.\n");
//                 }
//                 expect_token(&tokens_iter, Token_paren_close);
//                 break;
//             case Token_introspect_extension_mode_string:
//                 field_ext.ext_mode_string = true;
//                 expect_token(&tokens_iter, Token_paren_open);
//                 expect_token(&tokens_iter, Token_introspect_extension_key_count);
//                 expect_token(&tokens_iter, Token_colon);
//                 if (next_token(&tokens_iter, &token)) {
//                     field_ext.string_count_field = string_from_view(token.token).cstr;
//                 }
//                 else {
//                     PANIC("Extension syntax error.\n");
//                 }
//                 expect_token(&tokens_iter, Token_paren_close);
//                 break;
//             }
//         }
//     }

//     dynarray_push_back(INTROSPECTED_STRUCTS, .structs, struct_info);

//     free_tokens_iter(&tokens_iter);
// }

typedef enum {
    STATE_STRUCT_BEGIN = 0,
    STATE_CURLY_PAREN_OPEN_RECEIVED,
    STATE_CURLY_PAREN_CLOSE_RECEIVED,
} ParseStructDefState;

bool generate_introspect(String int_filename) {
    FILE* file = fopen(int_filename.cstr, "r");
    if (file == NULL) {
        JUST_LOG_ERROR("Error opening file: [%s]\n", int_filename.cstr);
        return false;
    }

    String cmd_introspect = string_from_cstr("_introspect");
    string_append_cstr(&cmd_introspect, "__just_to_make_sure_no_token_overlap__");

    uint32 i = 0;
    bool gen_introspect = false;
    
    String struct_def_str = string_with_capacity(100);
    ParseStructDefState state = STATE_STRUCT_BEGIN;

    char ch;
    int32 paren_state = 0;
    usize paren_open_pos = 0;
    while ((ch = fgetc(file)) != EOF) {
        if (gen_introspect) {
            string_push_char(&struct_def_str, ch);
            switch (state) {
            case STATE_STRUCT_BEGIN:
                if (ch == '{') {
                    paren_state++;
                    paren_open_pos = struct_def_str.count - 1;
                    state = STATE_CURLY_PAREN_OPEN_RECEIVED;
                }
                break;
            case STATE_CURLY_PAREN_OPEN_RECEIVED:
                if (ch == '{') {
                    paren_state++;
                }
                else if (ch == '}') {
                    paren_state--;
                    if (paren_state == 0) {
                        state = STATE_CURLY_PAREN_CLOSE_RECEIVED;
                    }
                    else if (paren_state < 0) {
                        PANIC("Curly Paren Error\n");
                    }
                }
                break;
            case STATE_CURLY_PAREN_CLOSE_RECEIVED:
                if (ch == ';') {
                    StringView struct_def_view = string_as_view(struct_def_str);
                    StringView kind_substr = string_view_slice_view(struct_def_view, 0, paren_open_pos + 1);
                    // println_string_view(kind_substr);
                    if (string_view_contains_cstr(kind_substr, "enum")) {
                        JUST_LOG_DEBUG("is enum\n");
                        generate_introspect_for_enum(struct_def_view);
                    }
                    else {
                        JUST_LOG_DEBUG("is struct\n");
                        generate_introspect_for_struct(struct_def_view);
                    }
                    clear_string(&struct_def_str);
                    gen_introspect = false;
                    state = STATE_STRUCT_BEGIN;
                }
                break;
            }
        }
        else {
            if (ch == cmd_introspect.str[i]) {
                i++;
            }
            else {
                i = 0;
            }
            if (i == cmd_introspect.count) {
                i = 0;
                gen_introspect = true;
            }
        }
    }

    fclose(file);
    return true;
}

#include <dirent.h>
#include <sys/stat.h>

typedef struct {
    String full_path;
    String filename;
} FileEntry;

typedef struct {
    usize count;
    usize capacity;
    FileEntry* items;
} FileEntryList;

String SCANROOT = {0};
StringList EXCLUDE_FILES = {0};
StringList EXCLUDE_DIRS = {0};

void add_as_excluded_file(String filepath) {
    String excluded_filepath = string_new();
    string_append_format(excluded_filepath, "%s/%s", SCANROOT, filepath);
    dynarray_push_back(EXCLUDE_FILES, .items, excluded_filepath);
}

bool is_file_excluded(String filepath) {
    for (usize i = 0; i < EXCLUDE_FILES.count; i++) {
        if (ss_equals(EXCLUDE_FILES.items[i], filepath)) {
            return true;
        }
    }
    return false;
}

void add_as_excluded_dir(String dirpath) {
    String excluded_dirpath = string_new();
    string_append_format(excluded_dirpath, "%s/%s", SCANROOT, dirpath);
    dynarray_push_back(EXCLUDE_FILES, .items, dirpath);
}

bool is_dir_excluded(String dirpath) {
    for (usize i = 0; i < EXCLUDE_DIRS.count; i++) {
        if (ss_equals(EXCLUDE_DIRS.items[i], dirpath)) {
            return true;
        }
    }
    return false;
}

void files_in_directory_recursive(String path, FileEntryList* file_entries) {
    DIR* dir = opendir(path.cstr);
    if (!dir) {
        PANIC("Error opening dir: \"%s\"\n", path.cstr);
    }

    struct dirent* entry;
    while ((entry = readdir(dir)) != NULL) {
        if (std_strcmp(entry->d_name, ".") == 0 || std_strcmp(entry->d_name, "..") == 0) {
            continue;
        }

        String full_path = string_with_capacity(256);
        string_append_format(full_path, "%s/%s", path.cstr, entry->d_name);

        struct stat path_stat;
        if (stat(full_path.cstr, &path_stat) != 0) {
            PANIC("stat failed for: \"%s\"\n", full_path.cstr);
        }

        if (S_ISDIR(path_stat.st_mode)) {
            if (!is_dir_excluded(full_path)) {
                files_in_directory_recursive(full_path, file_entries);
            }
            free_string(full_path);
        }
        else {
            if (is_file_excluded(full_path)) {
                free_string(full_path);
            }
            else {
                String filename = string_from_cstr(entry->d_name);
                StringView ext = string_split_on_last(filename, '.').second;
                
                bool include_by_ext =
                    svcs_equals(ext, "c")
                    || svcs_equals(ext, "h");

                if (include_by_ext) {
                    FileEntry file_entry = {
                        .full_path = full_path,
                        .filename = filename,
                    };
                    dynarray_push_back(*file_entries, .items, file_entry);
                }
            }
        }
    }

    closedir(dir);
}

void list_file_entries(String path, FileEntryList* file_entries) {
    struct stat path_stat;
    if (stat(path.cstr, &path_stat) != 0) {
        PANIC("stat failed for: \"%s\"\n", path.cstr);
    }

    if (S_ISDIR(path_stat.st_mode)) {
        files_in_directory_recursive(path, file_entries);
    }
    else {
        int i_last_slash = -1;
        for (int i = 0; i < path.count; i++) {
            char ch = path.str[i];
            if (ch == '/' || ch == '\\') {
                i_last_slash = i;
            }
        }
        int start = i_last_slash + 1;
        String filename = string_from_view(string_slice_view(path, start, path.count - start));

        FileEntry file_entry = {
            .full_path = clone_string(path),
            .filename = filename,
        };
        dynarray_push_back(*file_entries, .items, file_entry);
    }
}

typedef struct {
    usize count;
    usize capacity;
    usize* items;
} ProcessIds;

int main(int argc, char* argv[]) {
    SET_LOG_LEVEL(LOG_LEVEL_WARN);

    uint32 argc_self = 1;
    uint32 argc_known = 3;
    uint32 argc_left = argc_self + argc_known;

    if (argc <= argc_left) {
        PANIC("Please input [root directory for scanning] [root directory for output] [output lib name]\n");
    }
    
    String arg__scanroot_path = string_from_cstr(argv[1]);
    String arg__genroot_path = string_from_cstr(argv[2]);
    String arg__genlibname = string_from_cstr(argv[3]);

    String genoutput_header_path = string_new();
    string_append_format(genoutput_header_path, "%s/introspect_gen__%s.h", arg__genroot_path.cstr, arg__genlibname.cstr);
    String genoutput_impl_path = string_new();
    string_append_format(genoutput_impl_path, "%s/introspect_gen__%s.c", arg__genroot_path.cstr, arg__genlibname.cstr);
    String genoutput_db_path = string_new();
    string_append_format(genoutput_db_path, "%s/introspect_gen__%s.db", arg__genroot_path.cstr, arg__genlibname.cstr);

    // println_string(arg__scanroot_path);
    // println_string(arg__genroot_path);
    // println_string(arg__genlibname);
    
    // println_string(genoutput_header_path);
    // println_string(genoutput_impl_path);
    // println_string(genoutput_db_path);

    bool arg__gen_db = false;

    bool on_db_section = false;
    StringList db_paths = {0};
    StringList include_paths = {0};
    for (uint32 i = argc_left; i < argc; i++) {
        String arg = string_from_cstr(argv[i]);
        // println_string(arg);
        if (scs_equals(arg, "--start-db")) {
            on_db_section = true;
        }
        else if (scs_equals(arg, "--end-db")) {
            on_db_section = false;
        }
        else if (scs_equals(arg, "--gen-db")) {
            arg__gen_db = true;
        }
        else {
            if (on_db_section) {
                dynarray_push_back(db_paths, .items, arg);
            }
            else {
                dynarray_push_back(include_paths, .items, arg);
            }
        }
    }

    for (usize i = 0; i < db_paths.count; i++) {
        // println_string(db_paths.items[i]);
        add_introspect_database(db_paths.items[i]);
    }

    // printf("-- DB --\n");
    // printf("metadata\n");
    // for (usize i = 0; i < INTROSPECT_DATABASE.metadata.libnames.count; i++) {
    //     String db_libname = INTROSPECT_DATABASE.metadata.libnames.items[i];
    //     printf(
    //         "%s\n",
    //         db_libname.cstr
    //     );
    // }
    // printf("structs\n");
    // for (usize i = 0; i < INTROSPECT_DATABASE.struct_database.count; i++) {
    //     IntrospectStructRecord* record = &INTROSPECT_DATABASE.struct_database.struct_records[i];
    //     printf(
    //         "%s: %llu, %llu\n",
    //         record->typename.cstr, record->layout.size, record->layout.alignment
    //     );
    // }
    // printf("-- DB --\n");

    SCANROOT = clone_string(arg__scanroot_path);
    add_as_excluded_file(genoutput_header_path);
    add_as_excluded_file(genoutput_impl_path);

    FileEntryList file_entries = {0};
    dynarray_reserve(file_entries, .items, 10);
    list_file_entries(arg__scanroot_path, &file_entries);
    free_string(arg__scanroot_path);

    usize FILE_COUNT = file_entries.count;

    String INTROSPECT_FILE_SUFFIX_EXT = string_from_cstr("int");
    String TEMPDIR_ROOT_PATH = string_from_cstr("introspect_temp");
    {
        struct stat st = {0};
        if (stat(TEMPDIR_ROOT_PATH.cstr, &st) == -1) {
            mkdir(TEMPDIR_ROOT_PATH.cstr);
        }
    }

    StringList int_filepaths = {0};
    dynarray_reserve(int_filepaths, .items, FILE_COUNT);
    for (usize i = 0; i < FILE_COUNT; i++) {
        String filename = file_entries.items[i].filename;
        String int_filepath = string_new();
        string_append_format(int_filepath, "%s/%s.%s", TEMPDIR_ROOT_PATH.cstr, filename.cstr, INTROSPECT_FILE_SUFFIX_EXT.cstr);
        dynarray_push_back(int_filepaths, .items, int_filepath);
    }

    ProcessIds process_ids = {0};
    dynarray_reserve(process_ids, .items, FILE_COUNT);
    process_ids.count = FILE_COUNT;

    bool spawn_success = true;
    usize PROCESS_COUNT = 0;
    for (usize i = 0; i < FILE_COUNT; i++) {
        String filepath = file_entries.items[i].full_path;
        String int_filepath = int_filepaths.items[i];

        if (spawn_success) {
            char** args_list = std_malloc(sizeof(char*) * (9 + 10 + include_paths.count));
            usize arg_i = 0;
    
            args_list[arg_i++] = "gcc";
            for (usize inc_i = 0; inc_i < include_paths.count; inc_i++) {
                args_list[arg_i++] = include_paths.items[inc_i].cstr;
            }
            args_list[arg_i++] = "-DPRE_INTROSPECT_PASS";
            args_list[arg_i++] = "-w";
            args_list[arg_i++] = "-E";
            args_list[arg_i++] = "-P";
            args_list[arg_i++] = filepath.cstr;
            args_list[arg_i++] = "-o";
            args_list[arg_i++] = int_filepath.cstr;
            args_list[arg_i++] = NULL;

            usize spawn_result = _spawnvp(
                _P_NOWAIT,
                "gcc",
                (const char* const*) args_list
            );
            if (spawn_result == -1) {
                JUST_LOG_ERROR("Failed to create preprocessor process for \"%s\"\n", filepath);
                spawn_success = false;
            }
            std_free(args_list);
    
            process_ids.items[i] = spawn_result;
            PROCESS_COUNT++;
        }
    }

    bool process_success = true;
    bool introspect_success = true;
    for (usize i = 0; i < PROCESS_COUNT; i++) {
        usize process_id = process_ids.items[i];
        String filepath = file_entries.items[i].full_path;

        int32 exit_status;
        usize wait_result = _cwait(&exit_status, process_ids.items[i], _WAIT_CHILD);
        if (wait_result == -1) {
            JUST_LOG_ERROR("Failed to wait process %llu, \"%s\"\n", process_id, filepath);
            process_success = false;
        }
        if (exit_status != 0) {
            JUST_LOG_ERROR("Process %llu exited with non-zero status, \"%s\"\n", process_id, filepath);
            process_success = false;
        }

        String int_filepath = int_filepaths.items[i];
        if (spawn_success && process_success && introspect_success) {
            introspect_success &= generate_introspect(int_filepath);
        }
    }

    for (usize i = 0; i < FILE_COUNT; i++) {
        String int_filepath = int_filepaths.items[i];
        remove(int_filepath.cstr);
    }
    rmdir(TEMPDIR_ROOT_PATH.cstr);

    if (!process_success || !introspect_success) {
        PANIC("Introspect failed\n");
    }

    compute_structs();
    compute_enums();

    IntrospectGenPair int_gen = gen_introspect_file(arg__genlibname);
    {
        char* filename = genoutput_header_path.cstr;
        StringBuilder* content = &int_gen.header;

        FILE* file = fopen(filename, "w+");
        if (file == NULL) {
            PANIC("Error opening output header file\n");
        }
        StringBuilderNode* node = content->head;
        while (node != NULL) {
            fputs(node->str, file);
            node = node->next;
        }
        fclose(file);
    }
    {
        char* filename = genoutput_impl_path.cstr;
        StringBuilder* content = &int_gen.impl;

        FILE* file = fopen(filename, "w+");
        if (file == NULL) {
            PANIC("Error opening output impl file\n");
        }
        StringBuilderNode* node = content->head;
        while (node != NULL) {
            fputs(node->str, file);
            node = node->next;
        }
        fclose(file);
    }

    if (arg__gen_db) {
        StringBuilder db_gen = gen_introspect_database(arg__genlibname);
        
        char* filename = genoutput_db_path.cstr;
        StringBuilder* content = &db_gen;

        FILE* file = fopen(filename, "w+");
        if (file == NULL) {
            PANIC("Error opening output impl file\n");
        }
        StringBuilderNode* node = content->head;
        while (node != NULL) {
            fputs(node->str, file);
            node = node->next;
        }
        fclose(file);
    }

    return 0;
}