#pragma once
#include "Status.h"

class SlowStatus : public Status {
private:
  friend class SaveSystem;
  int remaining_turns;

public:
  explicit SlowStatus(int duration = 1);
  StatusType get_type() const override;
  void on_turn_end(Robot &robot) override;
  bool is_finished() const override;
  void merge(const Status &other) override;
  int absorb_damage(int damage) override;
};
