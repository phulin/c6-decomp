#include "GameCore/HiddenVisibilityTypes.hpp"
#include "Serialization/Array.inl"
#include "au/Serialization/GameCore/HiddenVisibilityTypes.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2d4fe70
OStream& operator<<(OStream& stream, const GameCore::HiddenVisibilityTypes& value) {
    const int raw = static_cast<int>(value);
    stream << raw;
    return stream;
}

// Linux XP2 RVA 0x2d4fea0
IStream& operator>>(IStream& stream, GameCore::HiddenVisibilityTypes& value) {
    int raw;
    stream >> raw;
    value = static_cast<GameCore::HiddenVisibilityTypes>(raw);
    return stream;
}

} // namespace Serialization
