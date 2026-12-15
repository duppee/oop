#include "KeyBindings.h"
#include <fstream>
#include <sstream>

namespace {

struct DefaultBinding {
  const char *name;
  Command command;
  char key;
};

const DefaultBinding defaults[] = {{"move_up", Command::MoveUp, 'w'},
                                   {"move_down", Command::MoveDown, 's'},
                                   {"move_left", Command::MoveLeft, 'a'},
                                   {"move_right", Command::MoveRight, 'd'},
                                   {"end_turn", Command::EndTurn, 'e'},
                                   {"main_menu", Command::MainMenu, 'q'},
                                   {"use_ability", Command::UseAbility, 'f'},
                                   {"change_view", Command::ChangeView, 'm'},
                                   {"inventory", Command::Inventory, 'i'},
                                   {"save_game", Command::SaveGame, 'k'},
                                   {"load_game", Command::LoadGame, 'l'}};

} // namespace

Command KeyBindings::command_by_name(const std::string &name) const {
  for (const DefaultBinding &binding : defaults) {
    if (name == binding.name) {
      return binding.command;
    }
  }
  return Command::Unknown;
}

KeyBindings::KeyBindings() { set_defaults(); }

void KeyBindings::set_defaults() {
  bindings.clear();
  for (const DefaultBinding &binding : defaults) {
    bindings.push_back({binding.command, binding.key});
  }
}

bool KeyBindings::load(const std::string &filename) {
  set_defaults();
  std::ifstream file(filename);
  if (!file) {
    return false;
  }
  std::vector<std::pair<Command, char>> loaded;
  std::string line;
  while (std::getline(file, line)) {
    std::istringstream entry(line);
    std::string name;
    std::string key;
    std::string extra;
    if (!(entry >> name)) {
      continue;
    }
    const Command command = command_by_name(name);
    if (command == Command::Unknown || !(entry >> key) || key.size() != 1 ||
        key[0] < '!' || key[0] > '~' || (entry >> extra)) {
      return false;
    }
    for (const auto &binding : loaded) {
      if (binding.first == command || binding.second == key[0]) {
        return false;
      }
    }
    loaded.push_back({command, key[0]});
  }
  if (!file.eof() || file.bad() || loaded.size() != bindings.size()) {
    return false;
  }
  bindings = std::move(loaded);
  return true;
}

Command KeyBindings::command_for(char key) const {
  for (const auto &binding : bindings) {
    if (binding.second == key) {
      return binding.first;
    }
  }
  return Command::Unknown;
}

char KeyBindings::key_for(Command command) const {
  for (const auto &binding : bindings) {
    if (binding.first == command) {
      return binding.second;
    }
  }
  return '?';
}
