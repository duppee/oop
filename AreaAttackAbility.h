#pragma once
#include "UntargetedAbility.h"

class AreaAttackAbility : public UntargetedAbility {
private:
  friend class SaveSystem;
  int damage;
  int energy_cost;
  int range;

public:
  AreaAttackAbility();
  bool apply(Level &level, int robot_index) override;
  int get_energy_cost() const override;
  void upgrade() override;
  AbilityType get_type() const override;
};
