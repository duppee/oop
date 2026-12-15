#include "AreaAttackAbility.h"
#include "Level.h"
#include "OverloadStatus.h"
#include "Position.h"
#include "Robot.h"
#include <cstdlib>
#include <memory>

AreaAttackAbility::AreaAttackAbility()
    : damage(15), energy_cost(20), range(1) {}

bool AreaAttackAbility::apply(Level &level, int robot_index) {
  Robot &robot = level.get_robot(robot_index);
  const Position &position = level.get_robot_position(robot_index);
  if (!robot.is_alive()) {
    return false;
  }
  if (!robot.spend_energy(energy_cost)) {
    return false;
  }
  for (int i = 0; i < level.get_robot_count(); i++) {
    Robot &target_robot = level.get_robot(i);
    const Position &target_position = level.get_robot_position(i);
    if (i == robot_index || !target_robot.is_alive()) {
      continue;
    }
    const int dx = target_position.get_x() - position.get_x();
    const int dy = target_position.get_y() - position.get_y();
    if (std::abs(dx) > range || std::abs(dy) > range) {
      continue;
    }
    target_robot.take_damage(damage);
    target_robot.add_status(std::make_shared<OverloadStatus>());
    if (!target_robot.is_alive()) {
      robot.gain_experience(5);
    }
  }
  return true;
}

int AreaAttackAbility::get_energy_cost() const { return energy_cost; }

void AreaAttackAbility::upgrade() { range++; }

AbilityType AreaAttackAbility::get_type() const {
  return AbilityType::AreaAttack;
}
