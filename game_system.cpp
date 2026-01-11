#include "game_system.hpp"
#include "format"
#include "draw_functions.hpp"


Game* game = nullptr;

Game::Game()=default;

void Game::drawUI(){
    int bound_size = 60;
    Color ui_bg_color = {20, 20, 20, 240};

    DrawRectangle(0,0, windowSize.x, bound_size, ui_bg_color);
    DrawRectangle(0,bound_size, bound_size, windowSize.y, ui_bg_color);
    DrawRectangle(bound_size,windowSize.y-bound_size, windowSize.x-bound_size, bound_size, ui_bg_color);
    DrawRectangle(windowSize.x-bound_size,bound_size, bound_size, windowSize.y-bound_size, ui_bg_color);

    DrawFPS(10,10);
    DrawDefaultText( (std::to_string(min_fps)), 14, 20, 30, ORANGE);
    DrawDefaultText( (std::to_string(max_fps)), 14, 60, 30, BLUE);

    DrawDefaultText( ("ms: "+std::format("{:.1f}", GetFrameTime()*1000)), 20, 120,
                     10, WHITE);
    DrawDefaultText( ("delta: "+std::format("{:.2f}", delta_time)), 20, 200,
                     10, WHITE);


    DrawDefaultText( ("x: "+std::format("{:.0f}",
                                        GetScreenToWorld2D(game->mouse_pos, game->camera).x)),
                     16, 10, windowSize.y-25, WHITE);

    DrawDefaultText( ("y: "+std::format("{:.0f}",
                                        GetScreenToWorld2D(game->mouse_pos, game->camera).y)),
                     16,80, windowSize.y-25,WHITE);

    DrawDefaultText( ("wx: "+std::format("{:.0f}", mouse_pos.x)), 16,
                     windowSize.x-140, windowSize.y-25, WHITE);
    DrawDefaultText( ("wy: "+std::format("{:.0f}", mouse_pos.y)),16,
                     windowSize.x-70,windowSize.y-25,  WHITE);


    DrawDefaultText( ("n: "+std::to_string(particles.size())), 20,
                     windowSize.x-160,10,WHITE);
    DrawDefaultText( ("drawn: "+std::to_string(drawn_particles)), 20,
                     windowSize.x-350,10,WHITE);

    //SLIDER
    ui.drawPlayerButtons();
    ui.drawOptionDebug();
    ui.drawSpeedSlides();
    if(ui.game_speed_slider<1){
        DrawRectangle(0, 0, windowSize.x, windowSize.y,
                      {0, 121, 241, static_cast<unsigned char>(50-ui.game_speed_slider*50)});
    }

    if(state == PAUSED){
        const int fontsize = 80;
        DrawDefaultText("Paused", fontsize, windowSize.x / 2 - fontsize * 2,
                        windowSize.y / 2 - fontsize * 2, {255, 255, 255, 50});
    }
    if(!draw_mode){
        const int fontsize = 50;
        DrawDefaultText("Drawing Disabled", fontsize, windowSize.x / 2 - fontsize * 4.2,
                        windowSize.y / 2 - fontsize * 2 + 50, {255, 255, 255, 50});
    }
}

void Game::update(){
    delta_time = GetFrameTime();
    current_fps = GetFPS();
    min_fps = current_fps < min_fps && current_fps > 0 ? current_fps : min_fps;
    max_fps = current_fps > max_fps ? current_fps : max_fps;
    if(windowSize.x != GetScreenWidth() || windowSize.y != GetScreenHeight()){
        windowSize = {GetScreenWidth(), GetScreenHeight()};
        initRenderer();
    }
    drawn_particles = 0;

    delta_time *= (float)map_range_to_pow_range(ui.game_speed_slider,
                                                0, 2, 0, 60, 2);

    delta_time>1 ? delta_time=1: delta_time;

    ui.update((float)windowSize.x, (float)windowSize.y);
}

void Game::initRenderer(){
    m_renderTexture = LoadRenderTexture(windowSize.x, windowSize.y);
}

void Game::initCamera(){
    camera.target = (Vector2) {gameSize.x/2.0f, gameSize.y/2.0f};
    camera.offset = (Vector2) {windowSize.x/2.0f, windowSize.y/2.0f};
    camera.zoom = 1.0f;
}
void Game::updateCamera(){
    //HANDLE ZOOM
    float zoom_factor = map_range(camera.zoom, MIN_ZOOM, MAX_ZOOM, 0.05f, 1.0);
    float mouse_move = GetMouseWheelMove();

    if(mouse_move != 0){
        camera.zoom += (mouse_move*zoom_factor); //Zoom Factor is a percentage value
        if (camera.zoom > MAX_ZOOM) camera.zoom = MAX_ZOOM;
        else if (camera.zoom < MIN_ZOOM) camera.zoom = MIN_ZOOM;
    }

    //HANDLE MOVEMENT
    if (IsMouseButtonDown(MOUSE_BUTTON_RIGHT)){
        Vector2 delta = GetMouseDelta();
        delta = Vector2Scale(delta, -1.0f/camera.zoom);
        camera.target = Vector2Add(camera.target, delta);
        camera.offset = (Vector2) {windowSize.x/2.0f, windowSize.y/2.0f};
    }
    if(IsMouseButtonPressed(MOUSE_BUTTON_MIDDLE)){
        initCamera();
    }
}


void Game::init(IVector2 game_size, IVector2 window_size, bool is_debug_mode){
    gameSize = game_size;
    windowSize = window_size;

    debug_mode = is_debug_mode;
    grid = {gameSize.x, gameSize.y, GRID_SIZE};
    particles.reserve(NUM_PARTICLES);
    ui = GameUI{};
    ui.init();

    for (int i = 0; i < NUM_PARTICLES; ++i) {
        particles.push_back(Particle::createRandom(i, {gameSize.x, gameSize.y}, GRID_SIZE));
        //particles[i] = Particle::createRandom(i);
    }
    /*
    for (int i = 0; i < SCREEN_X; ++i) {
        for (int j = 0; j < SCREEN_Y; ++j) {
            particles.push_back((Particle){Vector2((float)i,(float)j),
                                           Vector2(0.f,0.f),
                                           Vector2(0.f,0.f),
                                           1,
                                           BLUE,
                                           randomBoolean(0.05f),
                                           false});
        }
    }*/
    initRenderer();

}
