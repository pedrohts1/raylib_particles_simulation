#ifndef PARTICLES_LIFE_SIMULATION_MY_FUNCTIONS_H
#define PARTICLES_LIFE_SIMULATION_MY_FUNCTIONS_H

#include "vector"

const float epsilon = 0.0001f; //Required to do float comparision

struct IVector2{
    int x;
    int y;
};

float findVelocityAngle(float velx, float vely, bool in_radians = false);

bool randomBoolean(float true_probability = 0.5);

int randomIValueNegOrPos(int min, int max);
float randomFValueNegOrPos(float min, float max);

int roundToMultipleInt(int val, int step);

float roundToMultiple(float val, float step);

double map_range(double x, double in_min, double in_max, double out_min, double out_max);
double map_range_to_pow_range(double x, double in_min, double in_max, double out_min, double out_max, int power=2);

int wrap_around_range(int x, int min, int max);

float snap_to_values(float x, std::vector<float> values, float strengh);

#endif //PARTICLES_LIFE_SIMULATION_MY_FUNCTIONS_H
