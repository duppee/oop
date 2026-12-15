#pragma once

#include "StatusType.h"
#include <vector>

class Cell {
private:
  bool passable;
  int movement_cost;
  bool visibility = false;
  bool explored = false;
  std::vector<StatusType> statuses;

public:
  explicit Cell(bool passable = true, int movement_cost = 1);
  bool is_passable() const;
  int get_movement_cost() const;
  void set_passable(bool value);
  bool is_visible() const;
  void set_visibility(bool value);
  bool is_explored() const;
  bool add_status(StatusType type);
  int get_status_count() const;
  StatusType get_status(int index) const;
  void remove_status(int index);
};
