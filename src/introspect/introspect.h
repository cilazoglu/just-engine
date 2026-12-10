#pragma once

#include "core.h"

#ifdef PRE_INTROSPECT_PASS
    #define introspect _introspect__just_to_make_sure_no_token_overlap__
    #define introspect_with(...) _introspect_with__just_to_make_sure_no_token_overlap__(__VA_ARGS__)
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
 * - handle enum types
 * - handle void type (ofc void*, not void)
 * - handle multi layer pointers (i.e. uint32***)
 * - handle multi dimension arrays (i.e. arr[3][5][6])
 * - handle type aliasing with `alias()`
 * - function pointer `function_ptr()`
 * - IMPORTANT: find a way to solve "include order" and "type not defined in introspect file" issues
 * - IMPORTANT: support dynarray count/capacity other than usize
 */

typedef enum {
    TYPE_void, // TODO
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

typedef struct FieldInfo {
    Type type;
    char* typename; // char* type_str;
    char* fieldname; // char* name;
    MemoryLayout layout;
    usize offset; // void* ptr;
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

typedef struct {
    char* typename;
    MemoryLayout layout;
    usize field_count;
    FieldInfo* fields;
} StructTypeInfo;

#define structtypeinfo(TYPE) StructTypeInfo__##TYPE

#define just_print(TYPE, var) \
    do { \
        ASSERT(typeof_equals(var, TYPE)); \
        StructTypeInfo __sti = structtypeinfo(TYPE); \
        struct__print(var, __sti.fields, __sti.field_count); \
    } while (0)

#define just_pretty_print_with(TYPE, var, indent_token) \
    do { \
        ASSERT(typeof_equals(var, TYPE)); \
        StructTypeInfo __sti = structtypeinfo(TYPE); \
        struct__pretty_print(var, __sti.fields, __sti.field_count, 0, indent_token); \
    } while (0)

#define just_pretty_print(TYPE, var, indent_token) just_pretty_print_with(TYPE, var, DEFAULT_INDENT_TOKEN)

#define just_array_print(TYPE, arr, count) \
    do { \
        ASSERT(typeof_equals(arr[0], TYPE)); \
        StructTypeInfo __sti = structtypeinfo(TYPE); \
        struct_array__print(arr, count, sizeof(TYPE), __sti.fields, __sti.field_count); \
    } while (0)

#define just_array_pretty_print_with(TYPE, arr, count, indent_token) \
    do { \
        ASSERT(typeof_equals(arr[0], TYPE)); \
        StructTypeInfo __sti = structtypeinfo(TYPE); \
        struct_array__pretty_print(arr, count, sizeof(TYPE), __sti.fields, __sti.field_count, 0, indent_token); \
    } while (0)

#define just_array_pretty_print(TYPE, arr, count) just_array_pretty_print_with(TYPE, arr, count, DEFAULT_INDENT_TOKEN)

String test_str = {0};
typeof(test_str);
just_print(String, test_str)
just_array_print(String, test_str, count)

// -----

typedef struct {
    char* name;
    char* value;
    bool iota;
    // --
    bool defines_invalid;
    // --
} EnumMemberInfo;

// -----

#define ENUM_INVALID(Enum) ENUM_INVALID__##Enum
#define ENUM_COUNT(Enum) ENUM_COUNT__##Enum
#define ENUM_NAME(Enum) ENUM_NAME__##Enum
#define ENUM_VALUE(Enum) ENUM_VALUE__##Enum

// -----

