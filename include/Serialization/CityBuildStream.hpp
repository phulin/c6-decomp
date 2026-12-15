#pragma once

#include "XP2/Types.hpp"

namespace Serialization {
OStream& operator<<(OStream&, const GameCore::AI::CityManager&);
IStream& operator>>(IStream&, GameCore::AI::CityManager&);
OStream& operator<<(OStream&, const GameCore::AI::CityBuild&);
IStream& operator>>(IStream&, GameCore::AI::CityBuild&);
} // namespace Serialization
