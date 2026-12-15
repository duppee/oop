#include "StandardVisualization.h"

StandardVisualization::StandardVisualization() {
  MapPalette standard;
  standard.glyphs = {
      {MapEntity::Player, {'@', 0}},  {MapEntity::Ally, {'A', 0}},
      {MapEntity::Enemy, {'E', 0}},   {MapEntity::Wall, {'#', 0}},
      {MapEntity::Factory, {'F', 0}}, {MapEntity::Unknown, {'?', 0}},
      {MapEntity::Cost1, {'1', 0}},   {MapEntity::Cost2, {'2', 0}},
      {MapEntity::Cost3, {'3', 0}},   {MapEntity::Status1, {'1', 0}},
      {MapEntity::Status2, {'2', 0}}, {MapEntity::Status3, {'3', 0}}};
  palettes[DisplayMode::Standard] = standard;
  palettes[DisplayMode::Enemies] = standard;
  palettes[DisplayMode::Enemies].glyphs.at(MapEntity::Enemy).color = 31;
  palettes[DisplayMode::Walls] = standard;
  palettes[DisplayMode::Walls].glyphs.at(MapEntity::Wall).color = 33;
  palettes[DisplayMode::Walls].glyphs.at(MapEntity::Factory).color = 33;
  palettes[DisplayMode::Statuses] = standard;
  palettes[DisplayMode::Statuses].status_highlight = 35;
}

const MapPalette &StandardVisualization::palette(DisplayMode mode) const {
  return palettes.at(mode);
}
