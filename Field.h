#pragma once
#include "Cell.h"
#include <vector>

class Field {
private:
  int width;
  int height;
  std::vector<std::vector<Cell>> cells;
  void validate_coordinates(int x, int y) const;

public:
  Field(int width, int height);
  bool contains(int x, int y) const;
  const Cell &get_cell(int x, int y) const;
  Cell &get_cell(int x, int y);
  void set_passable(int x, int y, bool passable);
  int get_width() const;
  int get_height() const;
  void update_visibility(int player_x, int player_y, int vision_range);
};
