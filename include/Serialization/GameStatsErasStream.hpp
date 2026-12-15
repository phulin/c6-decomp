#pragma once

#include <iosfwd>

namespace GameCore::Game {
struct Stats;
struct Eras;

std::ostream& operator<<(std::ostream&, const Stats&);
std::istream& operator>>(std::istream&, Stats&);
std::ostream& operator<<(std::ostream&, const Eras&);
std::istream& operator>>(std::istream&, Eras&);
} // namespace GameCore::Game
