#include "Position.h"

Position::Position(int x, int y) : x(x), y(y) {}

int Position::get_x() const { return x; }

int Position::get_y() const { return y; }
