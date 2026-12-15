#include "Inventory.h"
#include "Robot.h"
#include <cstddef>

void Inventory::add_item(ItemType type) { items.push_back(type); }

int Inventory::get_item_count() const { return items.size(); }

ItemType Inventory::get_item(int index) const { return items.at(index); }

bool Inventory::use_item(int index, Robot &robot) {
  if (index < 0 || static_cast<std::size_t>(index) >= items.size() ||
      !robot.is_alive()) {
    return false;
  }
  switch (items[index]) {
  case ItemType::Health:
    if (robot.get_health() == robot.get_max_health()) {
      return false;
    }
    robot.heal(30);
    break;
  case ItemType::Energy:
    if (robot.get_energy() == robot.get_max_energy()) {
      return false;
    }
    robot.restore_energy(20);
    break;
  case ItemType::AttackBoost:
    robot.boost_attack(5, 3);
    break;
  default:
    return false;
  }
  items.erase(items.begin() + index);
  return true;
}
