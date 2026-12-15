#pragma once
#include "TargetedAbility.h"

class RangeAttackAbility : public TargetedAbility {
private:
  friend class SaveSystem;
  int damage;
  int energy_cost;
  int range;

public:
  RangeAttackAbility();
  bool apply(Level &level, int robot_index, const Position &target) override;
  int get_energy_cost() const override;
  void upgrade() override;
  AbilityType get_type() const override;
};
