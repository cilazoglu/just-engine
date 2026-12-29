#pragma once

#define JUSTENGINE_VERSION "0.4.0"

#include <stdio.h>

#include "raylib.h"
#include "raymath.h"
#include "rlgl.h"

#include "clay.h"

#define CIMGUI_DEFINE_ENUMS_AND_STRUCTS
#include "cimgui.h"
#include "raycimgui.h"

#define __HEAEDER_JUSTCSTD
#ifdef __HEAEDER_JUSTCSTD

#define STD_EXIT_SUCCESS 0
#define STD_EXIT_FAILURE 1

typedef unsigned long long size_t;

// stdlib.h

void std_exit(int _Code);
void* std_malloc(size_t _Size);
void* std_realloc(void *_Memory, size_t _NewSize);
void std_free(void *_Memory);

// string.h

void* std_memmove(void *_Dst, const void *_Src, size_t _Size);
void* std_memcpy(void *__restrict__ _Dst, const void *__restrict__ _Src, size_t _Size);
void* std_memset(void *_Dst, int _Val, size_t _Size);
int std_memcmp(const void *_Buf1, const void *_Buf2, size_t _Size);
int std_strcmp(const char *_Str1, const char *_Str2);

// stdio.h

int std_snprintf(char *__restrict__ __stream, size_t __n, const char *__restrict__ __format, ...);

#endif // __HEAEDER_JUSTCSTD

#define __HEADER_LOGGING
#ifdef __HEADER_LOGGING

typedef enum {
    LOG_LEVEL_ALL = 0,
    LOG_LEVEL_TRACE,
    LOG_LEVEL_DEBUG,
    LOG_LEVEL_INFO,
    LOG_LEVEL_WARN,
    LOG_LEVEL_ERROR,
    LOG_LEVEL_NONE,
} LogLevel;

void SET_LOG_LEVEL(LogLevel log_level);

void JUST_LOG_TRACE(const char* format, ...);
void JUST_LOG_DEBUG(const char* format, ...);
void JUST_LOG_INFO(const char* format, ...);
void JUST_LOG_WARN(const char* format, ...);
void JUST_LOG_ERROR(const char* format, ...);
void JUST_LOG_PANIC(const char* format, ...);


#define JUST_DEV_MARK() printf("-- [%s:%d] --\n", __FILE__, __LINE__)

#endif // __HEAEDER_LOGGING

#define __HEADER_CORE
#ifdef __HEADER_CORE

typedef     unsigned char           uint8;
typedef     unsigned short          uint16;
typedef     unsigned int            uint32;
typedef     unsigned long long      uint64;

typedef     char                    int8;
typedef     short                   int16;
typedef     int                     int32;
typedef     long long               int64;

typedef     float                   float32;
typedef     double                  float64;

typedef     uint64                  usize;
typedef     unsigned char           byte;
// typedef     uint8                   bool;

#define JUST_UINT8_MIN       ((uint8)    0x0)
#define JUST_UINT16_MIN      ((uint16)   0x0)
#define JUST_UINT32_MIN      ((uint32)   0x0)
#define JUST_UINT64_MIN      ((uint64)   0x0)

#define JUST_UINT8_MAX       ((uint8)    0xff)
#define JUST_UINT16_MAX      ((uint16)   0xffff)
#define JUST_UINT32_MAX      ((uint32)   0xffffffff)
#define JUST_UINT64_MAX      ((uint64)   0xffffffffffffffff)

#define JUST_USIZE_MIN       ((usize)    JUST_UINT64_MIN)
#define JUST_USIZE_MAX       ((usize)    JUST_UINT64_MAX)

#define Option(Type) DeclType_Option_##Type
#define Option_None {0}
#define Option_Some(val) { .is_some = true, .value = val, }
#define DECLARE__Option(Type) typedef struct { bool is_some; Type value; } Option(Type);

DECLARE__Option(uint8);
DECLARE__Option(uint16);
DECLARE__Option(uint32);
DECLARE__Option(uint64);
DECLARE__Option(int8);
DECLARE__Option(int16);
DECLARE__Option(int32);
DECLARE__Option(int64);
DECLARE__Option(float32);
DECLARE__Option(float64);
DECLARE__Option(usize);
DECLARE__Option(byte);
DECLARE__Option(char);

#define STRUCT_ZERO_INIT {0}    // Compile Time Zero Init
#define STARTUP_INIT {0}        // Left for Runtime Init on Startup
#define LAZY_INIT {0}           // Lazy Init on initial access
#define LATER_INIT {0}          // Init at some later time
#define UNINIT {0}              // Left uninitialized

#define ARRAY_LENGTH(arr) (sizeof((arr)) / sizeof((arr)[0]))

#define IS_ODD(a)  ((a & 1))
#define IS_EVEN(a)   (!IS_ODD(a))

#define MAX(a, b) ((a >= b) ? a : b)
#define MIN(a, b) ((a <= b) ? a : b)

#define SIGNOF(x) ( (x == 0) ? 0 : ( (x > 0) ? 1 : -1 ) )

#define branchless_if(cond, on_true, on_false) ( ( (!!(cond)) * (on_true) ) + ( (!!!(cond)) * (on_false) ) )

#define typeof_equals(var, Type) __builtin_types_compatible_p(__typeof__((var)), Type)

#define typeof_field(Type, field_name) (__typeof__(((Type*)0)->field_name))
#define just_offsetof(Type, field_name) __builtin_offsetof(Type, field_name)
// ((usize)&((Type*)0)->field_name)

#define PANIC(...) do { JUST_LOG_PANIC("[%s:%d]\n", __FILE__, __LINE__); JUST_LOG_PANIC(__VA_ARGS__); std_exit(STD_EXIT_FAILURE); } while(0)
#define UNREACHABLE() do { JUST_LOG_PANIC("UNREACHABLE: [%s:%d]\n", __FILE__, __LINE__); std_exit(STD_EXIT_FAILURE); } while(0)
#define ASSERT(expr) do { if (!((expr))) { JUST_LOG_PANIC("Assertion Failed: [%s:%d]\n", __FILE__, __LINE__); std_exit(STD_EXIT_FAILURE); } } while(0)

typedef struct {
    usize id;
    usize generation;
} EntityId;

static inline EntityId new_entity_id(usize id, usize generation) {
    return (EntityId) { id, generation };
}

// Memory is owned
typedef struct {
    usize length;
    byte* bytes;
} Buffer;

// Memory is only viewed
typedef Buffer BufferSlice;

typedef struct {
    usize length;
    byte* cursor;
    byte* bytes;
} FillBuffer;

static inline BufferSlice buffer_as_slice(Buffer buffer, usize start, usize length) {
    return (BufferSlice) {
        .bytes = buffer.bytes + start,
        .length = length,
    };
}

static inline BufferSlice buffer_into_slice(Buffer buffer) {
    return buffer_as_slice(buffer, 0, buffer.length);
}

static inline Buffer buffer_clone(Buffer buffer) {
    byte* bytes_clone = std_malloc(buffer.length);
    std_memcpy(bytes_clone, buffer.bytes, buffer.length);
    return (Buffer) {
        .length = buffer.length,
        .bytes = bytes_clone,
    };
}

static inline usize filled_length(FillBuffer* buffer) {
    return buffer->cursor - buffer->bytes;
}

#endif // __HEADER_CORE

#define __HEADER_MEMORY_MEMORY
#ifdef __HEADER_MEMORY_MEMORY

static inline Buffer* malloc_buffer(usize size) {
    Buffer* buffer = std_malloc(sizeof(Buffer) + size); // Buffer + [bytes]
    buffer->length = size;
    buffer->bytes = (byte*) (buffer + 1);
    return buffer;
}

static inline FillBuffer* malloc_fillbuffer(usize size) {
    FillBuffer* fillbuffer = std_malloc(sizeof(FillBuffer) + size); // FillBuffer + [bytes]
    fillbuffer->length = size;
    fillbuffer->bytes = (byte*) (fillbuffer + 1);
    fillbuffer->cursor = fillbuffer->bytes;
    return fillbuffer;
}

// -- Allocation --
typedef struct {
    usize size;
    usize alignment;
} MemoryLayout;

#define layoutof(TYPE) ((MemoryLayout) { .size = sizeof(TYPE), .alignment = _Alignof(TYPE) })
#define array_layoutof(TYPE, count) ((MemoryLayout) { .size = count * sizeof(TYPE), .alignment = _Alignof(TYPE) })

usize addr_align_up(usize addr, usize align);
void* ptr_align_up(void* ptr, usize align);

#define BUMP_ALLOCATOR_DEFAULT_SIZE (10 * 1024)

typedef struct {
    byte* base;
    byte* cursor;
    usize total_size;
} BumpAllocator;

typedef BumpAllocator TemporaryStorage;

BumpAllocator make_bump_allocator_with_size(usize size);
BumpAllocator make_bump_allocator();
void free_bump_allocator(BumpAllocator* bump_allocator);
void reset_bump_allocator(BumpAllocator* bump_allocator);
void* bump_alloc(BumpAllocator* bump_allocator, usize size);
void* bump_alloc_aligned(BumpAllocator* bump_allocator, MemoryLayout layout);

#define ARENA_ALLOCATOR_DEFAULT_REGION_SIZE (10 * 1024)

typedef struct ArenaRegion {
    struct ArenaRegion* next_region;
    usize total_size;
    usize free_size;
    byte* cursor;
    byte base[];
} ArenaRegion;

typedef struct {
    usize region_size;
    ArenaRegion* head_region;
} ArenaAllocator;

ArenaAllocator make_arena_allocator_with_region_size(usize region_size);
ArenaAllocator make_arena_allocator();
void free_arena_allocator(ArenaAllocator* arena_allocator);
void reset_arena_allocator(ArenaAllocator* arena_allocator);
void* arena_alloc(ArenaAllocator* arena_allocator, usize size);
void* arena_alloc_aligned(ArenaAllocator* arena_allocator, MemoryLayout layout);

// TODO: StackAllocator:        BumpAllocator which can free the latest allocation, keeps track of the stack of allocations
// TODO: StackArenaAllocator:   Arena version of StackAllocator

#endif // __HEADER_MEMORY_MEMORY

#define __HEADER_INTROSPECT_INTROSPECT
#ifdef __HEADER_INTROSPECT_INTROSPECT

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

#endif // __HEADER_INTROSPECT_INTROSPECT

#define __HEADER_BASE
#ifdef __HEADER_BASE

static const uint32 ALL_SET_32 = 0b11111111111111111111111111111111;

#define RECTANGLE_NICHE ( \
    (Rectangle) {   \
        .x = *(float32*) &ALL_SET_32, \
        .y = *(float32*) &ALL_SET_32, \
        .width = *(float32*) &ALL_SET_32, \
        .height = *(float32*) &ALL_SET_32, \
    }   \
)

#define BYTEWISE_EQUALS(e1, e2, type)   \
    ( bytewise_equals((byte*)e1, (byte*)e2, sizeof(type)) )

static inline bool bytewise_equals(byte* e1, byte* e2, uint32 count) {
    bool is_eq = 1;
    for (uint32 i = 0; i < count; i++) {
        is_eq &= (e1[i] == e2[i]);
    }
    return is_eq;
}

typedef enum {
    Anchor_Top_Left = 0,    // DEFAULT
    Anchor_Top_Right,
    Anchor_Bottom_Left,
    Anchor_Bottom_Right,

    Anchor_Top_Mid,
    Anchor_Bottom_Mid,
    Anchor_Left_Mid,
    Anchor_Right_Mid,

    Anchor_Center,
} AnchorType;

typedef struct {
    Vector2 origin;         // uv coordinate: [0.0, 1.0]
} Anchor;                   // {0} -> origin = {0, 0} -> Anchor_Top_Left

static inline Anchor make_anchor(AnchorType type) {
    switch (type) {
    default:
    case Anchor_Top_Left:
        return (Anchor) { .origin = {0, 0} };
    case Anchor_Top_Right:
        return (Anchor) { .origin = {1, 0} };
    case Anchor_Bottom_Left:
        return (Anchor) { .origin = {0, 1} };
    case Anchor_Bottom_Right:
        return (Anchor) { .origin = {1, 1} };

    case Anchor_Top_Mid:
        return (Anchor) { .origin = {0.5, 0} };
    case Anchor_Bottom_Mid:
        return (Anchor) { .origin = {0.5, 1} };
    case Anchor_Left_Mid:
        return (Anchor) { .origin = {0, 0.5} };
    case Anchor_Right_Mid:
        return (Anchor) { .origin = {1, 0.5} };

    case Anchor_Center:
        return (Anchor) { .origin = {0.5, 0.5} };
    }
    PANIC("Incorrect AnchorType!\n");
}

static inline Anchor make_custom_anchor(Vector2 origin) {
    return (Anchor) { .origin = origin };
}

typedef struct {
    Vector2 translation;
    Vector2 scale;
} SpaceShift;

typedef struct {
    union {
        struct {
            float32 width;
            float32 height;
        };
        Vector2 as_vec;
    };
} RectSize;

typedef struct {
    union {
        uint32 width;
        uint32 x;
    };
    union {
        uint32 height;
        uint32 y;
    };
} URectSize;

static inline Vector2 rectangle_position(Rectangle rect) {
    return (Vector2) {
        .x = rect.x,
        .y = rect.y,
    };
}

static inline RectSize rectangle_size(Rectangle rect) {
    return (RectSize) {
        .width = rect.width,
        .height = rect.height,
    };
}

static inline Rectangle into_rectangle(Vector2 position, RectSize size) {
    return (Rectangle) {
        .x = position.x,
        .y = position.y,
        .width = size.width,
        .height = size.height,
    };
}

static inline Vector2 find_rectangle_top_left(Anchor anchor, Vector2 position, RectSize size) {
    return Vector2Subtract(
        position,
        Vector2Multiply(anchor.origin, size.as_vec)
    );
}

static inline Vector2 find_rectangle_top_left_rect(Anchor anchor, Rectangle rect) {
    Vector2 position = {rect.x, rect.y};
    Vector2 size = {rect.width, rect.height};
    return Vector2Subtract(
        position,
        Vector2Multiply(anchor.origin, size)
    );
}

static inline Vector2 find_rectangle_position(Anchor anchor, Vector2 top_left, RectSize size) {
    return Vector2Add(
        top_left,
        Vector2Multiply(anchor.origin, size.as_vec)
    );
}

static inline Vector2 find_rectangle_position_rect(Anchor anchor, Rectangle rect) {
    Vector2 top_left = {rect.x, rect.y};
    Vector2 size = {rect.width, rect.height};
    return Vector2Add(
        top_left,
        Vector2Multiply(anchor.origin, size)
    );
}

typedef uint32 BitMask32;

static inline BitMask32 set_bit(BitMask32 mask, uint32 bit) {
    return mask | (1 << bit);
}

static inline BitMask32 unset_bit(BitMask32 mask, uint32 bit) {
    return mask & ((1 << bit) ^ 0xFFFFFFFF);
}

static inline bool check_bit(BitMask32 mask, uint32 bit) {
    return mask & (1 << bit);
}

static inline bool check_overlap(BitMask32 mask1, BitMask32 mask2) {
    return mask1 & mask2;
}

#define PRIMARY_LAYER 1

typedef struct {
    BitMask32 mask;
} Layers;

static inline void set_layer(Layers* layers, uint32 layer) {
    layers->mask = set_bit(layers->mask, layer);
}

static inline void unset_layer(Layers* layers, uint32 layer) {
    layers->mask = unset_bit(layers->mask, layer);
}

static inline bool check_layer(Layers layers, uint32 layer) {
    return check_bit(layers.mask, layer);
}

static inline bool check_layer_overlap(Layers ls1, Layers ls2) {
    return check_overlap(ls1.mask, ls2.mask);
}

static inline Layers on_single_layer(uint32 layer) {
    Layers layers = {0};
    set_layer(&layers, layer);
    return layers;
}

static inline Layers on_primary_layer() {
    return on_single_layer(PRIMARY_LAYER);
}

#endif // __HEADER_BASE

#define __HEADER_MATH_VECTOR
#ifdef __HEADER_MATH_VECTOR

typedef struct {
    int32 x;
    int32 y;
} IVector2;

static inline Vector2 IVector2ToVector2(IVector2 v) {
    return (Vector2) { .x = v.x, .y = v.y };
}

static inline IVector2 Vector2ToIVector2(Vector2 v) {
    return (IVector2) { .x = v.x, .y = v.y };
}

//----------------------------------------------------------------------------------
// START - Module Functions Definition - IVector2 math
//----------------------------------------------------------------------------------

// Vector with components value 0
static inline IVector2 IVector2Zero(void)
{
    IVector2 result = { 0, 0 };

    return result;
}

// Vector with components value 1
static inline IVector2 IVector2One(void)
{
    IVector2 result = { 1, 1 };

    return result;
}

// Add two vectors (v1 + v2)
static inline IVector2 IVector2Add(IVector2 v1, IVector2 v2)
{
    IVector2 result = { v1.x + v2.x, v1.y + v2.y };

    return result;
}

// Add vector and scalar value
static inline IVector2 IVector2AddValue(IVector2 v, int32 add)
{
    IVector2 result = { v.x + add, v.y + add };

    return result;
}

// Subtract two vectors (v1 - v2)
static inline IVector2 IVector2Subtract(IVector2 v1, IVector2 v2)
{
    IVector2 result = { v1.x - v2.x, v1.y - v2.y };

    return result;
}

// Subtract vector by scalar value
static inline IVector2 IVector2SubtractValue(IVector2 v, int32 sub)
{
    IVector2 result = { v.x - sub, v.y - sub };

    return result;
}

// Calculate vector length
static inline float IVector2Length(IVector2 v)
{
    float result = sqrtf((v.x*v.x) + (v.y*v.y));

    return result;
}

// Calculate vector square length
static inline int32 IVector2LengthSqr(IVector2 v)
{
    int32 result = (v.x*v.x) + (v.y*v.y);

    return result;
}

// Calculate two vectors dot product
static inline int32 IVector2DotProduct(IVector2 v1, IVector2 v2)
{
    int32 result = (v1.x*v2.x + v1.y*v2.y);

    return result;
}

// Calculate distance between two vectors
static inline float IVector2Distance(IVector2 v1, IVector2 v2)
{
    float result = sqrtf((v1.x - v2.x)*(v1.x - v2.x) + (v1.y - v2.y)*(v1.y - v2.y));

    return result;
}

// Calculate square distance between two vectors
static inline int32 IVector2DistanceSqr(IVector2 v1, IVector2 v2)
{
    int32 result = ((v1.x - v2.x)*(v1.x - v2.x) + (v1.y - v2.y)*(v1.y - v2.y));

    return result;
}

// Calculate angle between two vectors
// NOTE: Angle is calculated from origin point (0, 0)
static inline float IVector2Angle(IVector2 v1, IVector2 v2)
{
    float result = 0.0f;

    float dot = v1.x*v2.x + v1.y*v2.y;
    float det = v1.x*v2.y - v1.y*v2.x;

    result = atan2f(det, dot);

    return result;
}

// Calculate angle defined by a two vectors line
// NOTE: Parameters need to be normalized
// Current implementation should be aligned with glm::angle
static inline float IVector2LineAngle(IVector2 start, IVector2 end)
{
    float result = 0.0f;

    // TODO(10/9/2023): Currently angles move clockwise, determine if this is wanted behavior
    result = -atan2f(end.y - start.y, end.x - start.x);

    return result;
}

// Scale vector (multiply by value)
static inline IVector2 IVector2Scale(IVector2 v, int32 scale)
{
    IVector2 result = { v.x*scale, v.y*scale };

    return result;
}

// Multiply vector by vector
static inline IVector2 IVector2Multiply(IVector2 v1, IVector2 v2)
{
    IVector2 result = { v1.x*v2.x, v1.y*v2.y };

    return result;
}

// Negate vector
static inline IVector2 IVector2Negate(IVector2 v)
{
    IVector2 result = { -v.x, -v.y };

    return result;
}

// Divide vector by vector
static inline IVector2 IVector2Divide(IVector2 v1, IVector2 v2)
{
    IVector2 result = { v1.x/v2.x, v1.y/v2.y };

    return result;
}

// Normalize provided vector
static inline Vector2 IVector2Normalize(IVector2 v)
{
    Vector2 result = { 0 };
    float length = sqrtf((v.x*v.x) + (v.y*v.y));

    if (length > 0)
    {
        float ilength = 1.0f/length;
        result.x = v.x*ilength;
        result.y = v.y*ilength;
    }

    return result;
}

// Transforms a IVector2 by a given Matrix
static inline Vector2 IVector2Transform(IVector2 v, Matrix mat)
{
    Vector2 result = { 0 };

    float x = v.x;
    float y = v.y;
    float z = 0;

    result.x = mat.m0*x + mat.m4*y + mat.m8*z + mat.m12;
    result.y = mat.m1*x + mat.m5*y + mat.m9*z + mat.m13;

    return result;
}

// Calculate linear interpolation between two vectors
static inline IVector2 IVector2Lerp(IVector2 v1, IVector2 v2, float amount)
{
    IVector2 result = { 0 };

    result.x = v1.x + amount*(v2.x - v1.x);
    result.y = v1.y + amount*(v2.y - v1.y);

    return result;
}

// Calculate reflected vector to normal
static inline IVector2 IVector2Reflect(IVector2 v, IVector2 normal)
{
    IVector2 result = { 0 };

    int32 dotProduct = (v.x*normal.x + v.y*normal.y); // Dot product

    result.x = v.x - (2*normal.x)*dotProduct;
    result.y = v.y - (2*normal.y)*dotProduct;

    return result;
}

// Rotate vector by angle
static inline Vector2 IVector2Rotate(IVector2 v, float angle)
{
    Vector2 result = { 0 };

    float cosres = cosf(angle);
    float sinres = sinf(angle);

    result.x = v.x*cosres - v.y*sinres;
    result.y = v.x*sinres + v.y*cosres;

    return result;
}

// Move Vector towards target
static inline Vector2 IVector2MoveTowards(IVector2 v, IVector2 target, float maxDistance)
{
    Vector2 result = { 0 };

    float dx = target.x - v.x;
    float dy = target.y - v.y;
    float value = (dx*dx) + (dy*dy);

    if ((value == 0) || ((maxDistance >= 0) && (value <= maxDistance*maxDistance))) return IVector2ToVector2(target);

    float dist = sqrtf(value);

    result.x = v.x + dx/dist*maxDistance;
    result.y = v.y + dy/dist*maxDistance;

    return result;
}

// Invert the given vector
static inline Vector2 IVector2Invert(IVector2 v)
{
    Vector2 result = { 1.0f/v.x, 1.0f/v.y };

    return result;
}

// Clamp the components of the vector between
// min and max values specified by the given vectors
static inline IVector2 IVector2Clamp(IVector2 v, IVector2 min, IVector2 max)
{
    IVector2 result = { 0 };

    result.x = MIN(max.x, MAX(min.x, v.x));
    result.y = MIN(max.y, MAX(min.y, v.y));

    return result;
}

// Clamp the magnitude of the vector between two min and max values
static inline Vector2 IVector2ClampValue(IVector2 v, float min, float max)
{
    Vector2 result = IVector2ToVector2(v);

    float length = (v.x*v.x) + (v.y*v.y);
    if (length > 0.0f)
    {
        length = sqrtf(length);

        if (length < min)
        {
            float scale = min/length;
            result.x = v.x*scale;
            result.y = v.y*scale;
        }
        else if (length > max)
        {
            float scale = max/length;
            result.x = v.x*scale;
            result.y = v.y*scale;
        }
    }

    return result;
}

// Check whether two given vectors are almost equal
static inline bool IVector2Equals(IVector2 p, IVector2 q)
{
    bool result = p.x == q.x && p.y == q.y;

    return result;
}

//----------------------------------------------------------------------------------
// END - Module Functions Definition - IVector2 math
//----------------------------------------------------------------------------------

#define Vector2_From(val) ((Vector2) {val, val})
#define Vector2_Ones ((Vector2) {1.0, 1.0})
#define Vector2_Unit_X ((Vector2) {1.0, 0.0})
#define Vector2_Unit_Y ((Vector2) {0.0, 1.0})
#define Vector2_Neg_Unit_X ((Vector2) {-1.0, 0.0})
#define Vector2_Neg_Unit_Y ((Vector2) {0.0, -1.0})
#define Vector2_On_X(val) ((Vector2) {val, 0.0})
#define Vector2_On_Y(val) ((Vector2) {0.0, val})
#define Vector2_XX(vec) ((Vector2) {vec.x, vec.x})
#define Vector2_YY(vec) ((Vector2) {vec.y, vec.y})
#define Vector2_YX(vec) ((Vector2) {vec.y, vec.x})

static inline Vector2 vector2_from(float32 val) {
    return (Vector2) {val, val};
}

static inline Vector2 vector2_ones() {
    return (Vector2) {1.0, 1.0};
}

static inline Vector2 vector2_unit_x() {
    return (Vector2) {1.0, 0.0};
}

static inline Vector2 vector2_unit_y() {
    return (Vector2) {0.0, 1.0};
}

static inline Vector2 vector2_neg_unit_x() {
    return (Vector2) {-1.0, 0.0};
}

static inline Vector2 vector2_neg_unit_y() {
    return (Vector2) {0.0, -1.0};
}

static inline Vector2 vector2_on_x(float32 val) {
    return (Vector2) {val, 0.0};
}

static inline Vector2 vector2_on_y(float32 val) {
    return (Vector2) {0.0, val};
}

static inline Vector2 vector2_xx(Vector2 vec) {
    return (Vector2) {vec.x, vec.x};
}

static inline Vector2 vector2_yy(Vector2 vec) {
    return (Vector2) {vec.y, vec.y};
}

static inline Vector2 vector2_yx(Vector2 vec) {
    return (Vector2) {vec.y, vec.x};
}

#endif // __HEADER_MATH_VECTOR

#define __HEADER_MATH_TRANSFORM
#ifdef __HEADER_MATH_TRANSFORM

typedef enum {
    Rotation_CW = 1,
    Rotation_CCW = -1,
} RotationWay;

typedef struct {
    Anchor anchor;
    Vector2 position;       // position of the ancho
    Vector2 scale;
    float32 rotation;       // rotation around its anchor
    RotationWay rway;
} Transform2D;

#endif // __HEADER_MATH_TRANSFORM

#define __HEADER_MEMORY_DYNARRAY
#ifdef __HEADER_MEMORY_DYNARRAY

// NOTE: use of __typeof__

// ------------------------------------
// ------------------------------------
// dynarray<T_Size, ...T_Item_I>:
// - Allocator? allocator
// - T_Size count
// - T_Size capacity
// - [...T_Item_I* {items_field_i}]
// ------------------------------------
// ------------------------------------

#define dynarray_inmacro_variable_prefix __dynarray_inmacro_variable_prefix__
#define DYNARRAY_INITIAL_CAPACITY 2
#define DYNARRAY_GROWTH_FACTOR 2

// clear:
// - .count

#define dynarray_clear(arr) \
    do { \
        (arr).count = 0; \
    } while(0)

// free:
// - .count
// - .capacity
// - .items_field

#define dynarray_free(arr, items_field) \
    do { \
        if ((arr).capacity > 0) { \
            (arr).count = 0; \
            (arr).capacity = 0; \
            std_free((arr)items_field); \
        } \
    } while(0)

#define dynarray_free2(arr, items_field_1, items_field_2) \
    do { \
        if ((arr).capacity > 0) { \
            (arr).count = 0; \
            (arr).capacity = 0; \
            std_free((arr)items_field_1); \
            std_free((arr)items_field_2); \
        } \
    } while(0)

#define dynarray_free3(arr, items_field_1, items_field_2, items_field_3) \
    do { \
        if ((arr).capacity > 0) { \
            (arr).count = 0; \
            (arr).capacity = 0; \
            std_free((arr)items_field_1); \
            std_free((arr)items_field_2); \
            std_free((arr)items_field_3); \
        } \
    } while(0)

// free_in:
// - .allocator
// - .count
// - .capacity
// - .items_field

#define dynarray_free_in(arr, items_field) \
    do { \
        if ((arr).capacity > 0) { \
            (arr).count = 0; \
            (arr).capacity = 0; \
            just_free((arr).allocator, (arr)items_field); \
        } \
    } while(0)

#define dynarray_free2_in(arr, items_field_1, items_field_2) \
    do { \
        if ((arr).capacity > 0) { \
            (arr).count = 0; \
            (arr).capacity = 0; \
            just_free((arr).allocator, (arr)items_field_1); \
            just_free((arr).allocator, (arr)items_field_2); \
        } \
    } while(0)

#define dynarray_free3_in(arr, items_field_1, items_field_2, items_field_3) \
    do { \
        if ((arr).capacity > 0) { \
            (arr).count = 0; \
            (arr).capacity = 0; \
            just_free((arr).allocator, (arr)items_field_1); \
            just_free((arr).allocator, (arr)items_field_2); \
            just_free((arr).allocator, (arr)items_field_3); \
        } \
    } while(0)

// reserve:
// - .count
// - .capacity
// - .items_field

#define dynarray_reserve(arr, items_field, reserve_count) \
    do { \
        __typeof__((arr).capacity) dynarray_reserve__new_capacity = (arr).count + reserve_count; \
        if ((arr).capacity < dynarray_reserve__new_capacity) { \
            (arr).capacity = dynarray_reserve__new_capacity; \
            (arr)items_field = std_realloc((arr)items_field, (arr).capacity * sizeof((arr)items_field[0])); \
        } \
    } while(0)

#define dynarray_reserve2(arr, items_field_1, items_field_2, reserve_count) \
    do { \
        __typeof__((arr).capacity) dynarray_reserve__new_capacity = (arr).count + reserve_count; \
        if ((arr).capacity < dynarray_reserve__new_capacity) { \
            (arr).capacity = dynarray_reserve__new_capacity; \
            (arr)items_field_1 = std_realloc((arr)items_field_1, (arr).capacity * sizeof((arr)items_field_1[0])); \
            (arr)items_field_2 = std_realloc((arr)items_field_2, (arr).capacity * sizeof((arr)items_field_2[0])); \
        } \
    } while(0)

#define dynarray_reserve3(arr, items_field_1, items_field_2, items_field_3, reserve_count) \
    do { \
        __typeof__((arr).capacity) dynarray_reserve__new_capacity = (arr).count + reserve_count; \
        if ((arr).capacity < dynarray_reserve__new_capacity) { \
            (arr).capacity = dynarray_reserve__new_capacity; \
            (arr)items_field_1 = std_realloc((arr)items_field_1, (arr).capacity * sizeof((arr)items_field_1[0])); \
            (arr)items_field_2 = std_realloc((arr)items_field_2, (arr).capacity * sizeof((arr)items_field_2[0])); \
            (arr)items_field_3 = std_realloc((arr)items_field_3, (arr).capacity * sizeof((arr)items_field_3[0])); \
        } \
    } while(0)

// reserve_in:
// - .allocator
// - .count
// - .capacity
// - .items_field

#define dynarray_reserve_in(arr, items_field, reserve_count) \
    do { \
        __typeof__((arr).capacity) dynarray_reserve__new_capacity = (arr).count + reserve_count; \
        if ((arr).capacity < dynarray_reserve__new_capacity) { \
            (arr).capacity = dynarray_reserve__new_capacity; \
            (arr)items_field = just_realloc_array((arr).allocator, /*Type*/((arr)items_field[0]), /*ptr*/((arr)items_field), /*count*/((arr).capacity)); \
        } \
    } while(0)

#define dynarray_reserve2_in(arr, items_field_1, items_field_2, reserve_count) \
    do { \
        __typeof__((arr).capacity) dynarray_reserve__new_capacity = (arr).count + reserve_count; \
        if ((arr).capacity < dynarray_reserve__new_capacity) { \
            (arr).capacity = dynarray_reserve__new_capacity; \
            (arr)items_field_1 = just_realloc_array((arr).allocator, /*Type*/((arr)items_field_1[0]), /*ptr*/((arr)items_field_1), /*count*/((arr).capacity)); \
            (arr)items_field_2 = just_realloc_array((arr).allocator, /*Type*/((arr)items_field_2[0]), /*ptr*/((arr)items_field_2), /*count*/((arr).capacity)); \
        } \
    } while(0)

#define dynarray_reserve3_in(arr, items_field_1, items_field_2, items_field_3, reserve_count) \
    do { \
        __typeof__((arr).capacity) dynarray_reserve__new_capacity = (arr).count + reserve_count; \
        if ((arr).capacity < dynarray_reserve__new_capacity) { \
            (arr).capacity = dynarray_reserve__new_capacity; \
            (arr)items_field_1 = just_realloc_array((arr).allocator, /*Type*/((arr)items_field_1[0]), /*ptr*/((arr)items_field_1), /*count*/((arr).capacity)); \
            (arr)items_field_2 = just_realloc_array((arr).allocator, /*Type*/((arr)items_field_2[0]), /*ptr*/((arr)items_field_2), /*count*/((arr).capacity)); \
            (arr)items_field_3 = just_realloc_array((arr).allocator, /*Type*/((arr)items_field_3[0]), /*ptr*/((arr)items_field_3), /*count*/((arr).capacity)); \
        } \
    } while(0)

// push_back:
// - .count
// - .capacity
// - .items_field

#define dynarray_push_back(arr, items_field, item) \
    do { \
        if ((arr).capacity == 0) { \
            (arr).capacity = DYNARRAY_INITIAL_CAPACITY; \
            (arr)items_field = std_malloc((arr).capacity * sizeof((item))); \
        } \
        else if ((arr).count == (arr).capacity) { \
            (arr).capacity = DYNARRAY_GROWTH_FACTOR * (arr).capacity; \
            (arr)items_field = std_realloc((arr)items_field, (arr).capacity * sizeof((item))); \
        } \
        \
        (arr)items_field[(arr).count] = (item); \
        (arr).count++; \
    } while(0)

#define dynarray_push_back2(arr, items_field_1, item_1, items_field_2, item_2) \
    do { \
        if ((arr).capacity == 0) { \
            (arr).capacity = DYNARRAY_INITIAL_CAPACITY; \
            (arr)items_field_1 = std_malloc((arr).capacity * sizeof((item_1))); \
            (arr)items_field_2 = std_malloc((arr).capacity * sizeof((item_2))); \
        } \
        else if ((arr).count == (arr).capacity) { \
            (arr).capacity = DYNARRAY_GROWTH_FACTOR * (arr).capacity; \
            (arr)items_field_1 = std_realloc((arr)items_field_1, (arr).capacity * sizeof((item_1))); \
            (arr)items_field_2 = std_realloc((arr)items_field_2, (arr).capacity * sizeof((item_2))); \
        } \
        \
        (arr)items_field_1[(arr).count] = (item_1); \
        (arr)items_field_2[(arr).count] = (item_2); \
        (arr).count++; \
    } while(0)

#define dynarray_push_back3(arr, items_field_1, item_1, items_field_2, item_2, items_field_3, item_3) \
    do { \
        if ((arr).capacity == 0) { \
            (arr).capacity = DYNARRAY_INITIAL_CAPACITY; \
            (arr)items_field_1 = std_malloc((arr).capacity * sizeof((item_1))); \
            (arr)items_field_2 = std_malloc((arr).capacity * sizeof((item_2))); \
            (arr)items_field_3 = std_malloc((arr).capacity * sizeof((item_3))); \
        } \
        else if ((arr).count == (arr).capacity) { \
            (arr).capacity = DYNARRAY_GROWTH_FACTOR * (arr).capacity; \
            (arr)items_field_1 = std_realloc((arr)items_field_1, (arr).capacity * sizeof((item_1))); \
            (arr)items_field_2 = std_realloc((arr)items_field_2, (arr).capacity * sizeof((item_2))); \
            (arr)items_field_3 = std_realloc((arr)items_field_3, (arr).capacity * sizeof((item_3))); \
        } \
        \
        (arr)items_field_1[(arr).count] = (item_1); \
        (arr)items_field_2[(arr).count] = (item_2); \
        (arr)items_field_3[(arr).count] = (item_3); \
        (arr).count++; \
    } while(0)

// push_back_in:
// - .allocator
// - .count
// - .capacity
// - .items_field

#define dynarray_push_back_in(arr, items_field, item) \
    do { \
        if ((arr).capacity == 0) { \
            (arr).capacity = DYNARRAY_INITIAL_CAPACITY; \
            (arr)items_field = just_alloc_array((arr).allocator, /*Type*/(item), /*count*/((arr).capacity)); \
        } \
        else if ((arr).count == (arr).capacity) { \
            (arr).capacity = DYNARRAY_GROWTH_FACTOR * (arr).capacity; \
            (arr)items_field = just_realloc_array((arr).allocator, /*Type*/(item), /*ptr*/((arr)items_field), /*count*/((arr).capacity)); \
        } \
        \
        (arr)items_field[(arr).count] = (item); \
        (arr).count++; \
    } while(0)

#define dynarray_push_back2_in(arr, items_field_1, item_1, items_field_2, item_2) \
    do { \
        if ((arr).capacity == 0) { \
            (arr).capacity = DYNARRAY_INITIAL_CAPACITY; \
            (arr)items_field_1 = just_alloc_array((arr).allocator, /*Type*/(item_1), /*count*/((arr).capacity)); \
            (arr)items_field_2 = just_alloc_array((arr).allocator, /*Type*/(item_2), /*count*/((arr).capacity)); \
        } \
        else if ((arr).count == (arr).capacity) { \
            (arr).capacity = DYNARRAY_GROWTH_FACTOR * (arr).capacity; \
            (arr)items_field_1 = just_realloc_array((arr).allocator, /*Type*/(item_1), /*ptr*/((arr)items_field_1), /*count*/((arr).capacity)); \
            (arr)items_field_2 = just_realloc_array((arr).allocator, /*Type*/(item_2), /*ptr*/((arr)items_field_2), /*count*/((arr).capacity)); \
        } \
        \
        (arr)items_field_1[(arr).count] = (item_1); \
        (arr)items_field_2[(arr).count] = (item_2); \
        (arr).count++; \
    } while(0)

#define dynarray_push_back3_in(arr, items_field_1, item_1, items_field_2, item_2, items_field_3, item_3) \
    do { \
        if ((arr).capacity == 0) { \
            (arr).capacity = DYNARRAY_INITIAL_CAPACITY; \
            (arr)items_field_1 = just_alloc_array((arr).allocator, /*Type*/(item_1), /*count*/((arr).capacity)); \
            (arr)items_field_2 = just_alloc_array((arr).allocator, /*Type*/(item_2), /*count*/((arr).capacity)); \
            (arr)items_field_3 = just_alloc_array((arr).allocator, /*Type*/(item_3), /*count*/((arr).capacity)); \
        } \
        else if ((arr).count == (arr).capacity) { \
            (arr).capacity = DYNARRAY_GROWTH_FACTOR * (arr).capacity; \
            (arr)items_field_1 = just_realloc_array((arr).allocator, /*Type*/(item_1), /*ptr*/((arr)items_field_1), /*count*/((arr).capacity)); \
            (arr)items_field_2 = just_realloc_array((arr).allocator, /*Type*/(item_2), /*ptr*/((arr)items_field_2), /*count*/((arr).capacity)); \
            (arr)items_field_3 = just_realloc_array((arr).allocator, /*Type*/(item_3), /*ptr*/((arr)items_field_3), /*count*/((arr).capacity)); \
        } \
        \
        (arr)items_field_1[(arr).count] = (item_1); \
        (arr)items_field_2[(arr).count] = (item_2); \
        (arr)items_field_3[(arr).count] = (item_3); \
        (arr).count++; \
    } while(0)

// insert:
// - .count
// - .capacity
// - .items_field

#define dynarray_insert(arr, index, items_field, item) \
    do { \
        usize dynarray_insert__index = MIN(index, (arr).count); \
        dynarray_reserve((arr), items_field, 1); \
        for (usize dynarray_insert__i = (arr).count; dynarray_insert__i > dynarray_insert__index; dynarray_insert__i--) { \
            (arr)items_field[dynarray_insert__i] = (arr)items_field[dynarray_insert__i - 1]; \
        } \
        (arr)items_field[dynarray_insert__index] = item; \
        (arr).count++; \
    } while(0)

#define dynarray_insert2(arr, index, items_field_1, item_1, items_field_2, item_2) \
    do { \
        usize dynarray_insert__index = MIN(index, (arr).count); \
        dynarray_reserve((arr), items_field, 1); \
        for (usize dynarray_insert__i = (arr).count; dynarray_insert__i > dynarray_insert__index; dynarray_insert__i--) { \
            (arr)items_field_1[dynarray_insert__i] = (arr)items_field_1[dynarray_insert__i - 1]; \
            (arr)items_field_2[dynarray_insert__i] = (arr)items_field_2[dynarray_insert__i - 1]; \
        } \
        (arr)items_field_1[dynarray_insert__index] = item_1; \
        (arr)items_field_2[dynarray_insert__index] = item_2; \
        (arr).count++; \
    } while(0)

#define dynarray_insert3(arr, index, items_field_1, item_1, items_field_2, item_2, items_field_3, item_3) \
    do { \
        usize dynarray_insert__index = MIN(index, (arr).count); \
        dynarray_reserve((arr), items_field, 1); \
        for (usize dynarray_insert__i = (arr).count; dynarray_insert__i > dynarray_insert__index; dynarray_insert__i--) { \
            (arr)items_field_1[dynarray_insert__i] = (arr)items_field_1[dynarray_insert__i - 1]; \
            (arr)items_field_2[dynarray_insert__i] = (arr)items_field_2[dynarray_insert__i - 1]; \
            (arr)items_field_3[dynarray_insert__i] = (arr)items_field_3[dynarray_insert__i - 1]; \
        } \
        (arr)items_field_1[dynarray_insert__index] = item_1; \
        (arr)items_field_2[dynarray_insert__index] = item_2; \
        (arr)items_field_3[dynarray_insert__index] = item_3; \
        (arr).count++; \
    } while(0)

// insert_in:
// - .allocator
// - .count
// - .capacity
// - .items_field

#define dynarray_insert_in(arr, index, items_field, item) \
    do { \
        usize dynarray_insert__index = MIN(index, (arr).count); \
        dynarray_reserve_in((arr), items_field, 1); \
        for (usize dynarray_insert__i = (arr).count; dynarray_insert__i > dynarray_insert__index; dynarray_insert__i--) { \
            (arr)items_field[dynarray_insert__i] = (arr)items_field[dynarray_insert__i - 1]; \
        } \
        (arr)items_field[dynarray_insert__index] = item; \
        (arr).count++; \
    } while(0)

#define dynarray_insert2_in(arr, index, items_field_1, item_1, items_field_2, item_2) \
    do { \
        usize dynarray_insert__index = MIN(index, (arr).count); \
        dynarray_reserve_in((arr), items_field, 1); \
        for (usize dynarray_insert__i = (arr).count; dynarray_insert__i > dynarray_insert__index; dynarray_insert__i--) { \
            (arr)items_field_1[dynarray_insert__i] = (arr)items_field_1[dynarray_insert__i - 1]; \
            (arr)items_field_2[dynarray_insert__i] = (arr)items_field_2[dynarray_insert__i - 1]; \
        } \
        (arr)items_field_1[dynarray_insert__index] = item_1; \
        (arr)items_field_2[dynarray_insert__index] = item_2; \
        (arr).count++; \
    } while(0)

#define dynarray_insert3_in(arr, index, items_field_1, item_1, items_field_2, item_2, items_field_4, item_3) \
    do { \
        usize dynarray_insert__index = MIN(index, (arr).count); \
        dynarray_reserve_in((arr), items_field, 1); \
        for (usize dynarray_insert__i = (arr).count; dynarray_insert__i > dynarray_insert__index; dynarray_insert__i--) { \
            (arr)items_field_1[dynarray_insert__i] = (arr)items_field_1[dynarray_insert__i - 1]; \
            (arr)items_field_2[dynarray_insert__i] = (arr)items_field_2[dynarray_insert__i - 1]; \
            (arr)items_field_3[dynarray_insert__i] = (arr)items_field_3[dynarray_insert__i - 1]; \
        } \
        (arr)items_field_1[dynarray_insert__index] = item_1; \
        (arr)items_field_2[dynarray_insert__index] = item_2; \
        (arr)items_field_3[dynarray_insert__index] = item_3; \
        (arr).count++; \
    } while(0)

// swap_remove:
// - .count
// - .items_field

#define dynarray_swap_remove(arr, index, items_field) \
    do { \
        (arr)items_field[index] = (arr)items_field[(arr).count - 1]; \
        (arr).count--; \
    } while(0)

#define dynarray_swap_remove2(arr, index, items_field_1, items_field_2) \
    do { \
        (arr)items_field_1[index] = (arr)items_field_1[(arr).count - 1]; \
        (arr)items_field_2[index] = (arr)items_field_2[(arr).count - 1]; \
        (arr).count--; \
    } while(0)

#define dynarray_swap_remove3(arr, index, items_field_1, items_field_2, items_field_3) \
    do { \
        (arr)items_field_1[index] = (arr)items_field_1[(arr).count - 1]; \
        (arr)items_field_2[index] = (arr)items_field_2[(arr).count - 1]; \
        (arr)items_field_3[index] = (arr)items_field_3[(arr).count - 1]; \
        (arr).count--; \
    } while(0)

// clone:
// - .count
// - .capacity
// - .items_field

#define dynarray_clone(dst_arr, src_arr, items_field) \
    do { \
        (dst_arr).count = (src_arr).count; \
        (dst_arr).capacity = (src_arr).count; \
        \
        (dst_arr)items_field = (src_arr)items_field; \
        (dst_arr)items_field = std_malloc(sizeof((src_arr)items_field[0]) * (src_arr).count); \
        std_memcpy((dst_arr)items_field, (src_arr)items_field, sizeof((src_arr)items_field[0]) * (src_arr).count); \
    } while(0)

#define dynarray_clone2(dst_arr, src_arr, items_field_1, items_field_2) \
    do { \
        (dst_arr).count = (src_arr).count; \
        (dst_arr).capacity = (src_arr).count; \
        \
        (dst_arr)items_field_1 = (src_arr)items_field_1; \
        (dst_arr)items_field_1 = std_malloc(sizeof((src_arr)items_field_1[0]) * (src_arr).count); \
        std_memcpy((dst_arr)items_field_1, (src_arr)items_field_1, sizeof((src_arr)items_field_1[0]) * (src_arr).count); \
        \
        (dst_arr)items_field_2 = (src_arr)items_field_2; \
        (dst_arr)items_field_2 = std_malloc(sizeof((src_arr)items_field_2[0]) * (src_arr).count); \
        std_memcpy((dst_arr)items_field_2, (src_arr)items_field_2, sizeof((src_arr)items_field_2[0]) * (src_arr).count); \
    } while(0)

#define dynarray_clone3(dst_arr, src_arr, items_field_1, items_field_2, items_field_3) \
    do { \
        (dst_arr).count = (src_arr).count; \
        (dst_arr).capacity = (src_arr).count; \
        \
        (dst_arr)items_field_1 = (src_arr)items_field_1; \
        (dst_arr)items_field_1 = std_malloc(sizeof((src_arr)items_field_1[0]) * (src_arr).count); \
        std_memcpy((dst_arr)items_field_1, (src_arr)items_field_1, sizeof((src_arr)items_field_1[0]) * (src_arr).count); \
        \
        (dst_arr)items_field_2 = (src_arr)items_field_2; \
        (dst_arr)items_field_2 = std_malloc(sizeof((src_arr)items_field_2[0]) * (src_arr).count); \
        std_memcpy((dst_arr)items_field_2, (src_arr)items_field_2, sizeof((src_arr)items_field_2[0]) * (src_arr).count); \
        \
        (dst_arr)items_field_3 = (src_arr)items_field_3; \
        (dst_arr)items_field_3 = std_malloc(sizeof((src_arr)items_field_3[0]) * (src_arr).count); \
        std_memcpy((dst_arr)items_field_3, (src_arr)items_field_3, sizeof((src_arr)items_field_3[0]) * (src_arr).count); \
    } while(0)


// clone_in:
// - dst_arr.allocator
// - .count
// - .capacity
// - .items_field

#define dynarray_clone_in(dst_arr, src_arr, items_field) \
    do { \
        (dst_arr).count = (src_arr).count; \
        (dst_arr).capacity = (src_arr).count; \
        \
        (dst_arr)items_field = (src_arr)items_field; \
        (dst_arr)items_field = just_alloc_array((dst_arr).allocator, /*Type*/((dst_arr)items_field[0]), /*count*/((src_arr).count)); \
        std_memcpy((dst_arr)items_field, (src_arr)items_field, (sizeof((src_arr)items_field[0]) * (src_arr).count)); \
    } while(0)

#define dynarray_clone2_in(dst_arr, src_arr, items_field_1, items_field_2) \
    do { \
        (dst_arr).count = (src_arr).count; \
        (dst_arr).capacity = (src_arr).count; \
        \
        (dst_arr)items_field_1 = (src_arr)items_field_1; \
        (dst_arr)items_field_1 = just_alloc_array((dst_arr).allocator, /*Type*/((dst_arr)items_field_1[0]), /*count*/((src_arr).count)); \
        std_memcpy((dst_arr)items_field_1, (src_arr)items_field_1, (sizeof((src_arr)items_field_1[0]) * (src_arr).count)); \
        \
        (dst_arr)items_field_2 = (src_arr)items_field_2; \
        (dst_arr)items_field_2 = just_alloc_array((dst_arr).allocator, /*Type*/((dst_arr)items_field_2[0]), /*count*/((src_arr).count)); \
        std_memcpy((dst_arr)items_field_2, (src_arr)items_field_2, (sizeof((src_arr)items_field_2[0]) * (src_arr).count)); \
    } while(0)

#define dynarray_clone3_in(dst_arr, src_arr, items_field_1, items_field_2, items_field_3) \
    do { \
        (dst_arr).count = (src_arr).count; \
        (dst_arr).capacity = (src_arr).count; \
        \
        (dst_arr)items_field_1 = (src_arr)items_field_1; \
        (dst_arr)items_field_1 = just_alloc_array((dst_arr).allocator, /*Type*/((dst_arr)items_field_1[0]), /*count*/((src_arr).count)); \
        std_memcpy((dst_arr)items_field_1, (src_arr)items_field_1, (sizeof((src_arr)items_field_1[0]) * (src_arr).count)); \
        \
        (dst_arr)items_field_2 = (src_arr)items_field_2; \
        (dst_arr)items_field_2 = just_alloc_array((dst_arr).allocator, /*Type*/((dst_arr)items_field_2[0]), /*count*/((src_arr).count)); \
        std_memcpy((dst_arr)items_field_2, (src_arr)items_field_2, (sizeof((src_arr)items_field_2[0]) * (src_arr).count)); \
        \
        (dst_arr)items_field_3 = (src_arr)items_field_3; \
        (dst_arr)items_field_3 = just_alloc_array((dst_arr).allocator, /*Type*/((dst_arr)items_field_3[0]), /*count*/((src_arr).count)); \
        std_memcpy((dst_arr)items_field_3, (src_arr)items_field_3, (sizeof((src_arr)items_field_3[0]) * (src_arr).count)); \
    } while(0)

// -----

#endif // __HEADER_MEMORY_DYNARRAY

#define __HEADER_MEMORY_ALLOCATOR
#ifdef __HEADER_MEMORY_ALLOCATOR

typedef void* (*AllocFn)(void* allocator_data, MemoryLayout layout);
typedef void* (*ReallocFn)(void* allocator_data, void* ptr, MemoryLayout layout);
typedef void (*FreeFn)(void* allocator_data, void* ptr);

typedef struct {
    AllocFn alloc_fn;
    ReallocFn realloc_fn;
    FreeFn free_fn;
} AllocatorFns;

typedef struct {
    usize count;
    usize capacity;
    AllocatorFns* rows;
} AllocatorVTable;

void allocator_vtable_reserve(usize count);

// NOTE: requires strict all-reserves => all-adds order
AllocatorFns* allocator_vtable_add_entry(AllocatorFns allocator_fns_impl);

typedef struct {
    void* data;
    AllocatorFns* vtable_ptr;
} Allocator;

#define NO_ALLOCATOR (Allocator){0}
#define ALLOCATOR_IS_NULL(allocator) ((allocator).vtable_ptr == NULL)

void set_default_allocator(Allocator allocator);

#define just_alloc_single(allocator, Type)          just_alloc_aligned((allocator), layoutof(Type))
#define just_alloc_array(allocator, Type, count)    just_alloc_aligned((allocator), array_layoutof(Type, (count)))
#define just_realloc_single(allocator, Type, ptr)          just_realloc_aligned((allocator), (ptr), layoutof(Type))
#define just_realloc_array(allocator, Type, ptr, count)    just_realloc_aligned((allocator), (ptr), array_layoutof(Type, (count)))

void* just_alloc(Allocator allocator, usize size);
void* just_alloc_aligned(Allocator allocator, MemoryLayout layout);
void* just_realloc(Allocator allocator, void* ptr, usize size);
void* just_realloc_aligned(Allocator allocator, void* ptr, MemoryLayout layout);
void* just_free(Allocator allocator, void* ptr);

// Allocator Impls

#define JUST_ENGINE_ALLOCATOR_IMPL_COUNT 3
void just_engine__allocator_vtable_add_entries();

Allocator std_heap_allocator();                     // C malloc-free
Allocator just_bump_allocator(usize size);          // BumpAllocator
Allocator just_arena_allocator(usize region_size);  // ArenaAllocator

Allocator just_as_bump_allocator(BumpAllocator* bump_allocator);
Allocator just_as_arena_allocator(ArenaAllocator* arena_allocator);

#endif // __HEADER_MEMORY_ALLOCATOR

#define __HEADER_MEMORY_JUSTSTRING
#ifdef __HEADER_MEMORY_JUSTSTRING

bool char_is_eof(char ch);
bool char_is_whitespace(char ch);
bool char_is_word(char ch);

usize cstr_length(const char* cstr);
char* cstr_nclone(const char* cstr, usize count);
char* cstr_clone(const char* cstr);
char* cstr_nclone_in(Allocator allocator, const char* cstr, usize count);
char* cstr_clone_in(Allocator allocator, const char* cstr);
bool cstr_equals(const char* cstr1, const char* cstr2);

#define cstr_alloc_format(cstr_out, format, ...) \
    do { \
        int32 cstr_alloc_format__count = std_snprintf(NULL, 0, format, __VA_ARGS__); \
        (cstr_out) = std_malloc(cstr_alloc_format__count + 1); \
        std_snprintf((cstr_out), cstr_alloc_format__count + 1, format, __VA_ARGS__); \
    } while (0)

#define cstr_hinted_alloc_format(cstr_out, count_hint, format, ...) \
    do { \
        usize assert__count_hint = count_hint; \
        (cstr_out) = std_malloc(count_hint + 1); \
        int32 cstr_hinted_alloc_format__count = std_snprintf((cstr_out), count_hint + 1, format, __VA_ARGS__); \
        if (cstr_hinted_alloc_format__count > count_hint) { \
            std_free((cstr_out)); \
            (cstr_out) = std_malloc(cstr_hinted_alloc_format__count + 1); \
            std_snprintf((cstr_out), cstr_hinted_alloc_format__count + 1, format, __VA_ARGS__); \
        } \
    } while (0)

typedef struct {
    Allocator allocator ignore();
    usize count;
    usize capacity;
    union {
        char* str mode_string(count);
        char* cstr mode_string(count);
    };
} String;

typedef struct {
    usize count;
    char* str mode_string(count);
} StringView;

typedef struct {
    String first;
    String second;
} StringPair;

typedef struct {
    StringView first;
    StringView second;
} StringViewPair;

typedef struct {
    usize count;
    usize capacity;
    String* items mode_dynarray(count);
} StringList;

typedef struct {
    usize count;
    usize capacity;
    StringView* items mode_dynarray(count);
} StringViewList;

String string_new();
String string_with_capacity(usize capacity);
String string_from_cstr(const char* cstr);
String string_from_view(StringView string_view);
String clone_string(String string);

String string_new_in(Allocator allocator);
String string_with_capacity_in(Allocator allocator, usize capacity);
String string_from_cstr_in(Allocator allocator, const char* cstr);
String string_from_view_in(Allocator allocator, StringView string_view);
String clone_string_in(Allocator allocator, String string);

void string_reserve(String* string, usize reserve_count);

void clear_string(String* string);
void free_string(String string);

StringView cstrn_as_view(char* cstr, usize count);
StringView cstr_as_view(char* cstr);

bool ss_equals(String s1, String s2);
bool scs_equals(String s, char* cs);
bool ssv_equals(String s, StringView sv);
bool svsv_equals(StringView sv1, StringView sv2);
bool svcs_equals(StringView sv, char* cs);

bool sv_parse_uint64(StringView sv, uint64* out);
bool sv_parse_int64(StringView sv, int64* out);

#define string_view_use_as_cstr(string_view_in, cstr_use, CodeBlock) \
    do { \
        char string_view_use_as_cstr__temp_hold = (string_view_in).str[(string_view_in).count]; \
        (string_view_in).str[(string_view_in).count] = '\0'; \
        cstr_use = (string_view_in).str; \
        CodeBlock; \
        (string_view_in).str[(string_view_in).count] = string_view_use_as_cstr__temp_hold; \
    } while (0)

void string_push_char(String* string, char ch);

void string_nappend_cstr(String* string, char* cstr, usize count);
void string_append_cstr(String* string, char* cstr);
void string_append_sv(String* string, StringView sv);
String new_string_merged(String s1, String s2);

#define string_append_format(string, format, ...) \
    do { \
        int32 string_append_format__count = std_snprintf(NULL, 0, format, __VA_ARGS__); \
        string_reserve(&(string), string_append_format__count + 1); \
        std_snprintf((string).str + (string).count, string_append_format__count + 1, format, __VA_ARGS__); \
        (string).count += string_append_format__count; \
    } while (0)

#define string_hinted_append_format(string, count_hint, format, ...) \
    do { \
        usize assert__count_hint = count_hint; \
        string_reserve(&(string), count_hint + 1); \
        int32 string_hinted_append_format__count = std_snprintf((string).str + (string).count, count_hint + 1, format, __VA_ARGS__); \
        if (string_hinted_append_format__count > count_hint) { \
            string_reserve(&(string), string_hinted_append_format__count + 1); \
            std_snprintf((string).str + (string).count, string_hinted_append_format__count + 1, format, __VA_ARGS__); \
        } \
        (string).count += string_hinted_append_format__count; \
    } while (0)

StringView string_as_view(String string);
StringView string_slice_view(String string, usize start, usize count);
StringView string_view_slice_view(StringView string_view, usize start, usize count);

StringView string_view_chop_start(StringView string_view, usize count);
StringView string_view_chop_end(StringView string_view, usize count);

bool string_find_first(String string, char ch, usize* index);
bool string_find_last(String string, char ch, usize* index);
bool string_view_find_first(StringView string_view, char ch, usize* index);
bool string_view_find_last(StringView string_view, char ch, usize* index);

StringViewPair string_split_at(String string, usize index);
StringViewPair string_split_on_first(String string, char ch);
StringViewPair string_split_on_last(String string, char ch);

StringViewPair string_view_split_at(StringView string_view, usize index);
StringViewPair string_view_split_on_first(StringView string_view, char ch);
StringViewPair string_view_split_on_last(StringView string_view, char ch);

bool string_contains_sv(String string, StringView string_view);
bool string_contains_cstr(String string, char* cstr);
bool string_view_contains_sv(StringView sv_base, StringView sv_check);
bool string_view_contains_cstr(StringView string_view, char* cstr);

bool string_starts_with_sv(String string, StringView string_view);
bool string_starts_with_cstr(String string, char* cstr);
bool string_view_starts_with_sv(StringView sv_base, StringView sv_check);
bool string_view_starts_with_cstr(StringView string_view, char* cstr);

bool string_ends_with_sv(String string, StringView string_view);
bool string_ends_with_cstr(String string, char* cstr);
bool string_view_ends_with_sv(StringView sv_base, StringView sv_check);
bool string_view_ends_with_cstr(StringView string_view, char* cstr);

StringView string_view_trimmed(StringView string_view);
void string_view_replace_all(StringView string_view, char find, char replace);
void string_replace_all(String string, char find, char replace);
void string_replace_substring_all(String* string, StringView find_str, StringView replace_str);

void print_string_view(StringView string_view);
void println_string_view(StringView string_view);
void print_string(String string);
void println_string(String string);

typedef struct {
    StringView cursor;
} StringWordsIter;

StringWordsIter string_view_iter_words(StringView string_view);
StringWordsIter string_iter_words(String string);
bool next_word(StringWordsIter* words_iter, StringView* word_out);

typedef struct {
    char delim;
    StringView cursor;
} StringDelimIter;

StringDelimIter string_view_iter_delim(StringView string_view, char delim);
StringDelimIter string_iter_delim(String string, char delim);
bool delim_iter_next_item(StringDelimIter* delim_iter, StringView* item_out);

typedef struct {
    StringView cursor;
} StringVarDelimIter;

StringVarDelimIter string_view_iter_delim_var(StringView string_view);
StringVarDelimIter string_iter_delim_var(String string);
bool next_item_until_delim(StringVarDelimIter* delim_iter, char delim, StringView* item_out);

typedef struct {
    uint32 id;
    String token;
} StringToken;

typedef struct {
    uint32 id;
    const char* token;
} StaticStringToken;

StringToken* string_tokens_from_static(StaticStringToken* static_tokens, usize count);

typedef struct {
    int64 id;
    bool free_word;
    StringView token;
} StringTokenOut;

typedef struct {
    StringView original;
    StringView cursor;
    usize token_count;
    StringToken* tokens;
} StringTokensIter;

StringTokensIter string_view_iter_tokens(StringView string_view, StringToken* tokens, usize token_count);
StringTokensIter string_iter_tokens(String string, StringToken* tokens, usize token_count);
void free_tokens_iter(StringTokensIter* tokens_iter);
bool next_token_peekable(StringTokensIter* tokens_iter, StringTokenOut* token_out, bool peek);
bool next_token(StringTokensIter* tokens_iter, StringTokenOut* token_out);
bool peek_token(StringTokensIter* tokens_iter, StringTokenOut* token_out);
#define expect_token(tokens_iter_ptr, expected_token_id) \
    do { \
        StringTokenOut expect_token__token; \
        bool expect_token__result = next_token((tokens_iter_ptr), &expect_token__token); \
        if (!expect_token__result) { \
            PANIC("Token expect failed, no token\n"); \
        } \
        if ((expected_token_id) != expect_token__token.id) { \
            PANIC("Token expect failed, expected: %d, result: %d\n", (expected_token_id), expect_token__token.id); \
        } \
    } while (0)

#define expect_token_cstr(tokens_iter_ptr, expected_token_cstr) \
    do { \
        StringTokenOut expect_token__token; \
        bool expect_token__result = next_token((tokens_iter_ptr), &expect_token__token); \
        if (!expect_token__result) { \
            PANIC("Token expect failed, no token\n"); \
        } \
        if (svcs_equals(expect_token__token.token, expected_token_cstr)) { \
            string_view_use_as_cstr(expect_token__token.token, char* expect_token__token_token_cstr, ({ \
                PANIC("Token expect failed, expected: %s, result: %s\n", (expected_token_cstr), expect_token__token_token_cstr); \
            })); \
        } \
    } while (0)

typedef struct StringBuilderNode {
    struct StringBuilderNode* next;
    bool auto_free;
    Allocator allocator;
    usize count;
    char* str;
} StringBuilderNode;

typedef struct {
    Allocator allocator;
    usize total_count;
    StringBuilderNode* head;
    StringBuilderNode* tail;
} StringBuilder;

StringBuilder string_builder_new();
StringBuilder string_builder_new_in(Allocator allocator);
String build_string(StringBuilder* builder);

void string_builder_nappend_cstr(StringBuilder* builder, char* cstr, usize count);
void string_builder_nappend_cstr_owned(StringBuilder* builder, char* cstr, usize count);
void string_builder_nappend_cstr_in(StringBuilder* builder, Allocator allocator, char* cstr, usize count);
void string_builder_nappend_cstr_in_owned(StringBuilder* builder, Allocator allocator, char* cstr, usize count);

void string_builder_append_cstr(StringBuilder* builder, char* cstr);
void string_builder_append_cstr_owned(StringBuilder* builder, char* cstr);
void string_builder_append_cstr_in(StringBuilder* builder, Allocator allocator, char* cstr);
void string_builder_append_cstr_in_owned(StringBuilder* builder, Allocator allocator, char* cstr);

void string_builder_append_string(StringBuilder* builder, String string);
void string_builder_append_string_owned(StringBuilder* builder, String string);

#define string_builder_append_format(string_builder_ptr, format, ...) \
    do { \
        String string_builder_append_format__string = string_new(); \
        string_append_format(string_builder_append_format__string, format, __VA_ARGS__); \
        string_builder_append_string_owned((string_builder_ptr), string_builder_append_format__string); \
    } while(0)

#define string_builder_hinted_append_format(string_builder_ptr, count_hint, format, ...) \
    do { \
        String string_builder_append_format__string = string_new(); \
        string_hinted_append_format(string_builder_append_format__string, (count_hint), format, __VA_ARGS__); \
        string_builder_append_string_owned((string_builder_ptr), string_builder_append_format__string); \
    } while(0)

#define string_builder_append_format_in(string_builder_ptr, format, ...) \
    do { \
        String string_builder_append_format__string = string_new_in((string_builder_ptr)->allocator); \
        string_append_format(string_builder_append_format__string, format, __VA_ARGS__); \
        string_builder_append_string_owned((string_builder_ptr), string_builder_append_format__string); \
    } while(0)

#define string_builder_hinted_append_format_in(string_builder_ptr, count_hint, format, ...) \
    do { \
        String string_builder_append_format__string = string_new_in((string_builder_ptr)->allocator); \
        string_hinted_append_format(string_builder_append_format__string, (count_hint), format, __VA_ARGS__); \
        string_builder_append_string_owned((string_builder_ptr), string_builder_append_format__string); \
    } while(0)

// -

#endif // __HEADER_MEMORY_JUSTSTRING

#define __HEADER_MEMORY_JUSTCONTAINER
#ifdef __HEADER_MEMORY_JUSTCONTAINER

#define Queue(Type) Queue_##Type
#define queue_new(Type) Queue_##Type##__queue_new
#define queue_free(Type) Queue_##Type##__queue_free
#define queue_reset(Type) Queue_##Type##__queue_reset
#define queue_is_empty(Type) Queue_##Type##__queue_is_empty
#define queue_has_next(Type) Queue_##Type##__queue_has_next
#define queue_push(Type) Queue_##Type##__queue_push
#define queue_pop(Type) Queue_##Type##__queue_pop

typedef struct {
    usize head;
    usize tail;
    // --
    usize count;
    usize capacity;
    usize* items;
} Queue_usize;

Queue_usize Queue_usize__queue_new(usize capacity);
void Queue_usize__queue_free(Queue_usize* q);
void Queue_usize__queue_reset(Queue_usize* q);
bool Queue_usize__queue_is_full(Queue_usize* q);
bool Queue_usize__queue_is_empty(Queue_usize* q);
bool Queue_usize__queue_has_next(Queue_usize* q);
bool Queue_usize__queue_push(Queue_usize* q, usize item);
bool Queue_usize__queue_pop(Queue_usize* q, usize* set_item);

typedef struct {
    usize count; // top
    usize capacity;
    usize* items;
} Stack_usize;

Stack_usize Stack_usize__stack_new(usize capacity);
void Stack_usize__stack_free(Stack_usize* s);
void Stack_usize__stack_reset(Stack_usize* s);
bool Stack_usize__stack_is_full(Stack_usize* s);
bool Stack_usize__stack_is_empty(Stack_usize* s);
bool Stack_usize__stack_has_next(Stack_usize* s);
bool Stack_usize__stack_push(Stack_usize* s, usize item);
bool Stack_usize__stack_pop(Stack_usize* s, usize* set_item);

// TODO: InfiniteQueue
// TODO: InfiniteStack

#endif // __HEADER_MEMORY_JUSTCONTAINER

#define __HEADER_FILE_JUSTFILESTAT
#ifdef __HEADER_FILE_JUSTFILESTAT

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

#endif // __HEADER_FILE_JUSTFILESTAT

#define __HEADER_FILE_JUSTFILE
#ifdef __HEADER_FILE_JUSTFILE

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

#endif // __HEADER_FILE_JUSTFILE

#define __HEADER_THREAD_TASK
#ifdef __HEADER_THREAD_TASK

typedef void ThreadArgVoid;
typedef uint32 (*ThreadHandlerFn)(ThreadArgVoid* thread_arg);

typedef struct {
    ThreadHandlerFn handler;
    ThreadArgVoid* arg;
} ThreadEntry;

typedef struct {
    BumpAllocator temp_storage;
} TaskExecutorContext;
typedef void TaskArgVoid;
typedef void (*TaskHandlerFn)(TaskExecutorContext* context, TaskArgVoid* task_arg);

typedef struct {
    TaskHandlerFn handler;
    TaskArgVoid* arg;
} Task;

#endif // __HEADER_THREAD_TASK

#define __HEADER_THREAD_THREAD
#ifdef __HEADER_THREAD_THREAD

typedef struct {
    unsigned int id;
    uintptr_t handle;
} Thread;

Thread thread_spawn(ThreadHandlerFn handler, ThreadArgVoid* arg);
Thread thread_spawn_with(ThreadEntry entry);
void end_thread(unsigned int return_code);
void thread_join(Thread thread);
bool thread_try_join(Thread thread);

#endif // __HEADER_THREAD_THREAD

#define __HEADER_THREAD_THREADSYNC
#ifdef __HEADER_THREAD_THREADSYNC

// Sync objects are opeque
// because windows.h and raylib.h
// has name collisions

typedef void SRWLock;

SRWLock* alloc_create_srw_lock();
void free_srw_lock(SRWLock* lock);
void srw_lock_acquire_exclusive(SRWLock* lock);
void srw_lock_acquire_shared(SRWLock* lock);
void srw_lock_release_exclusive(SRWLock* lock);
void srw_lock_release_shared(SRWLock* lock);

#define SRW_LOCK_EXCLUSIVE_ZONE(SRW_LOCK, CodeBlock) \
    do {\
        srw_lock_acquire_exclusive(SRW_LOCK);\
        do { CodeBlock; } while(0);\
        srw_lock_release_exclusive(SRW_LOCK);\
    } while (0)

#define SRW_LOCK_SHARED_ZONE(SRW_LOCK, CodeBlock) \
    do {\
        srw_lock_acquire_shared(SRW_LOCK);\
        do { CodeBlock; } while(0);\
        srw_lock_release_shared(SRW_LOCK);\
    } while (0)

#endif // __HEADER_THREAD_THREADSYNC

#define __HEADER_THREAD_THREADPOOL
#ifdef __HEADER_THREAD_THREADPOOL

typedef enum {
    // NO_SHUTDOWN = 0
    THREADPOOL_IMMEDIATE_SHUTDOWN = 1,
    THREADPOOL_GRACEFULL_SHUTDOWN = 2,
} ThreadPoolShutdown;

// ThreadPool is opeque
// because windows.h and raylib.h
// has name collisions
// and ThreadPool includes windows structs
typedef void ThreadPool;

ThreadPool* thread_pool_create(unsigned int n_threads, unsigned int task_queue_capacity);
bool thread_pool_add_task(ThreadPool* pool, Task task);
void thread_pool_shutdown(ThreadPool* pool, ThreadPoolShutdown shutdown);

void example_async_task_print_int_arg(TaskArgVoid* arg);

#endif // __HEADER_THREAD_THREADPOOL

#define __HEADER_NETWORK_NETWORK
#ifdef __HEADER_NETWORK_NETWORK

#define SOCKET_WRITE_QUEUE_CAPACITY 10

typedef uint64 Socket;

typedef struct {
    char* bind;
    char* host;
    char* service;
    uint16 port;
} SocketAddr;

typedef enum {
    CONNECT_SUCCESS = 0,
    CONNECT_FAIL_GENERAL,
    CONNECT_FAIL_SSL_GENERAL,
    CONNECT_FAIL_SSL_VERIFY,
} ConnectResult;

typedef enum {
    NETWORK_PROTOCOL_TCP = 0,
    NETWORK_PROTOCOL_UDP,
    NETWORK_PROTOCOL_TLS,
    NETWORK_PROTOCOL_DTLS,
} NetworkProtocolEnum;

typedef enum {
    SERVER_STOP_ONLY = 0,
    SERVER_STOP_CLOSE_CONNECTIONS,
} ServerStopEnum;

typedef enum {
    CONNECTION_CLOSE_IMMEDIATE = 0,
    CONNECTION_CLOSE_GRACEFULL,
} ConnectionCloseEnum;

typedef struct {
    Socket socket;
    SocketAddr remote_addr;
} ReadContext;

typedef struct {
    Socket socket;
    SocketAddr remote_addr;
} WriteContext;

typedef void (*OnAcceptFn)(uint32 server_id, Socket socket, void* arg);
typedef void (*OnStopFn)(uint32 server_id, Socket server_socket, void* arg);

typedef void (*OnConnectFn)(uint32 connect_id, Socket socket, ConnectResult result, void* arg);
typedef void (*OnCloseFn)(Socket socket, void* arg);

typedef bool (*OnReadFn)(ReadContext context, BufferSlice read_buffer, void* arg); // -> do_continue
typedef void (*OnWriteFn)(WriteContext context, void* arg);

typedef struct {
    bool configure_server;
    bool configure_tls;
    // --
    char* server_cert_file;
    char* server_key_file;
} NetworkConfig;

void configure_network_system(NetworkConfig config);
void start_network_thread();

void network_start_server(SocketAddr bind_addr, NetworkProtocolEnum protocol, uint32 server_id, OnAcceptFn on_accept, void* arg);
void network_stop_server(uint32 server_id, ServerStopEnum stop_kind, OnStopFn on_stop, void* arg);

void network_connect(SocketAddr remote_addr, NetworkProtocolEnum protocol, uint32 connect_id, OnConnectFn on_connect, void* arg);
void network_close_connection(Socket socket, ConnectionCloseEnum close_kind, OnCloseFn on_close, void* arg);

void network_start_read(Socket socket, OnReadFn on_read, void* arg);
void network_write_buffer(Socket socket, BufferSlice buffer, OnWriteFn on_write, void* arg);
void network_write_buffer_to(Socket socket, SocketAddr remote_addr, BufferSlice buffer, OnWriteFn on_write, void* arg);

uint16 just_htons(uint16 hostnum);
uint32 just_htonl(uint32 hostnum);
uint64 just_htonll(uint64 hostnum);

uint16 just_ntohs(uint16 netnum);
uint32 just_ntohl(uint32 netnum);
uint64 just_ntohll(uint64 netnum);

#endif // __HEADER_NETWORK_NETWORK

#define __HEADER_NETWORK_HTTPCLIENT
#ifdef __HEADER_NETWORK_HTTPCLIENT

#ifndef HTTP_CURL_NO_DEFINE

#define CURL_DEPRECATED(version, message)                       \
  __attribute__((deprecated("since " # version ". " message)))

/* This is a return code for the read callback that, when returned, will
   signal libcurl to immediately abort the current transfer. */
#define CURL_READFUNC_ABORT 0x10000000
/* This is a return code for the read callback that, when returned, will
   signal libcurl to pause sending data on the current transfer. */
#define CURL_READFUNC_PAUSE 0x10000001

/* This is a return code for the progress callback that, when returned, will
   signal libcurl to continue executing the default progress function */
#define CURL_PROGRESSFUNC_CONTINUE 0x10000001

#define CURLPAUSE_RECV      (1<<0)
#define CURLPAUSE_RECV_CONT (0)

#define CURLPAUSE_SEND      (1<<2)
#define CURLPAUSE_SEND_CONT (0)

#define CURLPAUSE_ALL       (CURLPAUSE_RECV|CURLPAUSE_SEND)
#define CURLPAUSE_CONT      (CURLPAUSE_RECV_CONT|CURLPAUSE_SEND_CONT)

#define CURLINFO_STRING   0x100000
#define CURLINFO_LONG     0x200000
#define CURLINFO_DOUBLE   0x300000
#define CURLINFO_SLIST    0x400000
#define CURLINFO_PTR      0x400000 /* same as SLIST */
#define CURLINFO_SOCKET   0x500000
#define CURLINFO_OFF_T    0x600000
#define CURLINFO_MASK     0x0fffff
#define CURLINFO_TYPEMASK 0xf00000

typedef enum {
  CURLINFO_NONE, /* first, never use this */
  CURLINFO_EFFECTIVE_URL    = CURLINFO_STRING + 1,
  CURLINFO_RESPONSE_CODE    = CURLINFO_LONG   + 2,
  CURLINFO_TOTAL_TIME       = CURLINFO_DOUBLE + 3,
  CURLINFO_NAMELOOKUP_TIME  = CURLINFO_DOUBLE + 4,
  CURLINFO_CONNECT_TIME     = CURLINFO_DOUBLE + 5,
  CURLINFO_PRETRANSFER_TIME = CURLINFO_DOUBLE + 6,
  CURLINFO_SIZE_UPLOAD CURL_DEPRECATED(7.55.0, "Use CURLINFO_SIZE_UPLOAD_T")
                            = CURLINFO_DOUBLE + 7,
  CURLINFO_SIZE_UPLOAD_T    = CURLINFO_OFF_T  + 7,
  CURLINFO_SIZE_DOWNLOAD
                       CURL_DEPRECATED(7.55.0, "Use CURLINFO_SIZE_DOWNLOAD_T")
                            = CURLINFO_DOUBLE + 8,
  CURLINFO_SIZE_DOWNLOAD_T  = CURLINFO_OFF_T  + 8,
  CURLINFO_SPEED_DOWNLOAD
                       CURL_DEPRECATED(7.55.0, "Use CURLINFO_SPEED_DOWNLOAD_T")
                            = CURLINFO_DOUBLE + 9,
  CURLINFO_SPEED_DOWNLOAD_T = CURLINFO_OFF_T  + 9,
  CURLINFO_SPEED_UPLOAD
                       CURL_DEPRECATED(7.55.0, "Use CURLINFO_SPEED_UPLOAD_T")
                            = CURLINFO_DOUBLE + 10,
  CURLINFO_SPEED_UPLOAD_T   = CURLINFO_OFF_T  + 10,
  CURLINFO_HEADER_SIZE      = CURLINFO_LONG   + 11,
  CURLINFO_REQUEST_SIZE     = CURLINFO_LONG   + 12,
  CURLINFO_SSL_VERIFYRESULT = CURLINFO_LONG   + 13,
  CURLINFO_FILETIME         = CURLINFO_LONG   + 14,
  CURLINFO_FILETIME_T       = CURLINFO_OFF_T  + 14,
  CURLINFO_CONTENT_LENGTH_DOWNLOAD
                       CURL_DEPRECATED(7.55.0,
                                      "Use CURLINFO_CONTENT_LENGTH_DOWNLOAD_T")
                            = CURLINFO_DOUBLE + 15,
  CURLINFO_CONTENT_LENGTH_DOWNLOAD_T = CURLINFO_OFF_T  + 15,
  CURLINFO_CONTENT_LENGTH_UPLOAD
                       CURL_DEPRECATED(7.55.0,
                                       "Use CURLINFO_CONTENT_LENGTH_UPLOAD_T")
                            = CURLINFO_DOUBLE + 16,
  CURLINFO_CONTENT_LENGTH_UPLOAD_T   = CURLINFO_OFF_T  + 16,
  CURLINFO_STARTTRANSFER_TIME = CURLINFO_DOUBLE + 17,
  CURLINFO_CONTENT_TYPE     = CURLINFO_STRING + 18,
  CURLINFO_REDIRECT_TIME    = CURLINFO_DOUBLE + 19,
  CURLINFO_REDIRECT_COUNT   = CURLINFO_LONG   + 20,
  CURLINFO_PRIVATE          = CURLINFO_STRING + 21,
  CURLINFO_HTTP_CONNECTCODE = CURLINFO_LONG   + 22,
  CURLINFO_HTTPAUTH_AVAIL   = CURLINFO_LONG   + 23,
  CURLINFO_PROXYAUTH_AVAIL  = CURLINFO_LONG   + 24,
  CURLINFO_OS_ERRNO         = CURLINFO_LONG   + 25,
  CURLINFO_NUM_CONNECTS     = CURLINFO_LONG   + 26,
  CURLINFO_SSL_ENGINES      = CURLINFO_SLIST  + 27,
  CURLINFO_COOKIELIST       = CURLINFO_SLIST  + 28,
  CURLINFO_LASTSOCKET  CURL_DEPRECATED(7.45.0, "Use CURLINFO_ACTIVESOCKET")
                            = CURLINFO_LONG   + 29,
  CURLINFO_FTP_ENTRY_PATH   = CURLINFO_STRING + 30,
  CURLINFO_REDIRECT_URL     = CURLINFO_STRING + 31,
  CURLINFO_PRIMARY_IP       = CURLINFO_STRING + 32,
  CURLINFO_APPCONNECT_TIME  = CURLINFO_DOUBLE + 33,
  CURLINFO_CERTINFO         = CURLINFO_PTR    + 34,
  CURLINFO_CONDITION_UNMET  = CURLINFO_LONG   + 35,
  CURLINFO_RTSP_SESSION_ID  = CURLINFO_STRING + 36,
  CURLINFO_RTSP_CLIENT_CSEQ = CURLINFO_LONG   + 37,
  CURLINFO_RTSP_SERVER_CSEQ = CURLINFO_LONG   + 38,
  CURLINFO_RTSP_CSEQ_RECV   = CURLINFO_LONG   + 39,
  CURLINFO_PRIMARY_PORT     = CURLINFO_LONG   + 40,
  CURLINFO_LOCAL_IP         = CURLINFO_STRING + 41,
  CURLINFO_LOCAL_PORT       = CURLINFO_LONG   + 42,
  CURLINFO_TLS_SESSION CURL_DEPRECATED(7.48.0, "Use CURLINFO_TLS_SSL_PTR")
                            = CURLINFO_PTR    + 43,
  CURLINFO_ACTIVESOCKET     = CURLINFO_SOCKET + 44,
  CURLINFO_TLS_SSL_PTR      = CURLINFO_PTR    + 45,
  CURLINFO_HTTP_VERSION     = CURLINFO_LONG   + 46,
  CURLINFO_PROXY_SSL_VERIFYRESULT = CURLINFO_LONG + 47,
  CURLINFO_PROTOCOL    CURL_DEPRECATED(7.85.0, "Use CURLINFO_SCHEME")
                            = CURLINFO_LONG   + 48,
  CURLINFO_SCHEME           = CURLINFO_STRING + 49,
  CURLINFO_TOTAL_TIME_T     = CURLINFO_OFF_T + 50,
  CURLINFO_NAMELOOKUP_TIME_T = CURLINFO_OFF_T + 51,
  CURLINFO_CONNECT_TIME_T   = CURLINFO_OFF_T + 52,
  CURLINFO_PRETRANSFER_TIME_T = CURLINFO_OFF_T + 53,
  CURLINFO_STARTTRANSFER_TIME_T = CURLINFO_OFF_T + 54,
  CURLINFO_REDIRECT_TIME_T  = CURLINFO_OFF_T + 55,
  CURLINFO_APPCONNECT_TIME_T = CURLINFO_OFF_T + 56,
  CURLINFO_RETRY_AFTER      = CURLINFO_OFF_T + 57,
  CURLINFO_EFFECTIVE_METHOD = CURLINFO_STRING + 58,
  CURLINFO_PROXY_ERROR      = CURLINFO_LONG + 59,
  CURLINFO_REFERER          = CURLINFO_STRING + 60,
  CURLINFO_CAINFO           = CURLINFO_STRING + 61,
  CURLINFO_CAPATH           = CURLINFO_STRING + 62,
  CURLINFO_XFER_ID          = CURLINFO_OFF_T + 63,
  CURLINFO_CONN_ID          = CURLINFO_OFF_T + 64,
  CURLINFO_QUEUE_TIME_T     = CURLINFO_OFF_T + 65,
  CURLINFO_USED_PROXY       = CURLINFO_LONG + 66,
  CURLINFO_POSTTRANSFER_TIME_T = CURLINFO_OFF_T + 67,
  CURLINFO_EARLYDATA_SENT_T = CURLINFO_OFF_T + 68,
  CURLINFO_HTTPAUTH_USED    = CURLINFO_LONG + 69,
  CURLINFO_PROXYAUTH_USED   = CURLINFO_LONG + 70,
  CURLINFO_LASTONE          = 70
} CurlInfo;

typedef enum {
    CURLE_OK = 0,
    CURLE_UNSUPPORTED_PROTOCOL,    /* 1 */
    CURLE_FAILED_INIT,             /* 2 */
    CURLE_URL_MALFORMAT,           /* 3 */
    CURLE_NOT_BUILT_IN,            /* 4 - [was obsoleted in August 2007 for
                                        7.17.0, reused in April 2011 for 7.21.5] */
    CURLE_COULDNT_RESOLVE_PROXY,   /* 5 */
    CURLE_COULDNT_RESOLVE_HOST,    /* 6 */
    CURLE_COULDNT_CONNECT,         /* 7 */
    CURLE_WEIRD_SERVER_REPLY,      /* 8 */
    CURLE_REMOTE_ACCESS_DENIED,    /* 9 a service was denied by the server
                                        due to lack of access - when login fails
                                        this is not returned. */
    CURLE_FTP_ACCEPT_FAILED,       /* 10 - [was obsoleted in April 2006 for
                                        7.15.4, reused in Dec 2011 for 7.24.0]*/
    CURLE_FTP_WEIRD_PASS_REPLY,    /* 11 */
    CURLE_FTP_ACCEPT_TIMEOUT,      /* 12 - timeout occurred accepting server
                                        [was obsoleted in August 2007 for 7.17.0,
                                        reused in Dec 2011 for 7.24.0]*/
    CURLE_FTP_WEIRD_PASV_REPLY,    /* 13 */
    CURLE_FTP_WEIRD_227_FORMAT,    /* 14 */
    CURLE_FTP_CANT_GET_HOST,       /* 15 */
    CURLE_HTTP2,                   /* 16 - A problem in the http2 framing layer.
                                        [was obsoleted in August 2007 for 7.17.0,
                                        reused in July 2014 for 7.38.0] */
    CURLE_FTP_COULDNT_SET_TYPE,    /* 17 */
    CURLE_PARTIAL_FILE,            /* 18 */
    CURLE_FTP_COULDNT_RETR_FILE,   /* 19 */
    CURLE_OBSOLETE20,              /* 20 - NOT USED */
    CURLE_QUOTE_ERROR,             /* 21 - quote command failure */
    CURLE_HTTP_RETURNED_ERROR,     /* 22 */
    CURLE_WRITE_ERROR,             /* 23 */
    CURLE_OBSOLETE24,              /* 24 - NOT USED */
    CURLE_UPLOAD_FAILED,           /* 25 - failed upload "command" */
    CURLE_READ_ERROR,              /* 26 - could not open/read from file */
    CURLE_OUT_OF_MEMORY,           /* 27 */
    CURLE_OPERATION_TIMEDOUT,      /* 28 - the timeout time was reached */
    CURLE_OBSOLETE29,              /* 29 - NOT USED */
    CURLE_FTP_PORT_FAILED,         /* 30 - FTP PORT operation failed */
    CURLE_FTP_COULDNT_USE_REST,    /* 31 - the REST command failed */
    CURLE_OBSOLETE32,              /* 32 - NOT USED */
    CURLE_RANGE_ERROR,             /* 33 - RANGE "command" did not work */
    CURLE_OBSOLETE34,              /* 34 */
    CURLE_SSL_CONNECT_ERROR,       /* 35 - wrong when connecting with SSL */
    CURLE_BAD_DOWNLOAD_RESUME,     /* 36 - could not resume download */
    CURLE_FILE_COULDNT_READ_FILE,  /* 37 */
    CURLE_LDAP_CANNOT_BIND,        /* 38 */
    CURLE_LDAP_SEARCH_FAILED,      /* 39 */
    CURLE_OBSOLETE40,              /* 40 - NOT USED */
    CURLE_OBSOLETE41,              /* 41 - NOT USED starting with 7.53.0 */
    CURLE_ABORTED_BY_CALLBACK,     /* 42 */
    CURLE_BAD_FUNCTION_ARGUMENT,   /* 43 */
    CURLE_OBSOLETE44,              /* 44 - NOT USED */
    CURLE_INTERFACE_FAILED,        /* 45 - CURLOPT_INTERFACE failed */
    CURLE_OBSOLETE46,              /* 46 - NOT USED */
    CURLE_TOO_MANY_REDIRECTS,      /* 47 - catch endless re-direct loops */
    CURLE_UNKNOWN_OPTION,          /* 48 - User specified an unknown option */
    CURLE_SETOPT_OPTION_SYNTAX,    /* 49 - Malformed setopt option */
    CURLE_OBSOLETE50,              /* 50 - NOT USED */
    CURLE_OBSOLETE51,              /* 51 - NOT USED */
    CURLE_GOT_NOTHING,             /* 52 - when this is a specific error */
    CURLE_SSL_ENGINE_NOTFOUND,     /* 53 - SSL crypto engine not found */
    CURLE_SSL_ENGINE_SETFAILED,    /* 54 - can not set SSL crypto engine as
                                        default */
    CURLE_SEND_ERROR,              /* 55 - failed sending network data */
    CURLE_RECV_ERROR,              /* 56 - failure in receiving network data */
    CURLE_OBSOLETE57,              /* 57 - NOT IN USE */
    CURLE_SSL_CERTPROBLEM,         /* 58 - problem with the local certificate */
    CURLE_SSL_CIPHER,              /* 59 - could not use specified cipher */
    CURLE_PEER_FAILED_VERIFICATION, /* 60 - peer's certificate or fingerprint
                                        was not verified fine */
    CURLE_BAD_CONTENT_ENCODING,    /* 61 - Unrecognized/bad encoding */
    CURLE_OBSOLETE62,              /* 62 - NOT IN USE since 7.82.0 */
    CURLE_FILESIZE_EXCEEDED,       /* 63 - Maximum file size exceeded */
    CURLE_USE_SSL_FAILED,          /* 64 - Requested FTP SSL level failed */
    CURLE_SEND_FAIL_REWIND,        /* 65 - Sending the data requires a rewind
                                        that failed */
    CURLE_SSL_ENGINE_INITFAILED,   /* 66 - failed to initialise ENGINE */
    CURLE_LOGIN_DENIED,            /* 67 - user, password or similar was not
                                        accepted and we failed to login */
    CURLE_TFTP_NOTFOUND,           /* 68 - file not found on server */
    CURLE_TFTP_PERM,               /* 69 - permission problem on server */
    CURLE_REMOTE_DISK_FULL,        /* 70 - out of disk space on server */
    CURLE_TFTP_ILLEGAL,            /* 71 - Illegal TFTP operation */
    CURLE_TFTP_UNKNOWNID,          /* 72 - Unknown transfer ID */
    CURLE_REMOTE_FILE_EXISTS,      /* 73 - File already exists */
    CURLE_TFTP_NOSUCHUSER,         /* 74 - No such user */
    CURLE_OBSOLETE75,              /* 75 - NOT IN USE since 7.82.0 */
    CURLE_OBSOLETE76,              /* 76 - NOT IN USE since 7.82.0 */
    CURLE_SSL_CACERT_BADFILE,      /* 77 - could not load CACERT file, missing
                                        or wrong format */
    CURLE_REMOTE_FILE_NOT_FOUND,   /* 78 - remote file not found */
    CURLE_SSH,                     /* 79 - error from the SSH layer, somewhat
                                        generic so the error message will be of
                                        interest when this has happened */

    CURLE_SSL_SHUTDOWN_FAILED,     /* 80 - Failed to shut down the SSL
                                        connection */
    CURLE_AGAIN,                   /* 81 - socket is not ready for send/recv,
                                        wait till it is ready and try again (Added
                                        in 7.18.2) */
    CURLE_SSL_CRL_BADFILE,         /* 82 - could not load CRL file, missing or
                                        wrong format (Added in 7.19.0) */
    CURLE_SSL_ISSUER_ERROR,        /* 83 - Issuer check failed.  (Added in
                                        7.19.0) */
    CURLE_FTP_PRET_FAILED,         /* 84 - a PRET command failed */
    CURLE_RTSP_CSEQ_ERROR,         /* 85 - mismatch of RTSP CSeq numbers */
    CURLE_RTSP_SESSION_ERROR,      /* 86 - mismatch of RTSP Session Ids */
    CURLE_FTP_BAD_FILE_LIST,       /* 87 - unable to parse FTP file list */
    CURLE_CHUNK_FAILED,            /* 88 - chunk callback reported error */
    CURLE_NO_CONNECTION_AVAILABLE, /* 89 - No connection available, the
                                        session will be queued */
    CURLE_SSL_PINNEDPUBKEYNOTMATCH, /* 90 - specified pinned public key did not
                                        match */
    CURLE_SSL_INVALIDCERTSTATUS,   /* 91 - invalid certificate status */
    CURLE_HTTP2_STREAM,            /* 92 - stream error in HTTP/2 framing layer
                                        */
    CURLE_RECURSIVE_API_CALL,      /* 93 - an api function was called from
                                        inside a callback */
    CURLE_AUTH_ERROR,              /* 94 - an authentication function returned an
                                        error */
    CURLE_HTTP3,                   /* 95 - An HTTP/3 layer problem */
    CURLE_QUIC_CONNECT_ERROR,      /* 96 - QUIC connection error */
    CURLE_PROXY,                   /* 97 - proxy handshake error */
    CURLE_SSL_CLIENTCERT,          /* 98 - client-side certificate required */
    CURLE_UNRECOVERABLE_POLL,      /* 99 - poll/select returned fatal error */
    CURLE_TOO_LARGE,               /* 100 - a value/data met its maximum */
    CURLE_ECH_REQUIRED,            /* 101 - ECH tried but failed */
    CURL_LAST /* never use! */
} CurlErrorCode;

typedef enum {
    CURLM_CALL_MULTI_PERFORM = -1, /* please call curl_multi_perform() or
                                    curl_multi_socket*() soon */
    CURLM_OK,
    CURLM_BAD_HANDLE,      /* the passed-in handle is not a valid CURLM handle */
    CURLM_BAD_EASY_HANDLE, /* an easy handle was not good/valid */
    CURLM_OUT_OF_MEMORY,   /* if you ever get this, you are in deep sh*t */
    CURLM_INTERNAL_ERROR,  /* this is a libcurl bug */
    CURLM_BAD_SOCKET,      /* the passed in socket argument did not match */
    CURLM_UNKNOWN_OPTION,  /* curl_multi_setopt() with unsupported option */
    CURLM_ADDED_ALREADY,   /* an easy handle already added to a multi handle was
                            attempted to get added - again */
    CURLM_RECURSIVE_API_CALL, /* an api function was called from inside a
                                callback */
    CURLM_WAKEUP_FAILURE,  /* wakeup is unavailable or failed */
    CURLM_BAD_FUNCTION_ARGUMENT, /* function called with a bad parameter */
    CURLM_ABORTED_BY_CALLBACK,
    CURLM_UNRECOVERABLE_POLL,
    CURLM_LAST
} CurlMultiCode;

typedef enum {
  CURLMSG_NONE, /* first, not used */
  CURLMSG_DONE, /* This easy handle has completed. 'result' contains
                   the CURLcode of the transfer */
  CURLMSG_LAST /* last, not used */
} CURLMSG;

typedef void HttpRequest;

typedef void HttpRequestMulti;

typedef struct {
  CURLMSG msg;       /* what this message means */
  HttpRequest* easy_handle; /* the handle it concerns */
  union {
    void* whatever;    /* message-specific data */
    CurlErrorCode result;   /* return code for transfer */
  } data;
} CurlMessage;

#endif

typedef enum {
    HTTP_VERSION_1_0 = 0,
    HTTP_VERSION_1_1,
    HTTP_VERSION_2_0,
    HTTP_VERSION_ENUM_COUNT,
} HttpVersion;

typedef enum {
    HTTP_METHOD_GET = 0,
    HTTP_METHOD_POST,
    HTTP_METHOD_ENUM_COUNT,
} HttpMethod;

typedef struct {
    String key;
    String value;
} HttpHeader;

typedef struct {
    usize count;
    usize capacity;
    HttpHeader* headers;
} HttpHeaders;

typedef struct {
    bool success;
    CurlErrorCode error_code;
    const char* error_msg;
} HttpEasyResult;

typedef struct {
    bool success;
    CurlMultiCode error_code;
    const char* error_msg;
} HttpMultiResult;

typedef usize (*CurlReadFn)(char* buffer, usize size, usize nitems, void* userdata);
typedef usize (*CurlWriteFn)(char* ptr, usize size, usize nmemb, void* userdata);
typedef int32 (*CurlProgressFn)(void* clientp, int64 dltotal, int64 dlnow, int64 ultotal, int64 ulnow);

typedef struct {
    CurlReadFn read_fn;
    void* read_arg;
    CurlWriteFn write_fn;
    void* write_arg;
    CurlProgressFn progress_fn;
    void* progress_arg;
} CurlCallbacks;

typedef struct {
    bool verify_peer;
    bool verify_host;
    String cainfo_file;
} CurlSSLOpt;

void just_http_global_init_default();
void just_http_global_cleanup();

HttpHeaders http_headers_from_static(char* kv_list[][2], usize count);
void http_headers_add_header_static(HttpHeaders* headers, char* key, char* value);

HttpRequest* http_request_easy_init();

void http_request_set_threaded_use(HttpRequest* req);
void http_request_set_verbose(HttpRequest* req);

void http_request_set_ssl_opt(HttpRequest* req, CurlSSLOpt ssl_opt);
void http_request_set_callbacks(HttpRequest* req, CurlCallbacks callbacks);

void http_request_set_version(HttpRequest* req, HttpVersion version);
void http_request_set_method(HttpRequest* req, HttpMethod method);
void http_request_set_url(HttpRequest* req, String url);
void http_request_set_headers(HttpRequest* req, HttpHeaders headers);
void http_request_set_body(HttpRequest* req, String body);

HttpEasyResult http_request_easy_perform(HttpRequest* req);
bool http_request_getinfo(HttpRequest* req, CurlInfo info, void* arg);
void http_request_easy_cleanup(HttpRequest* req);

HttpRequestMulti* http_request_multi_init();

void http_request_multi_add_request(HttpRequestMulti* reqset, HttpRequest* req);
void http_request_multi_remove_request(HttpRequestMulti* reqset, HttpRequest* req);

HttpMultiResult http_request_multi_perform(HttpRequestMulti* reqset, int32* running_handles);
HttpMultiResult http_request_multi_poll(HttpRequestMulti* reqset, int32 timeout_ms);
HttpMultiResult http_request_multi_wakeup(HttpRequestMulti* reqset);
CurlMessage* http_request_multi_info_read(HttpRequestMulti* reqset, int32* msgs_in_queue);
void http_request_multi_cleanup(HttpRequestMulti* reqset);

CurlErrorCode http_request_easy_pause(HttpRequest* req, int32 bitmask);

#endif // __HEADER_NETWORK_HTTPCLIENT

#define __HEADER_ASSET_ASSET
#ifdef __HEADER_ASSET_ASSET

#define TEXTURE_SLOTS 100
#define DEFAULT_TEXTURE_HANDLE_ID   0
#define BLANK_TEXTURE_HANDLE_ID     1
#define WHITE_TEXTURE_HANDLE_ID     2

typedef struct {
    uint32 id;
} TextureHandle;

TextureHandle new_texture_handle(uint32 id);

typedef struct {
    bool exists;
    Image* texture;
} ImageResponse;

typedef struct {
    bool exists;
    Texture* texture;
} TextureResponse;

typedef struct {
    uint32 next_slot_available_bump;
    bool slots[TEXTURE_SLOTS];
    bool image_ready[TEXTURE_SLOTS];
    bool texture_ready[TEXTURE_SLOTS];
    bool image_changed[TEXTURE_SLOTS];
    Image images[TEXTURE_SLOTS];
    Texture textures[TEXTURE_SLOTS];
} TextureAssets;

TextureAssets new_texture_assets();

TextureHandle texture_assets_reserve_texture_slot(TextureAssets* assets);

void texture_assets_put_image(TextureAssets* assets, TextureHandle handle, Image image);
void texture_assets_put_texture(TextureAssets* assets, TextureHandle handle, Texture texture);
void texture_assets_load_image_unchecked(TextureAssets* assets, TextureHandle handle);
void texture_assets_load_texture_uncheched(TextureAssets* assets, TextureHandle handle);
void texture_assets_update_texture_unchecked(TextureAssets* assets, TextureHandle handle);
void texture_assets_update_texture_rec_unchecked(TextureAssets* assets, TextureHandle handle, Rectangle rec);
void texture_assets_put_image_and_load_texture(TextureAssets* assets, TextureHandle handle, Image image);
void texture_assets_load_texture_then_unload_image(TextureAssets* assets, TextureHandle handle, Image image);

ImageResponse texture_assets_get_image(TextureAssets* assets, TextureHandle handle);
Image* texture_assets_get_image_or_default(TextureAssets* assets, TextureHandle handle);
Image* texture_assets_get_image_unchecked(TextureAssets* assets, TextureHandle handle);
ImageResponse texture_assets_get_image_mut(TextureAssets* assets, TextureHandle handle);
Image* texture_assets_get_image_unchecked_mut(TextureAssets* assets, TextureHandle handle);

TextureResponse texture_assets_get_texture(TextureAssets* assets, TextureHandle handle);
Texture* texture_assets_get_texture_or_default(TextureAssets* assets, TextureHandle handle);
Texture* texture_assets_get_texture_unchecked(TextureAssets* assets, TextureHandle handle);

void texture_assets_unload_image(TextureAssets* assets, TextureHandle handle);
void texture_assets_unload_texture(TextureAssets* assets, TextureHandle handle);
void texture_assets_unload_slot(TextureAssets* assets, TextureHandle handle);

#endif // __HEADER_ASSET_ASSET

#define __HEADER_EVENTS_DECLMACRO
#ifdef __HEADER_EVENTS_DECLMACRO

/**
 * Use matching versions of DECLARE and DEFINE_IMPL macros
 * Both ACCESS_SINGLE_THREADED or ACCESS_MULTI_THREADED
 * 
 * Event types have these constraints:
 * - Should define field "bool consumed"
 */

#define EventBuffer(TYPE_EVENT) EventBuffer_##TYPE_EVENT
#define Events(TYPE_EVENT) Events_##TYPE_EVENT
#define EventsIter(TYPE_EVENT) EventsIter_##TYPE_EVENT

#define events_create(TYPE_EVENT) TYPE_EVENT##__events_create
#define events_send_single(TYPE_EVENT) TYPE_EVENT##__events_send_single
#define events_send_batch(TYPE_EVENT) TYPE_EVENT##__events_send_batch
#define events_swap_buffers(TYPE_EVENT) TYPE_EVENT##__events_swap_buffers

/**
 * SHOULD ALWAYS BE PAIRED WITH A `events_iter_end` CALL TO RELEASE THE LOCK
 */
#define events_begin_iter(TYPE_EVENT) TYPE_EVENT##__events_begin_iter
/**
 * SHOULD ALWAYS BE PAIRED WITH A `events_iter_end` CALL TO RELEASE THE LOCK
 */
#define events_begin_iter_all(TYPE_EVENT) TYPE_EVENT##__events_begin_iter_all
/**
 * 
 * @return offset for next frame
 * 
 */
#define events_iter_end(TYPE_EVENT) TYPE_EVENT##__events_iter_end
#define events_iter_has_next(TYPE_EVENT) TYPE_EVENT##__events_iter_has_next
#define events_iter_read_next(TYPE_EVENT) TYPE_EVENT##__events_iter_read_next
#define events_iter_consume_next(TYPE_EVENT) TYPE_EVENT##__events_iter_consume_next
#define events_iter_maybe_consume_next(TYPE_EVENT) TYPE_EVENT##__events_iter_maybe_consume_next

// -------------------------------------------------------------------------------------------------------------------

#define __DECLARE__EVENT_SYSTEM__ACCESS_SINGLE_THREADED(TYPE_EVENT) \
\
    typedef struct {\
        usize count;\
        usize capacity;\
        TYPE_EVENT* items;\
    } EventBuffer_##TYPE_EVENT;\
\
    typedef struct {\
        EventBuffer_##TYPE_EVENT event_buffers[2];\
        uint8 this_frame_ind;\
    } Events_##TYPE_EVENT;\
\
    Events_##TYPE_EVENT TYPE_EVENT##__events_create();\
    void TYPE_EVENT##__events_send_single(Events_##TYPE_EVENT* events, TYPE_EVENT event);\
    void TYPE_EVENT##__events_send_batch(Events_##TYPE_EVENT* events, TYPE_EVENT* event_list, usize count);\
    void TYPE_EVENT##__events_swap_buffers(Events_##TYPE_EVENT* events);\
\
    typedef struct {\
        usize index;\
        Events_##TYPE_EVENT* events;\
    } EventsIter_##TYPE_EVENT;\
\
    EventsIter_##TYPE_EVENT TYPE_EVENT##__events_begin_iter(Events_##TYPE_EVENT* events, usize offset);\
    EventsIter_##TYPE_EVENT TYPE_EVENT##__events_begin_iter_all(Events_##TYPE_EVENT* events);\
    usize TYPE_EVENT##__events_iter_end(EventsIter_##TYPE_EVENT* iter);\
    bool TYPE_EVENT##__events_iter_has_next(EventsIter_##TYPE_EVENT* iter);\
    TYPE_EVENT TYPE_EVENT##__events_iter_read_next(EventsIter_##TYPE_EVENT* iter);\
    TYPE_EVENT TYPE_EVENT##__events_iter_consume_next(EventsIter_##TYPE_EVENT* iter);\
    TYPE_EVENT TYPE_EVENT##__events_iter_maybe_consume_next(EventsIter_##TYPE_EVENT* iter, bool** set_consumed); \
\
    typedef enum { TYPE_EVENT##__VARIANT__DECLARE__EVENT_SYSTEM__ACCESS_SINGLE_THREADED = 0 } TYPE_EVENT##__ENUM__DECLARE__EVENT_SYSTEM__ACCESS_SINGLE_THREADED

// -------------------------------------------------------------------------------------------------------------------

#define __DECLARE__EVENT_SYSTEM__ACCESS_MULTI_THREADED(TYPE_EVENT) \
\
    typedef struct {\
        usize count;\
        usize capacity;\
        TYPE_EVENT* items;\
    } EventBuffer_##TYPE_EVENT;\
\
    typedef struct {\
        SRWLock* rw_lock;\
        EventBuffer_##TYPE_EVENT event_buffers[2];\
        uint8 this_frame_ind;\
    } Events_##TYPE_EVENT;\
\
    Events_##TYPE_EVENT TYPE_EVENT##__events_create();\
    void TYPE_EVENT##__events_send_single(Events_##TYPE_EVENT* events, TYPE_EVENT event);\
    void TYPE_EVENT##__events_send_batch(Events_##TYPE_EVENT* events, TYPE_EVENT* event_list, usize count);\
    void TYPE_EVENT##__events_swap_buffers(Events_##TYPE_EVENT* events);\
\
    typedef struct {\
        usize index;\
        Events_##TYPE_EVENT* events;\
    } EventsIter_##TYPE_EVENT;\
\
    EventsIter_##TYPE_EVENT TYPE_EVENT##__events_begin_iter(Events_##TYPE_EVENT* events, usize offset);\
    EventsIter_##TYPE_EVENT TYPE_EVENT##__events_begin_iter_all(Events_##TYPE_EVENT* events);\
    usize TYPE_EVENT##__events_iter_end(EventsIter_##TYPE_EVENT* iter);\
    bool TYPE_EVENT##__events_iter_has_next(EventsIter_##TYPE_EVENT* iter);\
    TYPE_EVENT TYPE_EVENT##__events_iter_read_next(EventsIter_##TYPE_EVENT* iter);\
    TYPE_EVENT TYPE_EVENT##__events_iter_consume_next(EventsIter_##TYPE_EVENT* iter);\
    TYPE_EVENT TYPE_EVENT##__events_iter_maybe_consume_next(EventsIter_##TYPE_EVENT* iter, bool** set_consumed); \
\
    typedef enum { TYPE_EVENT##__VARIANT__DECLARE__EVENT_SYSTEM__ACCESS_MULTI_THREADED = 0 } TYPE_EVENT##__ENUM__DECLARE__EVENT_SYSTEM__ACCESS_MULTI_THREADED

// -------------------------------------------------------------------------------------------------------------------

#define __IMPL_____EVENT_SYSTEM__ACCESS_SINGLE_THREADED(TYPE_EVENT) \
\
    void TYPE_EVENT##__event_buffer_push_back(EventBuffer_##TYPE_EVENT* buffer, TYPE_EVENT item) {\
        const uint32 INITIAL_CAPACITY = 32;\
        const uint32 GROWTH_FACTOR = 2;\
\
        if (buffer->capacity == 0) {\
            buffer->capacity = INITIAL_CAPACITY;\
            buffer->items = std_malloc(buffer->capacity * sizeof(*&item));\
        }\
        else if (buffer->count == buffer->capacity) {\
            buffer->capacity = GROWTH_FACTOR * buffer->capacity;\
            buffer->items = std_realloc(buffer->items, buffer->capacity * sizeof(*&item));\
        }\
\
        buffer->items[buffer->count] = item;\
        buffer->count++;\
\
    }\
\
    void TYPE_EVENT##__event_buffer_push_back_batch(EventBuffer_##TYPE_EVENT* buffer, TYPE_EVENT* items, usize count) {\
        const uint32 INITIAL_CAPACITY = 32;\
        const uint32 GROWTH_FACTOR = 2;\
\
        if (buffer->capacity == 0) {\
            buffer->capacity = __max(INITIAL_CAPACITY, count);\
            buffer->items = std_malloc(buffer->capacity * sizeof(*items));\
        }\
        else if (buffer->count + count > buffer->capacity) {\
            buffer->capacity = __max(GROWTH_FACTOR * buffer->capacity, buffer->count + count);\
            buffer->items = std_realloc(buffer->items, buffer->capacity * sizeof(*items));\
        }\
\
        std_memcpy(buffer->items + buffer->count, items, count * sizeof(*items));\
        buffer->count += count;\
\
    }\
\
    void TYPE_EVENT##__event_buffer_clear(EventBuffer_##TYPE_EVENT* buffer) {\
        buffer->count = 0;\
    }\
\
    Events_##TYPE_EVENT TYPE_EVENT##__events_create() {\
        Events_##TYPE_EVENT events = {0};\
        return events;\
    }\
\
    void TYPE_EVENT##__events_send_single(Events_##TYPE_EVENT* events, TYPE_EVENT event) {\
        TYPE_EVENT##__event_buffer_push_back(&events->event_buffers[events->this_frame_ind], event);\
    }\
\
    void TYPE_EVENT##__events_send_batch(Events_##TYPE_EVENT* events, TYPE_EVENT* event_list, usize count) {\
        TYPE_EVENT##__event_buffer_push_back_batch(&events->event_buffers[events->this_frame_ind], event_list, count);\
    }\
\
    void TYPE_EVENT##__events_swap_buffers(Events_##TYPE_EVENT* events) {\
        events->this_frame_ind = !events->this_frame_ind;\
        TYPE_EVENT##__event_buffer_clear(&events->event_buffers[events->this_frame_ind]);\
    }\
\
    EventsIter_##TYPE_EVENT TYPE_EVENT##__events_begin_iter(Events_##TYPE_EVENT* events, usize offset) {\
        return (EventsIter_##TYPE_EVENT) {\
            .index = offset,\
            .events = events,\
        };\
    }\
\
    EventsIter_##TYPE_EVENT TYPE_EVENT##__events_begin_iter_all(Events_##TYPE_EVENT* events) {\
        return TYPE_EVENT##__events_begin_iter(events, 0);\
    }\
\
    usize TYPE_EVENT##__events_iter_end(EventsIter_##TYPE_EVENT* iter) {\
        usize count = iter->events->event_buffers[iter->events->this_frame_ind].count;\
        return count;\
    }\
\
    bool TYPE_EVENT##__events_iter_has_next(EventsIter_##TYPE_EVENT* iter) {\
            return iter->index < iter->events->event_buffers[0].count + iter->events->event_buffers[1].count;\
    }\
\
    TYPE_EVENT TYPE_EVENT##__events_iter_read_next(EventsIter_##TYPE_EVENT* iter) {\
        EventBuffer_##TYPE_EVENT events_this_frame = iter->events->event_buffers[iter->events->this_frame_ind];\
        EventBuffer_##TYPE_EVENT events_last_frame = iter->events->event_buffers[!iter->events->this_frame_ind];\
\
        usize index = iter->index;\
        iter->index++;\
\
        if (index < events_last_frame.count) {\
            return events_last_frame.items[index];\
        }\
        return events_this_frame.items[index - events_last_frame.count];\
    }\
\
    TYPE_EVENT TYPE_EVENT##__events_iter_consume_next(EventsIter_##TYPE_EVENT* iter) {\
        EventBuffer_##TYPE_EVENT events_this_frame = iter->events->event_buffers[iter->events->this_frame_ind];\
        EventBuffer_##TYPE_EVENT events_last_frame = iter->events->event_buffers[!iter->events->this_frame_ind];\
\
        usize index = iter->index;\
        iter->index++;\
\
        TYPE_EVENT* event;\
        if (index < events_last_frame.count) {\
            event = &events_last_frame.items[index];\
        }\
        else {\
            event = &events_this_frame.items[index - events_last_frame.count];\
        }\
\
        event->consumed = true;\
        return *event;\
    }\
\
    TYPE_EVENT TYPE_EVENT##__events_iter_maybe_consume_next(EventsIter_##TYPE_EVENT* iter, bool** set_consumed) {\
        EventBuffer_##TYPE_EVENT events_this_frame = iter->events->event_buffers[iter->events->this_frame_ind];\
        EventBuffer_##TYPE_EVENT events_last_frame = iter->events->event_buffers[!iter->events->this_frame_ind];\
\
        usize index = iter->index;\
        iter->index++;\
\
        TYPE_EVENT* event;\
        if (index < events_last_frame.count) {\
            event = &events_last_frame.items[index];\
        }\
        else {\
            event = &events_this_frame.items[index - events_last_frame.count];\
        }\
\
        *set_consumed = &event->consumed;\
        return *event;\
    } \
\
    typedef enum { TYPE_EVENT##__VARIANT__IMPL_____EVENT_SYSTEM__ACCESS_SINGLE_THREADED = 0 } TYPE_EVENT##__ENUM__IMPL_____EVENT_SYSTEM__ACCESS_SINGLE_THREADED

// -------------------------------------------------------------------------------------------------------------------

#define __IMPL_____EVENT_SYSTEM__ACCESS_MULTI_THREADED(TYPE_EVENT) \
\
    void TYPE_EVENT##__event_buffer_push_back(EventBuffer_##TYPE_EVENT* buffer, TYPE_EVENT item) {\
        const uint32 INITIAL_CAPACITY = 32;\
        const uint32 GROWTH_FACTOR = 2;\
\
        if (buffer->capacity == 0) {\
            buffer->capacity = INITIAL_CAPACITY;\
            buffer->items = std_malloc(buffer->capacity * sizeof(*&item));\
        }\
        else if (buffer->count == buffer->capacity) {\
            buffer->capacity = GROWTH_FACTOR * buffer->capacity;\
            buffer->items = std_realloc(buffer->items, buffer->capacity * sizeof(*&item));\
        }\
\
        buffer->items[buffer->count] = item;\
        buffer->count++;\
\
    }\
\
    void TYPE_EVENT##__event_buffer_push_back_batch(EventBuffer_##TYPE_EVENT* buffer, TYPE_EVENT* items, usize count) {\
        const uint32 INITIAL_CAPACITY = 32;\
        const uint32 GROWTH_FACTOR = 2;\
\
        if (buffer->capacity == 0) {\
            buffer->capacity = __max(INITIAL_CAPACITY, count);\
            buffer->items = std_malloc(buffer->capacity * sizeof(*items));\
        }\
        else if (buffer->count + count > buffer->capacity) {\
            buffer->capacity = __max(GROWTH_FACTOR * buffer->capacity, buffer->count + count);\
            buffer->items = std_realloc(buffer->items, buffer->capacity * sizeof(*items));\
        }\
\
        std_memcpy(buffer->items + buffer->count, items, count * sizeof(*items));\
        buffer->count += count;\
\
    }\
\
    void TYPE_EVENT##__event_buffer_clear(EventBuffer_##TYPE_EVENT* buffer) {\
        buffer->count = 0;\
    }\
\
    Events_##TYPE_EVENT TYPE_EVENT##__events_create() {\
        Events_##TYPE_EVENT events = {0};\
        events.rw_lock = alloc_create_srw_lock();\
        return events;\
    }\
\
    void TYPE_EVENT##__events_send_single(Events_##TYPE_EVENT* events, TYPE_EVENT event) {\
        srw_lock_acquire_exclusive(events->rw_lock);\
            TYPE_EVENT##__event_buffer_push_back(&events->event_buffers[events->this_frame_ind], event);\
        srw_lock_release_exclusive(events->rw_lock);\
    }\
\
    void TYPE_EVENT##__events_send_batch(Events_##TYPE_EVENT* events, TYPE_EVENT* event_list, usize count) {\
        srw_lock_acquire_exclusive(events->rw_lock);\
            TYPE_EVENT##__event_buffer_push_back_batch(&events->event_buffers[events->this_frame_ind], event_list, count);\
        srw_lock_release_exclusive(events->rw_lock);\
    }\
\
    void TYPE_EVENT##__events_swap_buffers(Events_##TYPE_EVENT* events) {\
        srw_lock_acquire_exclusive(events->rw_lock);\
            events->this_frame_ind = !events->this_frame_ind;\
            TYPE_EVENT##__event_buffer_clear(&events->event_buffers[events->this_frame_ind]);\
        srw_lock_release_exclusive(events->rw_lock);\
    }\
\
    EventsIter_##TYPE_EVENT TYPE_EVENT##__events_begin_iter(Events_##TYPE_EVENT* events, usize offset) {\
        srw_lock_acquire_shared(events->rw_lock);\
        return (EventsIter_##TYPE_EVENT) {\
            .index = offset,\
            .events = events,\
        };\
    }\
\
    EventsIter_##TYPE_EVENT TYPE_EVENT##__events_begin_iter_all(Events_##TYPE_EVENT* events) {\
        return TYPE_EVENT##__events_begin_iter(events, 0);\
    }\
\
    usize TYPE_EVENT##__events_iter_end(EventsIter_##TYPE_EVENT* iter) {\
        usize count = iter->events->event_buffers[iter->events->this_frame_ind].count;\
        srw_lock_release_shared(iter->events->rw_lock);\
        return count;\
    }\
\
    bool TYPE_EVENT##__events_iter_has_next(EventsIter_##TYPE_EVENT* iter) {\
            return iter->index < iter->events->event_buffers[0].count + iter->events->event_buffers[1].count;\
    }\
\
    TYPE_EVENT TYPE_EVENT##__events_iter_read_next(EventsIter_##TYPE_EVENT* iter) {\
        EventBuffer_##TYPE_EVENT events_this_frame = iter->events->event_buffers[iter->events->this_frame_ind];\
        EventBuffer_##TYPE_EVENT events_last_frame = iter->events->event_buffers[!iter->events->this_frame_ind];\
\
        usize index = iter->index;\
        iter->index++;\
\
        if (index < events_last_frame.count) {\
            return events_last_frame.items[index];\
        }\
        return events_this_frame.items[index - events_last_frame.count];\
    }\
\
    TYPE_EVENT TYPE_EVENT##__events_iter_consume_next(EventsIter_##TYPE_EVENT* iter) {\
        EventBuffer_##TYPE_EVENT events_this_frame = iter->events->event_buffers[iter->events->this_frame_ind];\
        EventBuffer_##TYPE_EVENT events_last_frame = iter->events->event_buffers[!iter->events->this_frame_ind];\
\
        usize index = iter->index;\
        iter->index++;\
\
        TYPE_EVENT* event;\
        if (index < events_last_frame.count) {\
            event = &events_last_frame.items[index];\
        }\
        else {\
            event = &events_this_frame.items[index - events_last_frame.count];\
        }\
\
        event->consumed = true;\
        return *event;\
    }\
\
    TYPE_EVENT TYPE_EVENT##__events_iter_maybe_consume_next(EventsIter_##TYPE_EVENT* iter, bool** set_consumed) {\
        EventBuffer_##TYPE_EVENT events_this_frame = iter->events->event_buffers[iter->events->this_frame_ind];\
        EventBuffer_##TYPE_EVENT events_last_frame = iter->events->event_buffers[!iter->events->this_frame_ind];\
\
        usize index = iter->index;\
        iter->index++;\
\
        TYPE_EVENT* event;\
        if (index < events_last_frame.count) {\
            event = &events_last_frame.items[index];\
        }\
        else {\
            event = &events_this_frame.items[index - events_last_frame.count];\
        }\
\
        *set_consumed = &event->consumed;\
        return *event;\
    } \
\
    typedef enum { TYPE_EVENT##__VARIANT__IMPL_____EVENT_SYSTEM__ACCESS_MULTI_THREADED = 0 } TYPE_EVENT##__ENUM__IMPL_____EVENT_SYSTEM__ACCESS_MULTI_THREADED

// -------------------------------------------------------------------------------------------------------------------

#endif // __HEADER_EVENTS_DECLMACRO

#define __HEADER_EVENTS_EVENTS
#ifdef __HEADER_EVENTS_EVENTS

typedef enum {
    AssetEvent_ImageLoaded,
    AssetEvent_ImageChanged,
    AssetEvent_ImageUnloaded,
    AssetEvent_TextureLoaded,
    AssetEvent_TextureChanged,
    AssetEvent_TextureUnloaded,
} TextureAssetEventType;

typedef struct {
    TextureHandle handle;
    TextureAssetEventType type;
    bool consumed;
} TextureAssetEvent;

typedef struct {
    usize count;
    usize capacity;
    TextureAssetEvent* items;
} EventBuffer_TextureAssetEvent;

typedef struct {
    SRWLock* rw_lock;
    EventBuffer_TextureAssetEvent event_buffers[2];
    uint8 this_frame_ind;
} Events_TextureAssetEvent;

Events_TextureAssetEvent TextureAssetEvent__events_create();
void TextureAssetEvent__events_send_single(Events_TextureAssetEvent* events, TextureAssetEvent event);
void TextureAssetEvent__events_send_batch(Events_TextureAssetEvent* events, TextureAssetEvent* event_list, usize count);
void TextureAssetEvent__events_swap_buffers(Events_TextureAssetEvent* events);

typedef struct {
    usize index;
    Events_TextureAssetEvent* events;
} EventsIter_TextureAssetEvent;

/**
 * SHOULD ALWAYS BE PAIRED WITH A `events_iter_end` CALL TO RELEASE THE LOCK
 */
EventsIter_TextureAssetEvent TextureAssetEvent__events_begin_iter(Events_TextureAssetEvent* events, usize offset);
/**
 * SHOULD ALWAYS BE PAIRED WITH A `events_iter_end` CALL TO RELEASE THE LOCK
 */
EventsIter_TextureAssetEvent TextureAssetEvent__events_begin_iter_all(Events_TextureAssetEvent* events);
/**
 * 
 * @return offset for next frame
 */
usize TextureAssetEvent__events_iter_end(EventsIter_TextureAssetEvent* iter);
bool TextureAssetEvent__events_iter_has_next(EventsIter_TextureAssetEvent* iter);
TextureAssetEvent TextureAssetEvent__events_iter_read_next(EventsIter_TextureAssetEvent* iter);
TextureAssetEvent TextureAssetEvent__events_iter_consume_next(EventsIter_TextureAssetEvent* iter);
TextureAssetEvent TextureAssetEvent__events_iter_maybe_consume_next(EventsIter_TextureAssetEvent* iter, bool** set_consumed);

#endif // __HEADER_EVENTS_EVENTS

#define __HEADER_ASSET_ASSETSERVER
#ifdef __HEADER_ASSET_ASSETSERVER

typedef struct {
    ThreadPool* RES_threadpool;
    TextureAssets* RES_texture_assets;
    Events_TextureAssetEvent* RES_texture_assets_events;
    const char const* asset_folder;
} FileImageServer;

TextureHandle asyncio_file_load_image(
    FileImageServer* server,
    const char* filepath
);

TextureHandle file_load_image(
    FileImageServer* server,
    const char* filepath
);

TextureHandle file_load_texture(
    FileImageServer* server,
    const char* filepath
);

#endif // __HEADER_ASSET_ASSETSERVER

#define __HEADER_INPUT_INPUT
#ifdef __HEADER_INPUT_INPUT

// rcore: Configuration values
//------------------------------------------------------------------------------------
// #define MAX_FILEPATH_CAPACITY        8192       // Maximum file paths capacity
// #define MAX_FILEPATH_LENGTH          4096       // Maximum length for filepaths (Linux PATH_MAX default value)

// #define MAX_KEYBOARD_KEYS             512       // Maximum number of keyboard keys supported
// #define MAX_MOUSE_BUTTONS               8       // Maximum number of mouse buttons supported
// #define MAX_GAMEPADS                    4       // Maximum number of gamepads supported
// #define MAX_GAMEPAD_AXIS                8       // Maximum number of axis supported (per gamepad)
// #define MAX_GAMEPAD_BUTTONS            32       // Maximum number of buttons supported (per gamepad)
// #define MAX_GAMEPAD_VIBRATION_TIME      2.0f    // Maximum vibration time in seconds
// #define MAX_TOUCH_POINTS                8       // Maximum number of touch points supported
// #define MAX_KEY_PRESSED_QUEUE          16       // Maximum number of keys in the key input queue
// #define MAX_CHAR_PRESSED_QUEUE         16       // Maximum number of characters in the char input queue

// #define MAX_DECOMPRESSION_SIZE         64       // Max size allocated for decompression in MB

// #define MAX_AUTOMATION_EVENTS       16384       // Maximum number of automation events to record
//------------------------------------------------------------------------------------

// same MAX definitions as in raylib
#define MAX_KEYBOARD_KEYS 512
#define MAX_MOUSE_BUTTONS 8
#define MAX_GAMEPADS 4
#define MAX_GAMEPAD_BUTTONS 32
#define MAX_GAMEPAD_AXES 8

#define MAX_CONTROLS 1024

typedef enum {
    KEY_STATE_NULL = 0,
    KEY_STATE_RELEASED = 1,
    KEY_STATE_PRESSED = 2,
    KEY_STATE_REPEATED = 3,
} KeyState;

#define KeyState_IsUp(ks) ((ks) <= KEY_STATE_RELEASED)
#define KeyState_IsDown(ks) ((ks) >= KEY_STATE_PRESSED)

KeyState next_key_state(KeyState key_state, bool state_isdown);

typedef struct {
    bool active;
    bool prev_active;
    KeyState keys[MAX_KEYBOARD_KEYS];
} KeyInputs;

bool key_just_pressed(KeyInputs* key_inputs, uint32 key);
bool key_is_repeated(KeyInputs* key_inputs, uint32 key);
bool key_is_released(KeyInputs* key_inputs, uint32 key);
bool key_is_up(KeyInputs* key_inputs, uint32 key);
bool key_is_down(KeyInputs* key_inputs, uint32 key);
KeyState get_key_state(KeyInputs* key_inputs, uint32 key);

void key_inputs_set_active(KeyInputs* key_inputs, bool active);
void update_key_state(KeyInputs* key_inputs, uint32 key, bool state_isdown);
void set_key_repeated(KeyInputs* key_inputs, uint32 key);

typedef struct {
    bool active;
    bool prev_active;
    KeyState buttons[MAX_MOUSE_BUTTONS];
    Vector2 mouse_position;
    Vector2 prev_mouse_position;
    Vector2 freeze_mouse_position;
    Vector2 wheel;
    Vector2 prev_wheel;
} MouseInputs;

bool mouse_button_just_pressed(MouseInputs* mouse_inputs, uint32 button);
bool mouse_button_is_repeated(MouseInputs* mouse_inputs, uint32 button);
bool mouse_button_is_released(MouseInputs* mouse_inputs, uint32 button);
bool mouse_button_is_up(MouseInputs* mouse_inputs, uint32 button);
bool mouse_button_is_down(MouseInputs* mouse_inputs, uint32 button);
KeyState get_mouse_button_state(MouseInputs* mouse_inputs, uint32 button);
Vector2 get_mouse_position(MouseInputs* mouse_inputs);
Vector2 get_mouse_position_delta(MouseInputs* mouse_inputs);
float32 get_mouse_wheel_value(MouseInputs* mouse_inputs);
float32 get_mouse_wheel_delta(MouseInputs* mouse_inputs);
Vector2 get_mouse_wheel2_value(MouseInputs* mouse_inputs);
Vector2 get_mouse_wheel2_delta(MouseInputs* mouse_inputs);

void mouse_inputs_set_active(MouseInputs* mouse_inputs, bool active);
void update_mouse_button_state(MouseInputs* mouse_inputs, uint32 button, bool state_isdown);
void update_mouse_position(MouseInputs* mouse_inputs, Vector2 position);
void update_mouse_wheel_value(MouseInputs* mouse_inputs, float32 value);
void update_mouse_wheel2_value(MouseInputs* mouse_inputs, Vector2 value);

typedef struct {
    bool active;
    bool prev_active;
    KeyState buttons[MAX_GAMEPAD_BUTTONS];
    float32 axis_values[MAX_GAMEPAD_AXES];
    float32 prev_axis_values[MAX_GAMEPAD_AXES];
} GamepadInputs;

bool gamepad_button_just_pressed(GamepadInputs* gamepad_inputs, uint32 button);
bool gamepad_button_is_repeated(GamepadInputs* gamepad_inputs, uint32 button);
bool gamepad_button_is_released(GamepadInputs* gamepad_inputs, uint32 button);
bool gamepad_button_is_up(GamepadInputs* gamepad_inputs, uint32 button);
bool gamepad_button_is_down(GamepadInputs* gamepad_inputs, uint32 button);
KeyState get_gamepad_button_state(GamepadInputs* gamepad_inputs, uint32 button);
float32 get_gamepad_axis_value(GamepadInputs* gamepad_inputs, uint32 axis);
float32 get_gamepad_axis_delta(GamepadInputs* gamepad_inputs, uint32 axis);

void gamepad_inputs_set_active(GamepadInputs* gamepad_inputs, bool active);
void update_gamepad_button_state(GamepadInputs* gamepad_inputs, uint32 button, bool state_isdown);
void update_gamepad_axis_value(GamepadInputs* gamepad_inputs, uint32 axis, float32 value);

typedef struct {
    uint32 map[MAX_CONTROLS];       // input -> control
    uint32 invmap[MAX_CONTROLS];    // control -> input
} ControlsMap;

void controls_map_set_control(ControlsMap* controls, uint32 input, uint32 control);
uint32 controls_map_get_input(ControlsMap* controls, uint32 control);
uint32 controls_map_get_control(ControlsMap* controls, uint32 input);

typedef struct {
    KeyInputs keyboard;
    MouseInputs mouse;
    GamepadInputs gamepads[MAX_GAMEPADS];
    ControlsMap controls;
} JustInput;

// SYSTEM

void SYSTEM_INPUT_poll_keyboard_inputs(KeyInputs* RES_key_inputs);
void SYSTEM_INPUT_poll_mouse_inputs(MouseInputs* RES_mouse_inputs);
void SYSTEM_INPUT_poll_gamepad_inputs(GamepadInputs* RES_gamepad_inputs, uint32 gamepad_id);
void SYSTEM_INPUT_poll_inputs(JustInput* RES_input);

// -----

// extern JustInputs JUST_INPUTS;

// Keyboard
bool just_key_just_pressed(uint32 key);
bool just_key_is_repeated(uint32 key);
bool just_key_is_released(uint32 key);
bool just_key_is_up(uint32 key);
bool just_key_is_down(uint32 key);
KeyState just_get_key_state(uint32 key);
void just_key_inputs_set_active(bool active);

// Mouse
bool just_mouse_button_just_pressed(uint32 button);
bool just_mouse_button_is_repeated(uint32 button);
bool just_mouse_button_is_released(uint32 button);
bool just_mouse_button_is_up(uint32 button);
bool just_mouse_button_is_down(uint32 button);
KeyState just_get_mouse_button_state(uint32 button);
Vector2 just_get_mouse_position();
Vector2 just_get_mouse_position_delta();
float32 just_get_mouse_wheel_value();
float32 just_get_mouse_wheel_delta();
Vector2 just_get_mouse_wheel2_value();
Vector2 just_get_mouse_wheel2_delta();
void just_mouse_inputs_set_active(bool active);

// Gamepad
bool just_gamepad_button_just_pressed(uint32 gamepad_id, uint32 button);
bool just_gamepad_button_is_repeated(uint32 gamepad_id, uint32 button);
bool just_gamepad_button_is_released(uint32 gamepad_id, uint32 button);
bool just_gamepad_button_is_up(uint32 gamepad_id, uint32 button);
bool just_gamepad_button_is_down(uint32 gamepad_id, uint32 button);
KeyState just_get_gamepad_button_state(uint32 gamepad_id, uint32 button);
float32 just_get_gamepad_axis_value(uint32 gamepad_id, uint32 axis);
float32 just_get_gamepad_axis_delta(uint32 gamepad_id, uint32 axis);
void just_gamepad_inputs_set_active(uint32 gamepad_id, bool active);

// Controls
void just_controls_map_set_control(uint32 input, uint32 control);
uint32 just_controls_map_get_input(uint32 control);
uint32 just_controls_map_get_control(uint32 input);

// System
void SYSTEM_INPUT_just_poll_inputs();

#endif // __HEADER_INPUT_INPUT

#define __HEADER_ANIMATION_TIMER
#ifdef __HEADER_ANIMATION_TIMER

typedef enum {
    Timer_Repeating = 0,
    Timer_NonRepeating,
} TimerMode;

typedef struct {
    TimerMode mode;
    float32 time_setup;
    float32 time_elapsed;
    bool finished;
} Timer;

Timer new_timer(float32 setup_secs, TimerMode mode);
void reset_timer(Timer* timer);
void tick_timer(Timer* timer, float32 delta_time);
bool timer_is_finished(Timer* timer);

typedef struct {
    TimerMode mode;
    uint32 checkpoint_count;
    float32* checkpoints;
    uint32 current_index;
    float32 time_elapsed;
    bool pulsed;
    bool finished;
} SequenceTimer;

SequenceTimer new_sequence_timer(float32* ref_checkpoints, uint32 count, TimerMode mode);
SequenceTimer new_sequence_timer_evenly_spaced(float32 time_between, uint32 count, TimerMode mode);
void reset_sequence_timer(SequenceTimer* timer);
void tick_sequence_timer(SequenceTimer* timer, float delta_time);
bool sequence_timer_has_pulsed(SequenceTimer* timer);
bool sequence_timer_is_finished(SequenceTimer* timer);

typedef struct {
    TimerMode mode;
    uint32 step_count;
    uint32 current_step;
    bool finished;
} StepTimer;

StepTimer new_step_timer(uint32 count, TimerMode mode);
void reset_step_timer(StepTimer* timer);
void tick_step_timer(StepTimer* timer);
bool step_timer_is_finished(StepTimer* timer);

#endif // __HEADER_ANIMATION_TIMER

#define __HEADER_ANIMATION_TWEEN
#ifdef __HEADER_ANIMATION_TWEEN

typedef float32 (*EaseFunction)(float32 p);

float32 ease_quadratic_in(float32 p);
float32 ease_quadratic_out(float32 p);
float32 ease_quadratic_in_out(float32 p);

float32 ease_cubic_in(float32 p);
float32 ease_cubic_out(float32 p);
float32 ease_cubic_in_out(float32 p);

float32 ease_quartic_in(float32 p);
float32 ease_quartic_out(float32 p);
float32 ease_quartic_in_out(float32 p);

float32 ease_quintic_in(float32 p);
float32 ease_quintic_out(float32 p);
float32 ease_quintic_in_out(float32 p);

float32 ease_sine_in(float32 p);
float32 ease_sine_out(float32 p);
float32 ease_sine_in_out(float32 p);

float32 ease_circular_in(float32 p);
float32 ease_circular_out(float32 p);
float32 ease_circular_in_out(float32 p);

float32 ease_exponential_in(float32 p);
float32 ease_exponential_out(float32 p);
float32 ease_exponential_in_out(float32 p);

float32 ease_elastic_in(float32 p);
float32 ease_elastic_out(float32 p);
float32 ease_elastic_in_out(float32 p);

float32 ease_back_in(float32 p);
float32 ease_back_out(float32 p);
float32 ease_back_in_out(float32 p);

float32 ease_bounce_in(float32 p);
float32 ease_bounce_out(float32 p);
float32 ease_bounce_in_out(float32 p);

typedef enum {
    ANIMATION_CURVE_LINEAR = 0,
    ANIMATION_CURVE_DELAY,
    ANIMATION_CURVE_STEP,
    ANIMATION_CURVE_EASED,
} AnimationCurveType;

typedef struct {
    AnimationCurveType type;
    union {
        float32 step_cutoff;
        EaseFunction ease_function;
    };
} AnimationCurve;

AnimationCurve animation_curve_linear();
AnimationCurve animation_curve_delay();
AnimationCurve animation_curve_step(float32 step_cutoff);
AnimationCurve animation_curve_eased(EaseFunction ease_function);

float32 eval_animation_curve(AnimationCurve curve, float32 progress);

typedef enum {
    TWEEN_ONCE = 0,
    TWEEN_REPEAT_STARTOVER,
    TWEEN_REPEAT_MIRRORED,
    // TODO: TWEEN_REPEAT_CURVEMIRRORED
} TweenMode;

typedef struct {
    TweenMode mode;
    AnimationCurve curve;
    float32 duration;
    // --
    float32 elapsed;
    int32 direction; // -1 | 1
} TweenState;

TweenState new_tween_state(TweenMode mode, AnimationCurve curve, float32 duration);
float32 tween_state_tick(TweenState* tween, float32 delta_time);

typedef struct {
    AnimationCurve curve;
    float32 duration;
} TweenSequenceStateSection;

typedef struct {
    usize count;
    usize capacity;
    TweenSequenceStateSection* items;
} TweenSequenceStateSectionList;

typedef struct {
    TweenMode mode;
    usize section;
    TweenSequenceStateSectionList sections;
    // --
    float32 elapsed;
    int32 direction; // -1 | 1
} TweenSequenceState;

TweenSequenceState new_tween_sequence_state(TweenMode mode);

typedef struct {
    usize section;
    float32 progress_out;
} TweenSequenceTickOut;

TweenSequenceTickOut tween_sequence_state_tick(TweenSequenceState* tween, float32 delta_time);

typedef struct {
    Vector2 start;
    Vector2 end;
} TweenLimits_Vector2;

typedef struct {
    usize count;
    usize capacity;
    TweenLimits_Vector2* items;
} TweenLimitsList_Vector2;

typedef struct {
    TweenState state;
    TweenLimits_Vector2 limits;
} Tween_Vector2;

typedef struct {
    TweenSequenceState state;
    TweenLimitsList_Vector2 limits_list;
} TweenSequence_Vector2;

Vector2 vector2_interpolate(Vector2 start, Vector2 end, float32 progress);
Vector2 Vector2__tween_tick(Tween_Vector2* tween, float32 delta_time);
Vector2 Vector2__tween_sequence_tick(TweenSequence_Vector2* tween, float32 delta_time);

// -------------------------------------------------------------------------------------------------------------------

#define Tween(TYPE) Tween_##TYPE
#define TweenSequence(TYPE) TweenSequence_##TYPE
#define tween_tick(TYPE) TYPE##__tween_tick
#define tween_sequence_tick(TYPE) TYPE##__tween_sequence_tick

// -------------------------------------------------------------------------------------------------------------------

#define __DECLARE__TWEEN(TYPE) \
\
    typedef struct { \
        TYPE start; \
        TYPE end; \
    } TweenLimits_##TYPE; \
\
    typedef struct { \
        usize count; \
        usize capacity; \
        TweenLimits_##TYPE* items; \
    } TweenLimitsList_##TYPE; \
\
    typedef struct { \
        TweenState state; \
        TweenLimits_##TYPE limits; \
    } Tween_##TYPE; \
\
    typedef struct { \
        TweenSequenceState state; \
        TweenLimitsList_##TYPE limits_list; \
    } TweenSequence_##TYPE; \
\
    TYPE TYPE##__tween_tick(Tween_##TYPE* tween, float32 delta_time); \
    TYPE TYPE##__tween_sequence_tick(TweenSequence_##TYPE* tween, float32 delta_time);

// -------------------------------------------------------------------------------------------------------------------

#define __IMPL_____TWEEN(TYPE, InterpolateFn) \
\
    TYPE TYPE##__tween_tick(Tween_##TYPE* tween, float32 delta_time) { \
        float32 progress_out = tween_state_tick(&tween->state, delta_time); \
        return (InterpolateFn)(tween->limits.start, tween->limits.end, progress_out); \
    } \
    TYPE TYPE##__tween_sequence_tick(Tween_##TYPE* tween, float32 delta_time) { \
        TweenSequenceTickOut tick_out = tween_sequence_state_tick(&tween->state, delta_time); \
        TweenLimits_##TYPE limits = tween->limits_list.items[tick_out.section]; \
        return (InterpolateFn)(limits.start, limits.end, tick_out.progress_out); \
    }

// -------------------------------------------------------------------------------------------------------------------

#endif // __HEADER_ANIMATION_TWEEN

#define __HEADER_ANIMATION_ANIMATION
#ifdef __HEADER_ANIMATION_ANIMATION

typedef struct {
    // -- Setup --
    URectSize texture_offset;
    URectSize sprite_size;
    uint32 rows;
    uint32 cols;
    uint32 frame_count;
    bool move_back;
    // -- State --
    StepTimer timer; // single timer for all frame transitions
    StepTimer* timers; // transition timers, count: .frame_count, .timers[.frame_count-1]: last->first
    uint32 current_frame;
    bool finished;
} SpriteSheetAnimationState;

SpriteSheetAnimationState new_animation_state_row(
    URectSize sprite_size,
    uint32 frame_count
);
SpriteSheetAnimationState new_animation_state_grid(
    URectSize sprite_size,
    uint32 rows,
    uint32 cols,
    uint32 frame_count
);

void animation_state_enable_timers(SpriteSheetAnimationState* state);
void animation_state_free_timers(SpriteSheetAnimationState* state);
StepTimer* animation_state_current_timer(SpriteSheetAnimationState* state);

void reset_animation_state(SpriteSheetAnimationState* state);
void tick_animation_state(SpriteSheetAnimationState* state);
void tick_back_animation_state(SpriteSheetAnimationState* state);
Rectangle animation_state_current_frame(SpriteSheetAnimationState* state);
bool animation_is_finished(SpriteSheetAnimationState* state);

#endif // __HEADER_ANIMATION_ANIMATION

#define __HEADER_PHYSICS_COLLISION
#ifdef __HEADER_PHYSICS_COLLISION

typedef struct {
    Vector2 position;
    Vector2 direction;
} Ray2;

typedef struct {
    Vector2 start;
    Vector2 end;
} LineSegmentCollider;

typedef struct {
    Vector2 center;
    float32 radius;
} CircleCollider;

typedef struct {
    float32 x_left;
    float32 x_right;
    float32 y_top;
    float32 y_bottom;
} AABBCollider;

typedef struct {
    usize count; // collider count
    usize capacity;
    AABBCollider bounding_box;
    AABBCollider* colliders mode_dynarray(count);
} AABBColliderSet;

// TODO: FreeRectangleCollider: arbitrarily rotated rectangle

AABBColliderSet clone_aabb_collider_set(AABBColliderSet* set);

static inline AABBCollider shift_aabb(SpaceShift shift, AABBCollider aabb) {
    return (AABBCollider) {
        .x_left = shift.translation.x + (aabb.x_left * shift.scale.x),
        .x_right = shift.translation.x + (aabb.x_right * shift.scale.x),
        .y_top = shift.translation.y + (aabb.y_top * shift.scale.y),
        .y_bottom = shift.translation.y + (aabb.y_bottom * shift.scale.y),
    };
}

float32 collider_dist_circle_circle(CircleCollider c1, CircleCollider c2);
bool check_point_inside_aabb(AABBCollider a1, Vector2 p);

bool check_collision_line_line(LineSegmentCollider l1, LineSegmentCollider l2);
bool check_collision_line_circle(LineSegmentCollider l1, CircleCollider c2);
bool check_collision_line_aabb(LineSegmentCollider l1, AABBCollider a2);

bool check_collision_circle_circle(CircleCollider c1, CircleCollider c2);
bool check_collision_circle_aabb(CircleCollider c1, AABBCollider a2);

bool check_collision_aabb_aabb(AABBCollider a1, AABBCollider a2);
AABBCollider get_collision_manifold_aabb_aabb(AABBCollider a1, AABBCollider a2);
bool check_shifted_collision_aabb_aabb(SpaceShift s1, AABBCollider a1, SpaceShift s2, AABBCollider a2, AABBCollider* manifold);

bool check_rayhit_circle(Ray2 ray, CircleCollider c1, float32 max_dist);
bool check_rayhit_aabb(Ray2 ray, AABBCollider a1, float32 max_dist);

bool check_collision_aabb_collider_sets(AABBColliderSet* s1, AABBColliderSet* s2, AABBCollider* manifold);
bool check_shifted_collision_aabb_collider_sets(SpaceShift o1, AABBColliderSet* s1, SpaceShift o2, AABBColliderSet* s2, AABBCollider* manifold);
void recalculate_bounding_box(AABBColliderSet* set);

#endif // __HEADER_PHYSICS_COLLISION

#define __HEADER_SHAPES_SHAPES
#ifdef __HEADER_SHAPES_SHAPES

typedef struct {
    float32 head_radius;
    Vector2 base;
    Vector2 direction; // normalized
    float32 length;
} Arrow;

Vector2 arrow_get_head(Arrow arrow);
void arrow_draw(Arrow arrow, float32 thick, Color color);

#endif // __HEADER_SHAPES_SHAPES

#define __HEADER_UI_UILAYOUT
#ifdef __HEADER_UI_UILAYOUT

typedef struct {
    Rectangle box;
    float32 box_padding;
    float32 row_padding;
    uint32 rows;
    //
    Rectangle content_box;
    RectSize row_size;
    uint32 next_row;
} RowLayout;

RowLayout make_row_layout(RowLayout layout);
Rectangle row_layout_next_n(RowLayout* layout, uint32 count);
Rectangle row_layout_next(RowLayout* layout);

typedef struct {
    Rectangle box;
    float32 box_padding;
    float32 col_padding;
    uint32 cols;
    //
    Rectangle content_box;
    RectSize col_size;
    uint32 next_col;
} ColumnLayout;

ColumnLayout make_column_layout(ColumnLayout layout);
Rectangle column_layout_next_n(ColumnLayout* layout, uint32 count);
Rectangle column_layout_next(ColumnLayout* layout);

typedef enum {
    Grid_RowMajor,
    Grid_ColumnMajor,
} GridMajor;

typedef struct {
    Rectangle box;
    float32 box_padding;
    float32 cell_padding;
    GridMajor major;
    uint32 rows;
    uint32 cols;
    //
    Rectangle content_box;
    RectSize cell_size;
    uint32 next_cell;
} GridLayout;

GridLayout make_grid_layout(GridLayout layout);
Rectangle grid_layout_next_n(GridLayout* layout, uint32 count);
Rectangle grid_layout_next(GridLayout* layout);

#endif // __HEADER_UI_UILAYOUT

#define __HEADER_UI_JUSTUI
#ifdef __HEADER_UI_JUSTUI

#define CUSTOM_UI_ELEMENT_SLOT_COUNT 100

typedef struct {
    uint32 id;
} UIElementId;

/**
 * Variants [0, CUSTOM_UI_ELEMENT_SLOT_COUNT) are reserved for custom elements
 */
typedef enum {
    UIElementType_Area = CUSTOM_UI_ELEMENT_SLOT_COUNT,
    UIElementType_Button,
    UIElementType_SelectionBox,
    UIElementType_Slider,
    UIElementType_ChoiceList,
    UIElementType_Panel,
} UIElementType;

typedef struct {
    // bool idle;
    bool on_hover;
    bool on_press;
    //
    bool just_begin_hover;
    bool just_end_hover;
    bool just_pressed;
    //
    bool just_clicked;
    Vector2 click_point_relative;
} UIElementState;

// TODO: maybe utilize bitmask
// typedef enum {
//     ON_HOVER,
//     ON_PRESS,
//     //
//     JUST_BEGIN_HOVER,
//     JUST_END_HOVER,
//     JUST_PRESSED,
//     //
//     JUST_CLICKED,
// } UIElementStateEnum;

/**
 * Specific UI Elements have to start with UIElement field
 */
typedef struct {
    UIElementId id;
    UIElementType type;
    UIElementState state;
    uint32 layer;
    Anchor anchor;
    Vector2 position;
    RectSize size;
    bool disabled;
} UIElement;

// ----------------
typedef enum {
    UIEvent_BeginHover,
    UIEvent_StayHover,
    UIEvent_EndHover,
    UIEvent_Pressed,
    UIEvent_Released,
    UIEvent_Update,
    UIEvent_Draw,
    UIEvent_DropElement,
} UIEvent;

typedef struct {
    float32 delta_time;
    Vector2 mouse;      // relative to element top-left
    Vector2 element_origin;
} UIEventContext;

void put_ui_handle_vtable_entry(uint32 type_id, void (*handler)(UIElement* elem, UIEvent event, UIEventContext context));
// ----------------

typedef struct {
    uint32 layer;
    uint32 index;
} ElementSort;

typedef struct {
    BumpAllocator memory;
    byte* memory_reset_cursor;
    uint32 count;
    UIElement** elems;
    ElementSort* layer_sort;
    UIElement* pressed_element;
    bool active;
} UIElementStore;

// ----------------
typedef struct {
    bool is_bordered;
    float32 thick;
    Color color;
} UIBorderStyle;

typedef struct {
    Font font;
    float32 font_size;
    float32 spacing;
    Color color;
} UITextStyle;
// ----------------

typedef struct {
    Color idle_color;
    Color hovered_color;
    UIBorderStyle border;
} AreaStyle;

typedef struct {
    UIElement elem;
    AreaStyle style;
} Area;

typedef struct {
    Color idle_color;
    Color hovered_color;
    Color pressed_color;
    Color disabled_color;
    UIBorderStyle border;
    UITextStyle title;
} ButtonStyle;

typedef struct {
    UIElement elem;
    ButtonStyle style;
    Vector2 draw_offset;
    char title[20];
} Button;

void button_consume_click(Button* button);

typedef struct {
    Color selected_color;
    Color unselected_color;
    Color disabled_color;
    UIBorderStyle border;
    UITextStyle title;
} SelectionBoxStyle;

typedef struct {
    UIElement elem;
    SelectionBoxStyle style;
    char title[20];
    bool selected;
} SelectionBox;

typedef struct {
    Color line_color;
    Color cursor_color;
    UIBorderStyle border;
    UITextStyle title;
} SliderStyle;

typedef struct {
    UIElement elem;
    SliderStyle style;
    char title[20];
    float32 low_value;
    float32 high_value;
    float32 cursor; // [0, 1]
} Slider;

float32 get_slider_value(Slider* slider);

typedef struct {
    Color selected_color;
    Color unselected_color;
    Color disabled_color;
    UIBorderStyle border;
    UITextStyle title;
} ChoiceListStyle;

typedef struct {
    uint32 id;
    char title[20];
} ChoiceListOption;

typedef struct {
    UIElement elem;
    ChoiceListStyle style;
    GridLayout layout;
    Option(uint32) hovered_option_index;
    uint32 selected_option_id;
    uint32 option_count;
    ChoiceListOption options[20];
} ChoiceList;

typedef struct {
    UIElement elem;
    UIElementStore store;
    bool open;
} Panel;

// ----------------
Area make_ui_area(Area area);
Button make_ui_button(Button button);
SelectionBox make_ui_selection_box(SelectionBox selection_box);
Slider make_ui_slider(Slider slider);
ChoiceList make_ui_choice_list(ChoiceList choice_list);
Panel make_ui_panel(Panel panel);
// ----------------

UIElementStore ui_element_store_new_with_count_hint(uint32 count_hint);
UIElementStore ui_element_store_new();
UIElementStore ui_element_store_new_active_with_count_hint(uint32 count_hint);
UIElementStore ui_element_store_new_active();
void ui_element_store_drop_elements(UIElementStore* store);
void ui_element_store_drop(UIElementStore* store);
void ui_element_store_clear(UIElementStore* store);

void* get_ui_element_unchecked(UIElementStore* store, UIElementId elem_id);
UIElement* get_ui_element(UIElementStore* store, UIElementId elem_id);

// ----------------
UIElementId put_ui_element(UIElementStore* store, UIElement* elem, MemoryLayout layout);

UIElementId put_ui_element_area(UIElementStore* store, Area area);
UIElementId put_ui_element_button(UIElementStore* store, Button button);
UIElementId put_ui_element_selection_box(UIElementStore* store, SelectionBox sbox);
UIElementId put_ui_element_slider(UIElementStore* store, Slider slider);
UIElementId put_ui_element_choice_list(UIElementStore* store, ChoiceList choice_list);
UIElementId put_ui_element_panel(UIElementStore* store, Panel panel);
// ----------------

void SYSTEM_INPUT_handle_input_for_ui_store(
    UIElementStore* store
);

void SYSTEM_UPDATE_update_ui_elements(
    UIElementStore* store,
    float32 delta_time
);

void SYSTEM_RENDER_draw_ui_elements(
    UIElementStore* store
);


#endif // __HEADER_UI_JUSTUI

#define __HEADER_UI_JUSTCLAY
#ifdef __HEADER_UI_JUSTCLAY

#define JCLAY(...)                                                                                                                                                  \
    for (                                                                                                                                                           \
        CLAY__ELEMENT_DEFINITION_LATCH = (JustClay__OpenElement(), JustClay__ConfigureOpenElement(CLAY__CONFIG_WRAPPER(Clay_ElementDeclaration, __VA_ARGS__)), 0);  \
        CLAY__ELEMENT_DEFINITION_LATCH < 1;                                                                                                                         \
        CLAY__ELEMENT_DEFINITION_LATCH=1, JustClay__CloseElement()                                                                                                  \
    )

typedef uint32 Clay_Id;
#define CLAY_NULLID 0

#define RAYLIB_VECTOR2_TO_CLAY_VECTOR2(vector) (Clay_Vector2) { .x = (vector).x, .y = (vector).y }
#define CLAY_RECTANGLE_TO_RAYLIB_RECTANGLE(rectangle) (Rectangle) { .x = (rectangle).x, .y = (rectangle).y, .width = (rectangle).width, .height = (rectangle).height }
#define CLAY_COLOR_TO_RAYLIB_COLOR(color) (Color) { .r = (unsigned char)roundf((color).r), .g = (unsigned char)roundf((color).g), .b = (unsigned char)roundf((color).b), .a = (unsigned char)roundf((color).a) }
#define RAYLIB_COLOR_TO_CLAY_COLOR(color) (Clay_Color) { .r = (float)(color).r, .g = (float)(color).g, .b = (float)(color).b, .a = (float)((color).a) }

Clay_String string_to_clay_string(String string);
String clay_string_to_string(Clay_String clay_string);

// -----

typedef enum {
    CLAY_CUSTOM_ELEMENT_CHECKBOX,
} ClayCustomElementType;

typedef struct {
    bool active;
} ClayCustomElement_CheckBox;

typedef struct {
    ClayCustomElementType type;
    union {
        ClayCustomElement_CheckBox checkbox;
    } custom_data;
} ClayCustomElement;

// -----

typedef enum {
    JUSTCLAY_INPUT_KIND_POINTER,
    JUSTCLAY_INPUT_KIND_KEY,
} JustClay_InputKind;

typedef enum {
    JUSTCLAY_POINTER_INTERRACTION_ONHOVER,
    JUSTCLAY_POINTER_INTERRACTION_PRESSED,
    JUSTCLAY_POINTER_INTERRACTION_RELEASED,
} JustClay_PointerInterractionType;

typedef struct {
    bool consumed;
    Clay_ElementId element_id; // Clay_ElementId::id
    JustClay_PointerInterractionType interraction_type;
} JustClay_PointerEvent;

__DECLARE__EVENT_SYSTEM__ACCESS_SINGLE_THREADED(JustClay_PointerEvent);

typedef enum {
    JUSTCLAY_POINTER_ONHOVER,
    JUSTCLAY_POINTER_ONPRESS,
    JUSTCLAY_POINTER_JUSTBEGINHOVER,
    JUSTCLAY_POINTER_JUSTENDHOVER,
    JUSTCLAY_POINTER_JUSTPRESSED,
    JUSTCLAY_POINTER_JUSTRELEASED,
    JUSTCLAY_POINTER_JUSTCLICKED,
} JustClay_PointerStateEnum;

typedef struct {
    bool on_hover;
    bool on_press;
    bool just_begin_hover;
    bool just_end_hover;
    // active on the frame `MouseLeftButton` is pressed on the elements
    bool just_pressed;
    // active on the frame `MouseLeftButton` is released on the elements
    bool just_released;
    // active on the frame `MouseLeftButton` is released on the element
    // if the same element was previously pressed
    bool just_clicked;
} JustClay_PointerState;

typedef struct {
    bool is_modified;
    Clay_ElementId element_id; // set if .is_modified is true
    JustClay_PointerState pointer;
} JustClay_ElementState;

typedef void (*Clay_OnHoverFunction)(Clay_ElementId elementId, Clay_PointerData pointerData, intptr_t userData);
typedef void (*JustClay_OnPointerInterractFn)(Clay_ElementId element_id, JustClay_PointerState pointer_state, void* user_data);

typedef struct {
    void* user_data;
    JustClay_OnPointerInterractFn on_interract_fn;
} JustClay_OnPointerInterract_UserData;

typedef struct {
    int64 order;
    JustClay_OnPointerInterract_UserData just_on_pointer_interract_user_data;
    JustClay_ElementState state;
} JustClay_Element;

typedef struct {
    Clay_Id id; // Clay_ElementId::id
    JustClay_Element element;
} JustClay_ElementKV;

typedef struct {
    usize count;
    usize capacity;
    JustClay_ElementKV* items;
    Clay_ElementId hovered_element_id;
    Clay_ElementId pressed_element_id;
    // Clay_ElementId hovered_element_clay_id;
    // Clay_ElementId pressed_element_clay_id;
} JustClay_ElementStore;

JustClay_Element* JustClay_FindElement(Clay_Id id);
JustClay_ElementState JustClay_GetElementState(Clay_Id id);

Clay_ElementId JUSTCLAY_INTERRACT(Clay_ElementId element_id);
void JustClay__OpenElement();
void JustClay__CloseElement();
void JustClay__ConfigureOpenElement(const Clay_ElementDeclaration config);

Clay_Id JustClay_InterractWithPointer(JustClay_OnPointerInterractFn on_pointer_interract_fn, void* user_data);

// -----
// inside element creation
// -----
bool JustClay_This_Check(JustClay_PointerStateEnum state);
// --
bool JustClay_This_OnHover();
bool JustClay_This_OnPress();
bool JustClay_This_JustBeginHover();
bool JustClay_This_JustEndHover();
bool JustClay_This_JustPressed();
bool JustClay_This_JustReleased();
bool JustClay_This_JustClicked();
// -----

// -----
// after element creation, inside procedural block
// -----
bool JustClay_Check(JustClay_PointerStateEnum state);
// --
bool JustClay_OnHover();
bool JustClay_OnPress();
bool JustClay_JustBeginHover();
bool JustClay_JustEndHover();
bool JustClay_JustPressed();
bool JustClay_JustReleased();
bool JustClay_JustClicked();
// -----

// -----

typedef struct {
    usize count;
    usize capacity;
    Font* fonts;
} FontList;

void initialize_justclay(FontList* font_list);

// -- SYSTEM --

#define DEFAULT_MOUSE_CLICKBUTTON   MOUSE_BUTTON_LEFT
#define DEFAULT_KEYBOARD_CLICKKEY   KEY_ENTER
#define DEFAULT_KEYBOARD_NEXTKEY    KEY_DOWN
#define DEFAULT_KEYBOARD_PREVKEY    KEY_UP

typedef struct {
    JustClay_InputKind input_kind;
    Vector2 pointer_position;
    KeyState clickkey_state;
    KeyState nextkey_state;
    KeyState prevkey_state;
} JustClayInput;

void SYSTEM_PRE_PREPARE_reinit_justclay_if_necessary();

void SYSTEM_PRE_PREPARE_set_justclay_input(
    JustInput* RES_input,
    JustClayInput* set_justclay_input,
    uint32 mouse_button,
    uint32 clickkey,
    uint32 nextkey,
    uint32 prevkey
);
void SYSTEM_PRE_PREPARE_set_justclay_input_default(
    JustInput* RES_input,
    JustClayInput* set_justclay_input
);

void SYSTEM_PRE_PREPARE_justclay_set_state(
    JustClayInput justclay_input
);

void SYSTEM_POST_PREPARE_justclay_update_scroll_containers(
    Vector2 mouse_wheel_delta,
    float32 delta_time
);

void SYSTEM_RENDER_justclay_ui(
    TextureAssets* RES_TEXTURE_ASSETS,
    FontList RES_FONT_LIST,
    Clay_RenderCommandArray renderCommands
);

#endif // __HEADER_UI_JUSTCLAY

#define __HEADER_RENDER_RENDERTARGET
#ifdef __HEADER_RENDER_RENDERTARGET

typedef enum {
    RENDER_TARGET_WINDOW = 0,
    RENDER_TARGET_TEXTURE,
} RenderTargetType;

typedef usize WindowId;
typedef usize RenderTargetId;

// Limited to single instance in raylib which supports single window
typedef struct {
    WindowId window_id;
    const char* title;
    URectSize window_size;
    Color clear_color;
} RenderTargetWindow;

typedef struct {
    RenderTexture texture;
    URectSize texture_size;
    Color clear_color;
} RenderTargetTexture;

typedef struct {
    RenderTargetType type;
    union {
        RenderTargetWindow window;
        RenderTargetTexture texture;
    } target;
} RenderTarget;

typedef struct {
    usize count;
    usize capacity;
    // RenderTargetWindow* target_windows;
    // RenderTargetTexture* target_textures;
    RenderTarget* targets;
} RenderTargets;

RenderTargetId create_render_target_window(RenderTargets* render_targets, const char* title, URectSize window_size, Color clear_color);
RenderTargetId create_render_target_texture(RenderTargets* render_targets, URectSize texture_size, Color clear_color);
RenderTarget* get_render_target(RenderTargets* render_targets, RenderTargetId id);

// --

void render_target_begin_render(RenderTarget* render_target);
void render_target_end_render();

#endif // __HEADER_RENDER_RENDERTARGET

#define __HEADER_RENDER_CAMERA
#ifdef __HEADER_RENDER_CAMERA

#define PRIMARY_CAMERA_ID 0
typedef usize CameraId;

#endif // __HEADER_RENDER_CAMERA

#define __HEADER_RENDER_CAMERA2D
#ifdef __HEADER_RENDER_CAMERA2D

typedef struct {
    CameraId id;
    uint8 sort_index;
    bool disabled;
    // --
    Camera2D camera;
    RenderTargetId target;
    Layers layers;
} EntityCamera2D;

typedef struct {
    usize count;
    usize capacity;
    usize primary_camera_index;
    EntityCamera2D* cameras;
} EntityCamera2DStore;

EntityCamera2DStore make_entity_camera2d_store();
void destroy_entity_camera2d_store(EntityCamera2DStore* store);

EntityCamera2D* get_primary_entity_camera2d(EntityCamera2DStore* store);
void set_primary_entity_camera2d(EntityCamera2DStore* store, EntityCamera2D camera);

EntityCamera2D* get_entity_camera2d(EntityCamera2DStore* store, CameraId camera_id);
void add_entity_camera2d(EntityCamera2DStore* store, EntityCamera2D camera);

void sort_entity_camera2d_store(EntityCamera2DStore* store);

// --

void camera2d_begin_render(EntityCamera2D* entity_camera);
void camera2d_end_render();

#endif // __HEADER_RENDER_CAMERA2D

#define __HEADER_RENDER_ENTITY
#ifdef __HEADER_RENDER_ENTITY

typedef struct {
    usize index;
    usize generation;
} EntityKey;

typedef struct {
    usize index;
    usize generation;
} StaticEntityKey;

#define ENTITY_KEY_EQUALS(key1, key2) ((key1).index == (key2).index && (key1).generation == (key2).generation)
#define ENTITY_KEY_IS_VALID(key) ((key).index != JUST_USIZE_MAX)
#define ENTITY_KEY_IS_INVALID(key) ((key).index == JUST_USIZE_MAX)
#define ENTITY_KEY_SLOT_IS_FREE(key) (IS_EVEN((key).generation))
#define ENTITY_KEY_SLOT_IS_OCCUPIED(key) (IS_ODD((key).generation))
static inline EntityKey invalid_entity_key() {
    return (EntityKey) { .index = JUST_USIZE_MAX, .generation = 0 };
}
static inline StaticEntityKey invalid_static_entity_key() {
    return (StaticEntityKey) { .index = JUST_USIZE_MAX, .generation = 0 };
}

typedef struct {
    bool render_decided;
} EntityBaseInternal;

typedef struct {
    usize kind;
    usize data_size;
    // --
    uint8 sort_index;
    // --
    bool visible;
    // --
    bool use_layer_system;
    Layers layers;
    // --
    EntityBaseInternal __internal__;
} EntityBase;

#define entity_data_i(data_ptr, entity_size, i) ((byte*)(((byte*)(data_ptr)) + ((entity_size) * (i))))

typedef struct {
    MemoryLayout data_layout; // sizeof(Type impl EntityBase)
    bool nonstatic_entity_inserted;
    usize nonstatic_entity_start;
    // --
    usize count;
    usize capacity;
    usize free_list_head;
    EntityKey* indices; // occupied: .index -> data, free: .index -> indices (next_free), last_free ([.capacity]) := USIZE_MAX
    byte* data; // EntityBase*
    usize* erase;
} EntityStore;

EntityStore make_entity_store(usize entity_size, usize capacity);
void destroy_entity_store(EntityStore* store);
bool entity_store_grow(EntityStore* store, usize new_capacity);
// EntityKey spawn_entity(EntityStore* store, EntityBase entity);
EntityKey insert_entity_data(EntityStore* store, byte* entity_data, usize entity_size);
bool entity_is_valid(EntityStore* store, EntityKey key);
EntityBase* get_entity(EntityStore* store, EntityKey key);
EntityBase* get_entity_checked(EntityStore* store, EntityKey key);
EntityKey get_entity_key(EntityStore* store, EntityBase* entity);
EntityKey get_entity_key_checked(EntityStore* store, EntityBase* entity);
bool despawn_entity(EntityStore* store, EntityKey key);

StaticEntityKey insert_static_entity_data(EntityStore* store, byte* entity_data, usize entity_size);
bool static_entity_is_valid(EntityStore* store, StaticEntityKey key);
EntityBase* get_static_entity(EntityStore* store, StaticEntityKey key);
EntityBase* get_static_entity_checked(EntityStore* store, StaticEntityKey key);

#define make_uniform_entity_store(EntityType, capacity) make_entity_store(sizeof(EntityType), (capacity))
#define spawn_entity(store_ptr, entity) insert_entity_data((store_ptr), (void*)&((entity)), sizeof((entity)))
#define spawn_static_entity(store_ptr, entity) insert_static_entity_data((store_ptr), (void*)&((entity)), sizeof((entity)))

typedef struct {
    bool _unused;
} RenderEntityBaseInternal;

typedef struct {
    EntityKey entity_key;
    usize kind;
    usize data_size;
    uint8 sort_index;
    // --
    RenderEntityBaseInternal __internal__;
} RenderEntityBase;

typedef void (*EntityRenderExtractFn)(void* EXTRACT_RES, EntityBase* entity, RenderEntityBase* set_render_entity);
typedef void (*RenderEntityRenderFn)(void* RENDER_RES, RenderEntityBase* render_entity);

#define RENDER_LIST_SORT_RADIX 256
typedef struct {
    usize count;
    usize capacity;
    usize render_entity_size; // sizeof(Type impl RenderEntityBase)
    usize freq[RENDER_LIST_SORT_RADIX];
    byte* data;
    byte* sorted_data;
    // --
    RenderEntityBase* render_entity_src_slot;
    EntityRenderExtractFn extract_fn;
    RenderEntityRenderFn render_fn;
} EntityRenderList;

EntityRenderList make_entity_render_list(usize render_entity_size, usize capacity, EntityRenderExtractFn extract_fn, RenderEntityRenderFn render_fn);
void destroy_entity_render_list(EntityRenderList* render_list);

/**
 * call just after `entity->__internal__.render_decided` is set for each entity
 */
void entity_render_list_extract_base(EntityRenderList* render_list, EntityStore* store, void* EXTRACT_RES);
void entity_render_list_extract(EntityRenderList* render_list, EntityStore* store, void* EXTRACT_RES);
void entity_render_list_sort(EntityRenderList* render_list);
void entity_render_list_render(EntityRenderList* render_list, void* RENDER_RES);

#define make_uniform_entity_render_list(RenderEntityType, capacity, extract_fn, render_fn) \
    make_entity_render_list(sizeof(RenderEntityType), (capacity), (extract_fn), (render_fn))

typedef struct {
    usize index;
    usize count;
    usize entity_size;
    byte* data;
} EntityIter;

EntityIter entity_begin_iter(byte* data, usize data_count, usize data_size);
void entity_iter_reset(EntityIter* iter);
EntityBase* next_entity(EntityIter* iter);
RenderEntityBase* next_render_entity(EntityIter* iter);

typedef struct {
    EntityStore store;
    EntityRenderList render_list;
} EntityRenderPair;

EntityRenderPair make_entity_render_pair(
    usize entity_size, usize entity_store_capacity,
    usize render_entity_size, usize render_list_capacity, EntityRenderExtractFn extract_fn, RenderEntityRenderFn render_fn
);
void destroy_entity_render_pair(EntityRenderPair* entity_render);

#define make_uniform_entity_render_pair(EntityType, RenderEntityType, entity_store_capacity, render_list_capacity, extract_fn, render_fn) \
    make_entity_render_pair( \
        sizeof(EntityType), (entity_store_capacity), \
        sizeof(RenderEntityType), (render_list_capacity), (extract_fn), (render_fn) \
    )

typedef EntityStore (*EntityStore_MakeFn)();
typedef EntityRenderList (*EntityRenderList_MakeFn)();

// --

#endif // __HEADER_RENDER_ENTITY

#define __HEADER_RENDER_CAMERA_ENTITY
#ifdef __HEADER_RENDER_CAMERA_ENTITY

typedef struct {
    CameraId camera_id;
    EntityRenderList render_list;
} CameraRenderList;

typedef struct {
    usize count; // == camera_count
    usize capacity;
    CameraRenderList* items;
} CameraRenderLists;

void entity_render_list_sort_for_each_camera(CameraRenderLists* crender_lists);

#endif // __HEADER_RENDER_CAMERA_ENTITY

#define __HEADER_RENDER_SPRITE_ENTITY
#ifdef __HEADER_RENDER_SPRITE_ENTITY

typedef struct {
    bool render_anchor;
    uint32 render_anchor_radius;
    Color render_anchor_color;
    bool render_frame;
    uint32 render_frame_thickness;
    Color render_frame_color;
} SpriteDebugRenderOptions;

typedef struct {
    TextureHandle texture;
    Color tint;
    bool use_custom_size;
    Vector2 size;
    bool use_custom_source;
    Rectangle source;
    bool flip_x;
    bool flip_y;
    SpriteDebugRenderOptions debug_render_options;
} Sprite;

typedef struct {
    Texture texture;
    Color tint;
    Rectangle source;
    Rectangle destination;
    // Vector2 position;
    // Vector2 size;
    Vector2 origin;
    float32 rotation;
    SpriteDebugRenderOptions sprite_debug_render_options;
} SpriteRender;

typedef struct {
    TextureAssets* texture_assets;
} SpriteExtractRes;

SpriteRender extract_sprite_entity(SpriteExtractRes RES, Transform2D* transform, Sprite* sprite);
void render_sprite_entity(SpriteRender* sprite_render);

static inline Vector2 sprite_get_size(Sprite* sprite, TextureAssets* texture_assets) {
    if (sprite->use_custom_size) return sprite->size;
    if (sprite->use_custom_source) return rectangle_size(sprite->source).as_vec;
    if (texture_assets != NULL) {
        Texture* texture = texture_assets_get_texture_unchecked(texture_assets, sprite->texture);
        return (Vector2) { .x = texture->width, .y = texture->height };
    }
    PANIC("Sprite size is broken\n");
}

static inline SpaceShift sprite_get_space_shift(Transform2D* transform, Sprite* sprite, TextureAssets* texture_assets) {
    Vector2 sprite_size = sprite_get_size(sprite, texture_assets);
    return (SpaceShift) {
        .translation = Vector2Subtract(
            transform->position,
            Vector2Multiply(
                transform->scale,
                Vector2Multiply(sprite_size, transform->anchor.origin)
            )
        ),
        .scale = transform->scale,
    };
}

#endif // __HEADER_RENDER_SPRITE_ENTITY

#define __HEADER_RENDER_RENDER2D
#ifdef __HEADER_RENDER_RENDER2D

void render2d_prepare_camera_render_lists(
    EntityCamera2DStore* camera_store,
    CameraRenderLists* crender_lists,
    EntityRenderList_MakeFn entity_render_list_make_fn
);

void entity_render_list_extract_with_camera2d(
    void* EXTRACT_RES,
    EntityRenderList* render_list,
    EntityStore* store,
    CameraId camera_id,
    EntityCamera2D* entity_camera
);

void render2d_extract_for_each_camera2d(
    void* EXTRACT_RES,
    CameraRenderLists* crender_lists,
    EntityStore* store,
    EntityCamera2DStore* camera_store
);

void render2d_sort_for_each_camera2d(
    CameraRenderLists* crender_lists
);

void entity_render_for_each_camera2d(
    void* RENDER_RES,
    CameraRenderLists* crender_lists,
    EntityCamera2DStore* camera_store,
    RenderTargetId active_render_target
);

void render2d_render_entities_on_each_render_target_except_window(
    void* RENDER_RES,
    RenderTargets* render_targets,
    CameraRenderLists* crender_lists,
    EntityCamera2DStore* camera_store,
    // --
    RenderTargetId* render_target_order,
    usize render_target_order_count
);

void render2d_render_entities_on_main_window_render_target(
    void* RENDER_RES,
    RenderTargets* render_targets,
    CameraRenderLists* crender_lists,
    EntityCamera2DStore* camera_store,
    RenderTargetId main_window_render_target
);

#endif // __HEADER_RENDER_RENDER2D

#define __HEADER_COROUTINE_COROUTINE
#ifdef __HEADER_COROUTINE_COROUTINE

typedef enum {
    Coroutine_Yield = 0,    // yield execution for the next
    Coroutine_Suspend,      // suspend coroutine until it is resumed from outside
    Coroutine_End,          // end and remove the coroutine from execution
} CoroutineControl;

typedef CoroutineControl (*CoroutineFn)(void* state, void* data);

typedef struct {
    bool suspended;
    CoroutineFn fn;
    void* state; // internal state within fn
    void* data; // outside state
} Coroutine;

Coroutine make_coroutine(CoroutineFn fn, void* state, void* data);

// typeof is not standart until c23
// __typeof__ is implemented in gcc, clang and msvc
#define alloc_make_coroutine(coroutine, fn, state_val, data_val) \
    do { \
        __typeof__((state_val))* alloc_make_coroutine__state = std_malloc(sizeof((state_val))); \
        *alloc_make_coroutine__state = (state_val); \
        __typeof__((data_val))* alloc_make_coroutine__data = std_malloc(sizeof((data_val))); \
        *alloc_make_coroutine__data = (data_val); \
        (coroutine) = make_coroutine((fn), alloc_make_coroutine__state, alloc_make_coroutine__data); \
    } while(0)

typedef struct {
    usize count;
    usize capacity;
    Coroutine* coroutines;
} CoroutineList;

// single threaded
typedef struct {
    CoroutineList coroutine_list;
} CoroutineExecutor;

bool add_coroutine(CoroutineExecutor* executor, Coroutine coroutine);
bool remove_coroutine(CoroutineExecutor* executor, Coroutine coroutine);
bool suspend_coroutine(CoroutineExecutor* executor, Coroutine coroutine);
bool resume_coroutine(CoroutineExecutor* executor, Coroutine coroutine);

void execute_coroutines(CoroutineExecutor* executor);

#endif // __HEADER_COROUTINE_COROUTINE

#define __HEADER_EXECUTION_EXECUTION
#ifdef __HEADER_EXECUTION_EXECUTION

typedef enum {
    CORE_STAGE__FRAME_BEGIN = 0,
    //
    CORE_STAGE__INPUT = 1000,
    //
    CORE_STAGE__PREPARE__PRE_PREPARE = 2000,
    CORE_STAGE__PREPARE__PREPARE = 2500,
    CORE_STAGE__PREPARE__POST_PREPARE = 3000,
    //
    CORE_STAGE__UPDATE__PRE_UPDATE = 4000,
    CORE_STAGE__UPDATE__UPDATE = 4500,
    CORE_STAGE__UPDATE__POST_UPDATE = 5000,
    //
    CORE_STAGE__RENDER__PREPARE = 6000,
    CORE_STAGE__RENDER__QUEUE = 6500,
    CORE_STAGE__RENDER__EXTRACT = 7000,
    CORE_STAGE__RENDER__SORT = 7500,
    CORE_STAGE__RENDER__RENDER = 8000,
    CORE_STAGE__RENDER__RENDER_SCREEN = 8500,
    //
    CORE_STAGE__FRAME_END = __INT32_MAX__,
} JustEngineCoreStage;

typedef struct {
    bool return_now;
} AppControl;

typedef enum {
    SYSTEM_FN__VOID = 0,
    SYSTEM_FN__APP_CONTROL,
    SYSTEM_FN__KIND_COUNT,
} SystemFnKind;

typedef void (*SystemFn_Void)();
typedef void (*SystemFn_AppControl)(AppControl* app_control);

typedef struct {
    const char* name;
    SystemFnKind kind;
    union {
        void* fn;
        SystemFn_Void fn_void;
        SystemFn_AppControl fn_app_control;
    };
} SystemFn;

bool system_fn_equals(SystemFn s1, SystemFn s2);
bool system_fn_different(SystemFn s1, SystemFn s2);

#define system_fn_kind(FN) \
    ( \
        typeof_equals(&(FN), SystemFn_AppControl) ? SYSTEM_FN__APP_CONTROL \
        : typeof_equals(&(FN), SystemFn_Void) ? SYSTEM_FN__VOID \
        : SYSTEM_FN__KIND_COUNT \
    )

#define fn_into_system(FN) \
    ((SystemFn) { \
        .name = #FN, \
        .kind = system_fn_kind((FN)), \
        .fn = (FN), \
    })

#define null_system \
    ((SystemFn) { \
        .kind = SYSTEM_FN__VOID, \
        .fn = NULL, \
    })

#define MAX_DEP 10

typedef struct {
    usize count;
    SystemFn systems[MAX_DEP];
} SystemDependency;

typedef struct {
    bool run_first;
    bool run_last;
    SystemDependency run_after;
    SystemDependency run_before;
} SystemConstraint;

typedef struct {
    usize count;
    usize capacity;
    SystemFn* edges;
} SystemDAGEdges;

typedef struct {
    SystemFn system;
    usize n_deps;
    SystemDAGEdges edges_from;
    SystemDAGEdges edges_into;
} SystemDAGNode;

typedef struct {
    usize count;
    usize capacity;
    SystemDAGNode* nodes;
    Option(usize) first;
    Option(usize) last;
} SystemDAG;

void system_dag_add_system(SystemDAG* dag, SystemFn system);
void system_dag_add_system_with(SystemDAG* dag, SystemFn system, SystemConstraint constraint);

// void system_dag_add_system_void(SystemDAG* dag, SystemFn_Void system);
// void system_dag_add_system_void_with(SystemDAG* dag, SystemFn_Void system, SystemConstraint constraint);

// void system_dag_add_system_app_control(SystemDAG* dag, SystemFn_AppControl system);
// void system_dag_add_system_app_control_with(SystemDAG* dag, SystemFn_AppControl system, SystemConstraint constraint);

// #define system_dag_add_system(dag, system) \
//     _Generic((system), \
//         SystemFn_Void: system_dag_add_system_void((dag), (system)), \
//         SystemFn_AppControl: system_dag_add_system_app_control((dag), (system)) \
//     )

// #define system_dag_add_system_with(dag, system, constraint) \
//     _Generic((system), \
//         SystemFn_Void: system_dag_add_system_void_with((dag), (system), (constraint)), \
//         SystemFn_AppControl: system_dag_add_system_app_control_with((dag), (system), (constraint)) \
//     )

typedef struct {
    int32 stage_id;
    usize count;
    usize capacity;
    SystemFn* systems;
} AppStage;

AppStage app_stage_from_system_dag(int32 stage_id, SystemDAG* dag);
void app_stage_run_once(AppStage* stage, AppControl* app_control);

typedef struct {
    usize count;
    usize capacity;
    AppStage* stages;
} JustApp;

void just_app_add_stage(JustApp* app, AppStage stage);
void just_app_run_once(JustApp* app);

typedef struct {
    bool end;
    int32 transition_id;
    // --
    int32 chapter_id;
    void (*init_fn)(void);
    void (*deinit_fn)(void);
    JustApp app;
} JustChapter;

typedef JustChapter* JustChapterPtr;

void chapter_transition(JustChapter* from_chapter, int32 transition_id);

typedef struct {
    int32 initial_chapter;
    usize count;
    usize capacity;
    JustChapterPtr* chapters;
} JustChapters;

typedef struct {
    usize count;
    usize capacity;
    int32* stage_ids;
    SystemDAG* stages;
} JustAppBuilder;

void just_app_builder_add_system(JustAppBuilder* app_builder, int32 stage_id, SystemFn system);
void just_app_builder_add_system_with(JustAppBuilder* app_builder, int32 stage_id, SystemFn system, SystemConstraint constraint);

// void just_app_builder_add_system_void(JustAppBuilder* app_builder, int32 stage_id, SystemFn_Void system);
// void just_app_builder_add_system_void_with(JustAppBuilder* app_builder, int32 stage_id, SystemFn_Void system, SystemConstraint constraint);
// void just_app_builder_add_system_app_control(JustAppBuilder* app_builder, int32 stage_id, SystemFn_AppControl system);
// void just_app_builder_add_system_app_control_with(JustAppBuilder* app_builder, int32 stage_id, SystemFn_AppControl system, SystemConstraint constraint);

// #define just_app_builder_add_system(dag, system) \
//     _Generic((system), \
//         SystemFn_Void: just_app_builder_add_system_void((dag), (system)), \
//         SystemFn_AppControl: system_dag_add_system_app_control((dag), (system)) \
//     )

// #define just_app_builder_add_system_with(dag, system, constraint) \
//     _Generic((system), \
//         SystemFn_Void: just_app_builder_add_system_void_with((dag), (system), (constraint)), \
//         SystemFn_AppControl: just_app_builder_add_system_app_control_with((dag), (system), (constraint)) \
    )

JustApp just_app_builder_build_app(JustAppBuilder* app_builder);

JustAppBuilder* GLOBAL_APP_BUILDER();
void APP_ADD_SYSTEM(int32 stage_id, SystemFn system);
void APP_ADD_SYSTEM_WITH(int32 stage_id, SystemFn system, SystemConstraint constraint);
JustApp BUILD_APP();

#endif // __HEADER_EXECUTION_EXECUTION

#define __HEADER_LIB
#ifdef __HEADER_LIB

typedef struct {
    // --------
    struct {
        URectSize size; // 1920x1080
        const char* title;
        Color clear_color;
    } window;
    // --------
    struct {
        uint32 target_fps;
    } execution;
    // --------
    struct {
        EntityStore_MakeFn entity_store_make_fn;
        EntityRenderList_MakeFn entity_render_list_make_fn;
    } functions;
    // --------
    struct {
        usize size;
    } frame_storage;
    // --------
    struct {
        uint32 nthreads;
        uint32 task_queue_capacity;
    } threadpool;
    // --------
    struct {
        const char* asset_dir;
    } dir;
    // --------
    struct {
        URectSize render_screen_size; // 640x360
        Color clear_color;
        void* EXTRACT_RES;
        void* RENDER_RES;
    } render2d;
    // --------
    bool use_network_subsystem;
    struct {
        NetworkConfig config;
    } network;
    // --------
    bool use_http_client_subsystem;
    // --------
    struct {
        usize user_allocator_impl_count;
    } vtable;
    // --------
} JustEngineInit;

typedef struct {
    // --------
    struct {
        ThreadPoolShutdown shutdown;
    } threadpool;
    // --------
} JustEngineDeinit;

typedef struct {
    float32 delta_time;
    URectSize window_size;
    URectSize render_screen_size;
    // calculated, should match
    Vector2 window_render_screen_ratio; // window / screen_texture
} JustEngineFrameConstants;

typedef struct {
    // --------
    JustEngineFrameConstants frame_constants;
    // --------
    struct {
        bool should_close;
    } execution;
    // --------
    struct {
        EntityStore_MakeFn entity_store_make_fn;
        EntityRenderList_MakeFn entity_render_list_make_fn;
    } functions;
    // --------
    BumpAllocator frame_storage;
    ThreadPool* threadpool;
    // -- Image/Texture
    FileImageServer file_image_server;
    TextureAssets texture_assets;
    Events_TextureAssetEvent texture_asset_events;
    // -- Entity System
    EntityStore entity_store;
    // -- Render
    RenderTargets render_targets;
    struct {
        usize count;
        usize capacity;
        RenderTargetId* order;
    } render_target_order;
    struct {
        RenderTargetId main_window;
        RenderTargetId render_screen;
        TextureHandle render_screen_texture;
    } known_render_targets;
    // -- Render2D
    EntityCamera2DStore camera_store;
    // -- UI
    UIElementStore ui_store;
    // --------
} JustEngineGlobalResources;

typedef struct {
    // --------
    // -- Render
    EntityRenderList render_list;
    // -- 
    void* EXTRACT_RES;
    void* RENDER_RES;
    CameraRenderLists crender_lists;
    // --------
} JustEngineGlobalRenderResources;

extern JustEngineGlobalResources JUST_GLOBAL;
extern JustEngineGlobalRenderResources JUST_RENDER_GLOBAL;

void just_engine_init(JustEngineInit init);
void just_engine_deinit(JustEngineDeinit deinit);
void just_engine_run(JustChapters chapters, JustEngineInit init, JustEngineDeinit* deinit);

#define just_engine_mark_exit() (JUST_GLOBAL.execution.should_close = true)

void just_engine_set_render_target_order(RenderTargetId* order, usize count);

// ---------------------------

/**
 * -- STAGES --
 * 
 * INITIALIZE
 * ----------
 * 
 * FRAME_BEGIN
 * 
 * INPUT
 * 
 * PREPARE
 *      PRE_PREPARE
 *      PREAPRE
 *      POST_PREPARE
 * 
 * UPDATE
 *      PRE_UPDATE
 *      UPDATE
 *      POST_UPDATE
 * 
 * RENDER
 *      PREPARE
 *      QUEUE
 *      EXTRACT
 *      RENDER
 * 
 * FRAME_END
 * 
 */

// ---------------------------

void SYSTEM_FRAME_BEGIN_set_delta_time(
    JustEngineFrameConstants* RES_frame_constants
);

void SYSTEM_POST_UPDATE_camera_visibility(
    EntityCamera2DStore* RES_camera_store,
    EntityStore* RES_entity_store
);

void SYSTEM_POST_UPDATE_check_mutated_images(
    TextureAssets* RES_texture_assets,
    Events_TextureAssetEvent* RES_texture_asset_events
);

void SYSTEM_RENDER_EXTRACT_load_textures_for_loaded_or_changed_images(
    TextureAssets* RES_texture_assets,
    Events_TextureAssetEvent* RES_texture_asset_events
);

void SYSTEM_FRAME_END_swap_event_buffers(
    Events_TextureAssetEvent* RES_texture_asset_events
);

void SYSTEM_FRAME_END_reset_temporary_storage(
    TemporaryStorage* RES_temporary_storage
);

// ---------------------------

// -- FRAME_BEGIN --

void JUST_SYSTEM_FRAME_BEGIN_set_delta_time();
void JUST_SYSTEM_FRAME_BEGIN_begin_imgui();

// -- INPUT --

void JUST_SYSTEM_INPUT_handle_input_for_ui_store();

// -- PREPARE --
// -- -- PRE_PREPARE --
// -- -- PREPARE --
// -- -- POST_PREPARE --

// -- UPDATE --
// -- -- PRE_UPDATE --
// -- -- UPDATE --

void JUST_SYSTEM_UPDATE_update_ui_elements();

// -- -- POST_UPDATE --

void JUST_SYSTEM_POST_UPDATE_check_mutated_images();
void JUST_SYSTEM_POST_UPDATE_camera_visibility();

// -- RENDER --
// -- -- PREPARE --

void JUST_SYSTEM_RENDER_PREPARE_render2d();

// -- -- QUEUE --
// -- -- EXTRACT --

void JUST_SYSTEM_RENDER_EXTRACT_load_textures_for_loaded_or_changed_images();
// void JUST_SYSTEM_EXTRACT_RENDER_cull_and_sort_sprites();
void JUST_SYSTEM_RENDER_EXTRACT_render2d();

// -- -- SORT --

void JUST_SYSTEM_RENDER_SORT_render2d();

// -- -- RENDER --

void JUST_SYSTEM_RENDER_RENDER_render2d();

// void JUST_SYSTEM_RENDER_begin_drawing();
// void JUST_SYSTEM_RENDER_render2d();
// void JUST_SYSTEM_RENDER_end_drawing();

// -- -- RENDER_SCREEN --

void JUST_SYSTEM_RENDER_RENDER_SCREEN_begin_drawing();
void JUST_SYSTEM_RENDER_RENDER_SCREEN_render2d();
void JUST_SYSTEM_RENDER_RENDER_SCREEN_draw_ui_elements();
void JUST_SYSTEM_RENDER_RENDER_SCREEN_draw_imgui();
void JUST_SYSTEM_RENDER_RENDER_SCREEN_end_drawing();

// void JUST_SYSTEM_RENDER_SCREEN_begin_drawing();
// void JUST_SYSTEM_RENDER_SCREEN_draw_ui_elements();
// void JUST_SYSTEM_RENDER_SCREEN_draw_imgui();
// void JUST_SYSTEM_RENDER_SCREEN_end_drawing();

// -- FRAME_END --

void JUST_SYSTEM_FRAME_END_swap_event_buffers();
void JUST_SYSTEM_FRAME_END_reset_temporary_storage();

// ---------------------------

void APP_BUILDER_ADD__JUST_ENGINE_CORE_SYSTEMS(JustAppBuilder* app_builder);
void APP_ADD__JUST_ENGINE_CORE_SYSTEMS();

#endif // __HEADER_LIB

#define __HEADER_INTROSPECT_INTROSPECT_OUT
#ifdef __HEADER_INTROSPECT_INTROSPECT_OUT

typedef struct {
    char* token;
    uint32 count;
} IndentToken;

#define DEFAULT_INDENT_TOKEN ((IndentToken){ .count = 1, .token = "\t" })

// -----

#define __DECLARE__print_functions__stdout(TYPE) \
    void TYPE##__print(TYPE var); \
    void TYPE##_ptr__print(TYPE* ptr); \
    void TYPE##_array__print(TYPE* arr, usize count); \
    void TYPE##_array__pretty_print(TYPE* arr, usize count, uint32 indent, IndentToken indent_token); \
    void TYPE##_dynarray__print(TYPE* arr, usize count); \
    void TYPE##_dynarray__pretty_print(TYPE* arr, usize count, uint32 indent, IndentToken indent_token); \
\
    typedef enum { TYPE##__VARIANT__DECLARE__print_functions__stdout = 0 } TYPE##__ENUM__DECLARE__print_functions__stdout

void ptr__print(void* var);

__DECLARE__print_functions__stdout(char);
__DECLARE__print_functions__stdout(byte);
__DECLARE__print_functions__stdout(bool);
__DECLARE__print_functions__stdout(uint8);
__DECLARE__print_functions__stdout(uint16);
__DECLARE__print_functions__stdout(uint32);
__DECLARE__print_functions__stdout(uint64);
__DECLARE__print_functions__stdout(int8);
__DECLARE__print_functions__stdout(int16);
__DECLARE__print_functions__stdout(int32);
__DECLARE__print_functions__stdout(int64);
__DECLARE__print_functions__stdout(float32);
__DECLARE__print_functions__stdout(float64);
__DECLARE__print_functions__stdout(usize);

void char_cstr__print(char* cstr);
void char_string__print(char* str, usize count);

void struct__print(void* var, FieldInfo* fields, uint32 field_count);
void struct__pretty_print(void* var, FieldInfo* fields, uint32 field_count, uint32 indent, IndentToken indent_token);
void struct_ptr__print(void** ptr, FieldInfo* fields, uint32 field_count);
void struct_ptr__pretty_print(void** ptr, FieldInfo* fields, uint32 field_count, uint32 indent, IndentToken indent_token);
void struct_array__print(void* arr, usize count, uint32 struct_size, FieldInfo* fields, uint32 field_count);
void struct_array__pretty_print(void* arr, usize count, uint32 struct_size, FieldInfo* fields, uint32 field_count, uint32 indent, IndentToken indent_token);
void struct_dynarray__print(void* arr, usize count, uint32 struct_size, FieldInfo* fields, uint32 field_count);
void struct_dynarray__pretty_print(void* arr, usize count, uint32 struct_size, FieldInfo* fields, uint32 field_count, uint32 indent, IndentToken indent_token);

void introspect_field_print(FieldInfo field, void* var);
void introspect_field_pretty_print(FieldInfo field, void* var, uint32 indent, IndentToken indent_token);

// -----

#define __DECLARE__print_functions__sbappend(TYPE) \
    void TYPE##__sbappend(StringBuilder* sb, TYPE var); \
    void TYPE##_ptr__sbappend(StringBuilder* sb, TYPE* ptr); \
    void TYPE##_array__sbappend(StringBuilder* sb, TYPE* arr, usize count); \
    void TYPE##_array__pretty_sbappend(StringBuilder* sb, TYPE* arr, usize count, uint32 indent, IndentToken indent_token); \
    void TYPE##_dynarray__sbappend(StringBuilder* sb, TYPE* arr, usize count); \
    void TYPE##_dynarray__pretty_sbappend(StringBuilder* sb, TYPE* arr, usize count, uint32 indent, IndentToken indent_token); \
\
    typedef enum { TYPE##__VARIANT__DECLARE__print_functions__sbappend = 0 } TYPE##__ENUM__DECLARE__print_functions__sbappend

void ptr__sbappend(StringBuilder* sb, void* var);

__DECLARE__print_functions__sbappend(char);
__DECLARE__print_functions__sbappend(byte);
__DECLARE__print_functions__sbappend(bool);
__DECLARE__print_functions__sbappend(uint8);
__DECLARE__print_functions__sbappend(uint16);
__DECLARE__print_functions__sbappend(uint32);
__DECLARE__print_functions__sbappend(uint64);
__DECLARE__print_functions__sbappend(int8);
__DECLARE__print_functions__sbappend(int16);
__DECLARE__print_functions__sbappend(int32);
__DECLARE__print_functions__sbappend(int64);
__DECLARE__print_functions__sbappend(float32);
__DECLARE__print_functions__sbappend(float64);
__DECLARE__print_functions__sbappend(usize);

void char_cstr__sbappend(StringBuilder* sb, char* cstr);
void char_string__sbappend(StringBuilder* sb, char* str, usize count);

void struct__sbappend(StringBuilder* sb, void* var, FieldInfo* fields, uint32 field_count);
void struct__pretty_sbappend(StringBuilder* sb, void* var, FieldInfo* fields, uint32 field_count, uint32 indent, IndentToken indent_token);
void struct_ptr__sbappend(StringBuilder* sb, void** ptr, FieldInfo* fields, uint32 field_count);
void struct_ptr__pretty_sbappend(StringBuilder* sb, void** ptr, FieldInfo* fields, uint32 field_count, uint32 indent, IndentToken indent_token);
void struct_array__sbappend(StringBuilder* sb, void* arr, usize count, uint32 struct_size, FieldInfo* fields, uint32 field_count);
void struct_array__pretty_sbappend(StringBuilder* sb, void* arr, usize count, uint32 struct_size, FieldInfo* fields, uint32 field_count, uint32 indent, IndentToken indent_token);
void struct_dynarray__sbappend(StringBuilder* sb, void* arr, usize count, uint32 struct_size, FieldInfo* fields, uint32 field_count);
void struct_dynarray__pretty_sbappend(StringBuilder* sb, void* arr, usize count, uint32 struct_size, FieldInfo* fields, uint32 field_count, uint32 indent, IndentToken indent_token);

void introspect_field_sbappend(StringBuilder* sb, FieldInfo field, void* var);
void introspect_field_pretty_sbappend(StringBuilder* sb, FieldInfo field, void* var, uint32 indent, IndentToken indent_token);

String struct__tostring(void* var, FieldInfo* fields, uint32 field_count);
String struct__pretty_tostring(void* var, FieldInfo* fields, uint32 field_count, uint32 indent, IndentToken indent_token);
String struct_array__tostring(void* arr, usize count, uint32 struct_size, FieldInfo* fields, uint32 field_count);
String struct_array__pretty_tostring(void* arr, usize count, uint32 struct_size, FieldInfo* fields, uint32 field_count, uint32 indent, IndentToken indent_token);

String struct__tostring_in(Allocator allocator, void* var, FieldInfo* fields, uint32 field_count);
String struct__pretty_tostring_in(Allocator allocator, void* var, FieldInfo* fields, uint32 field_count, uint32 indent, IndentToken indent_token);
String struct_array__tostring_in(Allocator allocator, void* arr, usize count, uint32 struct_size, FieldInfo* fields, uint32 field_count);
String struct_array__pretty_tostring_in(Allocator allocator, void* arr, usize count, uint32 struct_size, FieldInfo* fields, uint32 field_count, uint32 indent, IndentToken indent_token);

// -----

#define just_print(TYPE, value_ptr) \
    do { \
        ASSERT(typeof_equals(*(value_ptr), TYPE)); \
        StructTypeInfo sti__ = structtypeinfo(TYPE); \
        struct__print((value_ptr), sti__.fields, sti__.field_count); \
    } while (0)

#define just_pretty_print_with(TYPE, value_ptr, indent_token) \
    do { \
        ASSERT(typeof_equals(*(value_ptr), TYPE)); \
        StructTypeInfo sti__ = structtypeinfo(TYPE); \
        struct__pretty_print((value_ptr), sti__.fields, sti__.field_count, 0, (indent_token)); \
    } while (0)

#define just_pretty_print(TYPE, value_ptr) \
    just_pretty_print_with(TYPE, (value_ptr), DEFAULT_INDENT_TOKEN)

#define new_just_array_print(TYPE, arr, count) \
    do { \
        ASSERT(typeof_equals((arr)[0], TYPE)); \
        StructTypeInfo sti__ = structtypeinfo(TYPE); \
        struct_array__print((arr), (count), sti__.layout.size, sti__.fields, sti__.field_count); \
    } while (0)

#define just_array_pretty_print_with(TYPE, arr, count, indent_token) \
    do { \
        ASSERT(typeof_equals((arr)[0], TYPE)); \
        StructTypeInfo sti__ = structtypeinfo(TYPE); \
        struct_array__pretty_print((arr), (count), sti__.layout.size, sti__.fields, sti__.field_count, 0, (indent_token)); \
    } while (0)

#define just_array_pretty_print(TYPE, arr, count) \
    just_array_pretty_print_with(TYPE, (arr), (count), DEFAULT_INDENT_TOKEN)

// -----

#define just_sbappend(TYPE, value_ptr, string_builder_ptr) \
    do { \
        ASSERT(typeof_equals(*(value_ptr), TYPE)); \
        StructTypeInfo sti__ = structtypeinfo(TYPE); \
        struct__sbappend((string_builder_ptr), (value_ptr), sti__.fields, sti__.field_count); \
    } while (0)

#define just_pretty_sbappend_with(TYPE, value_ptr, string_builder_ptr, indent_token) \
    do { \
        ASSERT(typeof_equals(*(value_ptr), TYPE)); \
        StructTypeInfo sti__ = structtypeinfo(TYPE); \
        struct__pretty_sbappend((string_builder_ptr), (value_ptr), sti__.fields, sti__.field_count, 0, (indent_token)); \
    } while (0)

#define just_pretty_sbappend(TYPE, value_ptr, string_builder_ptr) \
    just_pretty_sbappend_with(TYPE, (value_ptr), (string_builder_ptr), DEFAULT_INDENT_TOKEN)

#define new_just_array_sbappend(TYPE, arr, count, string_builder_ptr) \
    do { \
        ASSERT(typeof_equals((arr)[0], TYPE)); \
        StructTypeInfo sti__ = structtypeinfo(TYPE); \
        struct_array__sbappend((string_builder_ptr), (arr), (count), sti__.layout.size, sti__.fields, sti__.field_count); \
    } while (0)

#define just_array_pretty_sbappend_with(TYPE, arr, count, string_builder_ptr, indent_token) \
    do { \
        ASSERT(typeof_equals((arr)[0], TYPE)); \
        StructTypeInfo sti__ = structtypeinfo(TYPE); \
        struct_array__pretty_sbappend((string_builder_ptr), (arr), (count), sti__.layout.size, sti__.fields, sti__.field_count, 0, (indent_token)); \
    } while (0)

#define just_array_pretty_sbappend(TYPE, arr, count, string_builder_ptr) \
    just_array_pretty_sbappend_with(TYPE, (arr), (count), (string_builder_ptr), DEFAULT_INDENT_TOKEN)

// -----

#define just_tostring(TYPE, value_ptr) \
    struct__tostring((value_ptr), (structtypeinfo(TYPE)).fields, (structtypeinfo(TYPE)).field_count)

#define just_pretty_tostring_with(TYPE, value_ptr, indent_token) \
    struct__pretty_tostring((value_ptr), (structtypeinfo(TYPE)).fields, (structtypeinfo(TYPE)).field_count, 0, (indent_token))

#define just_pretty_tostring(TYPE, value_ptr) \
    just_pretty_tostring_with(TYPE, (value_ptr), DEFAULT_INDENT_TOKEN)

#define just_array_tostring(TYPE, arr, count) \
    struct_array__tostring((arr), (count), (structtypeinfo(TYPE)).layout.size, (structtypeinfo(TYPE)).fields, (structtypeinfo(TYPE)).field_count)

#define just_array_pretty_tostring_with(TYPE, arr, count, indent_token) \
    struct_array__pretty_tostring((arr), (count), (structtypeinfo(TYPE)).layout.size, (structtypeinfo(TYPE)).fields, (structtypeinfo(TYPE)).field_count, 0, (indent_token))

#define just_array_pretty_tostring(TYPE, arr, count) \
    just_array_pretty_tostring_with(TYPE, (arr), (count), DEFAULT_INDENT_TOKEN)

// -----

#define just_tostring_in(TYPE, value_ptr, allocator) \
    struct__tostring_in((allocator), (value_ptr), (structtypeinfo(TYPE)).fields, (structtypeinfo(TYPE)).field_count)

#define just_pretty_tostring_in_with(TYPE, value_ptr, allocator, indent_token) \
    struct__pretty_tostring_in((allocator), (value_ptr), (structtypeinfo(TYPE)).fields, (structtypeinfo(TYPE)).field_count, 0, (indent_token))

#define just_pretty_tostring_in(TYPE, value_ptr, allocator) \
    just_pretty_tostring_in_with(TYPE, (value_ptr), (allocator), DEFAULT_INDENT_TOKEN)

#define just_array_tostring_in(TYPE, arr, count, allocator) \
    struct_array__tostring_in((allocator), (arr), (count), (structtypeinfo(TYPE)).layout.size, (structtypeinfo(TYPE)).fields, (structtypeinfo(TYPE)).field_count)

#define just_array_pretty_tostring_in_with(TYPE, arr, count, allocator, indent_token) \
    struct_array__pretty_tostring_in((allocator), (arr), (count), (structtypeinfo(TYPE)).layout.size, (structtypeinfo(TYPE)).fields, (structtypeinfo(TYPE)).field_count, 0, (indent_token))

#define just_array_pretty_tostring_in(TYPE, arr, count, allocator) \
    just_array_pretty_tostring_in_with(TYPE, (arr), (count), (allocator), DEFAULT_INDENT_TOKEN)

// -----

#define ENUM_INVALID(Enum) ENUM_INVALID__##Enum
#define ENUM_COUNT(Enum) ENUM_COUNT__##Enum
#define ENUM_VALID_COUNT(Enum) ENUM_VALID_COUNT__##Enum
#define ENUM_NAME(Enum) ENUM_NAME__##Enum
#define ENUM_VALUE(Enum) ENUM_VALUE__##Enum

#define GET_ENUM_NAME(libname) libname##__gen_enum_name
#define GET_ENUM_VALUE(libname) libname##__gen_enum_value

// -----

/**
 * Old Print Functions
 * Usable by the users of justengine
 * Introspect does not internally use or generate them anymore
 * Usage:
 * __IMPL_____generate_print_functions(TYPE)
 */

#define just0_print(Type) Type##__print0
#define just0_pretty_print(Type) Type##__pretty_print0
#define just0_pretty_print_with(Type) Type##__pretty_print_with0
#define just0_array_print(Type) Type##_array__print0
#define just0_array_pretty_print(Type) Type##_array__pretty_print0
#define just0_array_pretty_print_with(Type) Type##_array__pretty_print_with0

// -----

#define just0_sbappend(Type) Type##__sbappend0
#define just0_pretty_sbappend(Type) Type##__pretty_sbappend0
#define just0_pretty_sbappend_with(Type) Type##__pretty_sbappend_with0
#define just0_array_sbappend(Type) Type##_array__sbappend0
#define just0_array_pretty_sbappend(Type) Type##_array__pretty_sbappend0
#define just0_array_pretty_sbappend_with(Type) Type##_array__pretty_sbappend_with0

#define just0_tostring(Type) Type##__tostring0
#define just0_pretty_tostring(Type) Type##__pretty_tostring0
#define just0_pretty_tostring_with(Type) Type##__pretty_tostring_with0
#define just0_array_tostring(Type) Type##_array__tostring0
#define just0_array_pretty_tostring(Type) Type##_array__pretty_tostring0
#define just0_array_pretty_tostring_with(Type) Type##_array__pretty_tostring_with0

#define just0_tostring_in(Type) Type##__tostring_in0
#define just0_pretty_tostring_in(Type) Type##__pretty_tostring_in0
#define just0_pretty_tostring_in_with(Type) Type##__pretty_tostring_in_with0
#define just0_array_tostring_in(Type) Type##_array__tostring_in0
#define just0_array_pretty_tostring_in(Type) Type##_array__pretty_tostring_in0
#define just0_array_pretty_tostring_in_with(Type) Type##_array__pretty_tostring_in_with0

// -----

#define __IMPL_____generate_print_functions(TYPE) \
    static inline void TYPE##__print(TYPE* var) { \
        struct__print(var, TYPE##__fields, ARRAY_LENGTH(TYPE##__fields)); \
    } \
    static inline void TYPE##__pretty_print_with(TYPE* var, uint32 indent, IndentToken indent_token) { \
        struct__pretty_print(var, TYPE##__fields, ARRAY_LENGTH(TYPE##__fields), indent, indent_token); \
    } \
    static inline void TYPE##__pretty_print(TYPE* var, uint32 indent) { \
        TYPE##__pretty_print_with(var, 0, DEFAULT_INDENT_TOKEN); \
    } \
\
    static inline void TYPE##_array__print(TYPE* var, usize count) { \
        struct_array__print(var, count, sizeof(TYPE), TYPE##__fields, ARRAY_LENGTH(TYPE##__fields)); \
    } \
    static inline void TYPE##_array__pretty_print_with(TYPE* var, usize count, uint32 indent, IndentToken indent_token) { \
        struct_array__pretty_print(var, count, sizeof(TYPE), TYPE##__fields, ARRAY_LENGTH(TYPE##__fields), indent, indent_token); \
    } \
    static inline void TYPE##_array__pretty_print(TYPE* var, usize count, uint32 indent) { \
        TYPE##_array__pretty_print_with(var, count, 0, DEFAULT_INDENT_TOKEN); \
    } \
\
    static inline void TYPE##__print0(char* name, TYPE* var) { \
        if (name) printf("%s: ", name); \
        TYPE##__print(var); \
        printf("\n"); \
    } \
    static inline void TYPE##__pretty_print0(char* name, TYPE* var) { \
        if (name) printf("%s: ", name); \
        TYPE##__pretty_print(var, 0); \
        printf("\n"); \
    } \
    static inline void TYPE##__pretty_print_with0(char* name, TYPE* var, IndentToken indent_token) { \
        if (name) printf("%s: ", name); \
        TYPE##__pretty_print_with(var, 0, indent_token); \
        printf("\n"); \
    } \
\
    static inline void TYPE##_array__print0(char* name, TYPE* var, usize count) { \
        if (name) printf("%s: ", name); \
        TYPE##_array__print(var, count); \
        printf("\n"); \
    } \
    static inline void TYPE##_array__pretty_print0(char* name, TYPE* var, usize count) { \
        if (name) printf("%s: ", name); \
        TYPE##_array__pretty_print(var, count, 0); \
        printf("\n"); \
    } \
    static inline void TYPE##_array__pretty_print_with0(char* name, TYPE* var, usize count, IndentToken indent_token) { \
        if (name) printf("%s: ", name); \
        TYPE##_array__pretty_print_with(var, count, 0, indent_token); \
        printf("\n"); \
    } \
\
\
\
    static inline void TYPE##__sbappend(StringBuilder* sb, TYPE* var) { \
        struct__sbappend(sb, var, TYPE##__fields, ARRAY_LENGTH(TYPE##__fields)); \
    } \
    static inline void TYPE##__pretty_sbappend_with(StringBuilder* sb, TYPE* var, uint32 indent, IndentToken indent_token) { \
        struct__pretty_sbappend(sb, var, TYPE##__fields, ARRAY_LENGTH(TYPE##__fields), indent, indent_token); \
    } \
    static inline void TYPE##__pretty_sbappend(StringBuilder* sb, TYPE* var, uint32 indent) { \
        TYPE##__pretty_sbappend_with(sb, var, 0, DEFAULT_INDENT_TOKEN); \
    } \
\
    static inline void TYPE##_array__sbappend(StringBuilder* sb, TYPE* var, usize count) { \
        struct_array__sbappend(sb, var, count, sizeof(TYPE), TYPE##__fields, ARRAY_LENGTH(TYPE##__fields)); \
    } \
    static inline void TYPE##_array__pretty_sbappend_with(StringBuilder* sb, TYPE* var, usize count, uint32 indent, IndentToken indent_token) { \
        struct_array__pretty_sbappend(sb, var, count, sizeof(TYPE), TYPE##__fields, ARRAY_LENGTH(TYPE##__fields), indent, indent_token); \
    } \
    static inline void TYPE##_array__pretty_sbappend(StringBuilder* sb, TYPE* var, usize count, uint32 indent) { \
        TYPE##_array__pretty_sbappend_with(sb, var, count, 0, DEFAULT_INDENT_TOKEN); \
    } \
\
    static inline void TYPE##__sbappend0(StringBuilder* sb, char* name, TYPE* var) { \
        if (name) string_builder_append_format(sb, "%s: ", name); \
        TYPE##__sbappend(sb, var); \
        string_builder_append_cstr(sb, "\n"); \
    } \
    static inline void TYPE##__pretty_sbappend0(StringBuilder* sb, char* name, TYPE* var) { \
        if (name) string_builder_append_format(sb, "%s: ", name); \
        TYPE##__pretty_sbappend(sb, var, 0); \
        string_builder_append_cstr(sb, "\n"); \
    } \
    static inline void TYPE##__pretty_sbappend_with0(StringBuilder* sb, char* name, TYPE* var, IndentToken indent_token) { \
        if (name) string_builder_append_format(sb, "%s: ", name); \
        TYPE##__pretty_sbappend_with(sb, var, 0, indent_token); \
        string_builder_append_cstr(sb, "\n"); \
    } \
\
    static inline void TYPE##_array__sbappend0(StringBuilder* sb, char* name, TYPE* var, usize count) { \
        if (name) string_builder_append_format(sb, "%s: ", name); \
        TYPE##_array__sbappend(sb, var, count); \
        string_builder_append_cstr(sb, "\n"); \
    } \
    static inline void TYPE##_array__pretty_sbappend0(StringBuilder* sb, char* name, TYPE* var, usize count) { \
        if (name) string_builder_append_format(sb, "%s: ", name); \
        TYPE##_array__pretty_sbappend(sb, var, count, 0); \
        string_builder_append_cstr(sb, "\n"); \
    } \
    static inline void TYPE##_array__pretty_sbappend_with0(StringBuilder* sb, char* name, TYPE* var, usize count, IndentToken indent_token) { \
        if (name) string_builder_append_format(sb, "%s: ", name); \
        TYPE##_array__pretty_sbappend_with(sb, var, count, 0, indent_token); \
        string_builder_append_cstr(sb, "\n"); \
    } \
\
\
\
    static inline String TYPE##__tostring0(char* name, TYPE* var) { \
        StringBuilder sb_var = string_builder_new(); \
        StringBuilder* sb = &sb_var; \
        if (name) string_builder_append_format(sb, "%s: ", name); \
        TYPE##__sbappend(sb, var); \
        string_builder_append_cstr(sb, "\n"); \
        return build_string(sb); \
    } \
    static inline String TYPE##__pretty_tostring0(char* name, TYPE* var) { \
        StringBuilder sb_var = string_builder_new(); \
        StringBuilder* sb = &sb_var; \
        if (name) string_builder_append_format(sb, "%s: ", name); \
        TYPE##__pretty_sbappend(sb, var, 0); \
        string_builder_append_cstr(sb, "\n"); \
        return build_string(sb); \
    } \
    static inline String TYPE##__pretty_tostring_with0(char* name, TYPE* var, IndentToken indent_token) { \
        StringBuilder sb_var = string_builder_new(); \
        StringBuilder* sb = &sb_var; \
        if (name) string_builder_append_format(sb, "%s: ", name); \
        TYPE##__pretty_sbappend_with(sb, var, 0, indent_token); \
        string_builder_append_cstr(sb, "\n"); \
        return build_string(sb); \
    } \
\
    static inline String TYPE##_array__tostring0(char* name, TYPE* var, usize count) { \
        StringBuilder sb_var = string_builder_new(); \
        StringBuilder* sb = &sb_var; \
        if (name) string_builder_append_format(sb, "%s: ", name); \
        TYPE##_array__sbappend(sb, var, count); \
        string_builder_append_cstr(sb, "\n"); \
        return build_string(sb); \
    } \
    static inline String TYPE##_array__pretty_tostring0(char* name, TYPE* var, usize count) { \
        StringBuilder sb_var = string_builder_new(); \
        StringBuilder* sb = &sb_var; \
        if (name) string_builder_append_format(sb, "%s: ", name); \
        TYPE##_array__pretty_sbappend(sb, var, count, 0); \
        string_builder_append_cstr(sb, "\n"); \
        return build_string(sb); \
    } \
    static inline String TYPE##_array__pretty_tostring_with0(char* name, TYPE* var, usize count, IndentToken indent_token) { \
        StringBuilder sb_var = string_builder_new(); \
        StringBuilder* sb = &sb_var; \
        if (name) string_builder_append_format(sb, "%s: ", name); \
        TYPE##_array__pretty_sbappend_with(sb, var, count, 0, indent_token); \
        string_builder_append_cstr(sb, "\n"); \
        return build_string(sb); \
    } \
\
\
\
    static inline String TYPE##__tostring_in0(Allocator allocator, char* name, TYPE* var) { \
        StringBuilder sb_var = string_builder_new_in(allocator); \
        StringBuilder* sb = &sb_var; \
        if (name) string_builder_append_format(sb, "%s: ", name); \
        TYPE##__sbappend(sb, var); \
        string_builder_append_cstr(sb, "\n"); \
        return build_string(sb); \
    } \
    static inline String TYPE##__pretty_tostring_in0(Allocator allocator, char* name, TYPE* var) { \
        StringBuilder sb_var = string_builder_new_in(allocator); \
        StringBuilder* sb = &sb_var; \
        if (name) string_builder_append_format(sb, "%s: ", name); \
        TYPE##__pretty_sbappend(sb, var, 0); \
        string_builder_append_cstr(sb, "\n"); \
        return build_string(sb); \
    } \
    static inline String TYPE##__pretty_tostring_in_with0(Allocator allocator, char* name, TYPE* var, IndentToken indent_token) { \
        StringBuilder sb_var = string_builder_new_in(allocator); \
        StringBuilder* sb = &sb_var; \
        if (name) string_builder_append_format(sb, "%s: ", name); \
        TYPE##__pretty_sbappend_with(sb, var, 0, indent_token); \
        string_builder_append_cstr(sb, "\n"); \
        return build_string(sb); \
    } \
\
    static inline String TYPE##_array__tostring_in0(Allocator allocator, char* name, TYPE* var, usize count) { \
        StringBuilder sb_var = string_builder_new_in(allocator); \
        StringBuilder* sb = &sb_var; \
        if (name) string_builder_append_format(sb, "%s: ", name); \
        TYPE##_array__sbappend(sb, var, count); \
        string_builder_append_cstr(sb, "\n"); \
        return build_string(sb); \
    } \
    static inline String TYPE##_array__pretty_tostring_in0(Allocator allocator, char* name, TYPE* var, usize count) { \
        StringBuilder sb_var = string_builder_new_in(allocator); \
        StringBuilder* sb = &sb_var; \
        if (name) string_builder_append_format(sb, "%s: ", name); \
        TYPE##_array__pretty_sbappend(sb, var, count, 0); \
        string_builder_append_cstr(sb, "\n"); \
        return build_string(sb); \
    } \
    static inline String TYPE##_array__pretty_tostring_in_with0(Allocator allocator, char* name, TYPE* var, usize count, IndentToken indent_token) { \
        StringBuilder sb_var = string_builder_new_in(allocator); \
        StringBuilder* sb = &sb_var; \
        if (name) string_builder_append_format(sb, "%s: ", name); \
        TYPE##_array__pretty_sbappend_with(sb, var, count, 0, indent_token); \
        string_builder_append_cstr(sb, "\n"); \
        return build_string(sb); \
    } \
\
\
\
    typedef enum { TYPE##__VARIANT__IMPL_____generate_print_functions = 0 } TYPE##__IMPL_____generate_print_functions

// -----

#endif // __HEADER_INTROSPECT_INTROSPECT_OUT
