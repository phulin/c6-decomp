#include "GameCore/GreatWorkSlotTypes.hpp"
#include "Serialization/Array.inl"
#include "au/Serialization/GameCore/GreatWorkSlotTypes.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2d4ff30
OStream& operator<<(OStream& stream, const GameCore::GreatWorkSlotTypes& value) {
    const int raw = static_cast<int>(value);
    stream << raw;
    return stream;
}

// Linux XP2 RVA 0x2d4ff60
IStream& operator>>(IStream& stream, GameCore::GreatWorkSlotTypes& value) {
    int raw;
    stream >> raw;
    value = static_cast<GameCore::GreatWorkSlotTypes>(raw);
    return stream;
}

} // namespace Serialization
