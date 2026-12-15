#pragma once
#include "Level.h"
#include <iosfwd>
#include <string>
#include <vector>

class FixedLevels {
private:
  friend class SaveSystem;
  std::vector<Level> levels;
  int first_level_number = 1;
  FixedLevels() = default;
  Cell read_cell(char symbol) const;
  Level read_level(std::istream &input) const;

public:
  explicit FixedLevels(const std::string &filename);
  bool has_level(int level_number) const;
  Level create_level(int level_number);
};
