#ifndef PARTICLES_LIFE_SIMULATION_PARTICLE_HPP
#define PARTICLES_LIFE_SIMULATION_PARTICLE_HPP

#include "vector"
#include "raylib.h"

using std::vector;

enum InteractionBehaviors{
    DIES,
    KILLS,
    STICKS,
    REPELS,
    PUSH,
    AVOID
};

const int PAR_SPEED_PER_FRAME = 1;
const int PAR_MAX_SPEED = PAR_SPEED_PER_FRAME;//max speed is 1 block per frame or 60 per second

class Particle{
public:
    Vector2 next_pos;
    Vector2 pos;
    Vector2 prev_pos;
    Vector2 draw_pos;
    Vector2 prev_draw_pos;
    Vector2 vel;
    Vector2 acc;
    Color base_color;
    Color current_color;
    float mass;
    int size;
    bool alive;
    bool selected;
    bool snap_grid;
    int id;
    IVector2 current_cell = {0, 0};

    Particle();

    Particle(Vector2 position, Vector2 velocity, Vector2 acceleration, float fmass, int isize,
             Color col, bool is_alive, bool snap_to_grid, int index_id);

    void draw();

    void update(Grid *grid, vector<Particle> *particles, float delta_time);

    void avoidBehavior(Grid *grid, IVector2 new_current_cell, array<int, 8> cells_around);
    void repelBehavior(Grid *grid, vector<Particle> *particles);

    void updateDrawPos(Grid *grid);

    void computeForce(Particle &other);

    void interactParticles(vector<int> others, vector<Particle> *particles);

    void interactAround(array<int, 8> cells_around, vector<Particle> *particles);

    void interactOtherParticle(Particle *other);

    void calculateNextCell();

    static Particle createRandom(int par_id, IVector2 container_size, int particle_size);
};




#endif //PARTICLES_LIFE_SIMULATION_PARTICLE_HPP
