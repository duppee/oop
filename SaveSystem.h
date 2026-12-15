#pragma once
#include "Campaign.h"
#include <iosfwd>
#include <limits>
#include <memory>
#include <string>

class SaveSystem {
private:
  std::string filename;

  template <typename LevelSource>
  bool save_game(const char *mode, const Game<LevelSource> &game,
                 const FixedLevels *fixed_source = nullptr) const;
  void require(bool valid) const;
  int read_int(std::istream &in, int minimum,
               int maximum = std::numeric_limits<int>::max()) const;
  bool read_flag(std::istream &in) const;
  int read_rank(std::istream &in) const;
  ItemType read_item(std::istream &in) const;
  DifficultySettings read_difficulty_settings(std::istream &in) const;
  void read_end(std::istream &in) const;

  void write_fixed_source(std::ostream &out, const FixedLevels &source,
                          int level_number) const;
  FixedLevels read_fixed_source(std::istream &in, int level_number) const;

  void write_level(std::ostream &out, const Level &level) const;
  Level read_level(std::istream &in, int enemy_strength_percent = 100) const;
  void write_robot(std::ostream &out, const Robot &robot) const;
  Robot read_robot(std::istream &in, int enemy_strength_percent) const;
  void write_ability(std::ostream &out, const Ability &ability) const;
  std::shared_ptr<Ability> read_ability(std::istream &in, int rank) const;
  void write_status(std::ostream &out, const Status &status) const;
  std::shared_ptr<Status> read_status(std::istream &in) const;

public:
  explicit SaveSystem(const std::string &save_filename = "save.txt");
  bool save(const Game<FixedLevels> &game) const;
  bool save(const Game<RandomLevels<3>> &game) const;
  bool save(const Game<EndlessLevels> &game) const;
  bool load(Campaign &campaign) const;
};
