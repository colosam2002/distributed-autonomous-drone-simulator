#include <SFML/Graphics.hpp>
#include <optional>

#include "GridMap.hpp"
#include "Drone.hpp"
#include "Renderer.hpp"

int main()
{
    constexpr int cell_size = 32;
    constexpr int map_width = 25;
    constexpr int map_height = 18;
    constexpr int ui_height = 80;

    GridMap map(map_width, map_height);

    for (int y = 3; y < 15; ++y)
    {
        map.set_obstacle({8, y});
    }

    for (int x = 12; x < 20; ++x)
    {
        map.set_obstacle({x, 10});
    }

    map.set_target({22, 15});

    Drone drone(
        Position{2, 2},
        Velocity{0, 0},
        Battery{100.0, 1.0}
    );

    Renderer renderer(cell_size, ui_height);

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

        window.clear(sf::Color(25, 25, 28));

        renderer.draw(window, map, drone);

        window.display();
    }

    return 0;
}