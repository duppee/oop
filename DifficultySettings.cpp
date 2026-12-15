#include "DifficultySettings.h"
#include <algorithm>
#include <random>

DifficultySettings DifficultySettings::generate(Difficulty difficulty) {
  DifficultySettings settings;
  settings.difficulty = difficulty;
  const int modifier_count = settings.modifier_limit();
  if (modifier_count == 0) {
    return settings;
  }

  std::vector<Modifier> available = {
      Modifier::OneAbilityPerTurn, Modifier::RandomStatus,
      Modifier::KeepStatuses, Modifier::NoAbilityUpgrades};
  std::mt19937 engine{std::random_device{}()};
  std::shuffle(available.begin(), available.end(), engine);
  for (int i = 0; i < modifier_count; ++i) {
    settings.modifiers.push_back(available[i]);
  }
  return settings;
}

int DifficultySettings::modifier_limit() const {
  switch (difficulty) {
  case Difficulty::Easy:
    return 0;
  case Difficulty::Hard:
    return 2;
  case Difficulty::Normal:
  default:
    return 1;
  }
}

int DifficultySettings::enemy_strength_percent() const {
  switch (difficulty) {
  case Difficulty::Easy:
    return 80;
  case Difficulty::Hard:
    return 125;
  case Difficulty::Normal:
  default:
    return 100;
  }
}

bool DifficultySettings::has_modifier(Modifier modifier) const {
  for (Modifier active : modifiers) {
    if (active == modifier) {
      return true;
    }
  }
  return false;
}
