#include "RangeAttackAbility.h"
#include "BurningStatus.h"
#include "Level.h"
#include "Position.h"
#include "Robot.h"
#include <cstdlib>
#include <memory>

RangeAttackAbility::RangeAttackAbility()
    : damage(20), energy_cost(15), range(3) {}

bool RangeAttackAbility::apply(Level &level, int robot_index,
                               const Position &target) {
  if (!level.get_field().contains(target.get_x(), target.get_y())) {
    return false;
  }
  Robot &robot = level.get_robot(robot_index);
  const Position &position = level.get_robot_position(robot_index);

  if (!robot.is_alive()) {
    return false;
  }
  const int dx = target.get_x() - position.get_x();
  const int dy = target.get_y() - position.get_y();
  if (std::abs(dx) > range || std::abs(dy) > range) {
    return false;
  }
  const int target_index = level.find_robot_at(target);
  if (target_index == -1 || target_index == robot_index) {
    return false;
  }
  if (!robot.spend_energy(energy_cost)) {
    return false;
  }
  Robot &target_robot = level.get_robot(target_index);
  target_robot.take_damage(damage);
  target_robot.add_status(std::make_shared<BurningStatus>(3));
  if (!target_robot.is_alive()) {
    robot.gain_experience(5);
  }
  return true;
}

int RangeAttackAbility::get_energy_cost() const { return energy_cost; }

void RangeAttackAbility::upgrade() { damage += 5; }

AbilityType RangeAttackAbility::get_type() const {
  return AbilityType::RangeAttack;
}
