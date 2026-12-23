#include "justengine.h"


FieldInfo URectSize__fields[2];
FieldInfo StepTimer__fields[4];
FieldInfo SpriteSheetAnimationState__fields[10];
FieldInfo AllocatorFns__fields[3];
FieldInfo Allocator__fields[2];
FieldInfo String__fields[4];
FieldInfo StringView__fields[2];
FieldInfo StringPair__fields[2];
FieldInfo StringViewPair__fields[2];
FieldInfo StringList__fields[3];
FieldInfo StringViewList__fields[3];
FieldInfo AABBCollider__fields[4];
FieldInfo AABBColliderSet__fields[4];
FieldInfo JustClay_PointerState__fields[7];

StructTypeInfo StructTypeInfo__URectSize;
StructTypeInfo StructTypeInfo__StepTimer;
StructTypeInfo StructTypeInfo__SpriteSheetAnimationState;
StructTypeInfo StructTypeInfo__AllocatorFns;
StructTypeInfo StructTypeInfo__Allocator;
StructTypeInfo StructTypeInfo__String;
StructTypeInfo StructTypeInfo__StringView;
StructTypeInfo StructTypeInfo__StringPair;
StructTypeInfo StructTypeInfo__StringViewPair;
StructTypeInfo StructTypeInfo__StringList;
StructTypeInfo StructTypeInfo__StringViewList;
StructTypeInfo StructTypeInfo__AABBCollider;
StructTypeInfo StructTypeInfo__AABBColliderSet;
StructTypeInfo StructTypeInfo__JustClay_PointerState;

bool justengine__get_structtypeinfo(char* typename, StructTypeInfo* set_type_info);


#define ENUM_VALID_COUNT__Type 17
#define ENUM_COUNT__Type 17
const char* ENUM_NAME__Type(uint32 val);
uint32 ENUM_VALUE__Type(char* name);


bool justengine__get_enum_name(char* typename, uint32 val, char** set_name);
bool justengine__get_enum_value(char* typename, char* name, uint32* set_val);


FieldInfo URectSize__union_0__variants[] = {
	{
		.type = TYPE_uint32, .typename = "uint32", .fieldname = "width",
		.layout = { .size = 4, .alignment = 4 }, .offset = 0,
	},
	{
		.type = TYPE_uint32, .typename = "uint32", .fieldname = "x",
		.layout = { .size = 4, .alignment = 4 }, .offset = 0,
	},
};

FieldInfo URectSize__union_1__variants[] = {
	{
		.type = TYPE_uint32, .typename = "uint32", .fieldname = "height",
		.layout = { .size = 4, .alignment = 4 }, .offset = 0,
	},
	{
		.type = TYPE_uint32, .typename = "uint32", .fieldname = "y",
		.layout = { .size = 4, .alignment = 4 }, .offset = 0,
	},
};

FieldInfo URectSize__fields[] = {
	{
		.type = TYPE_union, .typename = "union { uint32 width; uint32 x; }", .fieldname = "width",
		.layout = { .size = 4, .alignment = 4 }, .offset = 0,
		.is_named_union = false, .union_name = NULL, .union_header_variant = 0,
		.variant_count = ARRAY_LENGTH(URectSize__union_0__variants), .variants = URectSize__union_0__variants,
	},
	{
		.type = TYPE_union, .typename = "union { uint32 height; uint32 y; }", .fieldname = "height",
		.layout = { .size = 4, .alignment = 4 }, .offset = 4,
		.is_named_union = false, .union_name = NULL, .union_header_variant = 0,
		.variant_count = ARRAY_LENGTH(URectSize__union_1__variants), .variants = URectSize__union_1__variants,
	},
};

FieldInfo StepTimer__fields[] = {
	{
		.type = TYPE_uint32, .typename = "TimerMode", .fieldname = "mode",
		.layout = { .size = 4, .alignment = 4 }, .offset = 0,
	},
	{
		.type = TYPE_uint32, .typename = "uint32", .fieldname = "step_count",
		.layout = { .size = 4, .alignment = 4 }, .offset = 4,
	},
	{
		.type = TYPE_uint32, .typename = "uint32", .fieldname = "current_step",
		.layout = { .size = 4, .alignment = 4 }, .offset = 8,
	},
	{
		.type = TYPE_bool, .typename = "bool", .fieldname = "finished",
		.layout = { .size = 1, .alignment = 1 }, .offset = 12,
	},
};

FieldInfo SpriteSheetAnimationState__fields[] = {
	{
		.type = TYPE_struct, .typename = "URectSize", .fieldname = "texture_offset",
		.layout = { .size = 8, .alignment = 4 }, .offset = 0,
		.struct_type_info = &StructTypeInfo__URectSize, .field_count = ARRAY_LENGTH(URectSize__fields), .fields = URectSize__fields,
	},
	{
		.type = TYPE_struct, .typename = "URectSize", .fieldname = "sprite_size",
		.layout = { .size = 8, .alignment = 4 }, .offset = 8,
		.struct_type_info = &StructTypeInfo__URectSize, .field_count = ARRAY_LENGTH(URectSize__fields), .fields = URectSize__fields,
	},
	{
		.type = TYPE_uint32, .typename = "uint32", .fieldname = "rows",
		.layout = { .size = 4, .alignment = 4 }, .offset = 16,
	},
	{
		.type = TYPE_uint32, .typename = "uint32", .fieldname = "cols",
		.layout = { .size = 4, .alignment = 4 }, .offset = 20,
	},
	{
		.type = TYPE_uint32, .typename = "uint32", .fieldname = "frame_count",
		.layout = { .size = 4, .alignment = 4 }, .offset = 24,
	},
	{
		.type = TYPE_bool, .typename = "bool", .fieldname = "move_back",
		.layout = { .size = 1, .alignment = 1 }, .offset = 28,
	},
	{
		.type = TYPE_struct, .typename = "StepTimer", .fieldname = "timer",
		.layout = { .size = 16, .alignment = 4 }, .offset = 32,
		.struct_type_info = &StructTypeInfo__StepTimer, .field_count = ARRAY_LENGTH(StepTimer__fields), .fields = StepTimer__fields,
	},
	{
		.type = TYPE_struct, .typename = "StepTimer", .fieldname = "timers",
		.layout = { .size = 8, .alignment = 8 }, .offset = 48,
		.is_ptr = true, .ptr_depth = 1,
		.struct_type_info = &StructTypeInfo__StepTimer, .field_count = ARRAY_LENGTH(StepTimer__fields), .fields = StepTimer__fields,
	},
	{
		.type = TYPE_uint32, .typename = "uint32", .fieldname = "current_frame",
		.layout = { .size = 4, .alignment = 4 }, .offset = 56,
	},
	{
		.type = TYPE_bool, .typename = "bool", .fieldname = "finished",
		.layout = { .size = 1, .alignment = 1 }, .offset = 60,
	},
};

FieldInfo AllocatorFns__fields[] = {
	{
		.type = TYPE_usize, .typename = "AllocFn", .fieldname = "alloc_fn",
		.layout = { .size = 8, .alignment = 8 }, .offset = 0,
	},
	{
		.type = TYPE_usize, .typename = "ReallocFn", .fieldname = "realloc_fn",
		.layout = { .size = 8, .alignment = 8 }, .offset = 8,
	},
	{
		.type = TYPE_usize, .typename = "FreeFn", .fieldname = "free_fn",
		.layout = { .size = 8, .alignment = 8 }, .offset = 16,
	},
};

FieldInfo Allocator__fields[] = {
	{
		.type = TYPE_void, .typename = "void", .fieldname = "data",
		.layout = { .size = 8, .alignment = 8 }, .offset = 0,
		.is_ptr = true, .ptr_depth = 1,
	},
	{
		.type = TYPE_struct, .typename = "AllocatorFns", .fieldname = "vtable_ptr",
		.layout = { .size = 8, .alignment = 8 }, .offset = 8,
		.is_ptr = true, .ptr_depth = 1,
		.struct_type_info = &StructTypeInfo__AllocatorFns, .field_count = ARRAY_LENGTH(AllocatorFns__fields), .fields = AllocatorFns__fields,
	},
};

FieldInfo String__union_0__variants[] = {
	{
		.type = TYPE_char, .typename = "char", .fieldname = "str",
		.layout = { .size = 8, .alignment = 8 }, .offset = 0,
		.is_ptr = true, .ptr_depth = 1,
		.is_string = true, .count_field_offset = 16,
	},
	{
		.type = TYPE_char, .typename = "char", .fieldname = "cstr",
		.layout = { .size = 8, .alignment = 8 }, .offset = 0,
		.is_ptr = true, .ptr_depth = 1,
		.is_string = true, .count_field_offset = 16,
	},
};

FieldInfo String__fields[] = {
	{
		.type = TYPE_struct, .typename = "Allocator", .fieldname = "allocator",
		.layout = { .size = 16, .alignment = 8 }, .offset = 0,
		.ignore = true,
		.struct_type_info = &StructTypeInfo__Allocator, .field_count = ARRAY_LENGTH(Allocator__fields), .fields = Allocator__fields,
	},
	{
		.type = TYPE_usize, .typename = "usize", .fieldname = "count",
		.layout = { .size = 8, .alignment = 8 }, .offset = 16,
	},
	{
		.type = TYPE_usize, .typename = "usize", .fieldname = "capacity",
		.layout = { .size = 8, .alignment = 8 }, .offset = 24,
	},
	{
		.type = TYPE_union, .typename = "union { char* str _mode_string__just_to_make_sure_no_token_overlap__(count); char* cstr _mode_string__just_to_make_sure_no_token_overlap__(count); }", .fieldname = "str",
		.layout = { .size = 8, .alignment = 8 }, .offset = 32,
		.is_named_union = false, .union_name = NULL, .union_header_variant = 0,
		.variant_count = ARRAY_LENGTH(String__union_0__variants), .variants = String__union_0__variants,
	},
};

FieldInfo StringView__fields[] = {
	{
		.type = TYPE_usize, .typename = "usize", .fieldname = "count",
		.layout = { .size = 8, .alignment = 8 }, .offset = 0,
	},
	{
		.type = TYPE_char, .typename = "char", .fieldname = "str",
		.layout = { .size = 8, .alignment = 8 }, .offset = 8,
		.is_ptr = true, .ptr_depth = 1,
		.is_string = true, .count_field_offset = 0,
	},
};

FieldInfo StringPair__fields[] = {
	{
		.type = TYPE_struct, .typename = "String", .fieldname = "first",
		.layout = { .size = 40, .alignment = 8 }, .offset = 0,
		.struct_type_info = &StructTypeInfo__String, .field_count = ARRAY_LENGTH(String__fields), .fields = String__fields,
	},
	{
		.type = TYPE_struct, .typename = "String", .fieldname = "second",
		.layout = { .size = 40, .alignment = 8 }, .offset = 40,
		.struct_type_info = &StructTypeInfo__String, .field_count = ARRAY_LENGTH(String__fields), .fields = String__fields,
	},
};

FieldInfo StringViewPair__fields[] = {
	{
		.type = TYPE_struct, .typename = "StringView", .fieldname = "first",
		.layout = { .size = 16, .alignment = 8 }, .offset = 0,
		.struct_type_info = &StructTypeInfo__StringView, .field_count = ARRAY_LENGTH(StringView__fields), .fields = StringView__fields,
	},
	{
		.type = TYPE_struct, .typename = "StringView", .fieldname = "second",
		.layout = { .size = 16, .alignment = 8 }, .offset = 16,
		.struct_type_info = &StructTypeInfo__StringView, .field_count = ARRAY_LENGTH(StringView__fields), .fields = StringView__fields,
	},
};

FieldInfo StringList__fields[] = {
	{
		.type = TYPE_usize, .typename = "usize", .fieldname = "count",
		.layout = { .size = 8, .alignment = 8 }, .offset = 0,
	},
	{
		.type = TYPE_usize, .typename = "usize", .fieldname = "capacity",
		.layout = { .size = 8, .alignment = 8 }, .offset = 8,
	},
	{
		.type = TYPE_struct, .typename = "String", .fieldname = "items",
		.layout = { .size = 8, .alignment = 8 }, .offset = 16,
		.is_ptr = true, .ptr_depth = 1,
		.is_dynarray = true, .count_field_offset = 0,
		.struct_type_info = &StructTypeInfo__String, .field_count = ARRAY_LENGTH(String__fields), .fields = String__fields,
	},
};

FieldInfo StringViewList__fields[] = {
	{
		.type = TYPE_usize, .typename = "usize", .fieldname = "count",
		.layout = { .size = 8, .alignment = 8 }, .offset = 0,
	},
	{
		.type = TYPE_usize, .typename = "usize", .fieldname = "capacity",
		.layout = { .size = 8, .alignment = 8 }, .offset = 8,
	},
	{
		.type = TYPE_struct, .typename = "StringView", .fieldname = "items",
		.layout = { .size = 8, .alignment = 8 }, .offset = 16,
		.is_ptr = true, .ptr_depth = 1,
		.is_dynarray = true, .count_field_offset = 0,
		.struct_type_info = &StructTypeInfo__StringView, .field_count = ARRAY_LENGTH(StringView__fields), .fields = StringView__fields,
	},
};

FieldInfo AABBCollider__fields[] = {
	{
		.type = TYPE_float32, .typename = "float32", .fieldname = "x_left",
		.layout = { .size = 4, .alignment = 4 }, .offset = 0,
	},
	{
		.type = TYPE_float32, .typename = "float32", .fieldname = "x_right",
		.layout = { .size = 4, .alignment = 4 }, .offset = 4,
	},
	{
		.type = TYPE_float32, .typename = "float32", .fieldname = "y_top",
		.layout = { .size = 4, .alignment = 4 }, .offset = 8,
	},
	{
		.type = TYPE_float32, .typename = "float32", .fieldname = "y_bottom",
		.layout = { .size = 4, .alignment = 4 }, .offset = 12,
	},
};

FieldInfo AABBColliderSet__fields[] = {
	{
		.type = TYPE_usize, .typename = "usize", .fieldname = "count",
		.layout = { .size = 8, .alignment = 8 }, .offset = 0,
	},
	{
		.type = TYPE_usize, .typename = "usize", .fieldname = "capacity",
		.layout = { .size = 8, .alignment = 8 }, .offset = 8,
	},
	{
		.type = TYPE_struct, .typename = "AABBCollider", .fieldname = "bounding_box",
		.layout = { .size = 16, .alignment = 4 }, .offset = 16,
		.struct_type_info = &StructTypeInfo__AABBCollider, .field_count = ARRAY_LENGTH(AABBCollider__fields), .fields = AABBCollider__fields,
	},
	{
		.type = TYPE_struct, .typename = "AABBCollider", .fieldname = "colliders",
		.layout = { .size = 8, .alignment = 8 }, .offset = 32,
		.is_ptr = true, .ptr_depth = 1,
		.is_dynarray = true, .count_field_offset = 0,
		.struct_type_info = &StructTypeInfo__AABBCollider, .field_count = ARRAY_LENGTH(AABBCollider__fields), .fields = AABBCollider__fields,
	},
};

FieldInfo JustClay_PointerState__fields[] = {
	{
		.type = TYPE_bool, .typename = "bool", .fieldname = "on_hover",
		.layout = { .size = 1, .alignment = 1 }, .offset = 0,
	},
	{
		.type = TYPE_bool, .typename = "bool", .fieldname = "on_press",
		.layout = { .size = 1, .alignment = 1 }, .offset = 1,
	},
	{
		.type = TYPE_bool, .typename = "bool", .fieldname = "just_begin_hover",
		.layout = { .size = 1, .alignment = 1 }, .offset = 2,
	},
	{
		.type = TYPE_bool, .typename = "bool", .fieldname = "just_end_hover",
		.layout = { .size = 1, .alignment = 1 }, .offset = 3,
	},
	{
		.type = TYPE_bool, .typename = "bool", .fieldname = "just_pressed",
		.layout = { .size = 1, .alignment = 1 }, .offset = 4,
	},
	{
		.type = TYPE_bool, .typename = "bool", .fieldname = "just_released",
		.layout = { .size = 1, .alignment = 1 }, .offset = 5,
	},
	{
		.type = TYPE_bool, .typename = "bool", .fieldname = "just_clicked",
		.layout = { .size = 1, .alignment = 1 }, .offset = 6,
	},
};


StructTypeInfo StructTypeInfo__URectSize = {
	.typename = "URectSize",
	.layout = { .size = 8, .alignment = 4 },
	.field_count = ARRAY_LENGTH(URectSize__fields),
	.fields = URectSize__fields,
};

StructTypeInfo StructTypeInfo__StepTimer = {
	.typename = "StepTimer",
	.layout = { .size = 16, .alignment = 4 },
	.field_count = ARRAY_LENGTH(StepTimer__fields),
	.fields = StepTimer__fields,
};

StructTypeInfo StructTypeInfo__SpriteSheetAnimationState = {
	.typename = "SpriteSheetAnimationState",
	.layout = { .size = 64, .alignment = 8 },
	.field_count = ARRAY_LENGTH(SpriteSheetAnimationState__fields),
	.fields = SpriteSheetAnimationState__fields,
};

StructTypeInfo StructTypeInfo__AllocatorFns = {
	.typename = "AllocatorFns",
	.layout = { .size = 24, .alignment = 8 },
	.field_count = ARRAY_LENGTH(AllocatorFns__fields),
	.fields = AllocatorFns__fields,
};

StructTypeInfo StructTypeInfo__Allocator = {
	.typename = "Allocator",
	.layout = { .size = 16, .alignment = 8 },
	.field_count = ARRAY_LENGTH(Allocator__fields),
	.fields = Allocator__fields,
};

StructTypeInfo StructTypeInfo__String = {
	.typename = "String",
	.layout = { .size = 40, .alignment = 8 },
	.field_count = ARRAY_LENGTH(String__fields),
	.fields = String__fields,
};

StructTypeInfo StructTypeInfo__StringView = {
	.typename = "StringView",
	.layout = { .size = 16, .alignment = 8 },
	.field_count = ARRAY_LENGTH(StringView__fields),
	.fields = StringView__fields,
};

StructTypeInfo StructTypeInfo__StringPair = {
	.typename = "StringPair",
	.layout = { .size = 80, .alignment = 8 },
	.field_count = ARRAY_LENGTH(StringPair__fields),
	.fields = StringPair__fields,
};

StructTypeInfo StructTypeInfo__StringViewPair = {
	.typename = "StringViewPair",
	.layout = { .size = 32, .alignment = 8 },
	.field_count = ARRAY_LENGTH(StringViewPair__fields),
	.fields = StringViewPair__fields,
};

StructTypeInfo StructTypeInfo__StringList = {
	.typename = "StringList",
	.layout = { .size = 24, .alignment = 8 },
	.field_count = ARRAY_LENGTH(StringList__fields),
	.fields = StringList__fields,
};

StructTypeInfo StructTypeInfo__StringViewList = {
	.typename = "StringViewList",
	.layout = { .size = 24, .alignment = 8 },
	.field_count = ARRAY_LENGTH(StringViewList__fields),
	.fields = StringViewList__fields,
};

StructTypeInfo StructTypeInfo__AABBCollider = {
	.typename = "AABBCollider",
	.layout = { .size = 16, .alignment = 4 },
	.field_count = ARRAY_LENGTH(AABBCollider__fields),
	.fields = AABBCollider__fields,
};

StructTypeInfo StructTypeInfo__AABBColliderSet = {
	.typename = "AABBColliderSet",
	.layout = { .size = 40, .alignment = 8 },
	.field_count = ARRAY_LENGTH(AABBColliderSet__fields),
	.fields = AABBColliderSet__fields,
};

StructTypeInfo StructTypeInfo__JustClay_PointerState = {
	.typename = "JustClay_PointerState",
	.layout = { .size = 7, .alignment = 1 },
	.field_count = ARRAY_LENGTH(JustClay_PointerState__fields),
	.fields = JustClay_PointerState__fields,
};


bool justengine__get_structtypeinfo(char* typename, StructTypeInfo* set_type_info) {
	if (cstr_equals(typename, "URectSize")) { *set_type_info = structtypeinfo(URectSize); return true; }
	if (cstr_equals(typename, "StepTimer")) { *set_type_info = structtypeinfo(StepTimer); return true; }
	if (cstr_equals(typename, "SpriteSheetAnimationState")) { *set_type_info = structtypeinfo(SpriteSheetAnimationState); return true; }
	if (cstr_equals(typename, "AllocatorFns")) { *set_type_info = structtypeinfo(AllocatorFns); return true; }
	if (cstr_equals(typename, "Allocator")) { *set_type_info = structtypeinfo(Allocator); return true; }
	if (cstr_equals(typename, "String")) { *set_type_info = structtypeinfo(String); return true; }
	if (cstr_equals(typename, "StringView")) { *set_type_info = structtypeinfo(StringView); return true; }
	if (cstr_equals(typename, "StringPair")) { *set_type_info = structtypeinfo(StringPair); return true; }
	if (cstr_equals(typename, "StringViewPair")) { *set_type_info = structtypeinfo(StringViewPair); return true; }
	if (cstr_equals(typename, "StringList")) { *set_type_info = structtypeinfo(StringList); return true; }
	if (cstr_equals(typename, "StringViewList")) { *set_type_info = structtypeinfo(StringViewList); return true; }
	if (cstr_equals(typename, "AABBCollider")) { *set_type_info = structtypeinfo(AABBCollider); return true; }
	if (cstr_equals(typename, "AABBColliderSet")) { *set_type_info = structtypeinfo(AABBColliderSet); return true; }
	if (cstr_equals(typename, "JustClay_PointerState")) { *set_type_info = structtypeinfo(JustClay_PointerState); return true; }
	return false;
}


typedef enum {
	IntrospectProxy__TYPE_void,
	IntrospectProxy__TYPE_char,
	IntrospectProxy__TYPE_byte,
	IntrospectProxy__TYPE_bool,
	IntrospectProxy__TYPE_uint8,
	IntrospectProxy__TYPE_uint16,
	IntrospectProxy__TYPE_uint32,
	IntrospectProxy__TYPE_uint64,
	IntrospectProxy__TYPE_int8,
	IntrospectProxy__TYPE_int16,
	IntrospectProxy__TYPE_int32,
	IntrospectProxy__TYPE_int64,
	IntrospectProxy__TYPE_usize,
	IntrospectProxy__TYPE_float32,
	IntrospectProxy__TYPE_float64,
	IntrospectProxy__TYPE_struct,
	IntrospectProxy__TYPE_union,
} IntrospectProxy__Type;

const char* ENUM_NAME__Type(uint32 val) {
	switch (val) {
		case IntrospectProxy__TYPE_void: return "TYPE_void";
		case IntrospectProxy__TYPE_char: return "TYPE_char";
		case IntrospectProxy__TYPE_byte: return "TYPE_byte";
		case IntrospectProxy__TYPE_bool: return "TYPE_bool";
		case IntrospectProxy__TYPE_uint8: return "TYPE_uint8";
		case IntrospectProxy__TYPE_uint16: return "TYPE_uint16";
		case IntrospectProxy__TYPE_uint32: return "TYPE_uint32";
		case IntrospectProxy__TYPE_uint64: return "TYPE_uint64";
		case IntrospectProxy__TYPE_int8: return "TYPE_int8";
		case IntrospectProxy__TYPE_int16: return "TYPE_int16";
		case IntrospectProxy__TYPE_int32: return "TYPE_int32";
		case IntrospectProxy__TYPE_int64: return "TYPE_int64";
		case IntrospectProxy__TYPE_usize: return "TYPE_usize";
		case IntrospectProxy__TYPE_float32: return "TYPE_float32";
		case IntrospectProxy__TYPE_float64: return "TYPE_float64";
		case IntrospectProxy__TYPE_struct: return "TYPE_struct";
		case IntrospectProxy__TYPE_union: return "TYPE_union";
		default: PANIC("[Type] Unknown Enum Value: %d\n", val);
	}
}
uint32 ENUM_VALUE__Type(char* name) {
	if (cstr_equals(name, "TYPE_void")) return IntrospectProxy__TYPE_void;
	if (cstr_equals(name, "TYPE_char")) return IntrospectProxy__TYPE_char;
	if (cstr_equals(name, "TYPE_byte")) return IntrospectProxy__TYPE_byte;
	if (cstr_equals(name, "TYPE_bool")) return IntrospectProxy__TYPE_bool;
	if (cstr_equals(name, "TYPE_uint8")) return IntrospectProxy__TYPE_uint8;
	if (cstr_equals(name, "TYPE_uint16")) return IntrospectProxy__TYPE_uint16;
	if (cstr_equals(name, "TYPE_uint32")) return IntrospectProxy__TYPE_uint32;
	if (cstr_equals(name, "TYPE_uint64")) return IntrospectProxy__TYPE_uint64;
	if (cstr_equals(name, "TYPE_int8")) return IntrospectProxy__TYPE_int8;
	if (cstr_equals(name, "TYPE_int16")) return IntrospectProxy__TYPE_int16;
	if (cstr_equals(name, "TYPE_int32")) return IntrospectProxy__TYPE_int32;
	if (cstr_equals(name, "TYPE_int64")) return IntrospectProxy__TYPE_int64;
	if (cstr_equals(name, "TYPE_usize")) return IntrospectProxy__TYPE_usize;
	if (cstr_equals(name, "TYPE_float32")) return IntrospectProxy__TYPE_float32;
	if (cstr_equals(name, "TYPE_float64")) return IntrospectProxy__TYPE_float64;
	if (cstr_equals(name, "TYPE_struct")) return IntrospectProxy__TYPE_struct;
	if (cstr_equals(name, "TYPE_union")) return IntrospectProxy__TYPE_union;
	PANIC("[Type] Unknown Enum Name: %s\n", name);
}


bool justengine__get_enum_name(char* typename, uint32 val, char** set_name) {
	if (cstr_equals(typename, "Type")) { *set_name = (char*)ENUM_NAME(Type)(val); return true; }
	return false;
}

bool justengine__get_enum_value(char* typename, char* name, uint32* set_val) {
	if (cstr_equals(typename, "Type")) { *set_val = ENUM_VALUE(Type)(name); return true; }
	return false;
}


