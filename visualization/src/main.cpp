#include <SFML/Graphics.hpp>
#include <optional>

#include "GridMap.hpp"
#include "Drone.hpp"

int main()
{
    constexpr int cell_size = 32;
    constexpr int map_width = 25;
    constexpr int map_height = 18;
    constexpr int ui_height = 80;
    constexpr int map_offset_y = ui_height;

    GridMap map(map_width, map_height);

    // Static obstacles
    for (int y = 3; y < 15; ++y)
    {
        map.set_obstacle({8, y});
    }

    for (int x = 12; x < 20; ++x)
    {
        map.set_obstacle({x, 10});
    }

    // Target
    map.set_target({22, 15});

    // Drone
    Drone drone(
        Position{2, 2},
        Velocity{0, 0},
        Battery{100.0, 1.0}
    );

    sf::RenderWindow window(
        sf::VideoMode({
            static_cast<unsigned int>(map_width * cell_size),
            static_cast<unsigned int>(map_height * cell_size + ui_height)
        }),
        "Drone Swarm Simulator - Phase 1"
    );

    window.setFramerateLimit(60);

    while (window.isOpen())
    {
        while (const std::optional event = window.pollEvent())
{
            if (event->is<sf::Event::Closed>())
            {
                window.close();
            }

            if (const auto* key_pressed = event->getIf<sf::Event::KeyPressed>())
            {
                Position current = drone.get_position();
                Position next = current;

                if (key_pressed->scancode == sf::Keyboard::Scancode::W ||
                    key_pressed->scancode == sf::Keyboard::Scancode::Up)
                {
                    next.y -= 1;
                }
                else if (key_pressed->scancode == sf::Keyboard::Scancode::S ||
                        key_pressed->scancode == sf::Keyboard::Scancode::Down)
                {
                    next.y += 1;
                }
                else if (key_pressed->scancode == sf::Keyboard::Scancode::A ||
                        key_pressed->scancode == sf::Keyboard::Scancode::Left)
                {
                    next.x -= 1;
                }
                else if (key_pressed->scancode == sf::Keyboard::Scancode::D ||
                        key_pressed->scancode == sf::Keyboard::Scancode::Right)
                {
                    next.x += 1;
                }

                if (map.is_walkable(next))
                {
                    drone.move_to(next);
                }
            }
        }

        window.clear(sf::Color(25, 25, 25));

        // Draw map
        for (int y = 0; y < map.get_height(); ++y)
        {
            for (int x = 0; x < map.get_width(); ++x)
            {
                sf::RectangleShape cell(
                    sf::Vector2f(
                        static_cast<float>(cell_size - 1),
                        static_cast<float>(cell_size - 1)
                    )
                );

                cell.setPosition(
                    sf::Vector2f(
                        static_cast<float>(x * cell_size),
                        static_cast<float>(y * cell_size + map_offset_y)
                    )
                );

                CellType type = map.get_cell({x, y});

                if (type == CellType::Empty)
                {
                    cell.setFillColor(sf::Color(220, 220, 220));
                }
                else if (type == CellType::Obstacle)
                {
                    cell.setFillColor(sf::Color(40, 40, 40));
                }
                else if (type == CellType::Target)
                {
                    cell.setFillColor(sf::Color(80, 200, 120));
                }

                window.draw(cell);
            }
        }

        // Draw drone
        Position drone_pos = drone.get_position();
        bool mission_completed = map.is_target(drone_pos);

        sf::CircleShape drone_shape(static_cast<float>(cell_size) * 0.35f);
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

        drone_shape.setPosition(
            sf::Vector2f(
                static_cast<float>(drone_pos.x * cell_size) + cell_size * 0.15f,
                static_cast<float>(drone_pos.y * cell_size + map_offset_y) + cell_size * 0.15f
            )
        );

        window.draw(drone_shape);

        // Draw UI background
        sf::RectangleShape ui_background(
            sf::Vector2f(
                static_cast<float>(map_width * cell_size),
                static_cast<float>(ui_height)
            )
        );

        ui_background.setPosition(sf::Vector2f(0.0f, 0.0f));
        ui_background.setFillColor(sf::Color(20, 20, 20));
        window.draw(ui_background);

        // Battery bar background
        sf::RectangleShape battery_background(
            sf::Vector2f(200.0f, 24.0f)
        );

        battery_background.setPosition(sf::Vector2f(20.0f, 28.0f));
        battery_background.setFillColor(sf::Color(70, 70, 70));
        window.draw(battery_background);

        // Battery bar fill
        float battery_ratio = static_cast<float>(drone.get_battery_level() / 100.0);

        sf::RectangleShape battery_fill(
            sf::Vector2f(200.0f * battery_ratio, 24.0f)
        );

        battery_fill.setPosition(sf::Vector2f(20.0f, 28.0f));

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

        window.display();
    }

    return 0;
}