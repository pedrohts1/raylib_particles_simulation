#ifndef PARTICLES_LIFE_SIMULATION_DRAW_FUNCTIONS_HPP
#define PARTICLES_LIFE_SIMULATION_DRAW_FUNCTIONS_HPP

#include "string"

void drawAngleArrow(float angle, float posx, float posy, float head_size=5, float length=5, Color color=WHITE);

void DrawDefaultText(std::string text, float fontsize, int posx, int posy, Color color);

#endif //PARTICLES_LIFE_SIMULATION_DRAW_FUNCTIONS_HPP
