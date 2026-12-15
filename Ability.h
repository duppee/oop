#pragma once

#include "AbilityType.h"

class Ability {
public:
  virtual ~Ability() = 0;
  virtual int get_energy_cost() const = 0;
  virtual void upgrade() = 0;
  virtual AbilityType get_type() const = 0;
};
