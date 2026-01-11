#include "my_functions.hpp"
#include <cmath>
#include <random>

#include "vector"

using std::vector;

float findVelocityAngle(float velx, float vely, bool in_radians){
    float radians = std::atan2(vely, velx);

    if(in_radians) return radians;
    return radians * (180.0/M_PI);
}

int randomIValueNegOrPos(int min, int max){
    std::random_device rd; // obtain a random number from hardware
    std::mt19937 gen(rd()); // seed the generator
    std::uniform_int_distribution<> distr(min, max); // define the range

    int value = distr(gen);
    value = randomBoolean() ? value : -value;

    return value;
}
float randomFValueNegOrPos(float min, float max){
    std::random_device rd; // obtain a random number from hardware
    std::mt19937 gen(rd()); // seed the generator
    std::uniform_real_distribution<> distr(min, max); // define the range

    float value = distr(gen);
    value = randomBoolean() ? value : -value;

    return value;
}
bool randomBoolean(float true_probability) {
    static std::default_random_engine generator(std::random_device{}());
    // With p = 0.5 you get equal probability for true and false
    static std::bernoulli_distribution distribution(true_probability);
    return distribution(generator);
}

int roundToMultipleInt(int val, int step){
    return (int)(step * std::round(val / step));
}

float roundToMultiple(float val, float step){
    return step * std::round(val / step);
}

double map_range(double x, double in_min, double in_max, double out_min, double out_max) {
    return (x - in_min) * (out_max - out_min) / (in_max - in_min) + out_min;
}

double map_range_to_pow_range(double x, double in_min, double in_max, double out_min, double out_max, int power){
    // Normalize the input value to [0,1]
    double normalizedValue = (x - in_min) / (in_max - in_min);

    // Clamp the normalized value between 0 and 1
    normalizedValue = std::max(0.0, std::min(1.0, normalizedValue));

    // Apply power function to make the curve more pronounced after your desired point
    double curvedValue = std::pow(normalizedValue, power);

    // Linear interpolation with the curved value
    return out_min + (out_max - out_min) * curvedValue;
}

int wrap_around_range(int x, int min, int max){
    return x < min ? max : (x > max ? min : x);
}

float snap_to_values(float x, vector<float> values, float strengh){
    for(float val: values) {
       if(fabsf(val-x) < strengh){
           return val;
       }
    }
    return x;
}