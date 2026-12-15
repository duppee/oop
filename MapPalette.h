#pragma once
#include "MapGlyph.h"
#include <map>

enum class MapEntity {
  Player,
  Ally,
  Enemy,
  Wall,
  Factory,
  Unknown,
  Cost1,
  Cost2,
  Cost3,
  Status1,
  Status2,
  Status3
};

struct MapPalette {
  std::map<MapEntity, MapGlyph> glyphs;
  int status_highlight = 0;
};
