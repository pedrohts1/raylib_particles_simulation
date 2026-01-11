#include "raylib.h"
#include "raymath.h"
#include "cmath"
#include "draw_functions.hpp"
#include "game_system.hpp"

void drawAngleArrow(float angle, float posx, float posy, float head_size, float length, Color color){
    // Calculate the position of the tip of the arrow based on the angle and length
    Vector2 tipPos = {
            posx + length * cos(angle),
            posy + length * sin(angle)
    };
    // Calculate the left and right sides of the arrowhead with an offset of 30 degrees
    Vector2 leftPos = {
            tipPos.x - head_size * cos(angle - 30 * DEG2RAD),  // 30 degrees for the left side
            tipPos.y - head_size * sin(angle - 30 * DEG2RAD)
    };

    Vector2 rightPos = {
            tipPos.x - head_size * cos(angle + 30 * DEG2RAD),  // 30 degrees for the right side
            tipPos.y - head_size * sin(angle + 30 * DEG2RAD)
    };
    // Draw the arrowhead as a polygon (4 vertices: tip, left, right, back)
    Vector2 points[3] = {leftPos, tipPos, rightPos};

    // Draw the polygon (arrowhead with indent)
    DrawSplineLinear(points, 3, head_size/4, color);
}

void DrawDefaultText(std::string text, float fontsize, int posx, int posy, Color color){
    DrawTextEx(game->ui.font, text.c_str(), {(float)posx,(float)posy},
               fontsize, fontsize/10, color);
}

