#include "SaveSystem.h"
#include "BurningStatus.h"
#include "ItemGrantStatus.h"
#include "OverloadStatus.h"
#include "ShieldStatus.h"
#include "SlowStatus.h"
#include <algorithm>
#include <cstdio>
#include <fstream>
#include <limits>
#include <stdexcept>
#include <utility>

void SaveSystem::require(bool valid) const {
  if (!valid) {
    throw std::runtime_error("Invalid save");
  }
}

int SaveSystem::read_int(std::istream &in, int minimum, int maximum) const {
  int value;
  require(static_cast<bool>(in >> value));
  require(value >= minimum && value <= maximum);
  return value;
}

bool SaveSystem::read_flag(std::istream &in) const {
  return read_int(in, 0, 1) == 1;
}

int SaveSystem::read_rank(std::istream &in) const {
  const int rank = read_int(in, 1);
  // All rank-dependent characteristics must fit in an int.
  const long long rank_sum = rank * (rank + 1LL) / 2 - 1;
  require(rank_sum <= (std::numeric_limits<int>::max() - 5) / 15);
  return rank;
}

ItemType SaveSystem::read_item(std::istream &in) const {
  return static_cast<ItemType>(
      read_int(in, 0, static_cast<int>(ItemType::AttackBoost)));
}

DifficultySettings
SaveSystem::read_difficulty_settings(std::istream &in) const {
  DifficultySettings settings;
  settings.difficulty = static_cast<Difficulty>(read_int(in, 1, 3));
  const int modifier_limit = settings.modifier_limit();
  const int min_modifier_count =
      settings.difficulty == Difficulty::Normal ? 0 : modifier_limit;
  const int modifier_count = read_int(in, min_modifier_count, modifier_limit);
  for (int i = 0; i < modifier_count; ++i) {
    const auto modifier = static_cast<Modifier>(
        read_int(in, 0, static_cast<int>(Modifier::NoAbilityUpgrades)));
    require(!settings.has_modifier(modifier));
    settings.modifiers.push_back(modifier);
  }
  return settings;
}

void SaveSystem::read_end(std::istream &in) const {
  std::string end;
  require(static_cast<bool>(in >> end) && end == "END");
  require(!(in >> end) && in.eof() && !in.bad());
}

SaveSystem::SaveSystem(const std::string &save_filename)
    : filename(save_filename) {}

bool SaveSystem::save(const Game<FixedLevels> &game) const {
  return save_game("fixed", game, &game.level_source);
}

bool SaveSystem::save(const Game<RandomLevels<3>> &game) const {
  return save_game("random", game);
}

bool SaveSystem::save(const Game<EndlessLevels> &game) const {
  return save_game("endless", game);
}

template <typename LevelSource>
bool SaveSystem::save_game(const char *mode, const Game<LevelSource> &game,
                           const FixedLevels *fixed_source) const {
  if (!game.can_act()) {
    return false;
  }
  const std::string temporary =
      filename + "." + std::to_string(std::random_device{}()) + ".tmp";
  std::ofstream out(temporary);
  if (!out) {
    return false;
  }
  out << "ROBOT_GAME 3 " << mode << ' ' << game.level_number << '\n';
  out << static_cast<int>(game.settings.difficulty) << ' '
      << game.settings.modifiers.size();
  for (Modifier modifier : game.settings.modifiers) {
    out << ' ' << static_cast<int>(modifier);
  }
  out << ' ' << game.ability_used_this_turn << '\n';
  write_level(out, game.level);
  if (fixed_source != nullptr) {
    write_fixed_source(out, *fixed_source, game.level_number);
  }
  out << "END\n";
  out.close();
  if (!out || std::rename(temporary.c_str(), filename.c_str()) != 0) {
    std::remove(temporary.c_str());
    return false;
  }
  return true;
}

bool SaveSystem::load(Campaign &campaign) const {
  std::ifstream in(filename);
  try {
    std::string header;
    std::string mode;
    require(static_cast<bool>(in >> header) && header == "ROBOT_GAME");
    const int version = read_int(in, 2, 3);
    require(static_cast<bool>(in >> mode));
    require(mode == "fixed" || mode == "random" || mode == "endless");
    const int last_level =
        mode == "random" ? 3 : std::numeric_limits<int>::max() - 1;
    const int level_number = read_int(in, 1, last_level);
    DifficultySettings settings;
    bool used_ability = false;
    if (version == 3) {
      settings = read_difficulty_settings(in);
      used_ability = read_flag(in);
      require(!used_ability ||
              settings.has_modifier(Modifier::OneAbilityPerTurn));
    }
    Level level = read_level(in, settings.enemy_strength_percent());
    const Robot &player = level.get_robot(0);
    require(player.is_alive() && player.has_inventory() &&
            player.get_ability_count() > 0 && level.has_living_enemies());
    Campaign restored;
    if (mode == "fixed") {
      FixedLevels source = read_fixed_source(in, level_number);
      restored.fixed_game = std::make_shared<Game<FixedLevels>>(
          Game<FixedLevels>(std::move(source), std::move(level), level_number,
                            std::move(settings), used_ability));
    } else if (mode == "random") {
      restored.random_game =
          std::make_shared<Game<RandomLevels<3>>>(Game<RandomLevels<3>>(
              RandomLevels<3>(), std::move(level), level_number,
              std::move(settings), used_ability));
    } else {
      restored.endless_game = std::make_shared<Game<EndlessLevels>>(
          Game<EndlessLevels>(EndlessLevels(), std::move(level), level_number,
                              std::move(settings), used_ability));
    }
    read_end(in);
    campaign = std::move(restored);
    return true;
  } catch (const std::exception &) {
    return false;
  }
}

void SaveSystem::write_fixed_source(std::ostream &out,
                                    const FixedLevels &source,
                                    int level_number) const {
  const int first_remaining = level_number + 1 - source.first_level_number;
  out << source.levels.size() - first_remaining << '\n';
  for (std::size_t i = first_remaining; i < source.levels.size(); ++i) {
    write_level(out, source.levels[i]);
  }
}

FixedLevels SaveSystem::read_fixed_source(std::istream &in,
                                          int level_number) const {
  FixedLevels source;
  source.first_level_number = level_number + 1;
  const int remaining =
      read_int(in, 0, std::numeric_limits<int>::max() - 1 - level_number);
  for (int i = 0; i < remaining; ++i) {
    Level level = read_level(in);
    require(level.get_robot(0).is_alive() && level.has_living_enemies());
    source.levels.push_back(std::move(level));
  }
  return source;
}

void SaveSystem::write_level(std::ostream &out, const Level &level) const {
  const Field &field = level.field;
  out << field.get_width() << ' ' << field.get_height() << ' '
      << level.enemy_rank << '\n';
  for (int y = 0; y < field.get_height(); ++y) {
    for (int x = 0; x < field.get_width(); ++x) {
      const Cell &cell = field.get_cell(x, y);
      out << cell.is_passable() << ' ' << cell.get_movement_cost() << ' '
          << cell.is_explored() << ' ' << cell.is_visible() << ' '
          << cell.get_status_count();
      for (int i = 0; i < cell.get_status_count(); ++i) {
        out << ' ' << static_cast<int>(cell.get_status(i));
      }
      out << '\n';
    }
  }
  out << level.factories.size() << '\n';
  for (const RobotFactory &factory : level.factories) {
    out << factory.get_position().get_x() << ' '
        << factory.get_position().get_y() << ' ' << factory.enemy_spawn_interval
        << ' ' << factory.moves_count << '\n';
  }
  out << level.robots.size() << '\n';
  for (const auto &entry : level.robots) {
    out << entry.second.get_x() << ' ' << entry.second.get_y() << ' ';
    write_robot(out, entry.first);
  }
}

Level SaveSystem::read_level(std::istream &in,
                             int enemy_strength_percent) const {
  const int width = read_int(in, 5, 10);
  const int height = read_int(in, 5, 10);
  const int enemy_rank = read_rank(in);
  Field field(width, height);
  for (int y = 0; y < height; ++y) {
    for (int x = 0; x < width; ++x) {
      const bool passable = read_flag(in);
      Cell cell(passable, read_int(in, 1, 3));
      const bool explored = read_flag(in);
      const bool visible = read_flag(in);
      require(!visible || explored);
      cell.set_visibility(explored);
      cell.set_visibility(visible);
      const int statuses = read_int(in, 0, 2);
      for (int i = 0; i < statuses; ++i) {
        cell.add_status(static_cast<StatusType>(
            read_int(in, 0, static_cast<int>(StatusType::ItemGrant))));
      }
      field.get_cell(x, y) = std::move(cell);
    }
  }
  Level level(std::move(field), enemy_rank);
  level.set_enemy_strength(enemy_strength_percent);
  const int factory_count = read_int(in, 0, width * height / 4);
  for (int i = 0; i < factory_count; ++i) {
    const int x = read_int(in, 0, width - 2);
    const int y = read_int(in, 0, height - 2);
    const int interval = read_int(in, 1);
    RobotFactory factory(Position(x, y), interval);
    factory.moves_count = read_int(in, 0, interval - 1);
    for (int dy = 0; dy < 2; ++dy) {
      for (int dx = 0; dx < 2; ++dx) {
        require(!level.field.get_cell(x + dx, y + dy).is_passable());
        require(!level.is_factory_cell(Position(x + dx, y + dy)));
      }
    }
    level.factories.push_back(factory);
  }
  const int robot_count = read_int(in, 1, width * height);
  for (int i = 0; i < robot_count; ++i) {
    const int x = read_int(in, 0, width - 1);
    const int y = read_int(in, 0, height - 1);
    const Position position(x, y);
    Robot robot = read_robot(in, enemy_strength_percent);
    require(level.field.get_cell(x, y).is_passable());
    require(!robot.is_alive() || !level.is_occupied(position));
    require(i == 0 ? robot.belongs_to_player_team() : !robot.has_inventory());
    level.robots.push_back({std::move(robot), position});
  }
  return level;
}

void SaveSystem::write_robot(std::ostream &out, const Robot &robot) const {
  out << robot.is_player_team << ' ' << robot.rank << ' ' << robot.health << ' '
      << robot.energy << ' ' << robot.experience << ' ' << robot.movement_points
      << ' ' << robot.attack_bonus << ' ' << robot.attack_bonus_turns << '\n';
  out << robot.abilities.size() << '\n';
  for (const auto &ability : robot.abilities) {
    write_ability(out, *ability);
  }
  out << robot.statuses.size() << '\n';
  for (const auto &status : robot.statuses) {
    write_status(out, *status);
  }
  out << robot.has_inventory();
  if (robot.has_inventory()) {
    const Inventory &inventory = robot.get_inventory();
    out << ' ' << inventory.get_item_count();
    for (int i = 0; i < inventory.get_item_count(); ++i) {
      out << ' ' << static_cast<int>(inventory.get_item(i));
    }
  }
  out << '\n';
}

Robot SaveSystem::read_robot(std::istream &in,
                             int enemy_strength_percent) const {
  const bool player_team = read_flag(in);
  Robot robot(player_team, read_rank(in));
  if (!player_team) {
    robot.set_strength_percent(enemy_strength_percent);
  }
  robot.health = read_int(in, 0, robot.get_max_health());
  robot.energy = read_int(in, 0, robot.max_energy);
  robot.experience = read_int(in, 0, robot.experience_to_next_rank - 1);
  robot.movement_points = read_int(in, 0, robot.speed);
  robot.attack_bonus = read_int(
      in, 0, std::numeric_limits<int>::max() - robot.get_attack_power());
  require(robot.attack_bonus % 5 == 0);
  robot.attack_bonus_turns = read_int(in, 0, 3);
  require((robot.attack_bonus == 0) == (robot.attack_bonus_turns == 0));
  const int ability_count = read_int(in, 0, 4);
  for (int i = 0; i < ability_count; ++i) {
    auto ability = read_ability(in, robot.rank);
    require(!robot.has_ability(ability->get_type()));
    robot.add_ability(std::move(ability));
  }
  const int status_count = read_int(in, 0);
  for (int i = 0; i < status_count; ++i) {
    auto status = read_status(in);
    require(status->is_finished() || !robot.has_status(status->get_type()));
    robot.statuses.push_back(std::move(status));
  }
  if (read_flag(in)) {
    robot.create_inventory();
    const int item_count = read_int(in, 0);
    for (int i = 0; i < item_count; ++i) {
      robot.get_inventory().add_item(read_item(in));
    }
  }
  return robot;
}

void SaveSystem::write_ability(std::ostream &out,
                               const Ability &ability) const {
  out << static_cast<int>(ability.get_type()) << ' ';
  switch (ability.get_type()) {
  case AbilityType::AreaAttack:
    out << dynamic_cast<const AreaAttackAbility &>(ability).range;
    break;
  case AbilityType::RangeAttack:
    out << dynamic_cast<const RangeAttackAbility &>(ability).damage;
    break;
  case AbilityType::Healing:
    out << dynamic_cast<const HealingAbility &>(ability).healing_amount;
    break;
  case AbilityType::Teleport:
    out << ability.get_energy_cost();
    break;
  }
  out << '\n';
}

std::shared_ptr<Ability> SaveSystem::read_ability(std::istream &in,
                                                  int rank) const {
  const auto type = static_cast<AbilityType>(read_int(in, 1, 4));
  const int upgrades = rank - 1;
  switch (type) {
  case AbilityType::AreaAttack: {
    auto ability = std::make_shared<AreaAttackAbility>();
    ability->range = read_int(in, ability->range, ability->range + upgrades);
    return ability;
  }
  case AbilityType::RangeAttack: {
    auto ability = std::make_shared<RangeAttackAbility>();
    const int damage =
        read_int(in, ability->damage, ability->damage + 5 * upgrades);
    require((damage - ability->damage) % 5 == 0);
    ability->damage = damage;
    return ability;
  }
  case AbilityType::Healing: {
    auto ability = std::make_shared<HealingAbility>();
    const int amount = read_int(in, ability->healing_amount,
                                ability->healing_amount + 10 * upgrades);
    require((amount - ability->healing_amount) % 10 == 0);
    ability->healing_amount = amount;
    return ability;
  }
  case AbilityType::Teleport: {
    auto ability = std::make_shared<TeleportAbility>();
    ability->energy_cost = read_int(
        in, std::max(1, ability->energy_cost - upgrades), ability->energy_cost);
    return ability;
  }
  }
  throw std::runtime_error("Invalid ability");
}

void SaveSystem::write_status(std::ostream &out, const Status &status) const {
  out << static_cast<int>(status.get_type());
  switch (status.get_type()) {
  case StatusType::Slow:
    out << ' ' << dynamic_cast<const SlowStatus &>(status).remaining_turns;
    break;
  case StatusType::Burning:
    out << ' ' << dynamic_cast<const BurningStatus &>(status).remaining_turns;
    break;
  case StatusType::Shield:
    out << ' ' << dynamic_cast<const ShieldStatus &>(status).shield_points;
    break;
  case StatusType::ItemGrant: {
    const auto &grant = dynamic_cast<const ItemGrantStatus &>(status);
    out << ' ' << grant.finished << ' ' << grant.items.size();
    for (ItemType item : grant.items) {
      out << ' ' << static_cast<int>(item);
    }
    break;
  }
  case StatusType::Overload:
    break;
  }
  out << '\n';
}

std::shared_ptr<Status> SaveSystem::read_status(std::istream &in) const {
  const auto type = static_cast<StatusType>(
      read_int(in, 0, static_cast<int>(StatusType::ItemGrant)));
  switch (type) {
  case StatusType::Slow: {
    auto status = std::make_shared<SlowStatus>();
    status->remaining_turns = read_int(in, 0);
    return status;
  }
  case StatusType::Burning: {
    auto status = std::make_shared<BurningStatus>(1);
    status->remaining_turns = read_int(in, 0);
    return status;
  }
  case StatusType::Shield: {
    auto status = std::make_shared<ShieldStatus>(1);
    status->shield_points = read_int(in, 0);
    return status;
  }
  case StatusType::ItemGrant: {
    const bool finished = read_flag(in);
    const int count = read_int(in, 1);
    auto status = std::make_shared<ItemGrantStatus>(read_item(in));
    for (int i = 1; i < count; ++i) {
      status->items.push_back(read_item(in));
    }
    status->finished = finished;
    return status;
  }
  case StatusType::Overload:
    return std::make_shared<OverloadStatus>();
  }
  throw std::runtime_error("Invalid status");
}
