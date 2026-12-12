#pragma once

#ifndef PRE_INTROSPECT_PASS

#include "justengine.h"

static FieldInfo URectSize__fields[2];
static FieldInfo StepTimer__fields[4];
static FieldInfo SpriteSheetAnimationState__fields[9];
static FieldInfo AABBCollider__fields[4];
static FieldInfo AABBColliderSet__fields[4];
static FieldInfo JustClay_PointerState__fields[7];

static FieldInfo URectSize__union_0__variants[] = {
	{
		.type = TYPE_uint32, .typename = "uint32", .fieldname = "width",
		.layout = { .size = 4, .alignment = 4 }, .offset = 0,
	},
	{
		.type = TYPE_uint32, .typename = "uint32", .fieldname = "x",
		.layout = { .size = 4, .alignment = 4 }, .offset = 0,
	},
};

static FieldInfo URectSize__union_1__variants[] = {
	{
		.type = TYPE_uint32, .typename = "uint32", .fieldname = "height",
		.layout = { .size = 4, .alignment = 4 }, .offset = 0,
	},
	{
		.type = TYPE_uint32, .typename = "uint32", .fieldname = "y",
		.layout = { .size = 4, .alignment = 4 }, .offset = 0,
	},
};

static FieldInfo URectSize__fields[] = {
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

static FieldInfo StepTimer__fields[] = {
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
		.type = TYPE_bool, .typename = "_Bool", .fieldname = "finished",
		.layout = { .size = 1, .alignment = 1 }, .offset = 12,
	},
};

static FieldInfo SpriteSheetAnimationState__fields[] = {
	{
		.type = TYPE_struct, .typename = "URectSize", .fieldname = "texture_offset",
		.layout = { .size = 8, .alignment = 4 }, .offset = 0,
		.field_count = ARRAY_LENGTH(URectSize__fields), .fields = URectSize__fields,
	},
	{
		.type = TYPE_struct, .typename = "URectSize", .fieldname = "sprite_size",
		.layout = { .size = 8, .alignment = 4 }, .offset = 8,
		.field_count = ARRAY_LENGTH(URectSize__fields), .fields = URectSize__fields,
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
		.type = TYPE_bool, .typename = "_Bool", .fieldname = "move_back",
		.layout = { .size = 1, .alignment = 1 }, .offset = 28,
	},
	{
		.type = TYPE_struct, .typename = "StepTimer", .fieldname = "timer",
		.layout = { .size = 16, .alignment = 4 }, .offset = 32,
		.field_count = ARRAY_LENGTH(StepTimer__fields), .fields = StepTimer__fields,
	},
	{
		.type = TYPE_uint32, .typename = "uint32", .fieldname = "current_frame",
		.layout = { .size = 4, .alignment = 4 }, .offset = 48,
	},
	{
		.type = TYPE_bool, .typename = "_Bool", .fieldname = "finished",
		.layout = { .size = 1, .alignment = 1 }, .offset = 52,
	},
};

static FieldInfo AABBCollider__fields[] = {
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

static FieldInfo AABBColliderSet__fields[] = {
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
		.field_count = ARRAY_LENGTH(AABBCollider__fields), .fields = AABBCollider__fields,
	},
	{
		.type = TYPE_struct, .typename = "AABBCollider", .fieldname = "colliders",
		.layout = { .size = 8, .alignment = 8 }, .offset = 32,
		.is_ptr = true, .ptr_depth = 1,
		.is_dynarray = true, .count_field_offset = 32,
		.field_count = ARRAY_LENGTH(AABBCollider__fields), .fields = AABBCollider__fields,
	},
};

static FieldInfo JustClay_PointerState__fields[] = {
	{
		.type = TYPE_bool, .typename = "_Bool", .fieldname = "on_hover",
		.layout = { .size = 1, .alignment = 1 }, .offset = 0,
	},
	{
		.type = TYPE_bool, .typename = "_Bool", .fieldname = "on_press",
		.layout = { .size = 1, .alignment = 1 }, .offset = 1,
	},
	{
		.type = TYPE_bool, .typename = "_Bool", .fieldname = "just_begin_hover",
		.layout = { .size = 1, .alignment = 1 }, .offset = 2,
	},
	{
		.type = TYPE_bool, .typename = "_Bool", .fieldname = "just_end_hover",
		.layout = { .size = 1, .alignment = 1 }, .offset = 3,
	},
	{
		.type = TYPE_bool, .typename = "_Bool", .fieldname = "just_pressed",
		.layout = { .size = 1, .alignment = 1 }, .offset = 4,
	},
	{
		.type = TYPE_bool, .typename = "_Bool", .fieldname = "just_released",
		.layout = { .size = 1, .alignment = 1 }, .offset = 5,
	},
	{
		.type = TYPE_bool, .typename = "_Bool", .fieldname = "just_clicked",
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
	.layout = { .size = 56, .alignment = 4 },
	.field_count = ARRAY_LENGTH(SpriteSheetAnimationState__fields),
	.fields = SpriteSheetAnimationState__fields,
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


typedef enum {
	IntrospectProxy__TEST_VALUE_1 = -1,
	IntrospectProxy__TEST_VALUE_2 = 0,
	IntrospectProxy__TEST_VALUE_3 = (IntrospectProxy__TEST_VALUE_2+1) * 2,
	IntrospectProxy__TEST_VALUE_4 = (1<<2),
} IntrospectProxy__TestEnum;

#define ENUM_INVALID__TestEnum TEST_VALUE_1
#define ENUM_COUNT__TestEnum 3
static inline const char* ENUM_NAME__TestEnum(uint32 val) {
	switch (val) {
		case IntrospectProxy__TEST_VALUE_1: return "TEST_VALUE_1";
		case IntrospectProxy__TEST_VALUE_2: return "TEST_VALUE_2";
		case IntrospectProxy__TEST_VALUE_3: return "TEST_VALUE_3";
		case IntrospectProxy__TEST_VALUE_4: return "TEST_VALUE_4";
		default: PANIC("[TestEnum] Unknown Enum Value: %d\n", val);
	}
}
static inline uint32 ENUM_VALUE__TestEnum(char* name) {
	if (cstr_equals(name, "TEST_VALUE_1")) return IntrospectProxy__TEST_VALUE_1;
	if (cstr_equals(name, "TEST_VALUE_2")) return IntrospectProxy__TEST_VALUE_2;
	if (cstr_equals(name, "TEST_VALUE_3")) return IntrospectProxy__TEST_VALUE_3;
	if (cstr_equals(name, "TEST_VALUE_4")) return IntrospectProxy__TEST_VALUE_4;
	PANIC("[TestEnum] Unknown Enum Name: %s\n", name);
}

typedef enum {
	IntrospectProxy__HERO_STANCE__INVALID = IntrospectProxy__TEST_VALUE_1,
	IntrospectProxy__HERO_STANCE__MID = IntrospectProxy__TEST_VALUE_2,
	IntrospectProxy__HERO_STANCE__HIGH,
	IntrospectProxy__HERO_STANCE__LOW = IntrospectProxy__TEST_VALUE_4 +IntrospectProxy__HERO_STANCE__HIGH,
} IntrospectProxy__HeroStance;

#define ENUM_INVALID__HeroStance HERO_STANCE__INVALID
#define ENUM_COUNT__HeroStance 3
static inline const char* ENUM_NAME__HeroStance(uint32 val) {
	switch (val) {
		case IntrospectProxy__HERO_STANCE__INVALID: return "HERO_STANCE__INVALID";
		case IntrospectProxy__HERO_STANCE__MID: return "HERO_STANCE__MID";
		case IntrospectProxy__HERO_STANCE__HIGH: return "HERO_STANCE__HIGH";
		case IntrospectProxy__HERO_STANCE__LOW: return "HERO_STANCE__LOW";
		default: PANIC("[HeroStance] Unknown Enum Value: %d\n", val);
	}
}
static inline uint32 ENUM_VALUE__HeroStance(char* name) {
	if (cstr_equals(name, "HERO_STANCE__INVALID")) return IntrospectProxy__HERO_STANCE__INVALID;
	if (cstr_equals(name, "HERO_STANCE__MID")) return IntrospectProxy__HERO_STANCE__MID;
	if (cstr_equals(name, "HERO_STANCE__HIGH")) return IntrospectProxy__HERO_STANCE__HIGH;
	if (cstr_equals(name, "HERO_STANCE__LOW")) return IntrospectProxy__HERO_STANCE__LOW;
	PANIC("[HeroStance] Unknown Enum Name: %s\n", name);
}


#endif

