#pragma once
#include "Status.h"

class BurningStatus : public Status {
private:
  friend class SaveSystem;
  int remaining_turns;
  int damage_per_turn;

public:
  explicit BurningStatus(int duration);
  StatusType get_type() const override;
  void on_turn_end(Robot &robot) override;
  bool is_finished() const override;
  void merge(const Status &other) override;
  int absorb_damage(int damage) override;
};
