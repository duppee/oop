#pragma once
#include "DifficultySettings.h"
#include "DisplayMode.h"
#include "Inventory.h"
#include "KeyBindings.h"
#include "Level.h"
#include "MapPalette.h"
#include "Robot.h"
#include <string>

class ConsoleView {
private:
  DisplayMode display_mode = DisplayMode::Standard;
  const KeyBindings &bindings;
  MapEntity terrain_entity(const Level &level, const Cell &cell,
                           const Position &position) const;
  void print_glyph(const MapGlyph &glyph) const;

public:
  explicit ConsoleView(const KeyBindings &key_bindings);
  void display(const Level &level, int player_index,
               const MapPalette &palette) const;
  void display_main_menu() const;
  void display_difficulty_menu() const;
  void display_difficulty(const DifficultySettings &settings) const;
  void display_level_number(int level_number) const;
  void display_map_error(const std::string &message) const;
  void display_save_result(bool saved) const;
  void display_load_result(bool loaded) const;
  void display_controls_warning(const std::string &filename) const;
  static void display_visualization_warning(const std::string &filename);
  static void display_visualization_usage();
  void display_controls(const MapPalette &palette) const;
  void display_legend(const MapPalette &palette) const;
  void display_result(bool player_won) const;
  void display_ability_menu(bool allow_upgrades) const;
  void display_ability_limit() const;
  void display_ability(const Robot &robot) const;
  void display_ability_target_prompt() const;
  void switch_display_mode();
  void reset_display_mode();
  DisplayMode get_display_mode() const;
  void display_inventory(const Inventory &inventory) const;
};
