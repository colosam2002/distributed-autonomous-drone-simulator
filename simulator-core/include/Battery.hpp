#pragma once

class Battery
{
private:
    double level;
    double consumption_per_move;

public:
    Battery(double initial_level, double consumption_per_move);

    void consume();
    bool is_empty() const;
    double get_level() const;
};