#pragma once
#include "KeyBindings.h"
#include <iosfwd>

class ConsoleInput {
private:
  std::istream &input;
  const KeyBindings &bindings;

public:
  ConsoleInput(std::istream &input_stream, const KeyBindings &key_bindings);
  Command read_command();
  bool read_number(int &number);
  bool read_coordinates(int &x, int &y);
  bool finished() const;
};
