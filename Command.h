#pragma once

enum class Command {
  MoveUp,
  MoveDown,
  MoveLeft,
  MoveRight,
  EndTurn,
  MainMenu,
  UseAbility,
  ChangeView,
  Inventory,
  SaveGame,
  LoadGame,
  Unknown,
  EndOfInput
};
