#include "ItemGrantStatus.h"
#include "Robot.h"

ItemGrantStatus::ItemGrantStatus(ItemType type) { items.push_back(type); }

StatusType ItemGrantStatus::get_type() const { return StatusType::ItemGrant; }

void ItemGrantStatus::on_turn_end(Robot &robot) {
  if (finished) {
    return;
  }

  if (robot.has_inventory()) {
    for (ItemType type : items) {
      robot.get_inventory().add_item(type);
    }
  }
  finished = true;
}

bool ItemGrantStatus::is_finished() const { return finished; }

void ItemGrantStatus::merge(const Status &other) {
  const ItemGrantStatus *item_status =
      dynamic_cast<const ItemGrantStatus *>(&other);
  if (item_status != nullptr) {
    for (ItemType type : item_status->items) {
      items.push_back(type);
    }
  }
}

int ItemGrantStatus::absorb_damage(int damage) { return damage; }
