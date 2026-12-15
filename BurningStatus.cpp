#include "BurningStatus.h"
#include "Robot.h"
#include <stdexcept>

BurningStatus::BurningStatus(int duration)
    : remaining_turns(duration), damage_per_turn(5) {
  if (duration <= 0) {
    throw std::invalid_argument("Burning duration must be positive");
  }
}

StatusType BurningStatus::get_type() const { return StatusType::Burning; }

void BurningStatus::on_turn_end(Robot &robot) {
  if (remaining_turns > 0) {
    robot.take_damage(damage_per_turn);
    remaining_turns--;
  }
}

bool BurningStatus::is_finished() const { return remaining_turns == 0; }

void BurningStatus::merge(const Status &other) {
  const BurningStatus *burning = dynamic_cast<const BurningStatus *>(&other);

  if (burning != nullptr) {
    remaining_turns += burning->remaining_turns;
  }
}

int BurningStatus::absorb_damage(int damage) { return damage; }
