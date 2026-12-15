#include "RandomLevelGenerator.h"
#include <algorithm>
#include <utility>
#include <vector>

int RandomLevelGenerator::random_number(int minimum, int maximum) {
  std::uniform_int_distribution<int> distribution(minimum, maximum);
  return distribution(random_engine);
}

Level RandomLevelGenerator::create_level(int level_number) {
  const int width = 10;
  const int height = 6;
  const Position player_position(1, 1);
  const Position ally_position(1, 3);
  const RobotFactory factory(Position(7, 1), 5);
  const int wall_x = random_number(3, 5);
  const int wall_y = random_number(1, 3);
  Field field(width, height);
  std::vector<Position> status_positions;
  std::vector<Position> enemy_positions;
  for (int y = 0; y < height; ++y) {
    for (int x = 0; x < width; ++x) {
      const bool wall = x == wall_x && (y == wall_y || y == wall_y + 1);
      field.get_cell(x, y) = Cell(!wall, random_number(1, 3));
      const Position position(x, y);
      if (wall || factory.is_factory_position(position)) {
        continue;
      }
      const bool player_cell =
          x == player_position.get_x() && y == player_position.get_y();
      const bool ally_cell =
          x == ally_position.get_x() && y == ally_position.get_y();
      if (!player_cell && !ally_cell) {
        status_positions.push_back(position);
      }
      if (x >= 4) {
        enemy_positions.push_back(position);
      }
    }
  }
  const int status_limit = static_cast<int>(status_positions.size());
  const int base_status_cells = 8;
  const int extra_status_cells =
      std::min(level_number - 1, status_limit - base_status_cells);
  const int status_cell_count = base_status_cells + extra_status_cells;
  std::shuffle(status_positions.begin(), status_positions.end(), random_engine);
  for (int i = 0; i < status_cell_count; ++i) {
    const Position &position = status_positions[i];
    Cell &cell = field.get_cell(position.get_x(), position.get_y());
    cell.add_status(static_cast<StatusType>(random_number(0, 4)));
    if (random_number(1, 3) == 1) {
      cell.add_status(static_cast<StatusType>(random_number(0, 4)));
    }
  }

  const int enemy_rank = std::min(level_number, 10000);
  Level level(std::move(field), enemy_rank);
  level.add_robot(Robot(true), player_position);
  level.add_robot(Robot(true), ally_position);
  const int enemy_index =
      random_number(0, static_cast<int>(enemy_positions.size()) - 1);
  level.add_robot(Robot(false, enemy_rank), enemy_positions[enemy_index]);
  level.add_factory(factory);
  return level;
}
