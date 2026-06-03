#include "Drone.hpp"

Drone::Drone(Position start_position, Velocity initial_velocity, Battery battery)
    : pos(start_position),
      vel(initial_velocity),
      battery(battery)
{
}

Position Drone::get_position() const
{
    return pos;
}

Velocity Drone::get_velocity() const
{
    return vel;
}

double Drone::get_battery_level() const
{
    return battery.get_level();
}

bool Drone::has_battery() const
{
    return !battery.is_empty();
}