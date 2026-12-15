#include "SlowStatus.h"
#include <stdexcept>

SlowStatus::SlowStatus(int duration) : remaining_turns(duration) {
  if (duration <= 0) {
    throw std::invalid_argument("Slow duration must be positive");
  }
}

StatusType SlowStatus::get_type() const { return StatusType::Slow; }

void SlowStatus::on_turn_end(Robot &) {
  if (remaining_turns > 0) {
    remaining_turns--;
  }
}

bool SlowStatus::is_finished() const { return remaining_turns == 0; }

void SlowStatus::merge(const Status &other) {
  const SlowStatus *slow = dynamic_cast<const SlowStatus *>(&other);

  if (slow != nullptr) {
    remaining_turns += slow->remaining_turns;
  }
}

int SlowStatus::absorb_damage(int damage) { return damage; }
