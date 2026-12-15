#include "FixedLevels.h"
#include <fstream>
#include <stdexcept>
#include <utility>

Cell FixedLevels::read_cell(char symbol) const {
  StatusType status;
  switch (symbol) {
  case '1':
  case '2':
  case '3':
    return Cell(true, symbol - '0');
  case '#':
    return Cell(false);
  case 'P':
  case 'A':
  case 'E':
  case 'F':
    return Cell();
  case 's':
    status = StatusType::Slow;
    break;
  case 'o':
    status = StatusType::Overload;
    break;
  case 'b':
    status = StatusType::Burning;
    break;
  case 'h':
    status = StatusType::Shield;
    break;
  case 'i':
    status = StatusType::ItemGrant;
    break;
  default:
    throw std::runtime_error("Unknown map symbol");
  }
  Cell cell;
  cell.add_status(status);
  return cell;
}

Level FixedLevels::read_level(std::istream &input) const {
  int width;
  int height;
  if (!(input >> width >> height)) {
    throw std::runtime_error("Missing map dimensions");
  }
  Field field(width, height);
  std::vector<std::string> rows(height);
  Position player_position(-1, -1);
  for (int y = 0; y < height; ++y) {
    if (!(input >> rows[y]) ||
        rows[y].size() != static_cast<std::size_t>(width)) {
      throw std::runtime_error("Invalid map row");
    }
    for (int x = 0; x < width; ++x) {
      const char symbol = rows[y][x];
      field.get_cell(x, y) = read_cell(symbol);
      if (symbol == 'P') {
        if (player_position.get_x() != -1) {
          throw std::runtime_error("Map must have one player");
        }
        player_position = Position(x, y);
      }
    }
  }

  Level level(std::move(field));
  if (!level.add_robot(Robot(true), player_position)) {
    throw std::runtime_error("Missing player on map");
  }
  for (int y = 0; y < height; ++y) {
    for (int x = 0; x < width; ++x) {
      const char symbol = rows[y][x];
      if (symbol == 'A' || symbol == 'E') {
        if (!level.add_robot(Robot(symbol == 'A'), Position(x, y))) {
          throw std::runtime_error("Invalid robot placement");
        }
      } else if (symbol == 'F') {
        if (!level.add_factory(RobotFactory(Position(x, y), 5))) {
          throw std::runtime_error("Invalid factory placement");
        }
      }
    }
  }
  if (!level.has_living_enemies()) {
    throw std::runtime_error("Map must have an enemy");
  }
  return level;
}

FixedLevels::FixedLevels(const std::string &filename) {
  std::ifstream input(filename);
  if (!input) {
    throw std::runtime_error("Cannot open map file " + filename);
  }
  int count;
  if (!(input >> count) || count < 1) {
    throw std::runtime_error("Invalid map count");
  }
  for (int i = 0; i < count; ++i) {
    levels.push_back(read_level(input));
  }
  std::string extra;
  if (input >> extra) {
    throw std::runtime_error("Extra data after the last map");
  }
}

bool FixedLevels::has_level(int level_number) const {
  return level_number >= first_level_number &&
         static_cast<std::size_t>(level_number - first_level_number) <
             levels.size();
}

Level FixedLevels::create_level(int level_number) {
  return std::move(levels.at(level_number - first_level_number));
}
