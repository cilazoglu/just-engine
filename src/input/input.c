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

#define INPUT_ACTIVE_2(inputs_ptr) (!(inputs_ptr)->deactive && !(inputs_ptr)->prev_deactive)

// -- Keyboard

bool key_just_pressed(KeyInputs* key_inputs, uint32 key) {
    return INPUT_ACTIVE_2(key_inputs) && key_inputs->keys[key] == KEY_STATE_PRESSED;
}
bool key_is_repeated(KeyInputs* key_inputs, uint32 key) {
    return INPUT_ACTIVE_2(key_inputs) && key_inputs->keys[key] == KEY_STATE_REPEATED;
}
bool key_is_released(KeyInputs* key_inputs, uint32 key) {
    // TODO: handle active->deactive makes released?
    return INPUT_ACTIVE_2(key_inputs) && key_inputs->keys[key] == KEY_STATE_RELEASED;
}
bool key_is_up(KeyInputs* key_inputs, uint32 key) {
    return !INPUT_ACTIVE_2(key_inputs) || key_inputs->keys[key] <= KEY_STATE_RELEASED; // KEY_STATE_NULL || KEY_STATE_RELEASED
}
bool key_is_down(KeyInputs* key_inputs, uint32 key) {
    return INPUT_ACTIVE_2(key_inputs) && key_inputs->keys[key] >= KEY_STATE_PRESSED; // KEY_STATE_PRESSED || KEY_STATE_REPEATED
}
KeyState get_key_state(KeyInputs* key_inputs, uint32 key) {
    return INPUT_ACTIVE_2(key_inputs) ? key_inputs->keys[key] : KEY_STATE_NULL;
}

void key_inputs_set_active(KeyInputs* key_inputs, bool active) {
    key_inputs->deactive = !active;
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
    return INPUT_ACTIVE_2(mouse_inputs) && mouse_inputs->buttons[button] == KEY_STATE_PRESSED;
}
bool mouse_button_is_repeated(MouseInputs* mouse_inputs, uint32 button) {
    return INPUT_ACTIVE_2(mouse_inputs) && mouse_inputs->buttons[button] == KEY_STATE_REPEATED;
}
bool mouse_button_is_released(MouseInputs* mouse_inputs, uint32 button) {
    return INPUT_ACTIVE_2(mouse_inputs) && mouse_inputs->buttons[button] == KEY_STATE_RELEASED;
}
bool mouse_button_is_up(MouseInputs* mouse_inputs, uint32 button) {
    return !INPUT_ACTIVE_2(mouse_inputs) || mouse_inputs->buttons[button] <= KEY_STATE_RELEASED; // KEY_STATE_NULL || KEY_STATE_RELEASED
}
bool mouse_button_is_down(MouseInputs* mouse_inputs, uint32 button) {
    return INPUT_ACTIVE_2(mouse_inputs) && mouse_inputs->buttons[button] >= KEY_STATE_PRESSED; // KEY_STATE_PRESSED || KEY_STATE_REPEATED
}
KeyState get_mouse_button_state(MouseInputs* mouse_inputs, uint32 button) {
    return INPUT_ACTIVE_2(mouse_inputs) ? mouse_inputs->buttons[button] : KEY_STATE_NULL;
}
Vector2 get_mouse_position(MouseInputs* mouse_inputs) {
    return INPUT_ACTIVE_2(mouse_inputs) ? mouse_inputs->mouse_position : mouse_inputs->freeze_mouse_position;
}
Vector2 get_mouse_position_delta(MouseInputs* mouse_inputs) {
    return INPUT_ACTIVE_2(mouse_inputs) ? Vector2Subtract(mouse_inputs->mouse_position, mouse_inputs->prev_mouse_position) : Vector2Zero();
}
float32 get_mouse_wheel_value(MouseInputs* mouse_inputs) {
    return INPUT_ACTIVE_2(mouse_inputs) ? mouse_inputs->wheel.y : 0;
}
float32 get_mouse_wheel_delta(MouseInputs* mouse_inputs) {
    return INPUT_ACTIVE_2(mouse_inputs) ? (mouse_inputs->wheel.y - mouse_inputs->prev_wheel.y) : 0;
}
Vector2 get_mouse_wheel2_value(MouseInputs* mouse_inputs) {
    return INPUT_ACTIVE_2(mouse_inputs) ? mouse_inputs->wheel : Vector2Zero();
}
Vector2 get_mouse_wheel2_delta(MouseInputs* mouse_inputs) {
    return INPUT_ACTIVE_2(mouse_inputs) ? Vector2Subtract(mouse_inputs->wheel, mouse_inputs->prev_wheel) : Vector2Zero();
}

void mouse_inputs_set_active(MouseInputs* mouse_inputs, bool active) {
    if (!mouse_inputs->deactive && !active) {
        // active -> deactive
        mouse_inputs->freeze_mouse_position = mouse_inputs->mouse_position;
    }
    mouse_inputs->deactive = !active;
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
    return INPUT_ACTIVE_2(gamepad_inputs) && gamepad_inputs->buttons[button] == KEY_STATE_PRESSED;
}
bool gamepad_button_is_repeated(GamepadInputs* gamepad_inputs, uint32 button) {
    return INPUT_ACTIVE_2(gamepad_inputs) && gamepad_inputs->buttons[button] == KEY_STATE_REPEATED;
}
bool gamepad_button_is_released(GamepadInputs* gamepad_inputs, uint32 button) {
    return INPUT_ACTIVE_2(gamepad_inputs) && gamepad_inputs->buttons[button] == KEY_STATE_RELEASED;
}
bool gamepad_button_is_up(GamepadInputs* gamepad_inputs, uint32 button) {
    return !INPUT_ACTIVE_2(gamepad_inputs) || gamepad_inputs->buttons[button] <= KEY_STATE_RELEASED; // KEY_STATE_NULL || KEY_STATE_RELEASED
}
bool gamepad_button_is_down(GamepadInputs* gamepad_inputs, uint32 button) {
    return INPUT_ACTIVE_2(gamepad_inputs) && gamepad_inputs->buttons[button] >= KEY_STATE_PRESSED; // KEY_STATE_PRESSED || KEY_STATE_REPEATED
}
KeyState get_gamepad_button_state(GamepadInputs* gamepad_inputs, uint32 button) {
    return INPUT_ACTIVE_2(gamepad_inputs) ? gamepad_inputs->buttons[button] : KEY_STATE_NULL;
}
float32 get_gamepad_axis_value(GamepadInputs* gamepad_inputs, uint32 axis) {
    return INPUT_ACTIVE_2(gamepad_inputs) ? gamepad_inputs->axis_values[axis] : 0;
}
float32 get_gamepad_axis_delta(GamepadInputs* gamepad_inputs, uint32 axis) {
    return INPUT_ACTIVE_2(gamepad_inputs) ? (gamepad_inputs->axis_values[axis] - gamepad_inputs->prev_axis_values[axis]) : 0;
}


void gamepad_inputs_set_active(GamepadInputs* gamepad_inputs, bool active) {
    gamepad_inputs->deactive = !active;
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


void SYSTEM_INPUT_poll_keyboard_inputs(KeyInputs* RES_key_inputs) {
    RES_key_inputs->prev_deactive = RES_key_inputs->deactive;
    for (uint32 key = 0; key < MAX_KEYBOARD_KEYS; key++) {
        if (IsKeyPressedRepeat(key)) {
            set_key_repeated(RES_key_inputs, key);
        }
        else {
            update_key_state(RES_key_inputs, key, IsKeyDown(key));
        }
    }
}

void SYSTEM_INPUT_poll_mouse_inputs(MouseInputs* RES_mouse_inputs) {
    RES_mouse_inputs->prev_deactive = RES_mouse_inputs->deactive;
    for (uint32 button = 0; button < MAX_MOUSE_BUTTONS; button++) {
        update_mouse_button_state(RES_mouse_inputs, button, IsMouseButtonDown(button));
    }
    update_mouse_position(RES_mouse_inputs, GetMousePosition());
    update_mouse_wheel2_value(RES_mouse_inputs, GetMouseWheelMoveV());
}

void SYSTEM_INPUT_poll_gamepad_inputs(GamepadInputs* RES_gamepad_inputs, uint32 gamepad_id) {
    RES_gamepad_inputs->prev_deactive = RES_gamepad_inputs->deactive;

    for (uint32 button = 0; button < MAX_MOUSE_BUTTONS; button++) {
        update_gamepad_button_state(RES_gamepad_inputs, button, IsGamepadButtonDown(gamepad_id, button));
    }

    uint32 axis_count = GetGamepadAxisCount(gamepad_id);
    axis_count = MIN(axis_count, MAX_GAMEPAD_AXES);
    for (uint32 axis = 0; axis < axis_count && axis < MAX_GAMEPAD_AXES; axis++) {
        update_gamepad_axis_value(RES_gamepad_inputs, axis, GetGamepadAxisMovement(gamepad_id, axis));
    }
}

void SYSTEM_INPUT_poll_inputs(JustInput* RES_input) {
    SYSTEM_INPUT_poll_keyboard_inputs(&RES_input->keyboard);
    SYSTEM_INPUT_poll_mouse_inputs(&RES_input->mouse);
    for (uint32 gamepad_id = 0; gamepad_id < MAX_GAMEPADS; gamepad_id++) {
        SYSTEM_INPUT_poll_gamepad_inputs(&RES_input->gamepads[gamepad_id], gamepad_id);
    }
}

// -----

JustInput JUST_INPUT = {0};

bool just_key_just_pressed(uint32 key) {
    return key_just_pressed(&JUST_INPUT.keyboard, key);
}
bool just_key_is_repeated(uint32 key) {
    return key_is_repeated(&JUST_INPUT.keyboard, key);
}
bool just_key_is_released(uint32 key) {
    return key_is_released(&JUST_INPUT.keyboard, key);
}
bool just_key_is_up(uint32 key) {
    return key_is_up(&JUST_INPUT.keyboard, key);
}
bool just_key_is_down(uint32 key) {
    return key_is_down(&JUST_INPUT.keyboard, key);
}
KeyState just_get_key_state(uint32 key) {
    return get_key_state(&JUST_INPUT.keyboard, key);
}
void just_key_inputs_set_active(bool active) {
    key_inputs_set_active(&JUST_INPUT.keyboard, active);
}

bool just_mouse_button_just_pressed(uint32 button) {
    return mouse_button_just_pressed(&JUST_INPUT.mouse, button);
}
bool just_mouse_button_is_repeated(uint32 button) {
    return mouse_button_is_repeated(&JUST_INPUT.mouse, button);
}
bool just_mouse_button_is_released(uint32 button) {
    return mouse_button_is_released(&JUST_INPUT.mouse, button);
}
bool just_mouse_button_is_up(uint32 button) {
    return mouse_button_is_up(&JUST_INPUT.mouse, button);
}
bool just_mouse_button_is_down(uint32 button) {
    return mouse_button_is_down(&JUST_INPUT.mouse, button);
}
KeyState just_get_mouse_button_state(uint32 button) {
    return get_mouse_button_state(&JUST_INPUT.mouse, button);
}
Vector2 just_get_mouse_position() {
    return get_mouse_position(&JUST_INPUT.mouse);
}
Vector2 just_get_mouse_position_delta() {
    return get_mouse_position_delta(&JUST_INPUT.mouse);
}
float32 just_get_mouse_wheel_value() {
    return get_mouse_wheel_value(&JUST_INPUT.mouse);
}
float32 just_get_mouse_wheel_delta() {
    return get_mouse_wheel_delta(&JUST_INPUT.mouse);
}
Vector2 just_get_mouse_wheel2_value() {
    return get_mouse_wheel2_value(&JUST_INPUT.mouse);
}
Vector2 just_get_mouse_wheel2_delta() {
    return get_mouse_wheel2_delta(&JUST_INPUT.mouse);
}
void just_mouse_inputs_set_active(bool active) {
    mouse_inputs_set_active(&JUST_INPUT.mouse, active);
}

bool just_gamepad_button_just_pressed(uint32 gamepad_id, uint32 button) {
    return gamepad_button_just_pressed(&JUST_INPUT.gamepads[gamepad_id], button);
}
bool just_gamepad_button_is_repeated(uint32 gamepad_id, uint32 button) {
    return gamepad_button_is_repeated(&JUST_INPUT.gamepads[gamepad_id], button);
}
bool just_gamepad_button_is_released(uint32 gamepad_id, uint32 button) {
    return gamepad_button_is_released(&JUST_INPUT.gamepads[gamepad_id], button);
}
bool just_gamepad_button_is_up(uint32 gamepad_id, uint32 button) {
    return gamepad_button_is_up(&JUST_INPUT.gamepads[gamepad_id], button);
}
bool just_gamepad_button_is_down(uint32 gamepad_id, uint32 button) {
    return gamepad_button_is_down(&JUST_INPUT.gamepads[gamepad_id], button);
}
KeyState just_get_gamepad_button_state(uint32 gamepad_id, uint32 button) {
    return get_gamepad_button_state(&JUST_INPUT.gamepads[gamepad_id], button);
}
float32 just_get_gamepad_axis_value(uint32 gamepad_id, uint32 axis) {
    return get_gamepad_axis_value(&JUST_INPUT.gamepads[gamepad_id], axis);
}
float32 just_get_gamepad_axis_delta(uint32 gamepad_id, uint32 axis) {
    return get_gamepad_axis_delta(&JUST_INPUT.gamepads[gamepad_id], axis);
}
void just_gamepad_inputs_set_active(uint32 gamepad_id, bool active) {
    gamepad_inputs_set_active(&JUST_INPUT.gamepads[gamepad_id], active);
}

void just_controls_map_set_control(uint32 input, uint32 control) {
    return controls_map_set_control(&JUST_INPUT.controls, input, control);
}
uint32 just_controls_map_get_input(uint32 control) {
    return controls_map_get_input(&JUST_INPUT.controls, control);
}
uint32 just_controls_map_get_control(uint32 input) {
    return controls_map_get_control(&JUST_INPUT.controls, input);
}

void SYSTEM_INPUT_just_poll_inputs() {
    SYSTEM_INPUT_poll_inputs(&JUST_INPUT);
}
