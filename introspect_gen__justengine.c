#include "justengine.h"

extern FieldInfo URectSize__fields[2];
extern FieldInfo StepTimer__fields[4];
extern FieldInfo SpriteSheetAnimationState__fields[9];
extern FieldInfo AABBCollider__fields[4];
extern FieldInfo AABBColliderSet__fields[4];
extern FieldInfo JustClay_PointerState__fields[7];

extern StructTypeInfo StructTypeInfo__URectSize;
extern StructTypeInfo StructTypeInfo__StepTimer;
extern StructTypeInfo StructTypeInfo__SpriteSheetAnimationState;
extern StructTypeInfo StructTypeInfo__AABBCollider;
extern StructTypeInfo StructTypeInfo__AABBColliderSet;
extern StructTypeInfo StructTypeInfo__JustClay_PointerState;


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
		.type = TYPE_bool, .typename = "bool", .fieldname = "move_back",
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
		.type = TYPE_bool, .typename = "bool", .fieldname = "finished",
		.layout = { .size = 1, .alignment = 1 }, .offset = 52,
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



