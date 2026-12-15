#pragma once
#include "ConsoleInput.h"
#include "ConsoleView.h"
#include "Game.h"
#include "SaveSystem.h"
#include "StandardVisualization.h"
#include "TargetedAbility.h"
#include <exception>
#include <memory>

template <typename Visualization = StandardVisualization> class ConsoleSession {
private:
  ConsoleInput &input;
  ConsoleView view;
  Visualization visualization;
  SaveSystem saves;

  bool choose_difficulty(Difficulty &difficulty) {
    while (true) {
      view.display_difficulty_menu();
      int choice;
      if (!input.read_number(choice)) {
        if (input.finished()) {
          return false;
        }
        continue;
      }
      if (choice == 0) {
        return false;
      }
      if (choice >= 1 && choice <= 3) {
        difficulty = static_cast<Difficulty>(choice);
        return true;
      }
    }
  }

  template <typename LevelSource>
  bool choose_abilities(Game<LevelSource> &game) {
    while (game.needs_ability_choice()) {
      view.display_ability_menu(game.can_upgrade_abilities());
      int choice;
      if (!input.read_number(choice)) {
        if (input.finished()) {
          return false;
        }
        continue;
      }
      if (choice == 0) {
        return false;
      }
      if (choice >= 1 && choice <= 4) {
        game.choose_ability(static_cast<AbilityType>(choice));
      }
    }
    return true;
  }

  template <typename LevelSource>
  void use_ability(Game<LevelSource> &game, const Robot &player) {
    if (!game.can_use_player_ability()) {
      view.display_ability_limit();
      return;
    }
    view.display_ability(player);
    int ability_number;
    if (!input.read_number(ability_number) || ability_number < 1 ||
        ability_number > player.get_ability_count()) {
      return;
    }
    const int ability_index = ability_number - 1;
    const Ability &ability = player.get_ability(ability_index);
    if (dynamic_cast<const TargetedAbility *>(&ability) == nullptr) {
      game.use_player_ability(ability_index);
      return;
    }
    view.display_ability_target_prompt();
    int x;
    int y;
    if (input.read_coordinates(x, y)) {
      game.use_player_ability(ability_index, Position(x, y));
    }
  }

  template <typename LevelSource>
  void use_item(Game<LevelSource> &game, const Robot &player) {
    if (!player.has_inventory()) {
      return;
    }
    const Inventory &inventory = player.get_inventory();
    view.display_inventory(inventory);
    int item_number;
    if (inventory.get_item_count() > 0 && input.read_number(item_number) &&
        item_number > 0) {
      game.use_player_item(item_number - 1);
    }
  }

public:
  ConsoleSession(ConsoleInput &console_input, const ConsoleView &console_view,
                 const Visualization &appearance = Visualization())
      : input(console_input), view(console_view), visualization(appearance) {}

  void run_menu() {
    while (true) {
      view.display_main_menu();
      int choice;
      if (!input.read_number(choice)) {
        if (input.finished()) {
          return;
        }
        continue;
      }
      if (choice == 0) {
        return;
      }

      Campaign campaign;
      DifficultySettings settings;
      if (choice >= 1 && choice <= 3) {
        Difficulty difficulty;
        if (!choose_difficulty(difficulty)) {
          if (input.finished()) {
            return;
          }
          continue;
        }
        settings = DifficultySettings::generate(difficulty);
      }
      switch (choice) {
      case 1:
        try {
          campaign.fixed_game = std::make_shared<Game<FixedLevels>>(
              FixedLevels("maps/levels.txt"), settings);
        } catch (const std::exception &error) {
          view.display_map_error(error.what());
          continue;
        }
        break;
      case 2:
        campaign.random_game = std::make_shared<Game<RandomLevels<3>>>(
            RandomLevels<3>(), settings);
        break;
      case 3:
        campaign.endless_game =
            std::make_shared<Game<EndlessLevels>>(EndlessLevels(), settings);
        break;
      case 4: {
        const bool loaded = saves.load(campaign);
        view.display_load_result(loaded);
        if (!loaded) {
          continue;
        }
        break;
      }
      default:
        continue;
      }
      view.reset_display_mode();
      run(campaign);
    }
  }

  void run(Campaign &campaign) {
    while (true) {
      Command command;
      if (campaign.fixed_game) {
        command = run(*campaign.fixed_game);
      } else if (campaign.random_game) {
        command = run(*campaign.random_game);
      } else if (campaign.endless_game) {
        command = run(*campaign.endless_game);
      } else {
        return;
      }
      if (command != Command::LoadGame) {
        return;
      }
      view.display_load_result(saves.load(campaign));
    }
  }

  template <typename LevelSource> Command run(Game<LevelSource> &game) {
    view.display_difficulty(game.get_difficulty_settings());
    if (!choose_abilities(game)) {
      return Command::MainMenu;
    }
    view.display_controls(visualization.palette(view.get_display_mode()));
    int level_number = game.get_level_number();
    view.display_level_number(level_number);
    const int player_index = game.get_player_index();
    while (!game.is_finished()) {
      view.display(game.get_level(), player_index,
                   visualization.palette(view.get_display_mode()));
      const Command command = input.read_command();
      switch (command) {
      case Command::MainMenu:
      case Command::EndOfInput:
      case Command::LoadGame:
        return command;
      case Command::SaveGame:
        view.display_save_result(saves.save(game));
        break;
      case Command::ChangeView:
        view.switch_display_mode();
        view.display_legend(visualization.palette(view.get_display_mode()));
        break;
      case Command::UseAbility:
        use_ability(game, game.get_level().get_robot(player_index));
        break;
      case Command::Inventory:
        use_item(game, game.get_level().get_robot(player_index));
        break;
      default:
        game.handle_player_command(command);
        break;
      }
      if (!choose_abilities(game)) {
        return Command::MainMenu;
      }
      if (game.get_level_number() != level_number) {
        level_number = game.get_level_number();
        view.display_level_number(level_number);
      }
    }
    view.display(game.get_level(), player_index,
                 visualization.palette(view.get_display_mode()));
    view.display_result(game.player_won());
    return Command::MainMenu;
  }
};
