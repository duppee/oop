#pragma once
#include "ItemType.h"
#include <vector>

class Robot;

class Inventory {
private:
  std::vector<ItemType> items;

public:
  void add_item(ItemType type);
  int get_item_count() const;
  ItemType get_item(int index) const;
  bool use_item(int index, Robot &robot);
};
