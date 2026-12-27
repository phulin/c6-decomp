#include "GameCore/RelicSource.hpp"
#include "Serialization/Array.inl"
#include "au/Serialization/GameCore/RelicSource.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2d50290
OStream& operator<<(OStream& stream, const GameCore::RelicSource& value) {
    const int raw = static_cast<int>(value);
    stream << raw;
    return stream;
}

// Linux XP2 RVA 0x2d502c0
IStream& operator>>(IStream& stream, GameCore::RelicSource& value) {
    int raw;
    stream >> raw;
    value = static_cast<GameCore::RelicSource>(raw);
    return stream;
}

} // namespace Serialization
