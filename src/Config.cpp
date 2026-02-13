#include "Config.h"
#include <iostream>
#include <filesystem>
#include <filesystem>

namespace fs = std::filesystem;

const float Config::PLAYER_SPEED = 5.0f;
const float Config::PLAYER_CROUCH_SPEED = 2.5f;
const float Config::PLAYER_JUMP_HEIGHT = 1.5f;
const float Config::MOUSE_SENSITIVITY = 0.1f;

const float Config::DEFAULT_FOV = 75.0f;
const float Config::AIM_FOV = 45.0f;

std::string Config::language = "zh-CN";
std::string Config::assetPath = "";
std::vector<std::string> Config::assetRoots;

void Config::init() {
    fs::path exePath = fs::current_path();
    assetPath = exePath.string();
    // Prepare common asset roots for AppDir (AppImage) layouts
    assetRoots = {
        assetPath,            // current executable dir
        "./assets/",
        "./resources/",
        "./usr/share/TacticalStrike/assets/",
        "./AppDir/usr/share/TacticalStrike/assets/"
    };
    
    #ifdef _WIN32
    assetPath += "\\";
    #else
    assetPath += "/";
    #endif
    
    std::cout << "Asset path: " << assetPath << std::endl;
}

std::string Config::getAssetPath(const std::string& filename) {
    using namespace std::filesystem;
    // Try explicit roots first to support AppDir/AppImage packaging
    for (const auto& root : assetRoots) {
        path p = path(root) / filename;
        if (exists(p)) {
            return p.string();
        }
    }
    // Fallback to the original assetPath
    return (path(assetPath) / filename).string();
}
