#define RAYGUI_IMPLEMENTATION
#include "raygui.h"
#include "./media/raygui_styles/style_dark.h"

#include "raylib.h"
#include "game_ui.hpp"
#include "game_system.hpp"

void GameUI::init(const std::string& font_ttf) {
    GuiLoadStyleDark();
    font = LoadFontEx(font_ttf.c_str(), 32, 0, 250);
    GuiSetFont(font);
}

void GameUI::setFont(const std::string& font_ttf) const {
    GuiSetFont(font);
}

void GameUI::drawSpeedSlides() {
    if(game->state == GameState::FAST) { game_speed_slider=1; return; }
    GuiSliderPro((Rectangle){windowSizeX-300, windowSizeY-50,200, 15},
              "Speed", "", &game_speed_slider, 0, 2, 5);
    game_speed_slider = snap_to_values(game_speed_slider, {0.5, 1, 1.5}, 0.05);

    DrawLineEx({windowSizeX-300+50, windowSizeY-30},
               {windowSizeX-300+50, windowSizeY-25}, 1, WHITE); //0.5

    DrawLineEx({windowSizeX-300+100, windowSizeY-30},
               {windowSizeX-300+100, windowSizeY-25}, 1, WHITE); //1.0

    DrawLineEx({windowSizeX-300+150, windowSizeY-30},
               {windowSizeX-300+150, windowSizeY-25}, 1, WHITE); //1.5
}
void GameUI::drawOptionDebug(){
    GuiCheckBox((Rectangle){60, windowSizeY-50,15, 15},
                "Debug Mode", &game->debug_mode);
}

void GameUI::drawPlayerButtons(){
    //PAUSE AND PLAY BUTTON
    if(GuiButton((Rectangle){windowSizeX/2-37, 10,32, 32},"")){
        if(game->state != GameState::PAUSED){
            game->state = GameState::PAUSED;
            game->draw_mode = true;
        }else{
            game->state = GameState::RUNNING;
            game->draw_mode = true;
        }
        SetTargetFPS(60);
    }
    game->state != GameState::PAUSED ?
    GuiDrawIcon(GuiIconName::ICON_PLAYER_PAUSE, windowSizeX/2-37,10,2, BLUE) :
    GuiDrawIcon(GuiIconName::ICON_PLAYER_PLAY, windowSizeX/2-37,10,2, BLUE);

    //PLAY AND FASFOWARD BUTTON
    if(GuiButton((Rectangle){windowSizeX/2+5, 10,32, 32},"")){
        if(game->state != GameState::FAST){
            game->state = GameState::FAST;
            SetTargetFPS(0);
        }else{
            game->state = GameState::RUNNING;
            game->draw_mode = true;
            SetTargetFPS(60);
        }

    }
    if(game->state == GameState::FAST){
        GuiDrawIcon(GuiIconName::ICON_PLAYER_PLAY, windowSizeX/2+5,10,2, BLUE);

        if(GuiButton((Rectangle){windowSizeX/2+42, 10,32, 32},"")){
            game->draw_mode = !game->draw_mode;
        }

        game->draw_mode ?
        GuiDrawIcon(GuiIconName::ICON_EYE_OFF, windowSizeX/2+42,10,2, BLUE)
        : GuiDrawIcon(GuiIconName::ICON_EYE_ON, windowSizeX/2+42,10,2, BLUE);

    }else{
        GuiDrawIcon(GuiIconName::ICON_PLAYER_NEXT, windowSizeX/2+5,10,2, BLUE);
    }

}

void GameUI::update(float window_size_x, float window_size_y) {
    windowSizeX = window_size_x;
    windowSizeY = window_size_y;
}


void GameUI::stop() {
    UnloadFont(font);
}