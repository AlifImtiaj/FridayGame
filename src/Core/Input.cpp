#include "Core/Input.h"

namespace Friday {
// tried to assign them in the class, but couldn't do it, probably because of static, idk
const bool* Input::m_keys = nullptr;
int Input::m_keyCount = 0;
bool Input::m_previousState[SDL_SCANCODE_COUNT] = {};
bool Input::m_currentState[SDL_SCANCODE_COUNT] = {};

bool Input::Init() {
    // initializes the m_keys array
    m_keys = SDL_GetKeyboardState(&m_keyCount);

    // sets all the element of these 2 arrays false
    for (int i = 0; i < SDL_SCANCODE_COUNT; i++) {
        m_previousState[i] = false;
        m_currentState[i] = false;
    }

    if (!m_keys) {
        return false;
    }

    // set to the true if the corresponding key has been pressed or not
    for (int i = 0; i < m_keyCount && i < SDL_SCANCODE_COUNT; i++) {
        m_currentState[i] = m_keys[i];
        m_previousState[i] = m_keys[i];
    }
    return true;
}

void Input::Update() {
    if (!m_keys) {
        return;
    }

    // sets the current state into the previous state
    for (int i = 0; i < SDL_SCANCODE_COUNT; i++) {
        m_previousState[i] = m_currentState[i];
    }

    // reset the current state
    for (int i = 0; i < SDL_SCANCODE_COUNT; i++) {
        m_currentState[i] = false;
    }


    // update with whether input is held or not
    for (int i = 0; i < m_keyCount && i < SDL_SCANCODE_COUNT; i++) {
        m_currentState[i] = m_keys[i];
    }

}
bool Input::GetKeyDown(SDL_Scancode scancode) {
    if (!m_previousState[scancode] && m_currentState[scancode])
        return true;
    else return false;
}
bool Input::GetKey(SDL_Scancode scancode) {
    return m_keys[scancode];
}
bool Input::GetKeyUp(SDL_Scancode scancode) {
    if (m_previousState[scancode] && !m_currentState[scancode])
        return true;
    else return false;
}
}