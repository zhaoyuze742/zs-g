cmake_minimum_required(VERSION 3.10)
project(TacticalStrike)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(SDL2 REQUIRED)
find_package(SDL2_mixer REQUIRED)
find_package(SDL2_ttf REQUIRED)
find_package(OpenGL REQUIRED)

include_directories(${SDL2_INCLUDE_DIRS} ${SDL2_MIXER_INCLUDE_DIRS} ${SDL2_TTF_INCLUDE_DIRS})

set(SOURCES
    src/main.cpp
    src/Game.cpp
    src/Renderer.cpp
    src/Input.cpp
    src/Language.cpp
    src/Config.cpp
    src/WeaponSystem.cpp
    src/Weapon.cpp
    src/UI.cpp
)

add_executable(TacticalStrike ${SOURCES})

target_link_libraries(TacticalStrike 
    ${SDL2_LIBRARIES} 
    ${SDL2_MIXER_LIBRARIES}
    ${SDL2_TTF_LIBRARIES}
    OpenGL::GL
    pthread
)
