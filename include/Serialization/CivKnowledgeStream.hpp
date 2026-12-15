#pragma once

#include "Serialization/Stream.hpp"

namespace GameCore::AI {
class CivKnowledge;
class CityKnowledge;
class DistrictDefenses;
}

namespace Serialization {

OStream& operator<<(OStream&, const GameCore::AI::CivKnowledge&);
IStream& operator>>(IStream&, GameCore::AI::CivKnowledge&);
OStream& operator<<(OStream&, const GameCore::AI::CityKnowledge&);
IStream& operator>>(IStream&, GameCore::AI::CityKnowledge&);
OStream& operator<<(OStream&, const GameCore::AI::DistrictDefenses&);
IStream& operator>>(IStream&, GameCore::AI::DistrictDefenses&);

} // namespace Serialization
