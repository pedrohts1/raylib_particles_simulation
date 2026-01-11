#include <iostream>
#include "raylib.h"
#include "rlgl.h"
#include "raymath.h"
#include "vector"
#include "string"
#include "format"
#include <cmath>
#include "my_functions.hpp"
#include "main.hpp"
#include "game_system.hpp"
#include "grid.hpp"
#include "particle.hpp"


using std::string; using std::vector;


void loadGame(){

}

void handleInput(){
    game->mouse_pos = GetMousePosition();

    if(IsKeyPressed(KEY_SPACE)){
        game->state = game->state == GameState::PAUSED ? GameState::RUNNING : GameState::PAUSED;
        game->draw_mode = true;

        SetTargetFPS(60);
    }
    if(IsKeyPressed(KEY_R)){
        game->state = GameState::RUNNING;
        game->draw_mode = true;
        SetTargetFPS(60);
    }
    if(IsKeyPressed(KEY_D)){
        game->draw_mode = !game->draw_mode;
    }

    if(IsMouseButtonPressed(MOUSE_LEFT_BUTTON)){
        std::optional<IVector2> cell = game->grid.find_my_cell(GetScreenToWorld2D(game->mouse_pos, game->camera), game->grid.cell_size);
        if(!cell) return;

        int par_index = game->grid.cells[cell->x][cell->y].par_index;
        if(par_index != -1){
            game->particles[par_index].selected = !game->particles[par_index].selected;
        }
    }

}


int main() {
    std::printf("Hello\n");
    SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    InitWindow(SCREEN_X, SCREEN_Y, "Raylib");

    InitAudioDevice();
    SetTargetFPS(60);

    game = new Game();
    game->init({GAME_X, GAME_Y}, {SCREEN_X, SCREEN_Y}, false);
    game->initCamera();

    loadGame();

    while (!WindowShouldClose()) {
        //Updating
        handleInput();
        game->update();
        if (game->state != GameState::PAUSED){
            for (Particle &particle : game->particles) {
                particle.update(&game->grid, &game->particles, game->delta_time);
            }
        }

        if(!game->draw_mode){
            BeginDrawing();
            ClearBackground(BLACK);

            game->drawUI();
            EndDrawing();
            continue;
        }

        //Drawing
        game->updateCamera();

        BeginTextureMode(game->m_renderTexture);
        BeginMode2D(game->camera);
        ClearBackground(BLACK);

        for (Particle &particle : game->particles) {
            float halfWidth = game->windowSize.x / 2.0f / game->camera.zoom;
            float halfHeight = game->windowSize.y / 2.0f / game->camera.zoom;

            Vector2 screenMin = Vector2Subtract(game->camera.target, {halfWidth, halfHeight});
            Vector2 screenMax = Vector2Add(game->camera.target, {halfWidth, halfHeight});

            if (particle.draw_pos.x + particle.size > screenMin.x && particle.draw_pos.x < screenMax.x &&
                particle.draw_pos.y + particle.size > screenMin.y && particle.draw_pos.y < screenMax.y) {
                particle.draw();
                game->drawn_particles ++;
                //printf("%d\n", particle.id);
            }
            //particle.draw();
        }
        game->grid.draw_grid();



        EndMode2D();
        EndTextureMode();


        BeginDrawing();
        ClearBackground(BLACK);

        DrawTexturePro(game->m_renderTexture.texture,
                       { 0, 0, (float)game->m_renderTexture.texture.width,
                                -(float)game->m_renderTexture.texture.height},
                       { 0, 0, (float)game->m_renderTexture.texture.width,
                                (float)game->m_renderTexture.texture.height},
                                {0, 0}, 0, WHITE);
        game->drawUI();
        EndDrawing();
    }
    UnloadRenderTexture(game->m_renderTexture);
    CloseAudioDevice();
    CloseWindow();

    return 0;
}

