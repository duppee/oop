#include "FileVisualization.h"
#include <fstream>
#include <sstream>
#include <utility>

namespace {

const std::map<std::string, DisplayMode> modes = {
    {"standard", DisplayMode::Standard},
    {"enemies", DisplayMode::Enemies},
    {"walls", DisplayMode::Walls},
    {"statuses", DisplayMode::Statuses}};

const std::map<std::string, MapEntity> entities = {
    {"player", MapEntity::Player},    {"ally", MapEntity::Ally},
    {"enemy", MapEntity::Enemy},      {"wall", MapEntity::Wall},
    {"factory", MapEntity::Factory},  {"unknown", MapEntity::Unknown},
    {"cost_1", MapEntity::Cost1},     {"cost_2", MapEntity::Cost2},
    {"cost_3", MapEntity::Cost3},     {"status_1", MapEntity::Status1},
    {"status_2", MapEntity::Status2}, {"status_3", MapEntity::Status3}};

} // namespace

bool FileVisualization::valid_color(int color) const {
  return color == 0 || (color >= 30 && color <= 37) ||
         (color >= 90 && color <= 97);
}

bool FileVisualization::load(const std::string &filename) {
  std::ifstream file(filename);
  if (!file) {
    return false;
  }

  std::map<DisplayMode, MapPalette> loaded;
  std::string line;
  while (std::getline(file, line)) {
    std::istringstream entry(line);
    std::string mode_name;
    std::string entity_name;
    std::string symbol;
    std::string extra;
    int color;
    if (!(entry >> mode_name)) {
      continue;
    }
    if (!(entry >> entity_name >> symbol >> color) || (entry >> extra) ||
        symbol.size() != 1 || symbol[0] < '!' || symbol[0] > '~' ||
        !valid_color(color)) {
      return false;
    }
    const auto mode = modes.find(mode_name);
    const auto entity = entities.find(entity_name);
    if (mode == modes.end() || entity == entities.end()) {
      return false;
    }
    auto &glyphs = loaded[mode->second].glyphs;
    if (glyphs.count(entity->second) != 0) {
      return false;
    }
    glyphs[entity->second] = {symbol[0], color};
  }
  if (!file.eof() || file.bad() || loaded.size() != modes.size()) {
    return false;
  }
  for (const auto &entry : loaded) {
    if (entry.second.glyphs.size() != entities.size()) {
      return false;
    }
  }
  palettes = std::move(loaded);
  return true;
}

const MapPalette &FileVisualization::palette(DisplayMode mode) const {
  return palettes.at(mode);
}
