#include "input.h"

KeyState next_key_state(KeyState key_state, bool state_isdown) {
    switch (key_state) {
    case KEY_STATE_NULL:
    case KEY_STATE_RELEASED:
        return branchless_if(state_isdown, KEY_STATE_PRESSED, KEY_STATE_NULL);
    case KEY_STATE_PRESSED:
    case KEY_STATE_REPEATED:
        return branchless_if(state_isdown, KEY_STATE_REPEATED, KEY_STATE_RELEASED);
        break;
    }
}

// -- Keyboard

bool key_just_pressed(KeyInputs* key_inputs, uint32 key) {
    return key_inputs->keys[key] == KEY_STATE_PRESSED;
}
bool key_is_repeated(KeyInputs* key_inputs, uint32 key) {
    return key_inputs->keys[key] == KEY_STATE_REPEATED;
}
bool key_is_released(KeyInputs* key_inputs, uint32 key) {
    return key_inputs->keys[key] == KEY_STATE_RELEASED;
}
bool key_is_up(KeyInputs* key_inputs, uint32 key) {
    return key_inputs->keys[key] <= KEY_STATE_RELEASED; // KEY_STATE_NULL || KEY_STATE_RELEASED
}
bool key_is_down(KeyInputs* key_inputs, uint32 key) {
    return key_inputs->keys[key] >= KEY_STATE_PRESSED; // KEY_STATE_PRESSED || KEY_STATE_REPEATED
}
KeyState get_key_state(KeyInputs* key_inputs, uint32 key) {
    return key_inputs->keys[key];
}

void update_key_state(KeyInputs* key_inputs, uint32 key, bool state_isdown) {
    KeyState* key_state = &key_inputs->keys[key];
    *key_state = next_key_state(*key_state, state_isdown);
}

void set_key_repeated(KeyInputs* key_inputs, uint32 key) {
    key_inputs->keys[key] = KEY_STATE_REPEATED;
}

// -- Mouse

// typedef struct {
//     KeyState buttons[MAX_MOUSE_BUTTONS];
//     Vector2 mouse_position;
//     Vector2 prev_mouse_position;
//     Vector2 wheel;
//     Vector2 prev_wheel;
// } MouseInputs;

bool mouse_button_just_pressed(MouseInputs* mouse_inputs, uint32 button) {
    return mouse_inputs->buttons[button] == KEY_STATE_PRESSED;
}
bool mouse_button_is_repeated(MouseInputs* mouse_inputs, uint32 button) {
    return mouse_inputs->buttons[button] == KEY_STATE_REPEATED;
}
bool mouse_button_is_released(MouseInputs* mouse_inputs, uint32 button) {
    return mouse_inputs->buttons[button] == KEY_STATE_RELEASED;
}
bool mouse_button_is_up(MouseInputs* mouse_inputs, uint32 button) {
    return mouse_inputs->buttons[button] <= KEY_STATE_RELEASED; // KEY_STATE_NULL || KEY_STATE_RELEASED
}
bool mouse_button_is_down(MouseInputs* mouse_inputs, uint32 button) {
    return mouse_inputs->buttons[button] >= KEY_STATE_PRESSED; // KEY_STATE_PRESSED || KEY_STATE_REPEATED
}
KeyState get_mouse_button_state(MouseInputs* mouse_inputs, uint32 button) {
    return mouse_inputs->buttons[button];
}
Vector2 get_mouse_position(MouseInputs* mouse_inputs) {
    return mouse_inputs->mouse_position;
}
Vector2 get_mouse_position_delta(MouseInputs* mouse_inputs) {
    return Vector2Subtract(mouse_inputs->mouse_position, mouse_inputs->prev_mouse_position);
}
float32 get_mouse_wheel_value(MouseInputs* mouse_inputs) {
    return mouse_inputs->wheel.y;
}
float32 get_mouse_wheel_delta(MouseInputs* mouse_inputs) {
    return mouse_inputs->wheel.y - mouse_inputs->prev_wheel.y;
}
Vector2 get_mouse_wheel2_value(MouseInputs* mouse_inputs) {
    return mouse_inputs->wheel;
}
Vector2 get_mouse_wheel2_delta(MouseInputs* mouse_inputs) {
    return Vector2Subtract(mouse_inputs->wheel, mouse_inputs->prev_wheel);
}

void update_mouse_button_state(MouseInputs* mouse_inputs, uint32 button, bool state_isdown) {
    KeyState* button_state = &mouse_inputs->buttons[button];
    *button_state = next_key_state(*button_state, state_isdown);
}
void update_mouse_position(MouseInputs* mouse_inputs, Vector2 position) {
    mouse_inputs->prev_mouse_position = mouse_inputs->mouse_position;
    mouse_inputs->mouse_position = position;
}
void update_mouse_wheel_value(MouseInputs* mouse_inputs, float32 value) {
    mouse_inputs->prev_wheel.y = mouse_inputs->wheel.y;
    mouse_inputs->wheel.y = value;
}
void update_mouse_wheel2_value(MouseInputs* mouse_inputs, Vector2 value) {
    mouse_inputs->prev_wheel = mouse_inputs->wheel;
    mouse_inputs->wheel = value;
}

// -- Gamepad

bool gamepad_button_just_pressed(GamepadInputs* gamepad_inputs, uint32 button) {
    return gamepad_inputs->buttons[button] == KEY_STATE_PRESSED;
}
bool gamepad_button_is_repeated(GamepadInputs* gamepad_inputs, uint32 button) {
    return gamepad_inputs->buttons[button] == KEY_STATE_REPEATED;
}
bool gamepad_button_is_released(GamepadInputs* gamepad_inputs, uint32 button) {
    return gamepad_inputs->buttons[button] == KEY_STATE_RELEASED;
}
bool gamepad_button_is_up(GamepadInputs* gamepad_inputs, uint32 button) {
    return gamepad_inputs->buttons[button] <= KEY_STATE_RELEASED; // KEY_STATE_NULL || KEY_STATE_RELEASED
}
bool gamepad_button_is_down(GamepadInputs* gamepad_inputs, uint32 button) {
    return gamepad_inputs->buttons[button] >= KEY_STATE_PRESSED; // KEY_STATE_PRESSED || KEY_STATE_REPEATED
}
KeyState get_gamepad_button_state(GamepadInputs* gamepad_inputs, uint32 button) {
    return gamepad_inputs->buttons[button];
}
float32 get_gamepad_axis_value(GamepadInputs* gamepad_inputs, uint32 axis) {
    return gamepad_inputs->axis_values[axis];
}
float32 get_gamepad_axis_delta(GamepadInputs* gamepad_inputs, uint32 axis) {
    return gamepad_inputs->axis_values[axis] - gamepad_inputs->prev_axis_values[axis];
}

void update_gamepad_button_state(GamepadInputs* gamepad_inputs, uint32 button, bool state_isdown) {
    KeyState* button_state = &gamepad_inputs->buttons[button];
    *button_state = next_key_state(*button_state, state_isdown);
}

void update_gamepad_axis_value(GamepadInputs* gamepad_inputs, uint32 axis, float32 value) {
    gamepad_inputs->prev_axis_values[axis] = gamepad_inputs->axis_values[axis];
    gamepad_inputs->axis_values[axis] = value;
}

// -- ControlsMap

void controls_map_set_control(ControlsMap* controls, uint32 input, uint32 control) {
    controls->map[control] = input;
    controls->invmap[input] = control;
}

uint32 controls_map_get_input(ControlsMap* controls, uint32 control) {
    return controls->map[control];
}

uint32 controls_map_get_control(ControlsMap* controls, uint32 input) {
    return controls->invmap[input];
}

// SYSTEM


void SYSTEM_INPUT_get_keyboard_inputs(KeyInputs* RES_key_inputs) {
    for (uint32 key = 0; key < MAX_KEYBOARD_KEYS; key++) {
        if (IsKeyPressedRepeat(key)) {
            set_key_repeated(RES_key_inputs, key);
        }
        else {
            update_key_state(RES_key_inputs, key, IsKeyDown(key));
        }
    }
}

void SYSTEM_INPUT_get_mouse_inputs(MouseInputs* RES_mouse_inputs) {
    for (uint32 button = 0; button < MAX_MOUSE_BUTTONS; button++) {
        update_mouse_button_state(RES_mouse_inputs, button, IsMouseButtonDown(button));
    }
    update_mouse_position(RES_mouse_inputs, GetMousePosition());
    update_mouse_wheel2_value(RES_mouse_inputs, GetMouseWheelMoveV());
}

void SYSTEM_INPUT_get_gamepad_inputs(GamepadInputs* RES_gamepad_inputs, uint32 gamepad_id) {
    for (uint32 button = 0; button < MAX_MOUSE_BUTTONS; button++) {
        update_gamepad_button_state(RES_gamepad_inputs, button, IsGamepadButtonDown(gamepad_id, button));
    }

    uint32 axis_count = GetGamepadAxisCount(gamepad_id);
    axis_count = MIN(axis_count, MAX_GAMEPAD_AXES);
    for (uint32 axis = 0; axis < axis_count && axis < MAX_GAMEPAD_AXES; axis++) {
        update_gamepad_axis_value(RES_gamepad_inputs, axis, GetGamepadAxisMovement(gamepad_id, axis));
    }
}

void SYSTEM_INPUT_set_input(JustInput* RES_input) {
    SYSTEM_INPUT_get_keyboard_inputs(&RES_input->keyboard);
    SYSTEM_INPUT_get_mouse_inputs(&RES_input->mouse);
    for (uint32 gamepad_id = 0; gamepad_id < MAX_GAMEPADS; gamepad_id++) {
        SYSTEM_INPUT_get_gamepad_inputs(&RES_input->gamepads[gamepad_id], gamepad_id);
    }
}
