#pragma once
#include "ItemType.h"
#include "Status.h"
#include <vector>

class ItemGrantStatus : public Status {
private:
  friend class SaveSystem;
  std::vector<ItemType> items;
  bool finished = false;

public:
  explicit ItemGrantStatus(ItemType type);
  StatusType get_type() const override;
  void on_turn_end(Robot &robot) override;
  bool is_finished() const override;
  void merge(const Status &other) override;
  int absorb_damage(int damage) override;
};
