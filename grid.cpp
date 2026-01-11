#include "raylib.h"
#include "grid.hpp"
#include "cmath"
#include "game_system.hpp"
#include "draw_functions.hpp"

Grid::Grid(int grid_width, int grid_height, int cellsize){
    width = grid_width;
    height = grid_height;
    rows = width / cellsize;
    cols = height / cellsize;
    cell_size = cellsize;
    cells = vector<vector<Cell>>(rows, vector<Cell>(cols, (Cell){}));
    /*
    cells = std::make_unique<unique_ptr<Cell[]>[]>(rows);
    for (int i = 0; i < rows; ++i) {
        cells[i] = std::make_unique<Cell[]>(cols); // Each row is a unique_ptr to an array of Cells
    }*/
}

Grid::Grid(){
}

void Grid::draw_grid() const{
    Color color = {255,255,255,40};
    if(cell_size > 1){
        for (int i = 0; i < width; i+=cell_size) {
            DrawLine(i,0, i,height, color);
        }
        for (int j = 0; j < height; j+=cell_size) {
            DrawLine(0,j, width,j, color);
        }
        if(game->debug_mode){
            for (int row = 0; row < rows; row++) {
                for (int col = 0; col < cols; col++) {
                    if(cells[row][col].par_index == -1) continue;
                    DrawDefaultText(std::to_string(cells[row][col].par_index), cell_size/3,
                             row* cell_size,col* cell_size, WHITE);
                }
            }
        }
    }
    //BORDERS
    DrawLine(0,0, width,0, DARKPURPLE);
    DrawLine(0,0, 0,height, DARKPURPLE);
    DrawLine(0,height, width,height, DARKPURPLE);
    DrawLine(width,0, width,height, DARKPURPLE);
}

//Returns a vec with indexes of particles inside a square radius centered at a cell
//the radius is the number of cells to search
vector<int> Grid::find_particles_in_radius(int radius_in_cells, int center_row, int center_col){

    vector<int> particles_indexes;
    //particles_indexes.reserve(8); //for some reason makes slower game
    int cell_offset = radius_in_cells;
    for (int row = center_row-cell_offset; row <= center_row+cell_offset; ++row) {
        for (int col = center_col-cell_offset; col <= center_col+cell_offset; ++col) {
            if(row == center_row && col == center_col) continue;
            if(row> this->rows - 1 || row < 0) continue;
            if(col> this->cols - 1 || col < 0) continue;
            int index = this->cells
            [wrap_around_range(row, 0, this->rows - 1)]
            [wrap_around_range(col, 0, this->cols - 1)]
                    .par_index;

            if(index != -1) particles_indexes.push_back(index);

        }
    }
    return particles_indexes;
}



array<int, 8> Grid::get_cells_around(int cell_x, int cell_y) {

    int up_left = this->cells
    [wrap_around_range(cell_x - 1, 0, this->rows - 1)]
    [wrap_around_range(cell_y - 1, 0, this->cols - 1)]
            .par_index;
    int up_center = this->cells
    [wrap_around_range(cell_x, 0, this->rows - 1)]
    [wrap_around_range(cell_y - 1, 0, this->cols - 1)]
            .par_index;
    int up_right = this->cells
    [wrap_around_range(cell_x + 1, 0, this->rows - 1)]
    [wrap_around_range(cell_y - 1, 0, this->cols - 1)]
            .par_index;
    int mid_left = this->cells
    [wrap_around_range(cell_x - 1, 0, this->rows - 1)]
    [wrap_around_range(cell_y, 0, this->cols - 1)]
            .par_index;
    int mid_right = this->cells
    [wrap_around_range(cell_x + 1, 0, this->rows - 1)]
    [wrap_around_range(cell_y, 0, this->cols - 1)]
            .par_index;
    int dw_left = this->cells
    [wrap_around_range(cell_x - 1, 0, this->rows - 1)]
    [wrap_around_range(cell_y + 1, 0, this->cols - 1)]
            .par_index;
    int dw_center = this->cells
    [wrap_around_range(cell_x, 0, this->rows - 1)]
    [wrap_around_range(cell_y + 1, 0, this->cols - 1)]
            .par_index;
    int dw_right = this->cells
    [wrap_around_range(cell_x + 1, 0, this->rows - 1)]
    [wrap_around_range(cell_y + 1, 0, this->cols - 1)]
            .par_index;

    /*vector<int> neighbours;

    // Add valid neighbours to the vector
    if (up_left != -1) neighbours.push_back(up_left);
    if (up_center != -1) neighbours.push_back(up_center);
    if (up_right != -1) neighbours.push_back(up_right);
    if (mid_left != -1) neighbours.push_back(mid_left);
    if (mid_right != -1) neighbours.push_back(mid_right);
    if (dw_left != -1) neighbours.push_back(dw_left);
    if (dw_center != -1) neighbours.push_back(dw_center);
    if (dw_right != -1) neighbours.push_back(dw_right);*/


    array<int, 8> cells = {-1};
    cells[0] = up_left;
    cells[1] = up_center;
    cells[2] = up_right;
    cells[3] = mid_left;
    cells[4] = mid_right;
    cells[5] = dw_left;
    cells[6] = dw_center;
    cells[7] = dw_right;


    return cells;

}

std::optional<IVector2> Grid::find_my_cell(Vector2 pos, int size){
    // Calculate grid cell indices
    int cellX = static_cast<int>(pos.x / size);
    int cellY = static_cast<int>(pos.y / size);

    // Check bounds to avoid accessing out of the this
    if (cellX >= 0 && cellX < this->rows &&
        cellY >= 0 && cellY < this->cols) {

        return IVector2(cellX, cellY);
    } else {
        // Handle out-of-bounds case (optional)
        std::cerr << "Warning: Position is out of bounds! Position: ("
                  << pos.x << ", " << pos.y << ")\n";
        return std::nullopt;
    }
}