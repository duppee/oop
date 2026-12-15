#pragma once
#include "UntargetedAbility.h"

class HealingAbility : public UntargetedAbility {
private:
  friend class SaveSystem;
  int healing_amount;
  int energy_cost;

public:
  HealingAbility();
  bool apply(Level &level, int robot_index) override;
  int get_energy_cost() const override;
  void upgrade() override;
  AbilityType get_type() const override;
};
