#include "Level.h"
#include "BurningStatus.h"
#include "Cell.h"
#include "Field.h"
#include "HealingAbility.h"
#include "ItemGrantStatus.h"
#include "ItemType.h"
#include "OverloadStatus.h"
#include "Position.h"
#include "Robot.h"
#include "ShieldStatus.h"
#include "SlowStatus.h"
#include "StatusType.h"
#include "TargetedAbility.h"
#include "TeleportAbility.h"
#include "UntargetedAbility.h"
#include <cstddef>
#include <memory>
#include <utility>

Level::Level(int width, int height) : field(width, height) {}

Level::Level(Field level_field, int initial_enemy_rank)
    : field(std::move(level_field)), enemy_rank(initial_enemy_rank) {}

bool Level::is_occupied(const Position &position) const {
  return find_robot_at(position) != -1;
}

bool Level::add_robot(Robot robot, const Position &position) {
  if (!robot.is_alive()) {
    return false;
  }
  const int x = position.get_x();
  const int y = position.get_y();
  if (!field.contains(x, y) || !field.get_cell(x, y).is_passable() ||
      is_occupied(position)) {
    return false;
  }
  if (!robot.belongs_to_player_team() && robot.get_ability_count() == 0) {
    std::uniform_int_distribution<int> ability_choice(0, 1);
    if (ability_choice(random_engine) == 0) {
      robot.add_ability(std::make_shared<HealingAbility>());
    } else {
      robot.add_ability(std::make_shared<TeleportAbility>());
    }
  }
  if (!robot.belongs_to_player_team()) {
    robot.set_strength_percent(enemy_strength_percent);
  }
  robots.push_back({std::move(robot), position});
  return true;
}

void Level::set_enemy_strength(int percent) {
  enemy_strength_percent = percent;
  for (auto &entry : robots) {
    Robot &robot = entry.first;
    if (!robot.belongs_to_player_team()) {
      robot.set_strength_percent(percent);
    }
  }
}

void Level::apply_random_status(int robot_index) {
  std::uniform_int_distribution<int> status_choice(
      static_cast<int>(StatusType::Slow),
      static_cast<int>(StatusType::ItemGrant));
  apply_status(get_robot(robot_index),
               static_cast<StatusType>(status_choice(random_engine)));
}

int Level::find_robot_at(const Position &position) const {
  for (std::size_t i = 0; i < robots.size(); i++) {
    if (robots[i].first.is_alive() &&
        robots[i].second.get_x() == position.get_x() &&
        robots[i].second.get_y() == position.get_y()) {
      return i;
    }
  }
  return -1;
}

bool Level::move_robot(int index, int dx, int dy) {
  const bool valid_step =
      (dx == 0 && (dy == 1 || dy == -1)) || (dy == 0 && (dx == 1 || dx == -1));
  if (index < 0 || static_cast<std::size_t>(index) >= robots.size() ||
      !robots[index].first.is_alive() || !valid_step) {
    return false;
  }
  const Position target(robots[index].second.get_x() + dx,
                        robots[index].second.get_y() + dy);
  if (!field.contains(target.get_x(), target.get_y()) ||
      !field.get_cell(target.get_x(), target.get_y()).is_passable()) {
    return false;
  }
  const int target_robot = find_robot_at(target);
  if (target_robot == -1) {
    if (robots[index].first.has_status(StatusType::Slow)) {
      return false;
    }
    int cell_cost =
        field.get_cell(target.get_x(), target.get_y()).get_movement_cost();
    if (!robots.at(index).first.spend_movement_points(cell_cost)) {
      return false;
    }
    robots[index].second = target;
    apply_cell_statuses(index);
  } else {
    if (!robots.at(index).first.spend_energy(5)) {
      return false;
    }
    robots[index].first.interact(robots[target_robot].first);
    if (!robots.at(target_robot).first.is_alive()) {
      robots.at(index).first.gain_experience(5);
    }
  }
  return true;
}

const Field &Level::get_field() const { return field; }

int Level::get_robot_count() const { return robots.size(); }

const Robot &Level::get_robot(int index) const {
  return robots.at(index).first;
}

const Position &Level::get_robot_position(int index) const {
  return robots.at(index).second;
}

bool Level::set_passable(const Position &position, bool passable) {
  const int x = position.get_x();
  const int y = position.get_y();
  if (!field.contains(x, y) || (!passable && is_occupied(position)) ||
      (is_factory_cell(position) && passable)) {
    return false;
  }
  field.set_passable(x, y, passable);
  return true;
}

bool Level::has_living_enemies() const {
  for (const auto &robot : robots) {
    if (robot.first.is_alive() && !robot.first.belongs_to_player_team()) {
      return true;
    }
  }
  return false;
}

void Level::remove_dead_robots() {
  // Игрок добавляется первым и нужен для вывода результата игры.
  std::size_t i = 1;
  while (i < robots.size()) {
    if (robots[i].first.is_alive()) {
      ++i;
    } else {
      robots.erase(robots.begin() + i);
    }
  }
}

void Level::restore_energy(int amount) {
  for (auto &robot : robots) {
    if (robot.first.is_alive()) {
      robot.first.restore_energy(amount);
    }
  }
}

bool Level::add_factory(const RobotFactory &robot_factory) {
  for (int i = 0; i <= 1; i++) {
    for (int j = 0; j <= 1; j++) {
      int robot_factory_x = robot_factory.get_position().get_x() + j;
      int robot_factory_y = robot_factory.get_position().get_y() + i;
      if (!field.contains(robot_factory_x, robot_factory_y) ||
          !field.get_cell(robot_factory_x, robot_factory_y).is_passable() ||
          is_occupied(Position(robot_factory_x, robot_factory_y))) {
        return false;
      }
    }
  }
  factories.push_back(robot_factory);
  for (int i = 0; i <= 1; i++) {
    for (int j = 0; j <= 1; j++) {
      field.set_passable(robot_factory.get_position().get_x() + j,
                         robot_factory.get_position().get_y() + i, false);
    }
  }
  return true;
}

bool Level::is_factory_cell(const Position &position) const {
  for (const auto &factory : factories) {
    if (factory.is_factory_position(position)) {
      return true;
    }
  }
  return false;
}

bool Level::spawn_enemy_near_factory(const RobotFactory &robot_factory) {
  Position factory_pos = robot_factory.get_position();
  for (int dy = -1; dy <= 2; dy++) {
    for (int dx = -1; dx <= 2; dx++) {
      int fac_pos_x = factory_pos.get_x() + dx;
      int fac_pos_y = factory_pos.get_y() + dy;
      if (!is_factory_cell(Position(fac_pos_x, fac_pos_y))) {
        if (add_robot(Robot(false, enemy_rank),
                      Position(fac_pos_x, fac_pos_y))) {
          return true;
        }
      }
    }
  }
  return false;
}

void Level::advance_factories() {
  for (auto &factory : factories) {
    if (factory.advance_turn()) {
      spawn_enemy_near_factory(factory);
    }
  }
}

void Level::reset_movement_points() {
  for (auto &robot : robots) {
    if (robot.first.is_alive()) {
      robot.first.reset_movement_points();
    }
  }
}

void Level::update_visibility(int robot_index) {
  const Position robot_position = get_robot_position(robot_index);
  const int vision_range = get_robot(robot_index).get_vision_range();
  field.update_visibility(robot_position.get_x(), robot_position.get_y(),
                          vision_range);
}

Robot &Level::get_robot(int index) { return robots.at(index).first; }

bool Level::teleport_robot(int index, const Position &target) {
  if (index < 0 || static_cast<std::size_t>(index) >= robots.size() ||
      !robots[index].first.is_alive() ||
      robots[index].first.has_status(StatusType::Slow)) {
    return false;
  }
  const int x = target.get_x();
  const int y = target.get_y();
  if (!field.contains(x, y) || !field.get_cell(x, y).is_passable() ||
      is_occupied(target)) {
    return false;
  }
  robots[index].second = target;
  apply_cell_statuses(index);
  return true;
}

Ability *Level::find_ability(int robot_index, int ability_index) {
  if (robot_index < 0 ||
      static_cast<std::size_t>(robot_index) >= robots.size()) {
    return nullptr;
  }
  Robot &robot = get_robot(robot_index);
  if (!robot.is_alive() || ability_index < 0 ||
      ability_index >= robot.get_ability_count()) {
    return nullptr;
  }
  return &robot.get_ability(ability_index);
}

bool Level::remove_overload(int robot_index) {
  Robot &robot = get_robot(robot_index);
  if (!robot.has_status(StatusType::Overload)) {
    return false;
  }
  robot.remove_status(StatusType::Overload);
  return true;
}

bool Level::use_ability(int robot_index, int ability_index) {
  UntargetedAbility *ability = dynamic_cast<UntargetedAbility *>(
      find_ability(robot_index, ability_index));
  if (ability == nullptr) {
    return false;
  }
  if (remove_overload(robot_index)) {
    return false;
  }
  return ability->apply(*this, robot_index);
}

bool Level::use_ability(int robot_index, int ability_index,
                        const Position &target) {
  TargetedAbility *ability =
      dynamic_cast<TargetedAbility *>(find_ability(robot_index, ability_index));
  if (ability == nullptr) {
    return false;
  }
  if (remove_overload(robot_index)) {
    return false;
  }
  return ability->apply(*this, robot_index, target);
}

void Level::process_statuses() {
  for (auto &robot : robots) {
    if (robot.first.is_alive()) {
      robot.first.process_statuses();
    }
  }
}

void Level::apply_cell_statuses(int robot_index) {
  Robot &robot = get_robot(robot_index);
  const Position &position = get_robot_position(robot_index);
  Cell &cell = field.get_cell(position.get_x(), position.get_y());
  const int status_count = cell.get_status_count();
  if (status_count == 0) {
    return;
  }
  for (int i = 0; i < status_count; i++) {
    apply_status(robot, cell.get_status(i));
  }
  std::uniform_int_distribution<int> status_choice(0, status_count - 1);
  cell.remove_status(status_choice(random_engine));
}

void Level::apply_status(Robot &robot, StatusType type) {
  switch (type) {
  case StatusType::Slow:
    robot.add_status(std::make_shared<SlowStatus>());
    break;
  case StatusType::Overload:
    robot.add_status(std::make_shared<OverloadStatus>());
    break;
  case StatusType::Burning:
    robot.add_status(std::make_shared<BurningStatus>(3));
    break;
  case StatusType::Shield:
    robot.add_status(std::make_shared<ShieldStatus>(15));
    break;
  case StatusType::ItemGrant: {
    std::uniform_int_distribution<int> item_choice(0, 2);
    const auto item = static_cast<ItemType>(item_choice(random_engine));
    robot.add_status(std::make_shared<ItemGrantStatus>(item));
    break;
  }
  }
}
