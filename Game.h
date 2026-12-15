#pragma once
#include "AreaAttackAbility.h"
#include "Command.h"
#include "DifficultySettings.h"
#include "HealingAbility.h"
#include "Level.h"
#include "Position.h"
#include "RangeAttackAbility.h"
#include "Robot.h"
#include "TargetedAbility.h"
#include "TeleportAbility.h"
#include <algorithm>
#include <memory>
#include <random>
#include <utility>

template <typename LevelSource> class Game {
private:
  friend class SaveSystem;
  LevelSource level_source;
  Level level;
  DifficultySettings settings;
  int level_number = 1;
  int player_index = 0;
  int pending_ability_choices = 1;
  bool finished = false;
  bool ability_used_this_turn = false;
  void advance_level();
  bool can_act() const;
  void complete_action(int previous_rank);
  Game(LevelSource source, Level saved_level, int saved_number,
       DifficultySettings saved_settings, bool used_ability);
  void update_level_state();
  void end_turn();
  void start_player_turn();
  std::mt19937 random_engine{std::random_device{}()};
  void computer_turn();
  bool use_computer_ability(int robot_index);

public:
  explicit Game(LevelSource source = LevelSource(),
                DifficultySettings difficulty_settings = DifficultySettings());
  const Level &get_level() const { return level; }
  int get_level_number() const { return level_number; }
  int get_player_index() const { return player_index; }
  const DifficultySettings &get_difficulty_settings() const { return settings; }
  bool needs_ability_choice() const { return pending_ability_choices > 0; }
  bool can_upgrade_abilities() const;
  bool can_use_player_ability() const;
  bool is_finished() const { return finished; }
  bool player_won() const;
  void choose_ability(AbilityType type);
  void handle_player_command(Command command);
  void use_player_ability(int ability_index);
  void use_player_ability(int ability_index, const Position &target);
  void use_player_item(int item_index);
};

template <typename LevelSource>
Game<LevelSource>::Game(LevelSource source,
                        DifficultySettings difficulty_settings)
    : level_source(std::move(source)), level(level_source.create_level(1)),
      settings(std::move(difficulty_settings)) {
  level.set_enemy_strength(settings.enemy_strength_percent());
  level.get_robot(player_index).create_inventory();
  start_player_turn();
}

template <typename LevelSource>
Game<LevelSource>::Game(LevelSource source, Level saved_level, int saved_number,
                        DifficultySettings saved_settings, bool used_ability)
    : level_source(std::move(source)), level(std::move(saved_level)),
      settings(std::move(saved_settings)), level_number(saved_number),
      pending_ability_choices(0), ability_used_this_turn(used_ability) {}

template <typename LevelSource> void Game<LevelSource>::update_level_state() {
  const bool player_alive = level.get_robot(player_index).is_alive();
  if (!needs_ability_choice() &&
      (!player_alive || !level.has_living_enemies())) {
    level.remove_dead_robots();
    if (player_alive && level_source.has_level(level_number + 1)) {
      advance_level();
    } else {
      finished = true;
    }
  }
  level.update_visibility(player_index);
}

template <typename LevelSource> void Game<LevelSource>::advance_level() {
  Level next_level = level_source.create_level(level_number + 1);
  next_level.set_enemy_strength(settings.enemy_strength_percent());
  Robot &player = level.get_robot(player_index);
  player.prepare_for_next_level(settings.has_modifier(Modifier::KeepStatuses));
  next_level.get_robot(player_index) = std::move(player);
  level = std::move(next_level);
  ++level_number;
  start_player_turn();
}

template <typename LevelSource> void Game<LevelSource>::start_player_turn() {
  ability_used_this_turn = false;
  if (settings.has_modifier(Modifier::RandomStatus)) {
    level.apply_random_status(player_index);
  }
}

template <typename LevelSource> void Game<LevelSource>::end_turn() {
  computer_turn();
  level.process_statuses();
  level.remove_dead_robots();
  if (level.has_living_enemies() && level.get_robot(player_index).is_alive()) {
    level.restore_energy(5);
    level.reset_movement_points();
    level.advance_factories();
    start_player_turn();
  }
}

template <typename LevelSource> bool Game<LevelSource>::can_act() const {
  return !finished && !needs_ability_choice();
}

template <typename LevelSource>
bool Game<LevelSource>::can_upgrade_abilities() const {
  return !settings.has_modifier(Modifier::NoAbilityUpgrades);
}

template <typename LevelSource>
bool Game<LevelSource>::can_use_player_ability() const {
  return can_act() && !ability_used_this_turn;
}

template <typename LevelSource>
void Game<LevelSource>::complete_action(int previous_rank) {
  const Robot &player = level.get_robot(player_index);
  pending_ability_choices = player.get_rank() - previous_rank;
  if (!can_upgrade_abilities()) {
    pending_ability_choices =
        std::min(pending_ability_choices, 4 - player.get_ability_count());
  }
  update_level_state();
}

template <typename LevelSource> bool Game<LevelSource>::player_won() const {
  return finished && level.get_robot(player_index).is_alive();
}

template <typename LevelSource>
void Game<LevelSource>::handle_player_command(Command command) {
  if (!can_act()) {
    return;
  }
  const int previous_rank = level.get_robot(player_index).get_rank();
  switch (command) {
  case Command::MoveUp:
    level.move_robot(player_index, 0, -1);
    break;
  case Command::MoveDown:
    level.move_robot(player_index, 0, 1);
    break;
  case Command::MoveLeft:
    level.move_robot(player_index, -1, 0);
    break;
  case Command::MoveRight:
    level.move_robot(player_index, 1, 0);
    break;
  case Command::EndTurn:
    end_turn();
    break;
  default:
    return;
  }
  complete_action(previous_rank);
}

template <typename LevelSource> void Game<LevelSource>::computer_turn() {
  std::uniform_int_distribution<int> direction(0, 3);
  std::uniform_int_distribution<int> action_choice(0, 1);
  for (int i = 0; i < level.get_robot_count(); i++) {
    if (i == player_index || !level.get_robot(i).is_alive()) {
      continue;
    }
    while (level.get_robot(player_index).is_alive() &&
           level.has_living_enemies() && level.get_robot(i).is_alive()) {
      if (action_choice(random_engine) == 0 && use_computer_ability(i)) {
        continue;
      }
      const int step = direction(random_engine);
      bool action_performed = false;
      switch (step) {
      case 0:
        action_performed = level.move_robot(i, 0, 1);
        break;
      case 1:
        action_performed = level.move_robot(i, 0, -1);
        break;
      case 2:
        action_performed = level.move_robot(i, -1, 0);
        break;
      case 3:
        action_performed = level.move_robot(i, 1, 0);
        break;
      }
      if (!action_performed) {
        break;
      }
    }
  }
}

template <typename LevelSource>
void Game<LevelSource>::choose_ability(AbilityType type) {
  if (!needs_ability_choice()) {
    return;
  }
  Robot &robot = level.get_robot(player_index);
  for (int i = 0; i < robot.get_ability_count(); ++i) {
    Ability &ability = robot.get_ability(i);
    if (ability.get_type() == type) {
      if (!can_upgrade_abilities()) {
        return;
      }
      ability.upgrade();
      --pending_ability_choices;
      update_level_state();
      return;
    }
  }
  std::shared_ptr<Ability> ability;
  switch (type) {
  case AbilityType::AreaAttack:
    ability = std::make_shared<AreaAttackAbility>();
    break;
  case AbilityType::RangeAttack:
    ability = std::make_shared<RangeAttackAbility>();
    break;
  case AbilityType::Healing:
    ability = std::make_shared<HealingAbility>();
    break;
  case AbilityType::Teleport:
    ability = std::make_shared<TeleportAbility>();
    break;
  default:
    return;
  }
  robot.add_ability(std::move(ability));
  --pending_ability_choices;
  update_level_state();
}

template <typename LevelSource>
void Game<LevelSource>::use_player_ability(int ability_index) {
  if (!can_use_player_ability()) {
    return;
  }
  const int previous_rank = level.get_robot(player_index).get_rank();
  if (level.use_ability(player_index, ability_index)) {
    ability_used_this_turn = settings.has_modifier(Modifier::OneAbilityPerTurn);
  }
  complete_action(previous_rank);
}

template <typename LevelSource>
void Game<LevelSource>::use_player_ability(int ability_index,
                                           const Position &target) {
  if (!can_use_player_ability()) {
    return;
  }
  const int previous_rank = level.get_robot(player_index).get_rank();
  if (level.use_ability(player_index, ability_index, target)) {
    ability_used_this_turn = settings.has_modifier(Modifier::OneAbilityPerTurn);
  }
  complete_action(previous_rank);
}

template <typename LevelSource>
bool Game<LevelSource>::use_computer_ability(int robot_index) {
  const Robot &robot = level.get_robot(robot_index);
  if (!robot.is_alive() || robot.get_ability_count() == 0) {
    return false;
  }
  std::uniform_int_distribution<int> ability_choice(
      0, robot.get_ability_count() - 1);
  const int ability_index = ability_choice(random_engine);
  const Ability &ability = robot.get_ability(ability_index);
  if (dynamic_cast<const TargetedAbility *>(&ability) == nullptr) {
    return level.use_ability(robot_index, ability_index);
  }

  std::uniform_int_distribution<int> target_x(0, level.get_field().get_width() -
                                                     1);
  std::uniform_int_distribution<int> target_y(
      0, level.get_field().get_height() - 1);
  const int x = target_x(random_engine);
  const int y = target_y(random_engine);
  return level.use_ability(robot_index, ability_index, Position(x, y));
}

template <typename LevelSource>
void Game<LevelSource>::use_player_item(int item_index) {
  Robot &robot = level.get_robot(player_index);
  if (can_act() && robot.has_inventory()) {
    robot.get_inventory().use_item(item_index, robot);
  }
}
