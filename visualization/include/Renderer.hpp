#pragma once

#include <SFML/Graphics.hpp>
#include "GridMap.hpp"
#include "Drone.hpp"

class Renderer
{
private:
    int cell_size;
    int ui_height;
    int map_offset_y;

public:
    Renderer(int cell_size, int ui_height);

    void draw(
        sf::RenderWindow& window,
        const GridMap& map,
        const Drone& drone
    ) const;

private:
    void draw_ui(
        sf::RenderWindow& window,
        const GridMap& map,
        const Drone& drone
    ) const;

    void draw_map(
        sf::RenderWindow& window,
        const GridMap& map
    ) const;

    void draw_drone(
        sf::RenderWindow& window,
        const GridMap& map,
        const Drone& drone
    ) const;
};