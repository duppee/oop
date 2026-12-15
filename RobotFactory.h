#pragma once

#include "Position.h"
class RobotFactory {
private:
  friend class SaveSystem;
  Position upper_left_cell;
  int enemy_spawn_interval;
  int moves_count;

public:
  RobotFactory(const Position &position, int enemy_spawn_interval);
  const Position &get_position() const;
  bool is_factory_position(const Position &position) const;
  bool advance_turn();
};
