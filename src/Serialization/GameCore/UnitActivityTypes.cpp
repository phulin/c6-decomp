#include "GameCore/UnitActivityTypes.hpp"
#include "Serialization/Array.inl"
#include "au/Serialization/GameCore/UnitActivityTypes.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2d4fdb0
OStream& operator<<(OStream& stream, const GameCore::UnitActivityTypes& value) {
    const int raw = static_cast<int>(value);
    stream << raw;
    return stream;
}

// Linux XP2 RVA 0x2d4fde0
IStream& operator>>(IStream& stream, GameCore::UnitActivityTypes& value) {
    int raw;
    stream >> raw;
    value = static_cast<GameCore::UnitActivityTypes>(raw);
    return stream;
}

} // namespace Serialization
