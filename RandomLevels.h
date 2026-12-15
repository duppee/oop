#pragma once
#include "RandomLevelGenerator.h"

template <int LevelCount> class RandomLevels : public RandomLevelGenerator {
public:
  bool has_level(int level_number) const {
    return level_number > 0 && level_number <= LevelCount;
  }
};
