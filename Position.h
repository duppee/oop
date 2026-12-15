#pragma once

class Position {
private:
  int x;
  int y;

public:
  Position(int x, int y);
  int get_x() const;
  int get_y() const;
};
