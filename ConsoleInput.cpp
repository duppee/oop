#include "ConsoleInput.h"
#include <cctype>
#include <istream>
#include <string>

ConsoleInput::ConsoleInput(std::istream &input_stream,
                           const KeyBindings &key_bindings)
    : input(input_stream), bindings(key_bindings) {}

Command ConsoleInput::read_command() {
  char key;
  if (!(input >> key)) {
    return Command::EndOfInput;
  }
  return bindings.command_for(key);
}

bool ConsoleInput::read_number(int &number) {
  if (input >> number) {
    if (input.eof()) {
      return true;
    }
    const int next = input.peek();
    if (next == std::istream::traits_type::eof() || std::isspace(next)) {
      return true;
    }
  }
  if (!finished()) {
    input.clear();
    std::string rest_of_line;
    std::getline(input, rest_of_line);
  }
  return false;
}

bool ConsoleInput::read_coordinates(int &x, int &y) {
  return read_number(x) && read_number(y);
}

bool ConsoleInput::finished() const { return input.eof() || input.bad(); }
