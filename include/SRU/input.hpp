#pragma once
#include <string>

enum KeyState: char {
   KEYSTATE_NONE = 0,
   KEYSTATE_DOWN = 1,
   KEYSTATE_PRESSED = 2,
   KEYSTATE_RELEASED = 4,
   KEYSTATE_REPEATED = 8,
};

enum MouseState: char {
   MOUSESTATE_NONE = 0,
   MOUSESTATE_DOWN = 1,
   MOUSESTATE_PRESSED = 2,
   MOUSESTATE_RELEASED = 4,
};

struct Keybind {
   bool meta = false;
   bool alt = false;
   bool ctrl = false;
   bool shift = false;
   int key = 0;
};

void updateInput();

void blockInput();
void unblockInput();
void setInputBlocking(bool block);
bool isInputBlocked();

void setMouseOnUI();
void setMouseOutsideOfUI();
void setMouseOnUI(bool mouseOnUI);
bool isMouseOnUI();

KeyState getKeyState(int key);
MouseState getMouseState(int button);

bool isKeyDown(int key);
bool isKeyPressed(int key);
bool isKeyReleased(int key);
bool isKeyRepeated(int key);

bool isKeybindDown(Keybind keybind);
bool isKeybindPressed(Keybind keybind);
bool isKeybindReleased(Keybind keybind);
bool isKeybindRepeated(Keybind keybind);

bool isMouseDown(int button);
bool isMousePressed(int button);
bool isMouseReleased(int button);
bool isMouseDownUI(int button);
bool isMousePressedUI(int button);
bool isMouseReleasedUI(int button);
bool isMouseDownOutsideUI(int button);
bool isMousePressedOutsideUI(int button);
bool isMouseReleasedOutsideUI(int button);

bool handleKeybindPressWithSound(Keybind keybind, const std::string &sound);
bool handleKeybindReleaseWithSound(Keybind keybind, const std::string &sound);
bool handleKeybindRepeatWithSound(Keybind keybind, const std::string &sound);
bool handleKeyPressWithSound(int key, const std::string &sound);
bool handleKeyReleaseWithSound(int key, const std::string &sound);
bool handleKeyRepeatWithSound(int key, const std::string &sound);
bool handleMousePressWithSound(int button, const std::string &sound);
bool handleMouseReleaseWithSound(int button, const std::string &sound);

void resetKeyDown(int key);
void resetKeyPressed(int key);
void resetKeyReleased(int key);
void resetKeyRepeated(int key);
void resetMouseDown(int button);
void resetMousePressed(int button);
void resetMouseReleased(int button);
