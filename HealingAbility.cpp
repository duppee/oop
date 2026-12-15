#include "HealingAbility.h"
#include "Level.h"
#include "Robot.h"
#include "ShieldStatus.h"
#include <memory>

HealingAbility::HealingAbility() : healing_amount(30), energy_cost(10) {}

int HealingAbility::get_energy_cost() const { return energy_cost; }

void HealingAbility::upgrade() { healing_amount += 10; }

bool HealingAbility::apply(Level &level, int robot_index) {
  Robot &robot = level.get_robot(robot_index);
  if (!robot.is_alive()) {
    return false;
  }
  if (!robot.spend_energy(energy_cost)) {
    return false;
  }
  const int missing_health = robot.get_max_health() - robot.get_health();
  const int shield_amount = healing_amount - missing_health;
  robot.heal(healing_amount);
  if (shield_amount > 0) {
    robot.add_status(std::make_shared<ShieldStatus>(shield_amount));
  }
  return true;
}

AbilityType HealingAbility::get_type() const { return AbilityType::Healing; }
