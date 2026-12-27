#include "GameCore/GreatWorkListIndex.hpp"
#include "Serialization/Array.inl"
#include "au/Serialization/GameCore/GreatWorkListIndex.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2d4fff0
OStream& operator<<(OStream& stream, const GameCore::GreatWorkListIndex& value) {
    const int raw = static_cast<int>(value);
    stream << raw;
    return stream;
}

// Linux XP2 RVA 0x2d50020
IStream& operator>>(IStream& stream, GameCore::GreatWorkListIndex& value) {
    int raw;
    stream >> raw;
    value = static_cast<GameCore::GreatWorkListIndex>(raw);
    return stream;
}

} // namespace Serialization
