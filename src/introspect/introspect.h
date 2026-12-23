#pragma once

#include "core.h"
#include "memory/memory.h"

#ifdef PRE_INTROSPECT_PASS
    #define introspect _introspect__just_to_make_sure_no_token_overlap__
    #define introspect_with(...) _introspect_with__just_to_make_sure_no_token_overlap__(__VA_ARGS__)
    #define ignore(...) _ignore__just_to_make_sure_no_token_overlap__(__VA_ARGS__)
    #define alias(alias_type) _alias__just_to_make_sure_no_token_overlap__(alias_type)
    #define enum(...) _alias__just_to_make_sure_no_token_overlap__(uint32)
    #define union_header(...) _union_header__just_to_make_sure_no_token_overlap__(__VA_ARGS__)
    #define mode_discriminated_union(discriminant_field_uint32) _mode_discriminated_union__just_to_make_sure_no_token_overlap__(discriminant_field_uint32)
    #define mode_cstr(...) _mode_cstr__just_to_make_sure_no_token_overlap__(__VA_ARGS__)
    #define mode_dynarray(count_field_usize) _mode_dynarray__just_to_make_sure_no_token_overlap__(count_field_usize)
    #define mode_string(count_field_usize) _mode_string__just_to_make_sure_no_token_overlap__(count_field_usize)
    #define mode_function_ptr(...) _mode_function_ptr__just_to_make_sure_no_token_overlap__(__VA_ARGS__)
    #define defines_invalid(...) _defines_invalid__just_to_make_sure_no_token_overlap__(__VA_ARGS__)
#else
    #define introspect 
    #define introspect_with(...)
    #define ignore(...)
    #define alias(alias_type) 
    #define enum(...) 
    #define union_header(...) 
    #define mode_discriminated_union(discriminant_field_uint32) 
    #define mode_cstr(...) 
    #define mode_dynarray(count_field_usize) 
    #define mode_string(count_field_usize) 
    #define mode_function_ptr(...) 
    #define defines_invalid(...) 

    #define _introspect__just_to_make_sure_no_token_overlap__ 
    #define _introspect_with__just_to_make_sure_no_token_overlap__(...) 
    #define _ignore__just_to_make_sure_no_token_overlap__(...) 
    #define _alias__just_to_make_sure_no_token_overlap__(alias_type) 
    #define _union_header__just_to_make_sure_no_token_overlap__(...) 
    #define _mode_discriminated_union__just_to_make_sure_no_token_overlap__(discriminant_field_uint32) 
    #define _mode_cstr__just_to_make_sure_no_token_overlap__(...) 
    #define _mode_dynarray__just_to_make_sure_no_token_overlap__(count_field_usize) 
    #define _mode_string__just_to_make_sure_no_token_overlap__(count_field_usize) 
    #define _mode_function_ptr__just_to_make_sure_no_token_overlap__(...) 
    #define _defines_invalid__just_to_make_sure_no_token_overlap__(...) 
#endif

// TODO
/**
 * TODO:
 * - function pointer `function_ptr()`
 * - IMPORTANT: support dynarray count/capacity other than usize
 * - IMPORTANT: fix token string within name word
 * 
 * DONE:
 * - DONE: handle enum types
 * - DONE: handle void type (ofc void*, not void)
 * - DONE: handle multi layer pointers (i.e. uint32***)
 * - DONE: handle multi dimension arrays (i.e. arr[3][5][6])
 * - DONE: handle type aliasing with `alias()`
 * - DONE: IMPORTANT: find a way to solve "include order" and "type not defined in introspect file" issues
 */

// introspect // TODO: fix token string within name word
typedef enum {
    TYPE_void,
    TYPE_char,
    TYPE_byte,
    TYPE_bool,
    TYPE_uint8,
    TYPE_uint16,
    TYPE_uint32,
    TYPE_uint64,
    TYPE_int8,
    TYPE_int16,
    TYPE_int32,
    TYPE_int64,
    TYPE_usize,
    TYPE_float32,
    TYPE_float64,
    TYPE_struct,
    TYPE_union,
} Type;

struct StructTypeInfo_s;

typedef struct FieldInfo {
    Type type;
    char* typename; // char* type_str;
    char* fieldname; // char* name;
    MemoryLayout layout;
    usize offset; // void* ptr;
    // --
    bool ignore;
    // --
    bool is_ptr;
    uint32 ptr_depth;
    // --
    bool is_array;
    usize array_count; // total array length
    usize array_dimentions;
    usize array_each_dimention_count[10]; // max 10 dimensions
    // --
    bool is_cstr;
    // --
    bool is_dynarray;
    bool is_string;
    usize count_field_offset; // void* count_ptr;
    // --
    // usize struct_size; // -> .layout.size
    struct StructTypeInfo_s* struct_type_info;
    uint32 field_count;
    struct FieldInfo* fields;
    // --
    bool is_named_union;
    char* union_name;
    uint32 union_header_variant;
    // --
    bool is_discriminated_union;
    usize discriminant_field_offset; // void* discriminant_ptr;
    // --
    // usize union_size; // -> .layout.size
    uint32 variant_count;
    struct FieldInfo* variants;
    // --
} FieldInfo;

typedef struct StructTypeInfo_s {
    char* typename;
    MemoryLayout layout;
    usize field_count;
    FieldInfo* fields;
} StructTypeInfo;

#define structtypeinfo(TYPE) StructTypeInfo__##TYPE

// -----
