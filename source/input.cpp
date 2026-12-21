#include "SRU/input.hpp"
#include "SRU/audio.hpp"
#include <algorithm>
#include <raylib.h>

// Global state

constexpr static inline int keyStateCount = KEY_KB_MENU + 1;
constexpr static inline int mouseStateCount = MOUSE_BUTTON_BACK + 1;

static inline KeyState keyState[keyStateCount];
static inline MouseState mouseState[mouseStateCount];
static inline bool mouseOnUI = false;
static inline bool shouldBlockInput = false;

static inline bool isMetaDown = false;
static inline bool isAltDown = false;
static inline bool isCtrlDown = false;
static inline bool isShiftDown = false;

// Update input

void updateInput() {
   isMetaDown = (IsKeyDown(KEY_LEFT_SUPER) || IsKeyDown(KEY_RIGHT_SUPER));
   isAltDown = (IsKeyDown(KEY_LEFT_ALT) || IsKeyDown(KEY_RIGHT_ALT));
   isCtrlDown = (IsKeyDown(KEY_LEFT_CONTROL) || IsKeyDown(KEY_RIGHT_CONTROL));
   isShiftDown = (IsKeyDown(KEY_LEFT_SHIFT) || IsKeyDown(KEY_RIGHT_SHIFT));

   mouseOnUI = false;
   std::fill(keyState, keyState + keyStateCount, KEYSTATE_NONE);
   std::fill(mouseState, mouseState + mouseStateCount, MOUSESTATE_NONE);
}

// Input blocking

void blockInput() {
   shouldBlockInput = true;
}

void unblockInput() {
   shouldBlockInput = false;
}

void setInputBlocking(bool block) {
   shouldBlockInput = block;
}

bool isInputBlocked() {
   return shouldBlockInput;
}

void setMouseOnUI() {
   mouseOnUI = true;
}

void setMouseOutsideOfUI() {
   mouseOnUI = false;
}

void setMouseOnUI(bool mouseOnUI) {
   ::mouseOnUI = mouseOnUI;
}

bool isMouseOnUI() {
   return mouseOnUI;
}

// Get state

KeyState getKeyState(int key) {
   return keyState[key];
}

MouseState getMouseState(int button) {
   return mouseState[button];
}

// Check key state

static bool isKeyAState(int key, KeyState state) {
   if (shouldBlockInput) return false;
   bool isState = !(keyState[key] & state);
   keyState[key] = KeyState(keyState[key] | state);
   return isState;
}

bool isKeyDown(int key) {
   return IsKeyDown(key) && isKeyAState(key, KEYSTATE_DOWN);
}

bool isKeyPressed(int key) {
   return IsKeyPressed(key) && isKeyAState(key, KEYSTATE_PRESSED);
}

bool isKeyReleased(int key) {
   return IsKeyReleased(key) && isKeyAState(key, KEYSTATE_RELEASED);
}

bool isKeyRepeated(int key) {
   return (IsKeyPressed(key) && isKeyAState(key, KEYSTATE_PRESSED)) || (IsKeyPressedRepeat(key) && isKeyAState(key, KEYSTATE_REPEATED));
}

// Check keybinds

static bool keybindModifiersDown(Keybind keybind) {
   return keybind.meta == isMetaDown && keybind.alt == isAltDown && keybind.ctrl == isCtrlDown && keybind.shift == isShiftDown;
}

bool isKeybindDown(Keybind keybind) {
   return keybindModifiersDown(keybind) && isKeyDown(keybind.key);
}

bool isKeybindPressed(Keybind keybind) {
   return keybindModifiersDown(keybind) && isKeyPressed(keybind.key);
}

bool isKeybindReleased(Keybind keybind) {
   return keybindModifiersDown(keybind) && isKeyReleased(keybind.key);
}

bool isKeybindRepeated(Keybind keybind) {
   return keybindModifiersDown(keybind) && isKeyRepeated(keybind.key);
}

// Check mouse state

static bool isMouseAState(int button, MouseState state) {
   bool isState = !(mouseState[button] & state);
   mouseState[button] = MouseState(mouseState[button] | state);
   return isState;
}

bool isMouseDown(int button) {
   return IsMouseButtonDown(button) && isMouseAState(button, MOUSESTATE_DOWN);
}

bool isMousePressed(int button) {
   return IsMouseButtonPressed(button) && isMouseAState(button, MOUSESTATE_PRESSED);
}

bool isMouseReleased(int button) {
   return IsMouseButtonReleased(button) && isMouseAState(button, MOUSESTATE_RELEASED);
}

bool isMouseDownUI(int button) {
   return mouseOnUI && isMouseDown(button);
}

bool isMousePressedUI(int button) {
   return mouseOnUI && isMousePressed(button);
}

bool isMouseReleasedUI(int button) {
   return mouseOnUI && isMouseReleased(button);
}

bool isMouseDownOutsideUI(int button) {
   return !mouseOnUI && isMouseDown(button);
}

bool isMousePressedOutsideUI(int button) {
   return !mouseOnUI && isMousePressed(button);
}

bool isMouseReleasedOutsideUI(int button) {
   return !mouseOnUI && isMouseReleased(button);
}

// Input checks with sounds

bool handleKeybindPressWithSound(Keybind keybind, const std::string &sound) {
   bool isPressed = isKeybindPressed(keybind);
   if (isPressed) playSound(sound);
   return isPressed;
}

bool handleKeybindReleaseWithSound(Keybind keybind, const std::string &sound) {
   bool isReleased = isKeybindReleased(keybind);
   if (isReleased) playSound(sound);
   return isReleased;
}

bool handleKeybindRepeatWithSound(Keybind keybind, const std::string &sound) {
   bool isRepeated = isKeybindRepeated(keybind);
   if (isRepeated) playSound(sound);
   return isRepeated;
}

bool handleKeyPressWithSound(int key, const std::string &sound) {
   bool isPressed = isKeyPressed(key);
   if (isPressed) playSound(sound);
   return isPressed;
}

bool handleKeyReleaseWithSound(int key, const std::string &sound) {
   bool isReleased = isKeyReleased(key);
   if (isReleased) playSound(sound);
   return isReleased;
}

bool handleKeyRepeatWithSound(int key, const std::string &sound) {
   bool isRepeated = isKeyRepeated(key);
   if (isRepeated) playSound(sound);
   return isRepeated;
}

bool handleMousePressWithSound(int button, const std::string &sound) {
   bool isPressed = isMousePressed(button);
   if (isPressed) playSound(sound);
   return isPressed;
}

bool handleMouseReleaseWithSound(int button, const std::string &sound) {
   bool isReleased = isMouseReleased(button);
   if (isReleased) playSound(sound);
   return isReleased;
}

// Input resetting

void resetKeyDown(int key) {
   keyState[key] = KeyState(keyState[key] & ~KEYSTATE_DOWN);
}

void resetKeyPressed(int key) {
   keyState[key] = KeyState(keyState[key] & ~KEYSTATE_PRESSED);
}

void resetKeyReleased(int key) {
   keyState[key] = KeyState(keyState[key] & ~KEYSTATE_RELEASED);
}

void resetKeyRepeated(int key) {
   keyState[key] = KeyState(keyState[key] & ~KEYSTATE_REPEATED);
}

void resetMouseDown(int button) {
   mouseState[button] = MouseState(mouseState[button] & ~MOUSESTATE_DOWN);
}

void resetMousePressed(int button) {
   mouseState[button] = MouseState(mouseState[button] & ~MOUSESTATE_PRESSED);
}

void resetMouseReleased(int button) {
   mouseState[button] = MouseState(mouseState[button] & ~MOUSESTATE_RELEASED);
}
