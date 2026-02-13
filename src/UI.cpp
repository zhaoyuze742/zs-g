#include "UI.h"
#include <iostream>
#include <vector>

UI::UI(Renderer* _renderer, Language* _language) : renderer(_renderer), language(_language), selected(0), lastConfirmed(-1) {
    if (renderer) {
        // retrieve initial width/height from renderer if available
        width = renderer->getWidth();
        height = renderer->getHeight();
    }
}

UI::~UI() {}

void UI::renderMainMenu(Input& input) {
    if (!renderer || !language) return;
    // Draw title and menu items
    int w = renderer->getWidth();
    int h = renderer->getHeight();

    // Update selection from input
    if (input.isKeyPressed(SDL_SCANCODE_DOWN)) {
        selected = (selected + 1) % 5;
    } else if (input.isKeyPressed(SDL_SCANCODE_UP)) {
        selected = (selected + 5 - 1) % 5;
    } else if (input.isKeyPressed(SDL_SCANCODE_RETURN) || input.isKeyPressed(SDL_SCANCODE_KP_ENTER)) {
        lastConfirmed = selected;
    }

    // Title (localizable)
    std::string title = language->get("game_title");
    renderer->drawText(title, w/2.0f, 60.0f, 48.0f, Color::White, true);

    // Menu items labels
    std::vector<std::string> items = {
        language->get("menu.start_game"),
        language->get("menu.weapon_customization"),
        language->get("menu.settings"),
        language->get("menu.language"),
        language->get("menu.exit")
    };

    for (size_t i = 0; i < items.size(); ++i) {
        float y = 140.0f + i * 40.0f;
        float x = w / 2.0f;
        Color c = (i == (size_t)selected) ? Color::Yellow : Color::White;
        renderer->drawText(items[i], x, y, 24.0f, c, true);
    }
}

int UI::pollSelection() {
    return lastConfirmed;
}

void UI::resetSelection() {
    lastConfirmed = -1;
}
