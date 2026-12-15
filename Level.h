#pragma once
#include "Field.h"
#include "Position.h"
#include "Robot.h"
#include "RobotFactory.h"
#include <random>
#include <utility>
#include <vector>

class Level {
private:
  friend class SaveSystem;
  Field field;
  int enemy_rank = 1;
  int enemy_strength_percent = 100;
  std::vector<std::pair<Robot, Position>> robots;
  bool is_occupied(const Position &position) const;
  std::vector<RobotFactory> factories;
  bool spawn_enemy_near_factory(const RobotFactory &robot_factory);
  std::mt19937 random_engine{std::random_device{}()};
  void apply_cell_statuses(int robot_index);
  void apply_status(Robot &robot, StatusType type);
  Ability *find_ability(int robot_index, int ability_index);
  bool remove_overload(int robot_index);

public:
  Level(int width, int height);
  explicit Level(Field level_field, int initial_enemy_rank = 1);
  bool add_robot(Robot robot, const Position &position);
  void set_enemy_strength(int percent);
  void apply_random_status(int robot_index);
  bool move_robot(int index, int dx, int dy);
  const Field &get_field() const;
  int get_robot_count() const;
  int find_robot_at(const Position &position) const;
  Robot &get_robot(int index);
  const Robot &get_robot(int index) const;
  const Position &get_robot_position(int index) const;
  bool set_passable(const Position &position, bool passable);
  bool has_living_enemies() const;
  void remove_dead_robots();
  void restore_energy(int amount);
  bool add_factory(const RobotFactory &robot_factory);
  bool is_factory_cell(const Position &position) const;
  void advance_factories();
  void reset_movement_points();
  void update_visibility(int robot_index);
  bool teleport_robot(int index, const Position &target);
  bool use_ability(int robot_index, int ability_index);
  bool use_ability(int robot_index, int ability_index, const Position &target);
  void process_statuses();
};
