// Copyright (c) 2026 Peyman
//
// Lucid Drift — source code
// SPDX-License-Identifier: MIT
//
// MIT permission summary:
// You may use, copy, modify, merge, publish, distribute, sublicense, and/or
// sell copies of this software, including for commercial purposes.
// When distributing copies or substantial portions, include the complete
// copyright and permission notice from LICENSE.
//
// Additional project requirements for redistribution:
// - Preserve attribution to Lucid Drift and its original author, Peyman.
// - Clearly identify modified versions and the party responsible for them;
//   do not present them as official releases or imply original-author approval.
//
// This software is provided "AS IS", without warranty. The full license
// contains the complete warranty and liability disclaimer.
//
// This header is a guide, not the complete legal terms. Read LICENSE and
// ADDITIONAL-TERMS.md for the full conditions, especially before redistribution.

#include "input.h"

#include <filesystem>

void LDDrift::OpenFileKeyboardInputEvent(const std::pmr::vector<std::string>& files) {
#ifdef __linux__
    for (const std::string& file : files) {
        int resultOpenFile = open(file.c_str(), O_RDONLY | O_NONBLOCK);
        if (resultOpenFile == -1) {
            LDDrift::Logger::WarningLog("Engine", "Keyboard Input",
                                        Log(std::string(
                                                "We can not open keyboard input event file. Failed to open file: ") +
                                            file, LogType::ReadKeyboardInputEventFailed));
            continue;
        }
        fileKeyboardInputEvent_V.push_back(resultOpenFile);
    }
#endif
}

void LDDrift::CloseFileKeyboardInputEvent() {
#ifdef __linux__
    for (const int& file : fileKeyboardInputEvent_V) {
        close(file);
    }
#endif
}

void LDDrift::OpenFileMouseInputEvent(const std::pmr::vector<std::string>& files) {
#ifdef __linux__
    for (const std::string& file : files) {
        int resultOpenFile = open("/dev/input/by-id/usb-INSTANT_USB_GAMING_MOUSE-event-mouse",
                                  O_RDONLY | O_NONBLOCK);
        if (resultOpenFile == -1) {
            LDDrift::Logger::WarningLog("Engine", "Mouse Input",
                                        Log(std::string("We can not open mouse input event file. Failed to open file: ")
                                            + file, LogType::ReadMouseInputEventFailed));
            continue;
        }
        fileMouseInputEvent_V.push_back(resultOpenFile);
    }
#endif
}

void LDDrift::CloseFileMouseInputEvent() {
#ifdef __linux__
    for (const int& file : fileMouseInputEvent_V) {
        close(file);
    }
#endif
}

void LDDrift::input::Keyboard::Init() {
#ifdef _WIN32
    for (std::size_t KeyCode = 0; KeyCode < 256; ++KeyCode) {
        WindowsKeyCodes[KeyCode] = {false, false};
    }
#elifdef __linux__
    std::pmr::vector<std::string> keyboardInputFiles;
    for (const std::filesystem::path iteratePath = "/dev/input/by-id/";
         const std::filesystem::directory_entry& entry : std::filesystem::directory_iterator(iteratePath)) {
        std::string stringPath = entry.path().string();
        const bool FindSubstring = (
            stringPath.find("usb-") != std::string::npos && stringPath.find("-event-kbd") != std::string::npos
        );
        if (FindSubstring == false) {
            continue;
        }
        keyboardInputFiles.push_back(stringPath);
    }
    LDDrift::OpenFileKeyboardInputEvent(keyboardInputFiles);
    constexpr IsKeyPressedInFrame Default = {.Before = false, .Current = false};
    for (LD_uint KeyCode = 0; KeyCode <= 125; ++KeyCode) {
        LinuxKeyboard.push_back(Default);
    }
    KeyBoardKeyName = {
        "Key_RESERVED",
        "Key_ESC",
        "Key_1",
        "Key_2",
        "Key_3",
        "Key_4",
        "Key_5",
        "Key_6",
        "Key_7",
        "Key_8",
        "Key_9",
        "Key_0",
        "Key_MINUS",
        "Key_EQUALS",
        "Key_BACKSPACE",
        "Key_TAB",
        "Key_Q",
        "Key_W",
        "Key_E",
        "Key_R",
        "Key_T",
        "Key_Y",
        "Key_U",
        "Key_I",
        "Key_O",
        "Key_P",
        "Key_LBRACKET",
        "Key_RBRACKET",
        "Key_ENTER",
        "Key_LCONTROL",
        "Key_A",
        "Key_S",
        "Key_D",
        "Key_F",
        "Key_G",
        "Key_H",
        "Key_J",
        "Key_K",
        "Key_L",
        "Key_SEMICOLON",
        "Key_APOSTROPHE",
        "Key_GRAVE",
        "Key_LSHIFT",
        "Key_BACKSLASH",
        "Key_Z",
        "Key_X",
        "Key_C",
        "Key_V",
        "Key_B",
        "Key_N",
        "Key_M",
        "Key_COMMA",
        "Key_DOT",
        "Key_SLASH",
        "Key_RSHIFT",
        "Key_KPASTERISK",
        "Key_LALT",
        "Key_SPACE",
        "Key_CAPSLOCK",
        "Key_F1",
        "Key_F2",
        "Key_F3",
        "Key_F4",
        "Key_F5",
        "Key_F6",
        "Key_F7",
        "Key_F8",
        "Key_F9",
        "Key_F10",
        "Key_NUMLOCK",
        "Key_SCROLLLOCK",
        "Key_KP7",
        "Key_KP8",
        "Key_KP9",
        "Key_KPMINUS",
        "Key_KP4",
        "Key_KP5",
        "Key_KP6",
        "Key_KPPLUS",
        "Key_KP1",
        "Key_KP2",
        "Key_KP3",
        "Key_KP0",
        "Key_KPDOT",
        "Key_RESERVED_84",
        "Key_ZENKAKUHANKAKU",
        "Key_102ND",
        "Key_F11",
        "Key_F12",
        "Key_RO",
        "Key_KATAKANA",
        "Key_HIRAGANA",
        "Key_HENKAN",
        "Key_KATAKANAHIRAGANA",
        "Key_MUHENKAN",
        "Key_KPJPCOMMA",
        "Key_KPENTER",
        "Key_RCONTROL",
        "Key_KPSLASH",
        "Key_SYSRQ",
        "Key_RALT",
        "Key_LINEFEED",
        "Key_HOME",
        "Key_UP",
        "Key_PAGEUP",
        "Key_LEFT",
        "Key_RIGHT",
        "Key_END",
        "Key_DOWN",
        "Key_PAGEDOWN",
        "Key_INSERT",
        "Key_DELETE",
        "Key_MACRO",
        "Key_MUTE",
        "Key_VOLUMEDOWN",
        "Key_VOLUMEUP",
        "Key_POWER",
        "Key_KPEQUAL",
        "Key_KPPLUSMINUS",
        "Key_PAUSE",
        "Key_SCALE",
        "Key_KPCOMMA",
        "Key_HANGEUL",
        "Key_HANJA",
        "Key_YEN",
        "Key_LMETA",
        "Key_RMETA",
        "Key_COMPOSE",
        "Key_STOP",
        "Key_AGAIN",
        "Key_PROPS",
        "Key_UNDO",
        "Key_FRONT",
        "Key_COPY",
        "Key_OPEN",
        "Key_PASTE",
        "Key_FIND",
        "Key_CUT",
        "Key_HELP",
        "Key_MENU",
        "Key_CALC",
        "Key_SETUP",
        "Key_SLEEP",
        "Key_WAKEUP",
        "Key_FILE",
        "Key_SENDFILE",
        "Key_DELETEFILE",
        "Key_XFER",
        "Key_PROG1",
        "Key_PROG2",
        "Key_WWW",
        "Key_MSDOS",
        "Key_COFFEE",
        "Key_ROTATE_DISPLAY",
        "Key_CYCLEWINDOWS",
        "Key_MAIL",
        "Key_BOOKMARKS",
        "Key_COMPUTER",
        "Key_BACK",
        "Key_FORWARD",
        "Key_CLOSECD",
        "Key_EJECTCD",
        "Key_EJECTCLOSECD",
        "Key_NEXTSONG",
        "Key_PLAYPAUSE",
        "Key_PREVIOUSSONG",
        "Key_STOPCD",
        "Key_RECORD",
        "Key_REWIND",
        "Key_PHONE",
        "Key_ISO",
        "Key_CONFIG",
        "Key_HOMEPAGE",
        "Key_REFRESH",
        "Key_EXIT",
        "Key_MOVE",
        "Key_EDIT",
        "Key_SCROLLUP",
        "Key_SCROLLDOWN",
        "Key_KPLEFTPAREN",
        "Key_KPRIGHTPAREN"
    };
    for (int i = 0; i < 181; ++i) {
        KeyStringName[KeyBoardKeyName[i]] = static_cast<Event::Keyboard::LinuxKeyboardKeyCode>(i);
    }
#endif
}

void LDDrift::input::Keyboard::SetKeyTarget(const std::pmr::vector<Event::Keyboard::LinuxKeyboardKeyCode>& keys) {
    for (const auto& key : keys) {
        TargetKeys.insert(key);
    }
}

bool LDDrift::input::Keyboard::InputIsChar(const LD_lint& target) {
    if (target >= 65 && target <= 90) {
        return true;
    }
    if (target >= 97 && target <= 122) {
        return true;
    }
    return false;
}

void LDDrift::input::Keyboard::GetKeyInputEvent() {
#ifdef _WIN32
    for (const LD_uint& key : TargetKeys) {
        WindowsKeyCodes[key].Current = (GetAsyncKeyState(key) & 0x8000) != 0;
        ToUpdateValues.push_back(key);
    }
#elifdef __linux__
    if (TargetKeys.empty()) {
        return;
    }
    input_event event{};
    for (const int& file : fileKeyboardInputEvent_V) {
        while (true) {
            if (read(file, &event, sizeof(input_event)) != NO_EVENT_IS_AVAILABLE_TO_READ) {
                if (std::ranges::find(
                    TargetKeys, static_cast<LDDrift::Event::Keyboard::LinuxKeyboardKeyCode>(event.code)
                ) == TargetKeys.end()) {
                    continue;
                }
                if (event.type == EV_KEY) {
                    if (event.value == 0) {
                        LinuxKeyboard[event.code].Current = false;
                        ToUpdateValues.push_back(event.code);
                    } else if (event.value == 1) {
                        LinuxKeyboard[event.code].Current = true;
                        ToUpdateValues.push_back(event.code);
                    }
                }
            } else {
                break;
            }
        }
    }

#endif
}

bool LDDrift::input::Keyboard::IsKeyPressed(const Event::Keyboard::LinuxKeyboardKeyCode key) {
#ifdef __linux__
    GLB_assert(static_cast<LD_uint>(key) >= 0 && static_cast<LD_uint>(key) <= 125)
    return ((LinuxKeyboard[static_cast<LD_uint>(key)].Current == true) && (LinuxKeyboard[static_cast<LD_uint>(key)].
        Before == false));
#elifdef _WIN32
    GLB_assert(static_cast<LD_uint>(key) >= 0 && static_cast<LD_uint>(key) < 256)
    return WindowsKeyCodes[static_cast<LD_uint>(key)].Before == false && WindowsKeyCodes[static_cast<LD_uint>(key)].
        Current == true;
#endif
}

bool LDDrift::input::Keyboard::IsKeyHeld(const Event::Keyboard::LinuxKeyboardKeyCode key) {
#ifdef __linux__
    GLB_assert(static_cast<LD_uint>(key) >= 0 && static_cast<LD_uint>(key) <= 125);
    return ((LinuxKeyboard[static_cast<LD_uint>(key)].Current == true) && (LinuxKeyboard[static_cast<LD_uint>(key)].
        Before == true));
#elifdef _WIN32
    GLB_assert(static_cast<LD_uint>(key) >= 0 && static_cast<LD_uint>(key) < 256)
    return WindowsKeyCodes[key].Before == true && WindowsKeyCodes[key].Current == true;
#endif
}

bool LDDrift::input::Keyboard::IsKeyReleased(const Event::Keyboard::LinuxKeyboardKeyCode key) {
#ifdef __linux__
    GLB_assert(static_cast<LD_uint>(key) >= 0 && static_cast<LD_uint>(key) <= 125);
    return ((LinuxKeyboard[static_cast<LD_uint>(key)].Current == false) && (LinuxKeyboard[static_cast<LD_uint>(key)]
        .
        Before == true));
#elifdef _WIN32
    GLB_assert(key >= 0 && key < 256)
    return WindowsKeyCodes[key].Before == true && WindowsKeyCodes[key].Current == false;
#endif
}

std::pmr::vector<LDDrift::Event::Keyboard::LinuxKeyboardKeyCode> LDDrift::input::Keyboard::GetKeyPressed() {
#ifdef __linux__
    std::pmr::vector<LDDrift::Event::Keyboard::LinuxKeyboardKeyCode> LKeyCodes; // linux key codes
    for (const auto& key : TargetKeys) {
        if (LinuxKeyboard[static_cast<LD_uint>(key)].Current == true && LinuxKeyboard[static_cast<LD_uint>(key)].
            Before
            == false) {
            LKeyCodes.push_back(key);
        }
    }
    return LKeyCodes;
#elifdef _WIN32
    std::pmr::vector<LD_lint> WKeyCodes; // windows key codes
    for (const LD_uint& key : TargetKeys) {
        if (WindowsKeyCodes[key].Before == false && WindowsKeyCodes[key].Current == true) {
            WKeyCodes.push_back(key);
        }
    }
    return WKeyCodes;
#endif
}

void LDDrift::input::Keyboard::SetKeyTarget(const std::string& key) {
    TargetKeys.insert(KeyStringName[key]);
}

std::pmr::vector<LDDrift::Event::Keyboard::LinuxKeyboardKeyCode> LDDrift::input::Keyboard::GetKeyHeld() {
#ifdef __linux__
    std::pmr::vector<LDDrift::Event::Keyboard::LinuxKeyboardKeyCode> LKeyCodes; // linux key codes
    for (const auto& key : TargetKeys) {
        if (LinuxKeyboard[static_cast<LD_uint>(key)].Current == true && LinuxKeyboard[static_cast<LD_uint>(key)].
            Before
            == true) {
            LKeyCodes.push_back(key);
        }
    }
    return LKeyCodes;
#elifdef _WIN32
    std::pmr::vector<LD_lint> WKeyCodes; // windows key codes
    for (const LD_uint& key : TargetKeys) {
        if (WindowsKeyCodes[key].Before == true && WindowsKeyCodes[key].Current == true) {
            WKeyCodes.push_back(key);
        }
    }
    return WKeyCodes;
#endif
}

std::pmr::vector<LDDrift::Event::Keyboard::LinuxKeyboardKeyCode> LDDrift::input::Keyboard::GetKeyReleased() {
#ifdef __linux__
    std::pmr::vector<LDDrift::Event::Keyboard::LinuxKeyboardKeyCode> LKeyCodes; // linux key codes
    for (const auto& key : TargetKeys) {
        if (LinuxKeyboard[static_cast<LD_uint>(key)].Current == false && LinuxKeyboard[static_cast<LD_uint>(key)].
            Before
            == true) {
            LKeyCodes.push_back(key);
        }
    }
    return LKeyCodes;
#elifdef _WIN32
    std::pmr::vector<LD_lint> WKeyCodes; // windows key codes
    for (const LD_uint& key : TargetKeys) {
        if (WindowsKeyCodes[key].Before == true && WindowsKeyCodes[key].Current == false) {
            WKeyCodes.push_back(key);
        }
    }
    return WKeyCodes;
#endif
}

void LDDrift::input::Keyboard::Update() {
    if (ToUpdateValues.empty()) {
        return;
    }
#ifdef __linux__
    for (const LD_uint value : ToUpdateValues) {
        LinuxKeyboard[value].Before = LinuxKeyboard[value].Current;
        LinuxKeyboard[value].Current = LinuxKeyboard[value].Before ? true : false;
    }
#elifdef _WIN32
    for (const LD_uint& value : ToUpdateValues) {
        WindowsKeyCodes[value].Before = WindowsKeyCodes[value].Current;
    }
#endif
    ToUpdateValues.clear();
}

void LDDrift::input::Keyboard::Destroy() {
    CloseFileKeyboardInputEvent();
}

//////////////// mouse input event ////////////////

void LDDrift::input::Mouse::Init() {
#ifdef __linux__
    std::pmr::vector<std::string> mouseFilesOfInputEvent;
    for (const std::filesystem::path FileMouseInputEventPath = "/dev/input/by-id/";
         const std::filesystem::directory_entry& entry : std::filesystem::directory_iterator(FileMouseInputEventPath)) {
        const std::string stringPath = entry.path().string();
        const bool find = (
            stringPath.find("usb-") != std::string::npos && stringPath.find("-event-mouse") != std::string::npos
        );
        if (find == false) {
            continue;
        }
        mouseFilesOfInputEvent.push_back(stringPath);
    }
    OpenFileMouseInputEvent(mouseFilesOfInputEvent);
    for (LD_uint MouseCode = 0; MouseCode < 5; ++MouseCode) {
        LinuxMouse.push_back({.Before = false, .Current = false});
    }
#elifdef _WIN32
    for (LD_uint counter = 0; counter < 256; ++counter) {
        WindowsKeyCodes[counter] = {false, false};
    }
#endif
}

void LDDrift::input::Mouse::GetMouseInputEvent() {
#ifdef __linux__

    MouseXMove = 0.0f;
    MouseYMove = 0.0f;

    input_event event{};
    for (const int& file : fileMouseInputEvent_V) {
        while (true) {
            if (read(file, &event, sizeof(input_event)) != NO_EVENT_IS_AVAILABLE_TO_READ) {
                if (event.type == EV_KEY) {
                    if (event.value == 1) {
                        const LD_uint MouseCode = event.code - 272;
                        LinuxMouse[MouseCode].Current = true;
                    } else if (event.value == 0) {
                        LinuxMouse[event.code - 272].Current = false;
                    }
                }
                if (event.type == EV_REL && event.code == REL_WHEEL) {
                    if (event.value == 120) {
                        scrollOfMouseIsUp = true;
                        scrollOfMouseIsDown = false;
                    } else if (event.value == -120) {
                        scrollOfMouseIsDown = true;
                        scrollOfMouseIsUp = false;
                    }
                }
                if (event.type == EV_KEY) {
                    if (event.code == REL_X) {
                        MouseXMove = event.value;
                    }
                    if (event.code == REL_Y) {
                        MouseYMove = event.value;
                    }
                }
            } else {
                break;
            }
        }
    }
#elifdef _WIN32
    for (const LD_uint& key : TargetKeys) {
        WindowsKeyCodes[key].Current = (GetAsyncKeyState(key) & 0x8000) != 0;
        ToUpdateValues.push_back(key);
    }
#endif
}

LDDrift::VecPos2D LDDrift::input::Mouse::GetCursorGlobalPos(GLFWwindow* window) {
    double Mousex = 0, Mousey = 0;
    glfwGetCursorPos(window, &Mousex, &Mousey);
    int Windowx = 0, Windowy = 0;
    glfwGetWindowPos(window, &Windowx, &Windowy);
    return LDDrift::VecPos2D{
        static_cast<std::float32_t>(Mousex + Windowx),
        static_cast<std::float32_t>(Mousey + Windowy)
    };
}

bool LDDrift::input::Mouse::IsLeftMouseButtonPressed() {
#ifdef __linux__
    constexpr LD_lint LeftMouseButton = 0;
    return LinuxMouse[LeftMouseButton].Before == false && LinuxMouse[LeftMouseButton].Current == true;
#elifdef _WIN32
    return WindowsKeyCodes[VK_LBUTTON].Before == false && WindowsKeyCodes[VK_LBUTTON].Current == true;
#endif
}

bool LDDrift::input::Mouse::IsLeftMouseButtonHeld() {
#ifdef __linux__
    constexpr LD_lint LeftMouseButton = 0;
    return LinuxMouse[LeftMouseButton].Before == true && LinuxMouse[LeftMouseButton].Current == true;
#elifdef _WIN32
    return WindowsKeyCodes[VK_LBUTTON].Before == true && WindowsKeyCodes[VK_LBUTTON].Current == true;
#endif
}

bool LDDrift::input::Mouse::IsLeftMouseButtonReleased() {
#ifdef __linux__
    constexpr LD_lint LeftMouseButton = 0;
    return LinuxMouse[LeftMouseButton].Before == true && LinuxMouse[LeftMouseButton].Current == false;
#elifdef _WIN32
    return WindowsKeyCodes[VK_LBUTTON].Before == true && WindowsKeyCodes[VK_LBUTTON].Current == false;
#endif
}

bool LDDrift::input::Mouse::IsRightMouseButtonPressed() {
#ifdef __linux__
    constexpr LD_lint RightMouseButton = 1;
    return LinuxMouse[RightMouseButton].Before == false && LinuxMouse[RightMouseButton].Current == true;
#elifdef _WIN32
    return WindowsKeyCodes[VK_RBUTTON].Before == false && WindowsKeyCodes[VK_RBUTTON].Current == true;
#endif
}

bool LDDrift::input::Mouse::IsRightMouseButtonHeld() {
#ifdef __linux__
    constexpr LD_lint RightMouseButton = 1;
    return LinuxMouse[RightMouseButton].Before == true && LinuxMouse[RightMouseButton].Current == true;
#elifdef _WIN32
    return WindowsKeyCodes[VK_RBUTTON].Before == true && WindowsKeyCodes[VK_RBUTTON].Current == true;
#endif
}

bool LDDrift::input::Mouse::IsRightMouseButtonReleased() {
#ifdef __linux__
    constexpr LD_lint RightMouseButton = 1;
    return LinuxMouse[RightMouseButton].Before == true && LinuxMouse[RightMouseButton].Current == false;
#elifdef _WIN32
    return WindowsKeyCodes[VK_RBUTTON].Before == true && WindowsKeyCodes[VK_RBUTTON].Current == false;
#endif
}

bool LDDrift::input::Mouse::IsMiddleMouseButtonPressed() {
#ifdef __linux__
    constexpr LD_lint MiddleMouseButton = 2;
    return LinuxMouse[MiddleMouseButton].Before == false && LinuxMouse[MiddleMouseButton].Current == true;
#elifdef _WIN32
    return WindowsKeyCodes[VM_MBUTTON].Before == false && WindowsKeyCodes[VM_MBUTTON].Current == true;
#endif
}

bool LDDrift::input::Mouse::IsMiddleMouseButtonHeld() {
#ifdef __linux__
    constexpr LD_lint MiddleMouseButton = 2;
    return LinuxMouse[MiddleMouseButton].Before == true && LinuxMouse[MiddleMouseButton].Current == true;
#elifdef _WIN32
    return WindowsKeyCodes[VK_MBUTTON].Before == true && WindowsKeyCodes[VM_MBUTTON].Current == true;
#endif
}

bool LDDrift::input::Mouse::IsMiddleMouseButtonReleased() {
#ifdef __linux__
    constexpr LD_lint MiddleMouseButton = 2;
    return LinuxMouse[MiddleMouseButton].Before == true && LinuxMouse[MiddleMouseButton].Current == false;
#elifdef _WIN32
    return WindowsKeyCodes[VK_MBUTTON].Before == true && WindowsKeyCodes[VM_MBUTTON].Current == false;
#endif
}

bool LDDrift::input::Mouse::IsXButton1Pressed() {
#ifdef __linux__
    constexpr LD_lint XButton1 = 3;
    return LinuxMouse[XButton1].Before == false && LinuxMouse[XButton1].Current == true;
#elifdef _WIN32
    return WindowsKeyCodes[VK_XBUTTON1].Before == false && WindowsKeyCodes[VK_XBUTTON1].Current == true;
#endif
}

bool LDDrift::input::Mouse::IsXButton1Held() {
#ifdef __linux__
    constexpr LD_lint XButton1 = 3;
    return LinuxMouse[XButton1].Before == true && LinuxMouse[XButton1].Current == true;
#elifdef _WIN32
    return WindowsKeyCodes[VK_XBUTTON1].Before == true && WindowsKeyCodes[VK_XBUTTON1].Current == true;
#endif
}

bool LDDrift::input::Mouse::IsXButton1Released() {
#ifdef __linux__
    constexpr LD_lint XButton1 = 3;
    return LinuxMouse[XButton1].Before == true && LinuxMouse[XButton1].Current == false;
#elifdef _WIN32
    return WindowsKeyCodes[VK_XBUTTON1].Before == true && WindowsKeyCodes[VK_XBUTTON1].Current == false;
#endif
}

bool LDDrift::input::Mouse::IsXButton2Pressed() {
#ifdef __linux__
    constexpr LD_lint XButton2 = 4;
    return LinuxMouse[XButton2].Before == false && LinuxMouse[XButton2].Current == true;
#elifdef _WIN32
    return WindowsKeyCodes[VK_XBUTTON2].Before == false && WindowsKeyCodes[VK_XBUTTON2].Current == true;
#endif
}

bool LDDrift::input::Mouse::IsXButton2Held() {
#ifdef __linux__
    constexpr LD_lint XButton2 = 4;
    return LinuxMouse[XButton2].Before == true && LinuxMouse[XButton2].Current == true;
#elifdef _WIN32
    return WindowsKeyCodes[VK_XBUTTON2].Before == true && WindowsKeyCodes[VK_XBUTTON2].Current == true;
#endif
}

bool LDDrift::input::Mouse::IsXButton2Released() {
#ifdef __linux__
    constexpr LD_lint XButton2 = 4;
    return LinuxMouse[XButton2].Before == true && LinuxMouse[XButton2].Current == false;
#elifdef _WIN32
    return WindowsKeyCodes[VK_XBUTTON2].Before == true && WindowsKeyCodes[VK_XBUTTON2].Current == false;
#endif
}

void LDDrift::input::Mouse::Update() {
#ifdef __linux__
    for (auto& [Before, Current] : LinuxMouse) {
        Before = Current;
        Current = Before;
    }
#elifdef _WIN32
    for (const LD_uint& value : ToUpdateValues) {
        WindowsKeyCodes[value].Before = WindowsKeyCodes[value].Current;
    }
#endif
    scrollOfMouseIsDown = false;
    scrollOfMouseIsUp = false;
}

void LDDrift::input::Mouse::Destroy() {
    CloseFileMouseInputEvent();
}

void LDDrift::input::Mouse::ScrollCallback(GLFWwindow* window, double xOffset, double yOffset) {
    if (yOffset > 0.0) {
        scrollOfMouseIsUp = true;
    } else if (yOffset < 0.0) {
        scrollOfMouseIsDown = true;
    }
}

bool LDDrift::input::Mouse::ScrollDown() {
    return scrollOfMouseIsDown;
}

bool LDDrift::input::Mouse::ScrollUp() {
    return scrollOfMouseIsUp;
}

std::string LDDrift::input::ConvertKeyEnumToString(const Event::Keyboard::LinuxKeyboardKeyCode& target) {
    for (const auto& [_str, _enum] : LDDrift::KeyStringName) {
        if (_enum == target) {
            return _str;
        }
    }
    return NULL_STRING;
}

LDDrift::VecPos2D LDDrift::input::Mouse::GetCursorMovement() {
#ifdef __linux__
    return LDDrift::VecPos2D{MouseXMove, MouseYMove};
#endif
}

LDDrift::VecPos2D LDDrift::input::Mouse::GetCursorLocalPos(GLFWwindow* window) {
    double MouseX = 0, MouseY = 0;
    glfwGetCursorPos(window, &MouseX, &MouseY);
    return LDDrift::VecPos2D{static_cast<std::float32_t>(MouseX), static_cast<std::float32_t>(MouseY)};
}
