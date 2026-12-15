#pragma once
#include "Difficulty.h"
#include "Modifier.h"
#include <vector>

struct DifficultySettings {
  Difficulty difficulty = Difficulty::Normal;
  std::vector<Modifier> modifiers;

  static DifficultySettings generate(Difficulty difficulty);
  int modifier_limit() const;
  int enemy_strength_percent() const;
  bool has_modifier(Modifier modifier) const;
};
