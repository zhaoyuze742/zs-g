#include "Renderer.h"
#include "Config.h"
#include <iostream>
#include <cmath>

const Color Color::White(1.0f, 1.0f, 1.0f);
const Color Color::Black(0.0f, 0.0f, 0.0f);
const Color Color::Red(0.91f, 0.27f, 0.38f);
const Color Color::Green(0.0f, 1.0f, 0.0f);
const Color Color::Blue(0.0f, 0.0f, 1.0f);
const Color Color::Yellow(1.0f, 1.0f, 0.0f);
const Color Color::Gray(0.5f, 0.5f, 0.5f);
const Color Color::DarkBlue(0.1f, 0.1f, 0.18f);
const Color Color::DarkGray(0.15f, 0.15f, 0.2f);

Renderer::Renderer() : window(nullptr), glContext(nullptr), font(nullptr), titleFont(nullptr), width(0), height(0) {
}

Renderer::~Renderer() {
    shutdown();
}

bool Renderer::init(int w, int h) {
    width = w;
    height = h;
    
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO) < 0) {
        std::cerr << "SDL init failed: " << SDL_GetError() << std::endl;
        return false;
    }
    
    if (TTF_Init() < 0) {
        std::cerr << "TTF init failed: " << SDL_GetError() << std::endl;
        return false;
    }
    
    if (Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 2, 2048) < 0) {
        std::cerr << "Mixer init failed: " << SDL_GetError() << std::endl;
    }
    
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 2);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 1);
    SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);
    
    window = SDL_CreateWindow(
        "Tactical Strike",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        width,
        height,
        SDL_WINDOW_OPENGL | SDL_WINDOW_SHOWN
    );
    
    if (!window) {
        std::cerr << "Window creation failed: " << SDL_GetError() << std::endl;
        return false;
    }
    
    glContext = SDL_GL_CreateContext(window);
    if (!glContext) {
        std::cerr << "GL context creation failed: " << SDL_GetError() << std::endl;
        return false;
    }
    
    glViewport(0, 0, width, height);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(0, width, height, 0, -1, 1);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    
    loadFonts();
    
    return true;
}

void Renderer::shutdown() {
    if (titleFont) TTF_CloseFont(titleFont);
    if (font) TTF_CloseFont(font);
    TTF_Quit();
    
    if (glContext) SDL_GL_DeleteContext(glContext);
    if (window) SDL_DestroyWindow(window);
    
    Mix_CloseAudio();
    SDL_Quit();
}

bool Renderer::loadFonts() {
    std::string fontPath = Config::getAssetPath("resources/fonts/font.ttf");
    
    font = TTF_OpenFont(fontPath.c_str(), 18);
    titleFont = TTF_OpenFont(fontPath.c_str(), 48);
    
    if (!font || !titleFont) {
        font = TTF_OpenFont("/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf", 18);
        titleFont = TTF_OpenFont("/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf", 48);
        
        if (!font || !titleFont) {
            std::cerr << "Failed to load fonts" << std::endl;
            return false;
        }
    }
    
    return true;
}

void Renderer::beginFrame() {
    glLoadIdentity();
}

void Renderer::endFrame() {
}

void Renderer::clear(const Color& color) {
    glClearColor(color.r, color.g, color.b, color.a);
    glClear(GL_COLOR_BUFFER_BIT);
}

void Renderer::present() {
    SDL_GL_SwapWindow(window);
}

void Renderer::drawRect(float x, float y, float w, float h, const Color& color) {
    glColor4f(color.r, color.g, color.b, color.a);
    glBegin(GL_QUADS);
    glVertex2f(x, y);
    glVertex2f(x + w, y);
    glVertex2f(x + w, y + h);
    glVertex2f(x, y + h);
    glEnd();
}

void Renderer::drawCircle(float x, float y, float radius, const Color& color) {
    glColor4f(color.r, color.g, color.b, color.a);
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(x, y);
    for (int i = 0; i <= 360; i += 10) {
        float angle = i * 3.14159f / 180.0f;
        glVertex2f(x + cos(angle) * radius, y + sin(angle) * radius);
    }
    glEnd();
}

void Renderer::drawLine(float x1, float y1, float x2, float y2, const Color& color) {
    glColor4f(color.r, color.g, color.b, color.a);
    glBegin(GL_LINES);
    glVertex2f(x1, y1);
    glVertex2f(x2, y2);
    glEnd();
}

void Renderer::drawText(const std::string& text, float x, float y, float size, const Color& color, bool centered) {
    if (text.empty() || !font) return;
    
    SDL_Color sdlColor = {
        static_cast<Uint8>(color.r * 255),
        static_cast<Uint8>(color.g * 255),
        static_cast<Uint8>(color.b * 255),
        static_cast<Uint8>(color.a * 255)
    };
    
    SDL_Surface* surface = TTF_RenderUTF8_Blended(font, text.c_str(), sdlColor);
    if (!surface) return;
    
    GLuint texture;
    glGenTextures(1, &texture);
    glBindTexture(GL_TEXTURE_2D, texture);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, surface->w, surface->h, 0, GL_RGBA, GL_UNSIGNED_BYTE, surface->pixels);
    
    float w = static_cast<float>(surface->w) * (size / 18.0f);
    float h = static_cast<float>(surface->h) * (size / 18.0f);
    
    if (centered) {
        x -= w / 2;
        y -= h / 2;
    }
    
    glEnable(GL_TEXTURE_2D);
    glColor4f(color.r, color.g, color.b, color.a);
    glBegin(GL_QUADS);
    glTexCoord2f(0, 0); glVertex2f(x, y);
    glTexCoord2f(1, 0); glVertex2f(x + w, y);
    glTexCoord2f(1, 1); glVertex2f(x + w, y + h);
    glTexCoord2f(0, 1); glVertex2f(x, y + h);
    glEnd();
    glDisable(GL_TEXTURE_2D);
    
    glDeleteTextures(1, &texture);
    SDL_FreeSurface(surface);
}

void Renderer::setViewport(int x, int y, int w, int h) {
    glViewport(x, y, w, h);
}

void Renderer::drawCrosshair(float x, float y, float size, const Color& color) {
    float halfSize = size / 2;
    float gap = size / 4;
    
    glColor4f(color.r, color.g, color.b, color.a);
    glBegin(GL_LINES);
    
    glVertex2f(x - halfSize, y);
    glVertex2f(x - gap, y);
    glVertex2f(x + gap, y);
    glVertex2f(x + halfSize, y);
    glVertex2f(x, y - halfSize);
    glVertex2f(x, y - gap);
    glVertex2f(x, y + gap);
    glVertex2f(x, y + halfSize);
    
    glEnd();
}
