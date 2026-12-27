#include "GameCore/BeliefYieldTypes.hpp"
#include "Serialization/Array.inl"
#include "au/Serialization/GameCore/BeliefYieldTypes.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2d4fbd0
OStream& operator<<(OStream& stream, const GameCore::BeliefYieldTypes& value) {
    const int raw = static_cast<int>(value);
    stream << raw;
    return stream;
}

// Linux XP2 RVA 0x2d4fc00
IStream& operator>>(IStream& stream, GameCore::BeliefYieldTypes& value) {
    int raw;
    stream >> raw;
    value = static_cast<GameCore::BeliefYieldTypes>(raw);
    return stream;
}

} // namespace Serialization
