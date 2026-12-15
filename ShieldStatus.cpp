#include "ShieldStatus.h"
#include <stdexcept>

ShieldStatus::ShieldStatus(int amount) : shield_points(amount) {
  if (amount <= 0) {
    throw std::invalid_argument("Shield amount must be positive");
  }
}

StatusType ShieldStatus::get_type() const { return StatusType::Shield; }

void ShieldStatus::on_turn_end(Robot &) {}

bool ShieldStatus::is_finished() const { return shield_points == 0; }

void ShieldStatus::merge(const Status &other) {
  const ShieldStatus *shield = dynamic_cast<const ShieldStatus *>(&other);

  if (shield != nullptr) {
    shield_points += shield->shield_points;
  }
}

int ShieldStatus::absorb_damage(int damage) {
  if (damage <= 0) {
    return 0;
  }
  if (damage <= shield_points) {
    shield_points -= damage;
    return 0;
  }

  const int remaining_damage = damage - shield_points;
  shield_points = 0;
  return remaining_damage;
}
