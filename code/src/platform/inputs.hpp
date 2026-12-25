#pragma once

#include "platform/window.hpp"
#include <glm/ext/vector_float2.hpp>

// Constants
constexpr static int _MAX_RESSETABLE_KEY_COUNT = 20;
constexpr static int _MAX_KEY_COUNT = 347; // 346 max keycode
constexpr static int _MAX_MOUSE_BUTTON_COUNT = 5;

constexpr static bool _INPUTS_TEST_MODE_ = false;

// Structs
struct MouseInputs
{
    glm::vec2 MousePosition = glm::vec2();
    glm::vec2 MouseDeltaPosition = glm::vec2();
    glm::vec2 MouseScrollOffset = glm::vec2();
    char MouseButton[_MAX_MOUSE_BUTTON_COUNT] = {};
    char MouseButtonDown[_MAX_MOUSE_BUTTON_COUNT] = {};
    char MouseButtonUp[_MAX_MOUSE_BUTTON_COUNT] = {};
    GLenum Status = {};
};

struct KeyboardInputs
{
    int Key[_MAX_KEY_COUNT] = {};
    char KeyDown[_MAX_KEY_COUNT] = {};
    char KeyUp[_MAX_KEY_COUNT] {};
};

class Inputs
{
private:
    static MouseInputs Mouse;
    static KeyboardInputs Keyboard;

    static int RESETTABLE_KEYS[_MAX_RESSETABLE_KEY_COUNT];
    static int RESETTABLE_KEY_COUNT;
    static glm::vec2 LAST_MOUSE_POSITION;
    static char TEST_MODE;
    static char ReceivedMousePositionUpdate;
    static Window* WindowData;

    // Callbacks
        static void KeyCallback(GLFWwindow* window, int key, int scancode, int action, int mods);
        static void CursorPositionCallback(GLFWwindow* window, double xpos, double ypos);
        static void MouseButtonCallback(GLFWwindow* window, int button, int action, int mods);
        static void ScrollCallback(GLFWwindow* window, double xoffset, double yoffset);
    // --------

public:
    static void Initialize(Window& window);
    static void Update();

    static void SetMouseStatus(Window& window, GLenum status); // GLFW_CURSOR_DISABLED, GLFW_CURSOR_HIDDEN, GLFW_CURSOR_NORMAL

    static glm::vec2 GetMousePosition();
    static glm::vec2 GetMouseDelta();
    static glm::vec2 GetMouseScroll();

    static bool MouseButtonDown(int button);
    static bool MouseButtonPressed(int button);
    static bool MouseButtonReleased(int button);

    static bool KeyButtonDown(int key);
    static bool KeyButtonPressed(int key);
    static bool KeyButtonReleased(int key);
};
