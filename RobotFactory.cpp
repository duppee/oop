#include "RobotFactory.h"
#include <stdexcept>

RobotFactory::RobotFactory(const Position &position, int enemy_spawn_interval)
    : upper_left_cell(position), enemy_spawn_interval(enemy_spawn_interval),
      moves_count(0) {
  if (enemy_spawn_interval <= 0) {
    throw std::invalid_argument("enemy spawn interval must be positive");
  }
}

const Position &RobotFactory::get_position() const { return upper_left_cell; }

bool RobotFactory::is_factory_position(const Position &position) const {
  const int dx = position.get_x() - upper_left_cell.get_x();
  const int dy = position.get_y() - upper_left_cell.get_y();
  return dx >= 0 && dx <= 1 && dy >= 0 && dy <= 1;
}
bool RobotFactory::advance_turn() {
  moves_count++;
  if (moves_count == enemy_spawn_interval) {
    moves_count = 0;
    return true;
  }
  return false;
}
