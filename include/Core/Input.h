#pragma once
#include "SDL3/SDL_keyboard.h"
#include "SDL3/SDL_keycode.h"

namespace Friday {
// forward declaring this function so that input class know that Engine exists;
class Engine;

class Input {
    // making this a friend class of Input class so that Engine can call Input::Init() and Input::Update()
    // even if they are private functions and no other class can call Init() or Update()
    friend class Engine;
private:
    static const bool* m_keys;
    static int m_keyCount;

    static bool m_previousState[SDL_SCANCODE_COUNT];
    static bool m_currentState[SDL_SCANCODE_COUNT];

    static bool Init();
    static void Update();

public:
    

public:

    static bool GetKeyDown(SDL_Scancode scancode);
    static bool GetKey(SDL_Scancode scancode);
    static bool GetKeyUp(SDL_Scancode scancode);

private:


};
}