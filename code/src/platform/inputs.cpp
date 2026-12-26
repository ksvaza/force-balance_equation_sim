#include "platform/inputs.hpp"
#include "GLFW/glfw3.h"

#include <stdio.h>

// Static variable initializations
MouseInputs Inputs::Mouse = MouseInputs();
KeyboardInputs Inputs::Keyboard = KeyboardInputs();
int Inputs::RESETTABLE_KEYS[_MAX_RESSETABLE_KEY_COUNT] = {};
int Inputs::RESETTABLE_KEY_COUNT = {};
glm::vec2 Inputs::LAST_MOUSE_POSITION = {};
char Inputs::TEST_MODE = _INPUTS_TEST_MODE_;
char Inputs::ReceivedMousePositionUpdate = {};
Window* Inputs::WindowData = {};


void Inputs::Initialize(Window &window)
{
    // Set all keys to 0
    for (int i = 0; i < _MAX_KEY_COUNT; i++)
    {
        Keyboard.Key[i] = 0;
        Keyboard.KeyDown[i] = 0;
        Keyboard.KeyUp[i] = 0;
    }
    // Set all mouse buttons to 0
    for (int i = 0; i < _MAX_MOUSE_BUTTON_COUNT; i++)
    {
        Mouse.MouseButton[i] = 0;
        Mouse.MouseButtonDown[i] = 0;
        Mouse.MouseButtonUp[i] = 0;
    }
    // Set all resettable keys to 0
    for (int i = 0; i < _MAX_RESSETABLE_KEY_COUNT; i++)
    {
        RESETTABLE_KEYS[i] = 0;
    }
    // Set last mouse position to 0
    LAST_MOUSE_POSITION = glm::vec2(0.0f, 0.0f);

    // Set callbacks
    glfwSetKeyCallback(window.handle, KeyCallback);
    glfwSetCursorPosCallback(window.handle, CursorPositionCallback);
    glfwSetMouseButtonCallback(window.handle, MouseButtonCallback);
    glfwSetScrollCallback(window.handle, ScrollCallback);
    
    // sussy
    //glfwSetInputMode(*window, GLFW_CURSOR, GLFW_CURSOR_CAPTURED);

    // vajag
    if (glfwRawMouseMotionSupported()) { glfwSetInputMode(window.handle, GLFW_RAW_MOUSE_MOTION, GLFW_TRUE); }

    WindowData = &window;
}

void Inputs::Update()
{
    if (RESETTABLE_KEY_COUNT > 0)
    {
        for (int i = 0; i < RESETTABLE_KEY_COUNT; i++)
        {
            Keyboard.KeyDown[RESETTABLE_KEYS[i]] = 0;
            Keyboard.KeyUp[RESETTABLE_KEYS[i]] = 0;
        }
        RESETTABLE_KEY_COUNT = 0;
    }
    for (int i = 0; i < _MAX_MOUSE_BUTTON_COUNT; i++)
    {
        Mouse.MouseButtonDown[i] = 0;
        Mouse.MouseButtonUp[i] = 0;
    }
    if (ReceivedMousePositionUpdate)
    {
        Mouse.MouseDeltaPosition = Mouse.MousePosition - LAST_MOUSE_POSITION;
        LAST_MOUSE_POSITION = Mouse.MousePosition;
        ReceivedMousePositionUpdate = 0;
    } else
    {
        Mouse.MouseDeltaPosition = glm::vec2(0.0f, 0.0f);
    }
    Mouse.MouseScrollOffset = glm::vec2();
}

void Inputs::SetMouseStatus(Window& window, GLenum status)
{
    glfwSetInputMode(window.handle, GLFW_CURSOR, status);
    Mouse.Status = status;
}

glm::vec2 Inputs::GetMousePosition()
{
    return Mouse.MousePosition;
}

glm::vec2 Inputs::GetMouseDelta()
{
    return Mouse.MouseDeltaPosition;
}

glm::vec2 Inputs::GetMouseScroll()
{
    return Mouse.MouseScrollOffset;
}

bool Inputs::MouseButtonDown(int button)
{
    return ((button < _MAX_MOUSE_BUTTON_COUNT) && (button >= 0)) ? Mouse.MouseButton[button] : false;
}

bool Inputs::MouseButtonPressed(int button)
{
    return ((button < _MAX_MOUSE_BUTTON_COUNT) && (button >= 0)) ? Mouse.MouseButtonDown[button] : false;
}

bool Inputs::MouseButtonReleased(int button)
{
    return ((button < _MAX_MOUSE_BUTTON_COUNT) && (button >= 0)) ? Mouse.MouseButtonUp[button] : false;
}

bool Inputs::KeyButtonDown(int key)
{
    return ((key < _MAX_KEY_COUNT) && (key >= 0)) ? Keyboard.Key[key] : false;
}

bool Inputs::KeyButtonPressed(int key)
{
    return ((key < _MAX_KEY_COUNT) && (key >= 0)) ? Keyboard.KeyDown[key] : false;
}

bool Inputs::KeyButtonReleased(int key)
{
    return ((key < _MAX_KEY_COUNT) && (key >= 0)) ? Keyboard.KeyUp[key] : false;
}

// Callbacks
// --------------------------------------------------------------------------------------------------------------------------------

void Inputs::KeyCallback(GLFWwindow* window, int key, int scancode, int action, int mods)
{
    (void)window; (void)scancode; (void)mods;

    if (key >= _MAX_KEY_COUNT) { return; }

    Keyboard.Key[key] = action;

    if (action == GLFW_PRESS) { Keyboard.KeyDown[key] = 1; }
    else if (!action) { Keyboard.KeyUp[key] = 1; }

    RESETTABLE_KEYS[RESETTABLE_KEY_COUNT] = key;
    RESETTABLE_KEY_COUNT++;

    if (TEST_MODE)
    {
        if (action) { printf("Key: %d : %c pressed\n", key, key); }
        else { printf("Key: %d : %c released\n", key, key); }
    }

    //if (Keyboard.KeyDown[key]) { printf("%c", key); }

    if (RESETTABLE_KEY_COUNT >= _MAX_RESSETABLE_KEY_COUNT) { printf("\n_MAX_RESSETABLE_KEY_COUNT of %d exceded\n\n", _MAX_RESSETABLE_KEY_COUNT); RESETTABLE_KEY_COUNT--; }
}

void Inputs::CursorPositionCallback(GLFWwindow* window, double xpos, double ypos)
{
    (void)window;

    Mouse.MousePosition = glm::vec2((float)xpos, WindowData->height - (float)ypos);
    ReceivedMousePositionUpdate = 1;
}

void Inputs::MouseButtonCallback(GLFWwindow* window, int button, int action, int mods)
{
    (void)window; (void)mods;

    if (button >= _MAX_MOUSE_BUTTON_COUNT) { return; }

    Mouse.MouseButton[button] = action;

    if (action)
    {
        Mouse.MouseButtonDown[button] = 1;
        if (TEST_MODE) { printf("Mouse button: %d pressed\n", button); }
    }
    else
    {
        Mouse.MouseButtonUp[button] = 1;
        if (TEST_MODE) { printf("Mouse button: %d released\n", button); }
    }
}

void Inputs::ScrollCallback(GLFWwindow* window, double xoffset, double yoffset)
{
    (void)window;

    Mouse.MouseScrollOffset = glm::vec2((float)xoffset, (float)yoffset);

    if (TEST_MODE)
    {
        if (xoffset < 0) { printf("Mouse scrolled right\n"); }
        else if (xoffset > 0) { printf("Mouse scrolled left\n"); }
        if (yoffset > 0) { printf("Mouse scrolled up\n"); }
        else if (yoffset < 0) { printf("Mouse scrolled down\n"); }
    }
}
