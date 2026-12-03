#ifndef GAMESTATE_H
#define GAMESTATE_H
#include <iostream>
#include <string>


using std::cout;
using std::endl;
using std::ostream;
using std::string;

class GameState;
namespace std {
  template<>
  struct hash<GameState> {
  public:
    size_t operator()(const GameState& obj) const;
  };
}

class GameState {
friend size_t std::hash<GameState>::operator()(const GameState&) const;
friend ostream& operator<<(ostream& out, const GameState& state);
public:
  GameState() {}
  GameState(int missionaries, int cannibals, bool boatIsLeft) {
    this->missionaries = missionaries;
    this->cannibals = cannibals;
    this->boatIsLeft = boatIsLeft;
  }
  int getMissionariesLeft() const { return missionaries; }
  int getCannibalsLeft() const { return cannibals; }

  bool isValidState() const {
    if (missionaries < cannibals && missionaries > 0) {
      return false;
    }
    if (3 - missionaries < 3 - cannibals && 3 - missionaries > 0) {
      return false;
    }
    if (missionaries < 0 || cannibals < 0 || missionaries > 3 || cannibals > 3) {
      return false;
    }
    return true;
  }

  bool isBoatLeft() const {
    return boatIsLeft;
  }

  bool operator==(const GameState& other) const {
    return other.missionaries == missionaries && other.cannibals == cannibals && other.boatIsLeft == boatIsLeft;
  }

  bool operator<(const GameState& other) const {
    if (other.missionaries < missionaries) {
      return true;
    } else if (other.missionaries == missionaries && other.cannibals < cannibals) {
      return true;
    } else if (other.missionaries == missionaries && other.cannibals == cannibals && other.boatIsLeft < boatIsLeft) {
      return true;
    } else {
      return false;
    }
  }

  bool isNeighbor(const GameState& other) const {
    if (boatIsLeft == other.boatIsLeft) {
      return false;
    }
    int m = abs(missionaries - other.missionaries);
    int c = abs(cannibals - other.cannibals);
    int boat = m + c;
    if (boat > 2) {
      return false;
    }
    return true;
  }

private:
  int missionaries{0};
  int cannibals{0};
  bool boatIsLeft{false};
};

ostream& operator<<(ostream& out, const GameState& state) {
  for (int i = 0; i < state.missionaries; i++) {
    out << "M";
  }

  for (int i = 0; i < state.cannibals; i++) {
    out << "C";
  }

  if (state.boatIsLeft) {
    out << " B~~~~~~~ ";
  } else {
    out << " ~~~~~~~B ";
  }

  for (int i = 0; i < (3 - state.missionaries); i++) {
    out << "M";
  }
  for (int i = 0; i < (3 - state.cannibals); i++) {
    out << "C";
  }
  return out;
}

namespace std {
  size_t hash<GameState>::operator()(const GameState& obj) const {
    size_t val{0};
    val &= (unsigned long long)(0x0001 & obj.boatIsLeft) << 62ull;
    val &= (unsigned long long)(0x8FFF & obj.missionaries) << 31ull;
    val &= (0x8FFF & obj.cannibals);
    return val;
  }
}

#endif