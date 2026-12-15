#pragma once
#include "Ability.h"

class Level;

class UntargetedAbility : public Ability {
public:
  virtual bool apply(Level &level, int robot_index) = 0;
};
