#ifndef INPUT_H
#define INPUT_H

#include <SDL2/SDL.h>
#include <glm/glm.hpp>

enum class GameState {
    MAIN_MENU,
    PLAYING,
    PAUSED,
    CUSTOMIZATION,
    SETTINGS
};

class Input {
public:
    Input();
    ~Input();
    
    void update();
    
    bool isKeyDown(SDL_Scancode key) const;
    bool isKeyPressed(SDL_Scancode key) const;
    bool isMouseButtonDown(int button) const;
    bool isMouseButtonPressed(int button) const;
    
    glm::vec2 getMouseDelta() const { return mouseDelta; }
    void setMouseDelta(glm::vec2 delta) { mouseDelta = delta; }
    void resetMouseDelta() { mouseDelta = {0, 0}; }
    
    void showCursor(bool show);
    void grabCursor(bool grab);
    
    GameState getGameState() const { return gameState; }
    void setGameState(GameState state) { gameState = state; }
    
    bool shouldQuit() const { return quit; }
    void setQuit(bool q) { quit = q; }
    
private:
    const Uint8* keyboardState;
    SDL_Event event;
    
    bool keysDown[SDL_NUM_SCANCODES];
    bool keysPressed[SDL_NUM_SCANCODES];
    bool mouseButtonsDown[3];
    bool mouseButtonsPressed[3];
    
    glm::vec2 mouseDelta;
    
    GameState gameState;
    bool quit;
};

#endif
