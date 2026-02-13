#ifndef RENDERER_H
#define RENDERER_H

#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <SDL2/SDL_mixer.h>
#include <GL/gl.h>
#include <glm/glm.hpp>
#include <string>
#include <vector>

struct Color {
    float r, g, b, a;
    
    Color(float _r = 1.0f, float _g = 1.0f, float _b = 1.0f, float _a = 1.0f)
        : r(_r), g(_g), b(_b), a(_a) {}
    
    static const Color White;
    static const Color Black;
    static const Color Red;
    static const Color Green;
    static const Color Blue;
    static const Color Yellow;
    static const Color Gray;
    static const Color DarkBlue;
    static const Color DarkGray;
};

class Renderer {
public:
    Renderer();
    ~Renderer();
    
    bool init(int width, int height);
    void shutdown();
    
    void beginFrame();
    void endFrame();
    
    void clear(const Color& color = Color::DarkBlue);
    void present();
    
    void drawRect(float x, float y, float width, float height, const Color& color);
    void drawCircle(float x, float y, float radius, const Color& color);
    void drawLine(float x1, float y1, float x2, float y2, const Color& color);
    
    void drawText(const std::string& text, float x, float y, float size, const Color& color, bool centered = false);
    
    void setViewport(int x, int y, int width, int height);
    
    void drawCrosshair(float x, float y, float size, const Color& color);
    
    int getWidth() const { return width; }
    int getHeight() const { return height; }
    
private:
    SDL_Window* window;
    SDL_GLContext glContext;
    
    int width;
    int height;
    
    TTF_Font* font;
    TTF_Font* titleFont;
    
    bool loadFonts();
};

#endif
