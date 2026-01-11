#ifndef PARTICLES_LIFE_SIMULATION_GAME_SYSTEM_HPP
#define PARTICLES_LIFE_SIMULATION_GAME_SYSTEM_HPP

#include "raylib.h"
#include "raymath.h"
#include "grid.hpp"
#include "particle.hpp"
#include "game_ui.hpp"


enum GameState{
    START,
    RUNNING,
    PAUSED,
    FAST,
    END
};

class Game{
public:
    IVector2 gameSize;
    IVector2 windowSize;
    GameState state;
    Vector2 mouse_pos;
    Camera2D camera;
    Grid grid;
    GameUI ui;
    std::vector<Particle> particles;

    RenderTexture2D m_renderTexture;

    int current_fps;
    int min_fps=10000;
    int max_fps;
    float delta_time;
    int drawn_particles;

    bool debug_mode = false;
    bool draw_mode = true;

    // Constructors
    Game();

    // Member functions
    void drawUI();
    void update();
    void initRenderer();
    void initCamera();
    void updateCamera();
    void init(IVector2 game_size, IVector2 window_size, bool is_debug_mode = false);

};

// Declare the global game instance
extern Game* game;

#endif //PARTICLES_LIFE_SIMULATION_GAME_SYSTEM_HPP
