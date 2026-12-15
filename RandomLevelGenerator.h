#pragma once
#include "Level.h"
#include <random>

class RandomLevelGenerator {
private:
  std::mt19937 random_engine{std::random_device{}()};
  int random_number(int minimum, int maximum);

public:
  Level create_level(int level_number);
};
