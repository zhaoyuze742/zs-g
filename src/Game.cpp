#include "Game.h"
#include "UI.h"
#include "WeaponSystem.h"
#include "Language.h"
#include <chrono>
#include <thread>
#include <cmath>

Game::Game(Renderer* _renderer, Input* _input) : renderer(_renderer), input(_input), running(false), ui(nullptr), state(State::MENU), menuSelected(0), playerX(0.0f), playerY(0.0f), yaw(0.0f), crouching(false) {
}

Game::~Game() {
    cleanup();
}

bool Game::init() {
    if (!renderer || !input) return false;
    running = true;
    return true;
}

void Game::run() {
    if (!init()) return;
    // Initialize UI with language info
    if (!ui) ui = new UI(renderer, &Language::getInstance());
    // Initialize simple state
    playerX = 0.0f; playerY = 0.0f; yaw = 0.0f; crouching = false;
    auto lastTime = std::chrono::steady_clock::now();
    while (running) {
        input->update();
        if (input->shouldQuit()) {
            running = false;
            break;
        }

        // Compute delta time
        auto now = std::chrono::steady_clock::now();
        std::chrono::duration<float> delta = now - lastTime;
        lastTime = now;
        float dt = delta.count();

        // Rendering loop
        renderer->clear(Color::DarkBlue);
        renderer->beginFrame();

        int w = renderer->getWidth();
        int h = renderer->getHeight();

        // Simple state machine rendering
        if (state == State::MENU) {
            if (ui) ui->renderMainMenu(*input);
            int sel = ui ? ui->pollSelection() : -1;
            if (sel >= 0) {
                // Handle menu selections: 0 Start, 1 Customize, 2 Settings, 3 Language, 4 Exit
                switch (sel) {
                    case 0:
                        state = State::PLAYING;
                        running = true; // continue running and enter play state
                        break;
                    case 1:
                        state = State::CUSTOM;
                        break;
                    case 2:
                        state = State::SETTINGS;
                        break;
                    case 3:
                        Language::getInstance().cycleLanguage();
                        break;
                    case 4:
                        running = false;
                        break;
                }
            if (ui) ui->resetSelection();
            }
        } else if (state == State::PLAYING) {
            // Demo play state: simple movement & shooting
            // Update input-driven movement
            float speed = crouching ? 2.5f : 5.0f;
            if (input.isKeyDown(SDL_SCANCODE_W)) {
                playerX += cosf(yaw) * speed * dt;
                playerY += sinf(yaw) * speed * dt;
            }
            if (input.isKeyDown(SDL_SCANCODE_S)) {
                playerX -= cosf(yaw) * speed * dt;
                playerY -= sinf(yaw) * speed * dt;
            }
            if (input.isKeyDown(SDL_SCANCODE_A)) {
                playerX += -sinf(yaw) * speed * dt;
                playerY += cosf(yaw) * speed * dt;
            }
            if (input.isKeyDown(SDL_SCANCODE_D)) {
                playerX += sinf(yaw) * speed * dt;
                playerY += -cosf(yaw) * speed * dt;
            }
            // Update rotation from mouse
            yaw += input.getMouseDelta().x * 0.02f;
            // Clamp yaw to reasonable range
            if (yaw > 3.14159f) yaw -= 2.0f * 3.14159f; if (yaw < -3.14159f) yaw += 2.0f * 3.14159f;
            crouching = input.isKeyDown(SDL_SCANCODE_LSHIFT);
            // Shooting
            ws.updateCooldown(dt);
            if (ws.canFire() && input.isMouseButtonPressed(1)) {
                ws.fire();
            }
            // Weapon switching (1-6)
            if (input.isKeyPressed(SDL_SCANCODE_1)) ws.switchWeapon(0);
            if (input.isKeyPressed(SDL_SCANCODE_2)) ws.switchWeapon(1);
            if (input.isKeyPressed(SDL_SCANCODE_3)) ws.switchWeapon(2);
            if (input.isKeyPressed(SDL_SCANCODE_4)) ws.switchWeapon(3);
            if (input.isKeyPressed(SDL_SCANCODE_5)) ws.switchWeapon(4);
            if (input.isKeyPressed(SDL_SCANCODE_6)) ws.switchWeapon(5);
            // Render basic scene: crosshair and basic HUD info
            renderer->drawCrosshair(w/2.0f, h/2.0f, 20.0f, Color::White);
            // HUD: weapon name and ammo
            Weapon* cw = ws.getCurrentWeapon();
            if (cw) {
                std::string hud = cw->name + "  Ammo: " + std::to_string(cw->ammo) + "/" + std::to_string(cw->getMagSize());
                renderer->drawText(hud, 20.0f, h - 40.0f, 18.0f, Color::White, false);
            }
        } else if (state == State::CUSTOM) {
            // Placeholder for weapon customization screen
            renderer->drawText("Weapon Customization (demo)", w/2.0f, h/2.0f, 24.0f, Color::White, true);
        } else if (state == State::SETTINGS) {
            renderer->drawText("Settings (demo)", w/2.0f, h/2.0f, 24.0f, Color::White, true);
        }

        renderer->endFrame();
        renderer->present();

        // Cap frame rate
        std::this_thread::sleep_for(std::chrono::milliseconds(16));
    }
}

void Game::cleanup() {
    // no resources owned here for now
}
