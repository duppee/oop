#include "ConsoleView.h"
#include "Field.h"
#include "Level.h"
#include "Position.h"
#include "Robot.h"
#include <iostream>

ConsoleView::ConsoleView(const KeyBindings &key_bindings)
    : bindings(key_bindings) {}

MapEntity ConsoleView::terrain_entity(const Level &level, const Cell &cell,
                                      const Position &position) const {
  if (cell.is_passable() && cell.is_visible()) {
    const bool has_status = cell.get_status_count() > 0;
    switch (cell.get_movement_cost()) {
    case 1:
      return has_status ? MapEntity::Status1 : MapEntity::Cost1;
    case 2:
      return has_status ? MapEntity::Status2 : MapEntity::Cost2;
    default:
      return has_status ? MapEntity::Status3 : MapEntity::Cost3;
    }
  }
  if (cell.is_visible() && level.is_factory_cell(position)) {
    return MapEntity::Factory;
  }
  if (cell.is_explored() && !cell.is_passable()) {
    return MapEntity::Wall;
  }
  return MapEntity::Unknown;
}

void ConsoleView::print_glyph(const MapGlyph &glyph) const {
  if (glyph.color != 0) {
    std::cout << "\033[" << glyph.color << "m";
  }
  std::cout << glyph.symbol;
  if (glyph.color != 0) {
    std::cout << "\033[0m";
  }
}

void ConsoleView::display(const Level &level, int player_index,
                          const MapPalette &palette) const {
  const Field &field = level.get_field();
  for (int y = 0; y < field.get_height(); y++) {
    for (int x = 0; x < field.get_width(); x++) {
      const Cell &cell = field.get_cell(x, y);
      const Position position(x, y);
      MapEntity entity = terrain_entity(level, cell, position);
      const int robot_index =
          cell.is_visible() ? level.find_robot_at(position) : -1;
      if (robot_index != -1) {
        if (robot_index == player_index) {
          entity = MapEntity::Player;
        } else if (level.get_robot(robot_index).belongs_to_player_team()) {
          entity = MapEntity::Ally;
        } else {
          entity = MapEntity::Enemy;
        }
      }
      MapGlyph glyph = palette.glyphs.at(entity);
      if (palette.status_highlight != 0 && cell.is_visible() &&
          cell.get_status_count() > 0) {
        glyph.color = palette.status_highlight;
      }
      print_glyph(glyph);
      std::cout << ' ';
    }
    std::cout << "\n";
  }
  const Robot &player = level.get_robot(player_index);
  std::cout << "health: " << player.get_health() << '/'
            << player.get_max_health() << "\t"
            << "energy: " << player.get_energy() << "/"
            << player.get_max_energy() << '\t'
            << "movement: " << player.get_movement_points() << '/'
            << player.get_speed() << '\t'
            << "attack_power: " << player.get_attack_power() << '\n'
            << "rank: " << player.get_rank() << '\t'
            << "experience: " << player.get_experience() << '\t'
            << "experience to next rank: "
            << player.get_experience_to_next_rank() << '\n';
}

void ConsoleView::display_main_menu() const {
  std::cout << "new game:\n"
            << "1 - fixed levels\n"
            << "2 - random levels\n"
            << "3 - endless levels\n"
            << "4 - load game\n"
            << "0 - exit\n";
}

void ConsoleView::display_difficulty_menu() const {
  std::cout << "choose difficulty:\n"
            << "1 - easy (80% enemy health and attack, no modifiers)\n"
            << "2 - normal (100%, one random modifier)\n"
            << "3 - hard (125%, two random modifiers)\n"
            << "0 - main menu\n";
}

void ConsoleView::display_difficulty(const DifficultySettings &settings) const {
  std::cout << "difficulty: ";
  switch (settings.difficulty) {
  case Difficulty::Easy:
    std::cout << "easy";
    break;
  case Difficulty::Normal:
    std::cout << "normal";
    break;
  case Difficulty::Hard:
    std::cout << "hard";
    break;
  }
  std::cout << '\n';
  for (Modifier modifier : settings.modifiers) {
    switch (modifier) {
    case Modifier::OneAbilityPerTurn:
      std::cout << "- one ability per turn\n";
      break;
    case Modifier::RandomStatus:
      std::cout << "- random player status each turn\n";
      break;
    case Modifier::KeepStatuses:
      std::cout << "- statuses carry over to the next level\n";
      break;
    case Modifier::NoAbilityUpgrades:
      std::cout << "- abilities cannot be upgraded\n";
      break;
    }
  }
}

void ConsoleView::display_level_number(int level_number) const {
  std::cout << "level " << level_number << '\n';
}

void ConsoleView::display_map_error(const std::string &message) const {
  std::cout << "map error: " << message << '\n';
}

void ConsoleView::display_save_result(bool saved) const {
  std::cout << (saved ? "Game saved.\n" : "Cannot save game.\n");
}

void ConsoleView::display_load_result(bool loaded) const {
  std::cout << (loaded ? "Game loaded.\n" : "Cannot load game.\n");
}

void ConsoleView::display_controls_warning(const std::string &filename) const {
  std::cout << "Cannot use " << filename << ". Using default controls.\n";
}

void ConsoleView::display_visualization_warning(const std::string &filename) {
  std::cout << "Cannot use " << filename << ". Using standard visualization.\n";
}

void ConsoleView::display_visualization_usage() {
  std::cout << "Usage: game [--visual-config [filename]]\n";
}

void ConsoleView::display_controls(const MapPalette &palette) const {
  std::cout << "moving: " << bindings.key_for(Command::MoveUp) << '/'
            << bindings.key_for(Command::MoveDown) << '/'
            << bindings.key_for(Command::MoveLeft) << '/'
            << bindings.key_for(Command::MoveRight)
            << " (up/down/left/right) | " << bindings.key_for(Command::EndTurn)
            << " - end turn | " << bindings.key_for(Command::MainMenu)
            << " - main menu | " << bindings.key_for(Command::UseAbility)
            << " - use ability | " << bindings.key_for(Command::ChangeView)
            << " - change display mode | "
            << bindings.key_for(Command::Inventory) << " - inventory | "
            << bindings.key_for(Command::SaveGame) << " - save game | "
            << bindings.key_for(Command::LoadGame) << " - load game\n";
  display_legend(palette);
}

void ConsoleView::display_legend(const MapPalette &palette) const {
  const auto &glyphs = palette.glyphs;
  const char cost_1 = glyphs.at(MapEntity::Cost1).symbol;
  const char cost_2 = glyphs.at(MapEntity::Cost2).symbol;
  const char cost_3 = glyphs.at(MapEntity::Cost3).symbol;
  const char status_1 = glyphs.at(MapEntity::Status1).symbol;
  const char status_2 = glyphs.at(MapEntity::Status2).symbol;
  const char status_3 = glyphs.at(MapEntity::Status3).symbol;
  std::cout << glyphs.at(MapEntity::Player).symbol << " - you | "
            << glyphs.at(MapEntity::Ally).symbol << " - teammates | "
            << glyphs.at(MapEntity::Enemy).symbol << " - enemies\n"
            << cost_1 << '/' << cost_2 << '/' << cost_3 << " - movement cost | "
            << glyphs.at(MapEntity::Wall).symbol << " - wall | "
            << glyphs.at(MapEntity::Unknown).symbol << " - unknown cell | "
            << glyphs.at(MapEntity::Factory).symbol << " - robot factory\n";
  if (status_1 != cost_1 || status_2 != cost_2 || status_3 != cost_3) {
    std::cout << status_1 << '/' << status_2 << '/' << status_3
              << " - movement cost of cells with statuses\n";
  }
}

void ConsoleView::display_result(bool player_won) const {
  if (player_won) {
    std::cout << "victory!\n";
  } else {
    std::cout << "defeat!\n";
  }
}

void ConsoleView::display_ability_menu(bool allow_upgrades) const {
  std::cout << "choose an ability to open or upgrade:\n"
            << "1 - area attack\n"
            << "2 - ranged attack\n"
            << "3 - healing\n"
            << "4 - teleportation\n"
            << "0 - main menu\n";
  if (!allow_upgrades) {
    std::cout << "Choose a new ability. Upgrades are disabled.\n";
  }
}

void ConsoleView::display_ability_limit() const {
  std::cout << "An ability has already been used this turn.\n";
}

void ConsoleView::display_ability(const Robot &robot) const {
  for (int i = 0; i < robot.get_ability_count(); i++) {
    std::cout << i + 1
              << " - energy cost: " << robot.get_ability(i).get_energy_cost()
              << '\n';
  }
  std::cout << "enter ability number:\n";
}

void ConsoleView::display_ability_target_prompt() const {
  std::cout << "enter target coordinates: x y\n";
}

void ConsoleView::switch_display_mode() {
  switch (display_mode) {
  case DisplayMode::Standard:
    display_mode = DisplayMode::Enemies;
    std::cout << "View: enemies\n";
    break;
  case DisplayMode::Enemies:
    display_mode = DisplayMode::Walls;
    std::cout << "View: walls\n";
    break;
  case DisplayMode::Walls:
    display_mode = DisplayMode::Statuses;
    std::cout << "View: statuses\n";
    break;
  case DisplayMode::Statuses:
    display_mode = DisplayMode::Standard;
    std::cout << "View: standard\n";
    break;
  }
}

void ConsoleView::reset_display_mode() { display_mode = DisplayMode::Standard; }

DisplayMode ConsoleView::get_display_mode() const { return display_mode; }

void ConsoleView::display_inventory(const Inventory &inventory) const {
  if (inventory.get_item_count() == 0) {
    std::cout << "Inventory is empty\n";
    return;
  }
  for (int i = 0; i < inventory.get_item_count(); i++) {
    std::cout << i + 1 << " - ";
    switch (inventory.get_item(i)) {
    case ItemType::Health:
      std::cout << "health +30";
      break;
    case ItemType::Energy:
      std::cout << "energy +20";
      break;
    case ItemType::AttackBoost:
      std::cout << "attack +5 for 3 turns";
      break;
    }
    std::cout << '\n';
  }
  std::cout << "Enter item number, or 0 to cancel:\n";
}
