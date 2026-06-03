#pragma once

#include <vector>
#include "Position.hpp"

enum class CellType
{
    Empty,
    Obstacle,
    Target
};

class GridMap
{
private:
    int width;
    int height;
    std::vector<std::vector<CellType>> cells;

public:
    GridMap(int width, int height);

    int get_width() const;
    int get_height() const;

    bool is_inside(Position pos) const;
    bool is_obstacle(Position pos) const;
    bool is_walkable(Position pos) const;
    bool is_target(Position pos) const;

    CellType get_cell(Position pos) const;

    void set_obstacle(Position pos);
    void set_target(Position pos);
};