#pragma once
#include "StatusType.h"

class Robot;

class Status {
public:
  virtual ~Status() = 0;
  virtual StatusType get_type() const = 0;
  virtual void on_turn_end(Robot &robot) = 0;
  virtual bool is_finished() const = 0;
  virtual void merge(const Status &other) = 0;
  virtual int absorb_damage(int damage) = 0;
};
