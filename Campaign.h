#pragma once
#include "EndlessLevels.h"
#include "FixedLevels.h"
#include "Game.h"
#include "RandomLevels.h"
#include <memory>

struct Campaign {
  std::shared_ptr<Game<FixedLevels>> fixed_game;
  std::shared_ptr<Game<RandomLevels<3>>> random_game;
  std::shared_ptr<Game<EndlessLevels>> endless_game;
};
