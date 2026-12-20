#pragma once

#include "GameCore/Utilities/WeightedVector.hpp"
#include "Serialization/Stream.hpp"

namespace Serialization {
OStream& operator<<(OStream&, const GameCore::PlayerTypes&);
IStream& operator>>(IStream&, GameCore::PlayerTypes&);
}

namespace GameCore::Utilities {
Serialization::OStream& operator<<(Serialization::OStream&, const WeightedVector<PlayerTypes, 1>::WeightedElement&);
Serialization::IStream& operator>>(Serialization::IStream&, WeightedVector<PlayerTypes, 1>::WeightedElement&);
}
