#include "GameCore/GreatWorkObjectTypes.hpp"
#include "Serialization/Array.inl"
#include "au/Serialization/GameCore/GreatWorkObjectTypes.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2d4ff90
OStream& operator<<(OStream& stream, const GameCore::GreatWorkObjectTypes& value) {
    const int raw = static_cast<int>(value);
    stream << raw;
    return stream;
}

// Linux XP2 RVA 0x2d4ffc0
IStream& operator>>(IStream& stream, GameCore::GreatWorkObjectTypes& value) {
    int raw;
    stream >> raw;
    value = static_cast<GameCore::GreatWorkObjectTypes>(raw);
    return stream;
}

} // namespace Serialization
