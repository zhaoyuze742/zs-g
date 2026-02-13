#ifndef UI_H
#define UI_H

#include "Renderer.h"
#include "Language.h"
#include "Input.h"

class UI {
public:
    UI(Renderer* _renderer, Language* _language);
    ~UI();

    // Render the main menu screen (consumes input to navigate)
    void renderMainMenu(Input& input);

    // Return selected index when user confirms
    int pollSelection();
    void resetSelection();

    void setRenderer(Renderer* r){ renderer = r; }
    void setLanguage(Language* l){ language = l; }

private:
    Renderer* renderer;
    Language* language;
    int selected;
    int lastConfirmed;
    int width, height;
};

#endif
