#include "OverloadStatus.h"

StatusType OverloadStatus::get_type() const { return StatusType::Overload; }

void OverloadStatus::on_turn_end(Robot &) {}

bool OverloadStatus::is_finished() const { return false; }

void OverloadStatus::merge(const Status &) {}

int OverloadStatus::absorb_damage(int damage) { return damage; }
