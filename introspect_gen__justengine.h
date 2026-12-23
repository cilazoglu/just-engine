#pragma once

#ifndef PRE_INTROSPECT_PASS

#include "justengine.h"

extern FieldInfo URectSize__fields[2];
extern FieldInfo StepTimer__fields[4];
extern FieldInfo SpriteSheetAnimationState__fields[10];
extern FieldInfo AllocatorFns__fields[3];
extern FieldInfo Allocator__fields[2];
extern FieldInfo String__fields[4];
extern FieldInfo StringView__fields[2];
extern FieldInfo StringPair__fields[2];
extern FieldInfo StringViewPair__fields[2];
extern FieldInfo StringList__fields[3];
extern FieldInfo StringViewList__fields[3];
extern FieldInfo AABBCollider__fields[4];
extern FieldInfo AABBColliderSet__fields[4];
extern FieldInfo JustClay_PointerState__fields[7];

extern StructTypeInfo StructTypeInfo__URectSize;
extern StructTypeInfo StructTypeInfo__StepTimer;
extern StructTypeInfo StructTypeInfo__SpriteSheetAnimationState;
extern StructTypeInfo StructTypeInfo__AllocatorFns;
extern StructTypeInfo StructTypeInfo__Allocator;
extern StructTypeInfo StructTypeInfo__String;
extern StructTypeInfo StructTypeInfo__StringView;
extern StructTypeInfo StructTypeInfo__StringPair;
extern StructTypeInfo StructTypeInfo__StringViewPair;
extern StructTypeInfo StructTypeInfo__StringList;
extern StructTypeInfo StructTypeInfo__StringViewList;
extern StructTypeInfo StructTypeInfo__AABBCollider;
extern StructTypeInfo StructTypeInfo__AABBColliderSet;
extern StructTypeInfo StructTypeInfo__JustClay_PointerState;

bool justengine__get_structtypeinfo(char* typename, StructTypeInfo* set_type_info);


#define ENUM_VALID_COUNT__Type 17
#define ENUM_COUNT__Type 17
const char* ENUM_NAME__Type(uint32 val);
uint32 ENUM_VALUE__Type(char* name);


bool justengine__get_enum_name(char* typename, uint32 val, char** set_name);
bool justengine__get_enum_value(char* typename, char* name, uint32* set_val);


#endif

