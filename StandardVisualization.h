#pragma once
#include "DisplayMode.h"
#include "MapPalette.h"

class StandardVisualization {
private:
  std::map<DisplayMode, MapPalette> palettes;

public:
  StandardVisualization();
  const MapPalette &palette(DisplayMode mode) const;
};
