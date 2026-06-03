#include "Battery.hpp"

Battery::Battery(double initial_level, double consumption_per_move)
    : level(initial_level),
      consumption_per_move(consumption_per_move)
{
}

void Battery::consume()
{
    level -= consumption_per_move;

    if (level < 0.0)
    {
        level = 0.0;
    }
}

bool Battery::is_empty() const
{
    return level <= 0.0;
}

double Battery::get_level() const
{
    return level;
}