#include "GameCore/YieldTypes.hpp"
#include "Serialization/Array.inl"
#include "au/Serialization/GameCore/YieldTypes.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2d4fb70
OStream& operator<<(OStream& stream, const GameCore::YieldTypes& value) {
    const int raw = static_cast<int>(value);
    stream << raw;
    return stream;
}

// Linux XP2 RVA 0x2d4fba0
IStream& operator>>(IStream& stream, GameCore::YieldTypes& value) {
    int raw;
    stream >> raw;
    value = static_cast<GameCore::YieldTypes>(raw);
    return stream;
}

} // namespace Serialization
