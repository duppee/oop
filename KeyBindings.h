#pragma once
#include "Command.h"
#include <string>
#include <utility>
#include <vector>

class KeyBindings {
private:
  std::vector<std::pair<Command, char>> bindings;
  void set_defaults();
  Command command_by_name(const std::string &name) const;

public:
  KeyBindings();
  bool load(const std::string &filename);
  Command command_for(char key) const;
  char key_for(Command command) const;
};
