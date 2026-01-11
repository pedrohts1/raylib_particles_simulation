#include <iostream>
#include "format"
#include "random"
#include "optional"
#include "vector"
#include "raylib.h"
#include "raymath.h"
#include "my_functions.hpp"
#include "main.hpp"
#include "grid.hpp"
#include "game_system.hpp"
#include "particle.hpp"
#include "draw_functions.hpp"

using std::vector;
using std::format;


    Particle::Particle() : next_pos{0,0}, pos{0, 0}, prev_pos{0, 0},draw_pos{0, 0}, prev_draw_pos{0, 0}, vel{0, 0}, acc{0, 0},
                 base_color{WHITE}, current_color{WHITE}, mass(1.0f), size(1), alive(false), selected(false),snap_grid(false), id(-1), current_cell{0, 0} {}

    Particle::Particle(Vector2 position, Vector2 velocity, Vector2 acceleration, float fmass, int isize, Color col, bool is_alive, bool snap_to_grid, int index_id){
        next_pos = position;
        pos = position;
        prev_pos = position;
        draw_pos = position;
        prev_draw_pos = position;
        vel = velocity;
        acc = acceleration;
        base_color = col;
        current_color = col;
        mass = fmass;
        size = isize;
        alive = is_alive;
        selected = false;
        snap_grid = snap_to_grid;
        id = index_id;
    }


    Particle Particle::createRandom(int par_id, IVector2 container_size, int particle_size){
        Vector2 position = {(float) GetRandomValue(0, container_size.x),
                            (float) GetRandomValue(0, container_size.y)};
        Vector2 velocity = {randomFValueNegOrPos(PAR_MAX_SPEED*particle_size/100, PAR_MAX_SPEED*particle_size),
                            randomFValueNegOrPos(PAR_MAX_SPEED*particle_size/100, PAR_MAX_SPEED*particle_size)};
        //Vector2 velocity = { randomBoolean() ? (float)-PAR_MAX_SPEED : (float)PAR_MAX_SPEED, randomBoolean() ? (float)-PAR_MAX_SPEED : (float)PAR_MAX_SPEED};
        Vector2 acceleration = {0.0, 0.0};
        Color col = {static_cast<unsigned char>(GetRandomValue(0,255)),
                     static_cast<unsigned char>(GetRandomValue(0,255)),
                     static_cast<unsigned char>(GetRandomValue(0,255)), 255};

        return {position, velocity, acceleration, 1, particle_size, WHITE, true, true, par_id};
    }


void Particle::draw(){
        if(!alive){
            return;
        }

        if(selected){
            current_color = GREEN;

            Color grid_col = {230, 41, 55, 100};
            //DrawRectangle(draw_pos.x-size, draw_pos.y-size, size, size, grid_col);
            //DrawRectangle(draw_pos.x, draw_pos.y-size, size, size, grid_col);
            //DrawRectangle(draw_pos.x+size, draw_pos.y-size, size, size, grid_col);
            //DrawRectangle(draw_pos.x-size, draw_pos.y, size, size, grid_col);
            //DrawRectangle(draw_pos.x+size, draw_pos.y, size, size, grid_col);
            //DrawRectangle(draw_pos.x-size, draw_pos.y+size, size, size, grid_col);
            //DrawRectangle(draw_pos.x, draw_pos.y+size, size, size, grid_col);
            //DrawRectangle(draw_pos.x+size, draw_pos.y+size, size, size, grid_col);
        }else{
            current_color = base_color;
        }

        if(size > 1){
            DrawRectangle(draw_pos.x, draw_pos.y, size, size, current_color);
        }else{
            DrawPixel(draw_pos.x, draw_pos.y, current_color);
        }

        if(game->debug_mode){
            float angle = findVelocityAngle(vel.x, vel.y, true);
            drawAngleArrow(angle, draw_pos.x+size/2,draw_pos.y+size/2,size/5,size/10,WHITE);
        }

    }

    void Particle::update(Grid *grid, vector<Particle> *particles, float delta_time){
        if(!alive){
            return;
        }
        if(game->state == GameState::FAST) {
            delta_time = 1;
            vel = Vector2ClampValue(vel, (float)-PAR_SPEED_PER_FRAME*(float)size, (float)PAR_SPEED_PER_FRAME*(float)size);
        }
        vel = Vector2ClampValue(vel, (float)-PAR_MAX_SPEED*(float)size*60, (float)PAR_MAX_SPEED*(float)size*60);

        prev_draw_pos = draw_pos;
        prev_pos = pos;
        //vel.x *= (1.0f - 0.01 * GetFrameTime()); // Apply friction to x-velocity
        //vel.y *= (1.0f - 0.01 * GetFrameTime()); // Apply friction to y-velocity
        pos.x += vel.x * delta_time;
        pos.y += vel.y * delta_time;
        vel.x += acc.x * delta_time;
        vel.y += acc.y * delta_time;
        acc = {0,0};

        next_pos = Vector2Add(pos, Vector2Scale(vel, delta_time));


        // Wrap position around screen edges
        pos.x = fmod(pos.x + grid->width, grid->width);
        pos.y = fmod(pos.y + grid->height, grid->height);
        updateDrawPos(grid);

        std::optional<IVector2> new_current_cell = grid->find_my_cell(draw_pos,grid->cell_size);
        if(!new_current_cell) return;

        array<int, 8> cells_around = grid->get_cells_around(new_current_cell->x, new_current_cell->y);

        //avoidBehavior(grid, *new_current_cell, cells_around);
        repelBehavior(grid, particles);

        // Check if the position has changed
        if (draw_pos.x != prev_draw_pos.x || draw_pos.y != prev_draw_pos.y) {
            grid->cells[current_cell.x][current_cell.y].par_index = -1;
            current_cell = *new_current_cell;
            grid->cells[current_cell.x][current_cell.y].par_index = id;
        }
        //interactAround(cells_around, particles);

        //vector<int> par_in_radius = find_particles_in_radius(grid, 5,current_cell.x, current_cell.y);
        //interactParticles(par_in_radius, particles);

    }

    void Particle::repelBehavior(Grid *grid, vector<Particle> *particles){
        vector<int> par_in_radius = grid->find_particles_in_radius(10,current_cell.x, current_cell.y);

        for (int par_id: par_in_radius) {
            acc.x -= (pos.x - particles->at(par_id).pos.x) * 0.05;
            acc.y -= (pos.y - particles->at(par_id).pos.y) * 0.05;
        }
    }

    void Particle::avoidBehavior(Grid *grid, IVector2 new_current_cell, array<int, 8> cells_around){
        //AVOID
        if((new_current_cell.x != current_cell.x || new_current_cell.y != current_cell.y) &&
           grid->cells[new_current_cell.x][new_current_cell.y].par_index != -1){
            if(randomBoolean()){ //Random chooses up or down side
                if(cells_around[1] == -1) { //UP CELL
                    pos.y += size;
                }else if(cells_around[6] == -1) { //DOWN CELL
                    pos.y -= size;
                }else{
                    pos = prev_pos;
                }
            }else{
                if(cells_around[6] == -1) { //DOWN CELL
                    pos.y -= size;
                }else if(cells_around[1] == -1) { //UP CELL
                    pos.y += size;
                }else{
                    pos = prev_pos;
                }
            }
            //pos = prev_pos; #Make particles glue to each other
            updateDrawPos(grid);
        }
    }

    void Particle::updateDrawPos(Grid *grid){
        //printf("Checking POSX: %f against SCREEN_X: %d\n", pos.x, SCREEN_X);
        if(snap_grid){
            draw_pos.x = roundToMultipleInt((int)pos.x, grid->cell_size);
            draw_pos.y = roundToMultipleInt((int)pos.y, grid->cell_size);
            //printf("POSX: %f, DRAWPOSX: %f ", pos.x,draw_pos.x);
            //printf("POSY: %f, DRAWPOSY: %f \n", pos.y,draw_pos.y);
        }else {
            draw_pos = pos;
        }

    }

    void Particle::computeForce(Particle &other) {
        float separationStrength = 0.5f;
        float alignmentStrength = 0.8f;
        float cohesionStrength = 0.005f;
        Vector2 steer = {0.0f, 0.0f};

        float distance = Vector2Distance(pos, other.pos);
        Vector2 diff = Vector2Subtract(pos, other.pos);
        diff = Vector2Normalize(diff);
        diff = Vector2Scale(diff, separationStrength / distance); // Scale by strength and distance
        steer = Vector2Add(steer, diff);

        //steer = Vector2Scale(steer, 1.0f / count);

        Vector2 sep = steer;

        //ALIGNAMENT
        Vector2 averageVel = {0.0f, 0.0f};
        averageVel = Vector2Add(averageVel, other.vel);
        //averageVel = Vector2Scale(averageVel, 1.0f / count);
        // Scale to apply alignment strength
        averageVel = Vector2Scale(Vector2Subtract(averageVel, vel), alignmentStrength);
        Vector2 ali = averageVel;

        //COHESION
        Vector2 centerMass = {0.0f, 0.0f};
        centerMass = Vector2Add(centerMass, other.pos);
        //centerMass = Vector2Scale(centerMass, 1.0f / count);
        // Calculate direction toward center of mass
        Vector2 direction = Vector2Subtract(centerMass, pos);
        direction = Vector2Scale(Vector2Normalize(direction), cohesionStrength);
        Vector2 coh =  direction;

        acc = Vector2Scale(Vector2Add(Vector2Add(sep, ali), coh), 10);
    }

    void Particle::interactParticles(vector<int> others, vector<Particle> *particles){
        if(others.empty()){
            current_color = GRAY;
            return;
        }
        for (int index : others) {
            Particle &other = (*particles)[index];
            current_color = SKYBLUE;
            /*
            if(Vector2Distance(draw_pos, other_particle.draw_pos) < SCREEN_Y/2){
                //continue;
                //if(Vector2Distance(pos, other_particle.pos) < 40) continue;
                DrawLine(pos.x+ size/2,
                         pos.y+ size/2,
                         other_particle.pos.x+ size/2,
                         other_particle.pos.y+ size/2, RED);
            }

            float separationDistance = 20;
            float repulsionStrength = 400;
            Vector2 diff = Vector2Subtract(other.pos, pos);
            float dist = Vector2Length(diff);
            if (dist < separationDistance) {
                diff = Vector2Normalize(diff);
                acc = Vector2Scale(diff, repulsionStrength / dist);
            }*/
            //computeLennardJonesForce(other);
            computeForce(other);
        }
    }

    void Particle::interactAround(array<int, 8> cells_around, vector<Particle> *particles){
        for (int cell:cells_around) {
            Particle &other = (*particles)[cell];
            if(cell != -1){
                /*
                if(Vector2Distance(draw_pos, other.draw_pos) < 5){
                    //continue;
                    //if(Vector2Distance(pos, other_particle.pos) < 40) continue;
                    DrawLine(pos.x+ size/2,
                             pos.y+ size/2,
                             other.pos.x+ size/2,
                             other.pos.y+ size/2, RED);
                }*/
                interactOtherParticle(&other);
            }
        }
    }

    void Particle::interactOtherParticle(Particle *other){

        /*if(Vector2Distance(draw_pos, other->draw_pos) < size){
            //other.draw_pos

            Vector2 collisionVector = { pos.x - other->pos.x, pos.y - other->pos.y };
            float distance = std::sqrt(collisionVector.x * collisionVector.x + collisionVector.y * collisionVector.y);

            if (distance < 0.0001f) distance = 0.0001f; // Avoid division by zero
            // Normalize the collision vector
            Vector2 direction = { collisionVector.x / distance, collisionVector.y / distance };

            // Calculate relative velocity
            Vector2 relativeVelocity = { vel.x - other->vel.x, vel.y - other->vel.y };

            // Calculate velocity along the collision direction
            float velocityAlongCollision = relativeVelocity.x * direction.x + relativeVelocity.y * direction.y;

            // Ignore if particles are moving apart
            if (velocityAlongCollision > 0) return;

            // Calculate impulse scalar for elastic collision
            float impulse = (2.0f * velocityAlongCollision) / (mass + other->mass);

            // Apply impulse to the velocities of each particle
            vel.x -= impulse * other->mass * direction.x;
            vel.y -= impulse * other->mass * direction.y;
            other->vel.x += impulse * mass * direction.x;
            other->vel.y += impulse * mass * direction.y;

            // Optional: Resolve overlap by moving particles apart based on their masses
            float overlap = 1.0f - distance;
            pos.x += direction.x * overlap * (other->mass / (mass + other->mass));
            pos.y += direction.y * overlap * (other->mass / (mass + other->mass));
            other->pos.x -= direction.x * overlap * (mass / (mass + other->mass));
            other->pos.y -= direction.y * overlap * (mass / (mass + other->mass));

        }*/

    }

    void Particle::calculateNextCell(){
        Vector2 next_pos = Vector2Add(pos, vel);

    }


