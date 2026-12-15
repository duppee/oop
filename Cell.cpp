#include "Cell.h"
#include <stdexcept>

Cell::Cell(bool passable, int movement_cost)
    : passable(passable), movement_cost(movement_cost) {
  if (movement_cost < 1 or movement_cost > 3) {
    throw std::invalid_argument("inappropriate value for movement_cost");
  }
}

bool Cell::is_passable() const { return passable; }

int Cell::get_movement_cost() const { return movement_cost; }

void Cell::set_passable(bool value) { passable = value; }

bool Cell::is_visible() const { return visibility; }

void Cell::set_visibility(bool value) {
  visibility = value;
  if (visibility) {
    explored = true;
  }
}

bool Cell::is_explored() const { return explored; }

bool Cell::add_status(StatusType type) {
  if (statuses.size() >= 2) {
    return false;
  }
  statuses.push_back(type);
  return true;
}

int Cell::get_status_count() const { return statuses.size(); }

StatusType Cell::get_status(int index) const { return statuses.at(index); }

void Cell::remove_status(int index) {
  statuses.at(index);
  statuses.erase(statuses.begin() + index);
}
