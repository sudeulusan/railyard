#include "Yard.h"
#include <iostream>

// ---------------------------------------------------------------- track names
// (GIVEN)

std::string trackName(int track) {
  if (track == TRACK_A)
    return "A";
  if (track == TRACK_D)
    return "D";
  if (track == TRACK_L)
    return "L";
  return "S" + std::to_string(track);
}

bool parseTrack(const std::string &name, int &track) {
  if (name == "A")
    track = TRACK_A;
  else if (name == "D")
    track = TRACK_D;
  else if (name == "L")
    track = TRACK_L;
  else {
    if (name.size() < 2 || name.size() > 5 || name[0] != 'S' || name[1] == '0')
      return false;
    int number = 0;
    for (std::string::size_type i = 1; i < name.size(); ++i) {
      if (name[i] < '0' || name[i] > '9')
        return false;
      number = number * 10 + (name[i] - '0');
    }
    track = number;
  }
  return true;
}

// ---------------------------------------------------------------- Yard

Yard::Yard(int _numSidings, int _sidingCapacity, int _loopCapacity)
    : sidings(nullptr), numSidings(_numSidings),
      sidingCapacity(_sidingCapacity), loopCapacity(_loopCapacity),
      trainSize(0), departed(0), moves(0) {
  sidings = new WagonStack[numSidings];

  // TODO: Allocate numSidings empty sidings.
}

Yard::~Yard() {
  delete[] sidings;
  sidings = nullptr;
  // TODO: Free the array of sidings. This must also work for a yard that is not
  // built.
}

Yard::Yard(const Yard &other)
    : sidings(nullptr), numSidings(0), sidingCapacity(0), loopCapacity(0),
      trainSize(0), departed(0), moves(0) {
  if (other.sidings != nullptr) {
    sidings = new WagonStack[other.numSidings];

    for (int i = 0; i < other.numSidings; i++) {
      sidings[i] = other.sidings[i];
    }
  }
    sidingCapacity = other.sidingCapacity;
    loopCapacity = other.loopCapacity;
    trainSize = other.trainSize;
    departed = other.departed;
    moves = other.moves;
    numSidings = other.numSidings;
    arrival = other.arrival;
    loop = other.loop;  

  // TODO: Deep copy: every siding, the loop, the arrival track and all
  // counters.
  //  A copy of a yard that is not built is not built.
}

Yard &Yard::operator=(const Yard &other) {
  if (this == &other) {
    return *this;
  } else if (this->sidings == nullptr && other.sidings != nullptr) {

    sidings = new WagonStack[other.numSidings];
    for (int i = 0; i < other.numSidings; i++) {
      sidings[i] = other.sidings[i];
    }

  } else if (this->sidings != nullptr && other.sidings == nullptr) {
    delete[] sidings;
    sidings = nullptr;
  } else if (this->sidings != nullptr && other.sidings != nullptr){
    WagonStack *temp = sidings;
    sidings = new WagonStack[other.numSidings];
    for (int i = 0; i < other.numSidings; i++) {
      sidings[i] = other.sidings[i];
    }
    delete[] temp;
  }
  sidingCapacity = other.sidingCapacity;
  loopCapacity = other.loopCapacity;
  trainSize = other.trainSize;
  departed = other.departed;
  moves = other.moves;
  numSidings = other.numSidings;
  arrival = other.arrival;
  loop = other.loop;
  // TODO: Deep copy. The old sidings must not leak, y = y must change nothing,
  // and it
  //  must work when other (or *this) is not built.

  return *this;
}

bool Yard::hasTrack(int track) const {
  if (track == 0 || track == -1) {
    return true;
  }
  if (track == -2 && loopCapacity > 0) {
    return true;
  }
  if (track > 0 && numSidings >= track) {
    return true;
  }
  // TODO: A, D, the sidings 1 .. numSidings, and L only if loopCapacity > 0.
  (void)track;
  return false;
}

bool Yard::isIdle() const {

  if (arrival.isEmpty() && loop.isEmpty()) {
    for (int i = 0; i < numSidings; i++) {
      if (!sidings[i].isEmpty()) {
        return false;
      }
    }
    return true;
  }
  // TODO: true if A, every siding and the loop are empty.
  return false;
}

bool Yard::isAssembled() const {
  if (trainSize > 0 && departed == trainSize) {
    return true;
  }
  // TODO: true if a train has arrived and all of its wagons are in D.
  return false;
}

void Yard::loadTrain(const int *wagons, int n) {
  for (int i = 0; i < n; i++) {
    arrival.enqueue(wagons[i]);
  }
  trainSize = n;
  departed = 0;
  moves = 0;
  // TODO: The wagons enter A in the given order (wagons[0] is the front).
  //  trainSize = n, departed = 0, moves = 0.
}

bool Yard::movable(int track, int &wagon) const {
  if (hasTrack(track)) {
    if (track == 0) {

      return arrival.peek(wagon);
    } else if (track == -2) {

      return loop.peek(wagon);
    } else if (track > 0 && numSidings >= track) {

      return sidings[track - 1].peek(wagon);
    }
  }

  // TODO: The front of A or L, or the top of a siding. false if there is none.

  return false;
}

MoveResult Yard::check(int from, int to) const {
  int out = 0;
  if (!hasTrack(from) || !hasTrack(to)) {
    return NO_SUCH_TRACK;
  } else if (from == TRACK_D || to == TRACK_A || from == to) {
    return ILLEGAL_MOVE;
  } else if (!movable(from, out)) {
    return SOURCE_EMPTY;
  } else if (to == -1 && out != nextWagon()) {
    return WRONG_WAGON;
  } else if ((to == TRACK_L && loopCapacity == loop.size()) ||
             ((to > 0 && numSidings >= to) &&
              sidingCapacity == sidings[to - 1].size())) {
    return TARGET_FULL;
  }
  // TODO: The checks in the order of MoveResult (Section 1.2):
  //   1. both tracks exist in this yard          -> NO_SUCH_TRACK
  //   2. not from D, not to A, not from == to    -> ILLEGAL_MOVE
  //   3. there is a wagon on 'from'              -> SOURCE_EMPTY
  //   4. to D: the wagon is nextWagon()          -> WRONG_WAGON
  //   5. to a siding or the loop: it has room    -> TARGET_FULL

  return MOVE_OK;
}

MoveResult Yard::move(int from, int to) {
  int out = 0;
  MoveResult checked = check(from, to);
  if (checked != MOVE_OK) {
    return checked;
  }
  switch (from) {
  case TRACK_A:
    arrival.dequeue(out);
    break;
  case TRACK_L:
    loop.dequeue(out);
    break;
  default:
    sidings[from - 1].pop(out);
    break;
  }
  switch (to) {
  case TRACK_L:
    loop.enqueue(out);
    break;
  case TRACK_D:
    departed++;
    break;
  default:
    sidings[to - 1].push(out);
    break;
  }

  // TODO: If check(from, to) is not MOVE_OK, return it and change nothing.
  //  Otherwise take the wagon from 'from', put it on 'to' (for D: departed
  //  grows by one), count the move and return MOVE_OK.
  moves++;
  return MOVE_OK;
}

// GIVEN. A is printed from the front, a siding from the bottom, L from the
// front.
void Yard::print() const {
  std::cout << "--- Yard: " << departed << " of " << trainSize << " departed, "
            << moves << " move(s) ---" << std::endl;
  std::cout << "A:";
  for (int i = 0; i < arrival.size(); ++i)
    std::cout << " " << arrival.get(i);
  std::cout << std::endl;
  for (int s = 1; s <= numSidings; ++s) {
    std::cout << "S" << s << ":";
    for (int i = 0; i < sidings[s - 1].size(); ++i)
      std::cout << " " << sidings[s - 1].get(i);
    std::cout << std::endl;
  }
  if (loopCapacity > 0) {
    std::cout << "L:";
    for (int i = 0; i < loop.size(); ++i)
      std::cout << " " << loop.get(i);
    std::cout << std::endl;
  }
}
