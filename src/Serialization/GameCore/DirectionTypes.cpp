#include "GameCore/DirectionTypes.hpp"
#include "Serialization/Array.inl"
#include "au/Serialization/GameCore/DirectionTypes.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2d4fcf0
OStream& operator<<(OStream& stream, const GameCore::DirectionTypes& value) {
    const int raw = static_cast<int>(value);
    stream << raw;
    return stream;
}

// Linux XP2 RVA 0x2d4fd20
IStream& operator>>(IStream& stream, GameCore::DirectionTypes& value) {
    int raw;
    stream >> raw;
    value = static_cast<GameCore::DirectionTypes>(raw);
    return stream;
}

} // namespace Serialization
