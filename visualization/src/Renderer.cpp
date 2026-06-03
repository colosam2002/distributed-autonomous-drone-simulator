#include "Renderer.hpp"

Renderer::Renderer(int cell_size, int ui_height)
    : cell_size(cell_size),
      ui_height(ui_height),
      map_offset_y(ui_height)
{
}

void Renderer::draw(
    sf::RenderWindow& window,
    const GridMap& map,
    const Drone& drone
) const
{
    draw_ui(window, map, drone);
    draw_map(window, map);
    draw_drone(window, map, drone);
}

void Renderer::draw_ui(
    sf::RenderWindow& window,
    const GridMap& map,
    const Drone& drone
) const
{
    sf::RectangleShape ui_background(
        sf::Vector2f(
            static_cast<float>(map.get_width() * cell_size),
            static_cast<float>(ui_height)
        )
    );

    ui_background.setPosition(sf::Vector2f(0.0f, 0.0f));
    ui_background.setFillColor(sf::Color(18, 18, 22));
    window.draw(ui_background);

    sf::RectangleShape battery_background(
        sf::Vector2f(220.0f, 26.0f)
    );

    battery_background.setPosition(sf::Vector2f(20.0f, 27.0f));
    battery_background.setFillColor(sf::Color(60, 60, 65));
    window.draw(battery_background);

    float battery_ratio = static_cast<float>(drone.get_battery_level() / 100.0);

    if (battery_ratio < 0.0f)
    {
        battery_ratio = 0.0f;
    }

    if (battery_ratio > 1.0f)
    {
        battery_ratio = 1.0f;
    }

    sf::RectangleShape battery_fill(
        sf::Vector2f(220.0f * battery_ratio, 26.0f)
    );

    battery_fill.setPosition(sf::Vector2f(20.0f, 27.0f));

    if (battery_ratio > 0.5f)
    {
        battery_fill.setFillColor(sf::Color(80, 200, 120));
    }
    else if (battery_ratio > 0.2f)
    {
        battery_fill.setFillColor(sf::Color(230, 180, 60));
    }
    else
    {
        battery_fill.setFillColor(sf::Color(220, 80, 80));
    }

    window.draw(battery_fill);
}

void Renderer::draw_map(
    sf::RenderWindow& window,
    const GridMap& map
) const
{
    for (int y = 0; y < map.get_height(); ++y)
    {
        for (int x = 0; x < map.get_width(); ++x)
        {
            sf::RectangleShape cell(
                sf::Vector2f(
                    static_cast<float>(cell_size - 2),
                    static_cast<float>(cell_size - 2)
                )
            );

            cell.setPosition(
                sf::Vector2f(
                    static_cast<float>(x * cell_size + 1),
                    static_cast<float>(y * cell_size + map_offset_y + 1)
                )
            );

            CellType type = map.get_cell({x, y});

            if (type == CellType::Empty)
            {
                cell.setFillColor(sf::Color(218, 220, 225));
            }
            else if (type == CellType::Obstacle)
            {
                cell.setFillColor(sf::Color(42, 45, 50));
            }
            else if (type == CellType::Target)
            {
                cell.setFillColor(sf::Color(70, 180, 110));
            }

            window.draw(cell);
        }
    }
}

void Renderer::draw_drone(
    sf::RenderWindow& window,
    const GridMap& map,
    const Drone& drone
) const
{
    Position drone_pos = drone.get_position();
    bool mission_completed = map.is_target(drone_pos);

    sf::CircleShape drone_shape(static_cast<float>(cell_size) * 0.34f);

    drone_shape.setPosition(
        sf::Vector2f(
            static_cast<float>(drone_pos.x * cell_size) + cell_size * 0.16f,
            static_cast<float>(drone_pos.y * cell_size + map_offset_y) + cell_size * 0.16f
        )
    );

    if (mission_completed)
    {
        drone_shape.setFillColor(sf::Color(160, 80, 220));
    }
    else if (drone.has_battery())
    {
        drone_shape.setFillColor(sf::Color(80, 140, 255));
    }
    else
    {
        drone_shape.setFillColor(sf::Color(120, 120, 120));
    }

    drone_shape.setOutlineThickness(2.0f);
    drone_shape.setOutlineColor(sf::Color(20, 20, 25));

    window.draw(drone_shape);
}