#ifndef PARTICLES_LIFE_SIMULATION_GRID_HPP
#define PARTICLES_LIFE_SIMULATION_GRID_HPP

#include <iostream>
#include <cstring>
#include "vector"
#include "array"
#include "memory"
#include "my_functions.hpp"
#include "main.hpp"
#include "optional"

using std::vector;
using std::array;
using std::unique_ptr;

struct Cell{
    int row;
    int col;
    int par_index = -1;
};

class Grid{
    public:
    int width;
    int height;
    int rows;
    int cols;
    int cell_size;
    vector<vector<Cell>> cells; //2D Array cells[row][col] contains a index

    //unique_ptr<unique_ptr<Cell[]>[]> cells;

    Grid();
    Grid(int grid_width, int grid_height, int cellsize);
    void draw_grid() const;

    //Returns a vec with indexes of particles inside a square radius centered at a cell
    //the radius is the number of cells to search
    vector<int> find_particles_in_radius(int radius_in_cells, int center_row, int center_col);

    array<int, 8> get_cells_around(int cell_x, int cell_y);

    std::optional<IVector2> find_my_cell(Vector2 pos, int size);
};


#endif //PARTICLES_LIFE_SIMULATION_GRID_HPP
