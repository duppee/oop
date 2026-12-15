#pragma once
#include "RandomLevelGenerator.h"

class EndlessLevels : public RandomLevelGenerator {
public:
  bool has_level(int level_number) const { return level_number > 0; }
};
