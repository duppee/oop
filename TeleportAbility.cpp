#include "TeleportAbility.h"
#include "Level.h"
#include "Position.h"
#include "Robot.h"
#include <cstdlib>

TeleportAbility::TeleportAbility() : energy_cost(20), range(5) {}

bool TeleportAbility::apply(Level &level, int robot_index,
                            const Position &target) {
  if (!level.get_field().contains(target.get_x(), target.get_y())) {
    return false;
  }
  Robot &robot = level.get_robot(robot_index);
  const Position &position = level.get_robot_position(robot_index);
  const int dx = target.get_x() - position.get_x();
  const int dy = target.get_y() - position.get_y();
  if (std::abs(dx) > range || std::abs(dy) > range) {
    return false;
  }
  if (robot.get_energy() < energy_cost) {
    return false;
  }
  if (!level.teleport_robot(robot_index, target)) {
    return false;
  }
  robot.spend_energy(energy_cost);
  return true;
}

int TeleportAbility::get_energy_cost() const { return energy_cost; }

void TeleportAbility::upgrade() {
  if (energy_cost > 1) {
    energy_cost--;
  }
}

AbilityType TeleportAbility::get_type() const { return AbilityType::Teleport; }
