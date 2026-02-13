#ifndef GAME_H
#define GAME_H

#include "Renderer.h"
#include "Input.h"
#include "UI.h"
#include "WeaponSystem.h"

class Game {
public:
    Game(Renderer* renderer, Input* input);
    ~Game();

    bool init();
    void run();
    void cleanup();

private:
    Renderer* renderer;
    Input* input;
    UI* ui;
    WeaponSystem ws;
    enum class State { MENU, PLAYING, CUSTOM, SETTINGS, LANG } state;
    int menuSelected;
    bool running;
    // Simple 2D player state for demo (top-down style) or first-person approximation
    float playerX;
    float playerY;
    float yaw; // radians
    bool crouching;
};

#endif
