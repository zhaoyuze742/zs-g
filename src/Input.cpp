#include "Input.h"

Input::Input() : mouseDelta(0, 0), gameState(GameState::MAIN_MENU), quit(false) {
    keyboardState = SDL_GetKeyboardState(nullptr);
    
    for (int i = 0; i < SDL_NUM_SCANCODES; i++) {
        keysDown[i] = false;
        keysPressed[i] = false;
    }
    
    for (int i = 0; i < 3; i++) {
        mouseButtonsDown[i] = false;
        mouseButtonsPressed[i] = false;
    }
}

Input::~Input() {
}

void Input::update() {
    for (int i = 0; i < SDL_NUM_SCANCODES; i++) {
        keysPressed[i] = false;
    }
    
    for (int i = 0; i < 3; i++) {
        mouseButtonsPressed[i] = false;
    }
    
    resetMouseDelta();
    
    while (SDL_PollEvent(&event)) {
        switch (event.type) {
            case SDL_QUIT:
                quit = true;
                break;
                
            case SDL_KEYDOWN:
                if (event.key.repeat == 0) {
                    keysPressed[event.key.keysym.scancode] = true;
                    keysDown[event.key.keysym.scancode] = true;
                }
                break;
                
            case SDL_KEYUP:
                keysDown[event.key.keysym.scancode] = false;
                break;
                
            case SDL_MOUSEBUTTONDOWN:
                if (event.button.button >= 1 && event.button.button <= 3) {
                    mouseButtonsPressed[event.button.button - 1] = true;
                    mouseButtonsDown[event.button.button - 1] = true;
                }
                break;
                
            case SDL_MOUSEBUTTONUP:
                if (event.button.button >= 1 && event.button.button <= 3) {
                    mouseButtonsDown[event.button.button - 1] = false;
                }
                break;
                
            case SDL_MOUSEMOTION:
                mouseDelta.x = static_cast<float>(event.motion.xrel);
                mouseDelta.y = static_cast<float>(event.motion.yrel);
                break;
        }
    }
}

bool Input::isKeyDown(SDL_Scancode key) const {
    return keysDown[key];
}

bool Input::isKeyPressed(SDL_Scancode key) const {
    return keysPressed[key];
}

bool Input::isMouseButtonDown(int button) const {
    if (button >= 1 && button <= 3) {
        return mouseButtonsDown[button - 1];
    }
    return false;
}

bool Input::isMouseButtonPressed(int button) const {
    if (button >= 1 && button <= 3) {
        return mouseButtonsPressed[button - 1];
    }
    return false;
}

void Input::showCursor(bool show) {
    if (show) {
        SDL_ShowCursor(SDL_ENABLE);
    } else {
        SDL_ShowCursor(SDL_DISABLE);
    }
}

void Input::grabCursor(bool grab) {
    if (grab) {
        SDL_SetRelativeMouseMode(SDL_TRUE);
    } else {
        SDL_SetRelativeMouseMode(SDL_FALSE);
    }
}
