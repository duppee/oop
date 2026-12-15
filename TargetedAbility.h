#pragma once
#include "Ability.h"

class Level;
class Position;

class TargetedAbility : public Ability {
public:
  virtual bool apply(Level &level, int robot_index, const Position &target) = 0;
};
