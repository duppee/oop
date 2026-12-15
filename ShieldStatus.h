#pragma once
#include "Status.h"

class ShieldStatus : public Status {
private:
  friend class SaveSystem;
  int shield_points;

public:
  explicit ShieldStatus(int amount);
  StatusType get_type() const override;
  void on_turn_end(Robot &robot) override;
  bool is_finished() const override;
  void merge(const Status &other) override;
  int absorb_damage(int damage) override;
};
