#include <iostream>
#include "Config.h"
#include "Renderer.h"
#include "Input.h"
#include "Game.h"
#include "Language.h"

int main(int argc, char** argv) {
    // Initialize config and language
    Config::init();
    Language::getInstance().loadLanguage("en");

    // Create renderer and input
    Renderer renderer;
    Input input;
    if (!renderer.init(1280, 720)) {
        std::cerr << "Failed to initialize renderer" << std::endl;
        return -1;
    }

    // Create and run simple game loop
    Game game(&renderer, &input);
    game.run();

    // Cleanup is handled by destructors
    return 0;
}
