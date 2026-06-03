#include "GridMap.hpp"

GridMap::GridMap(int width, int height)
    : width(width),
      height(height),
      cells(height, std::vector<CellType>(width, CellType::Empty))
{
}

int GridMap::get_width() const
{
    return width;
}

int GridMap::get_height() const
{
    return height;
}

bool GridMap::is_inside(Position pos) const
{
    return pos.x >= 0 &&
           pos.x < width &&
           pos.y >= 0 &&
           pos.y < height;
}

bool GridMap::is_obstacle(Position pos) const
{
    if (!is_inside(pos))
    {
        return false;
    }

    return cells[pos.y][pos.x] == CellType::Obstacle;
}

bool GridMap::is_walkable(Position pos) const
{
    if (!is_inside(pos))
    {
        return false;
    }

    return cells[pos.y][pos.x] != CellType::Obstacle;
}

CellType GridMap::get_cell(Position pos) const
{
    if (!is_inside(pos))
    {
        return CellType::Obstacle;
    }

    return cells[pos.y][pos.x];
}

void GridMap::set_obstacle(Position pos)
{
    if (is_inside(pos))
    {
        cells[pos.y][pos.x] = CellType::Obstacle;
    }
}

void GridMap::set_target(Position pos)
{
    if (is_inside(pos))
    {
        cells[pos.y][pos.x] = CellType::Target;
    }
}

bool GridMap::is_target(Position pos) const
{
    if (!is_inside(pos))
    {
        return false;
    }

    return cells[pos.y][pos.x] == CellType::Target;
}