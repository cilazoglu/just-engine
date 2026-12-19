#pragma once

#include "base.h"
#include "timer.h"

#include "introspect/introspect.h"

// introspect
// typedef enum {
//     TEST_VALUE_1 defines_invalid() = -1,
//     TEST_VALUE_2 = 0,
//     TEST_VALUE_3 = (TEST_VALUE_2+1) * 2,
//     TEST_VALUE_4 = (1<<2),
// } TestEnum;

// introspect
// typedef enum {
//     HERO_STANCE__INVALID defines_invalid() = TEST_VALUE_1,
//     HERO_STANCE__MID = TEST_VALUE_2,
//     HERO_STANCE__HIGH,
//     HERO_STANCE__LOW = TEST_VALUE_4 +HERO_STANCE__HIGH,
//     // COUNT_ENUM_HERO_STANCE,
// } HeroStance;

introspect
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