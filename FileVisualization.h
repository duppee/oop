#pragma once
#include "DisplayMode.h"
#include "MapPalette.h"
#include <string>

class FileVisualization {
private:
  std::map<DisplayMode, MapPalette> palettes;
  bool valid_color(int color) const;

public:
  bool load(const std::string &filename);
  const MapPalette &palette(DisplayMode mode) const;
};
