#pragma once

#include "Position.hpp"
#include "Velocity.hpp"
#include "Battery.hpp"

class Drone
{
private:
    Position pos;
    Velocity vel;
    Battery battery;

public:
    Drone(Position start_position, Velocity initial_velocity, Battery battery);

    Position get_position() const;
    Velocity get_velocity() const;
    double get_battery_level() const;
    bool has_battery() const;

    bool move_to(Position new_position);
};