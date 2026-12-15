#pragma once

#include <iosfwd>

namespace GameCore::Game {
struct GreatPeople;
struct Religion;
struct ReligionData;

std::ostream& operator<<(std::ostream&, const GreatPeople&);
std::istream& operator>>(std::istream&, GreatPeople&);
std::ostream& operator<<(std::ostream&, const ReligionData&);
std::istream& operator>>(std::istream&, ReligionData&);
std::ostream& operator<<(std::ostream&, const Religion&);
std::istream& operator>>(std::istream&, Religion&);
} // namespace GameCore::Game
