#pragma once

#include "Ability.h"
#include "Inventory.h"
#include "Status.h"
#include <memory>
#include <vector>

class Robot {
private:
  friend class SaveSystem;
  int health;
  int max_health;
  int attack_power;
  int strength_percent = 100;
  int energy;
  int max_energy;
  int experience;
  int rank;
  int experience_to_next_rank;
  bool is_player_team;
  void rank_up();
  int vision_range;
  int speed;
  int movement_points;
  std::vector<std::shared_ptr<Ability>> abilities;
  std::vector<std::shared_ptr<Status>> statuses;
  int attack_bonus;
  int attack_bonus_turns;
  std::shared_ptr<Inventory> inventory;

public:
  explicit Robot(bool player_team, int initial_rank = 1);
  Robot(const Robot &) = delete;
  Robot &operator=(const Robot &) = delete;
  Robot(Robot &&) = default;
  Robot &operator=(Robot &&) = default;
  void take_damage(int amount);
  void heal(int amount);
  void restore_energy(int amount);
  bool spend_energy(int amount);
  void gain_experience(int amount);
  void interact(Robot &other);
  int get_health() const;
  bool is_alive() const;
  int get_max_health() const;
  int get_attack_power() const;
  int get_energy() const;
  int get_max_energy() const;
  int get_experience() const;
  int get_rank() const;
  int get_experience_to_next_rank() const;
  bool belongs_to_player_team() const;
  int get_vision_range() const;
  int get_speed() const;
  int get_movement_points() const;
  void reset_movement_points();
  void set_strength_percent(int percent);
  void prepare_for_next_level(bool keep_statuses = false);
  bool spend_movement_points(int amount);
  void add_ability(std::shared_ptr<Ability> ability);
  int get_ability_count() const;
  Ability &get_ability(int index);
  const Ability &get_ability(int index) const;
  bool has_ability(AbilityType type) const;
  void add_status(std::shared_ptr<Status> status);
  bool has_status(StatusType type) const;
  void remove_status(StatusType type);
  void process_statuses();
  void boost_attack(int amount, int duration);
  void create_inventory();
  bool has_inventory() const;
  Inventory &get_inventory();
  const Inventory &get_inventory() const;
};
