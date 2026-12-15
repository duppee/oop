#pragma once
#include "Status.h"

class OverloadStatus : public Status {
public:
  StatusType get_type() const override;
  void on_turn_end(Robot &robot) override;
  bool is_finished() const override;
  void merge(const Status &other) override;
  int absorb_damage(int damage) override;
};
