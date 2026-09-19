#pragma once

#include "base.h"

// same MAX definitions as in raylib
#define MAX_KEYBOARD_KEYS 512
#define MAX_MOUSE_BUTTONS 8
// #define MAX_GAMEPADS 4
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
    KeyState keys[MAX_KEYBOARD_KEYS];
} KeyInputs;

bool key_just_pressed(KeyInputs* key_inputs, uint32 key);
bool key_is_repeated(KeyInputs* key_inputs, uint32 key);
bool key_is_released(KeyInputs* key_inputs, uint32 key);
bool key_is_up(KeyInputs* key_inputs, uint32 key);
bool key_is_down(KeyInputs* key_inputs, uint32 key);
KeyState get_key_state(KeyInputs* key_inputs, uint32 key);

void update_key_state(KeyInputs* key_inputs, uint32 key, bool state_isdown);
void set_key_repeated(KeyInputs* key_inputs, uint32 key);

typedef struct {
    KeyState buttons[MAX_MOUSE_BUTTONS];
    Vector2 mouse_position;
    Vector2 prev_mouse_position;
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

void update_mouse_button_state(MouseInputs* mouse_inputs, uint32 button, bool state_isdown);
void update_mouse_position(MouseInputs* mouse_inputs, Vector2 position);
void update_mouse_wheel_value(MouseInputs* mouse_inputs, float32 value);
void update_mouse_wheel2_value(MouseInputs* mouse_inputs, Vector2 value);

typedef struct {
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
    GamepadInputs gamepad;
    ControlsMap controls;
} JustInput;

// SYSTEM

void SYSTEM_INPUT_get_keyboard_inputs(KeyInputs* RES_key_inputs);
void SYSTEM_INPUT_get_mouse_inputs(MouseInputs* RES_mouse_inputs);
void SYSTEM_INPUT_set_input(JustInput* RES_input);
