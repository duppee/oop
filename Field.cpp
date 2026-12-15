#include "Field.h"
#include <cstdlib>
#include <stdexcept>

Field::Field(int width, int height) : width(width), height(height) {
  if (width < 5 || height < 5 || width > 10 || height > 10) {
    throw std::invalid_argument("Invalid field size");
  }
  cells.resize(height, std::vector<Cell>(width));
}

bool Field::contains(int x, int y) const {
  return x >= 0 && x < width && y >= 0 && y < height;
}

void Field::validate_coordinates(int x, int y) const {
  if (!contains(x, y)) {
    throw std::out_of_range("Invalid cell parameters");
  }
}

const Cell &Field::get_cell(int x, int y) const {
  validate_coordinates(x, y);
  return cells[y][x];
}

void Field::set_passable(int x, int y, bool passable) {
  validate_coordinates(x, y);
  cells[y][x].set_passable(passable);
}

int Field::get_width() const { return width; }

int Field::get_height() const { return height; }

void Field::update_visibility(int player_x, int player_y, int vision_range) {
  for (int y = 0; y < height; y++) {
    for (int x = 0; x < width; x++) {
      if (std::abs(x - player_x) <= vision_range &&
          std::abs(y - player_y) <= vision_range) {
        cells[y][x].set_visibility(true);
      } else {
        cells[y][x].set_visibility(false);
      }
    }
  }
}

Cell &Field::get_cell(int x, int y) {
  validate_coordinates(x, y);
  return cells[y][x];
}
