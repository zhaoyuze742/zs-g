#ifndef CONFIG_H
#define CONFIG_H

#include <string>
#include <vector>
#include <filesystem>

struct Config {
    static const int SCREEN_WIDTH = 1280;
    static const int SCREEN_HEIGHT = 720;
    static const int FPS = 60;
    
    static const float PLAYER_SPEED;
    static const float PLAYER_CROUCH_SPEED;
    static const float PLAYER_JUMP_HEIGHT;
    static const float MOUSE_SENSITIVITY;
    
    static const float DEFAULT_FOV;
    static const float AIM_FOV;
    
    static std::string language;
    static std::string assetPath;
    static std::vector<std::string> assetRoots;
    
    static void init();
    static std::string getAssetPath(const std::string& filename);
};

#endif
