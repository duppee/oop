#include "Robot.h"

#include <algorithm>
#include <cstddef>
#include <stdexcept>
#include <utility>

Robot::Robot(bool player_team, int initial_rank) : is_player_team(player_team) {
  max_health = 100;
  health = max_health;
  attack_power = 10;
  max_energy = 50;
  energy = max_energy;
  experience = 0;
  rank = 1;
  experience_to_next_rank = 5;
  vision_range = 2;
  speed = 3;
  movement_points = speed;
  attack_bonus = 0;
  attack_bonus_turns = 0;
  while (rank < initial_rank) {
    rank_up();
  }
}

void Robot::take_damage(int amount) {
  if (amount <= 0 || !is_alive()) {
    return;
  }
  for (auto &status : statuses) {
    if (!status->is_finished()) {
      amount = status->absorb_damage(amount);
    }
    if (amount == 0) {
      break;
    }
  }
  health -= amount;
  if (health < 0) {
    health = 0;
  }
}

void Robot::heal(int amount) {
  if (amount > 0 && health != 0) {
    health += std::min(amount, get_max_health() - health);
  }
}

void Robot::restore_energy(int amount) {
  if (amount > 0) {
    energy += amount;
    if (energy > max_energy) {
      energy = max_energy;
    }
  }
}

bool Robot::spend_energy(int amount) {
  if (amount >= 0 && energy >= amount) {
    energy -= amount;
    return true;
  }
  return false;
}

void Robot::gain_experience(int amount) {
  if (amount > 0) {
    experience += amount;
    while (experience >= experience_to_next_rank) {
      experience -= experience_to_next_rank;
      rank_up();
    }
  }
}

void Robot::rank_up() {
  ++rank;

  const int previous_max_health = get_max_health();
  max_health += 10 * rank;
  const int new_max_energy = max_energy + 5 * rank;

  health =
      static_cast<long long>(health) * get_max_health() / previous_max_health;
  energy = static_cast<long long>(energy) * new_max_energy / max_energy;

  max_energy = new_max_energy;

  attack_power += rank;
  experience_to_next_rank += 15 * rank;
}

void Robot::interact(Robot &other) {
  if (this == &other || !is_alive() || !other.is_alive()) {
    return;
  }
  if (is_player_team == other.is_player_team) {
    heal(other.get_attack_power());
  } else {
    other.take_damage(get_attack_power());
  }
}

int Robot::get_health() const { return health; }

bool Robot::is_alive() const { return health > 0; }

int Robot::get_max_health() const {
  return static_cast<long long>(max_health) * strength_percent / 100;
}

int Robot::get_attack_power() const {
  return static_cast<long long>(attack_power) * strength_percent / 100 +
         attack_bonus;
}

int Robot::get_energy() const { return energy; }

int Robot::get_max_energy() const { return max_energy; }

int Robot::get_experience() const { return experience; }

int Robot::get_rank() const { return rank; }

int Robot::get_experience_to_next_rank() const {
  return experience_to_next_rank;
}

bool Robot::belongs_to_player_team() const { return is_player_team; }

int Robot::get_vision_range() const { return vision_range; }

int Robot::get_speed() const { return speed; }

int Robot::get_movement_points() const { return movement_points; }

void Robot::reset_movement_points() { movement_points = speed; }

void Robot::set_strength_percent(int percent) {
  const int previous_max_health = get_max_health();
  strength_percent = percent;
  if (is_alive()) {
    health = std::max(1LL, static_cast<long long>(health) * get_max_health() /
                               previous_max_health);
  }
}

void Robot::prepare_for_next_level(bool keep_statuses) {
  energy = max_energy;
  reset_movement_points();
  if (!keep_statuses) {
    statuses.clear();
  }
  attack_bonus = 0;
  attack_bonus_turns = 0;
}

bool Robot::spend_movement_points(int amount) {
  if (amount >= 0 && amount <= movement_points) {
    movement_points -= amount;
    return true;
  }
  return false;
}

void Robot::add_ability(std::shared_ptr<Ability> ability) {
  if (ability) {
    abilities.push_back(std::move(ability));
  }
}

int Robot::get_ability_count() const { return abilities.size(); }

Ability &Robot::get_ability(int index) { return *abilities.at(index); }

const Ability &Robot::get_ability(int index) const {
  return *abilities.at(index);
}

bool Robot::has_ability(AbilityType type) const {
  for (const auto &ability : abilities) {
    if (ability->get_type() == type) {
      return true;
    }
  }
  return false;
}

void Robot::add_status(std::shared_ptr<Status> status) {
  if (!status || !is_alive() || status->is_finished()) {
    return;
  }
  for (auto &current_status : statuses) {
    if (current_status->get_type() == status->get_type() &&
        !current_status->is_finished()) {
      current_status->merge(*status);
      return;
    }
  }
  statuses.push_back(std::move(status));
}

void Robot::remove_status(StatusType type) {
  std::size_t i = 0;
  while (i < statuses.size()) {
    if (statuses[i]->get_type() == type) {
      statuses.erase(statuses.begin() + i);
    } else {
      i++;
    }
  }
}

void Robot::process_statuses() {
  if (!is_alive()) {
    return;
  }
  for (auto &status : statuses) {
    if (!status->is_finished()) {
      status->on_turn_end(*this);
    }
    if (!is_alive()) {
      break;
    }
  }
  std::size_t i = 0;
  while (i < statuses.size()) {
    if (statuses[i]->is_finished()) {
      statuses.erase(statuses.begin() + i);
    } else {
      i++;
    }
  }
  if (attack_bonus_turns > 0) {
    attack_bonus_turns--;
    if (attack_bonus_turns == 0) {
      attack_bonus = 0;
    }
  }
}

bool Robot::has_status(StatusType type) const {
  for (const auto &status : statuses) {
    if (status->get_type() == type && !status->is_finished()) {
      return true;
    }
  }
  return false;
}

void Robot::boost_attack(int amount, int duration) {
  if (amount <= 0 || duration <= 0 || !is_alive()) {
    return;
  }
  attack_bonus += amount;
  if (duration > attack_bonus_turns) {
    attack_bonus_turns = duration;
  }
}

void Robot::create_inventory() {
  if (!inventory) {
    inventory = std::make_shared<Inventory>();
  }
}

bool Robot::has_inventory() const { return inventory != nullptr; }

Inventory &Robot::get_inventory() {
  if (!inventory) {
    throw std::logic_error("Robot has no inventory");
  }
  return *inventory;
}

const Inventory &Robot::get_inventory() const {
  if (!inventory) {
    throw std::logic_error("Robot has no inventory");
  }
  return *inventory;
}
