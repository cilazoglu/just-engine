#pragma once

#include "base.h"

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
    bool deactive;
    bool prev_deactive;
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
    bool deactive;
    bool prev_deactive;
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
    bool deactive;
    bool prev_deactive;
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
