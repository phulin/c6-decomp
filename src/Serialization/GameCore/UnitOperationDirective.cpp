#include "GameCore/UnitOperationDirective.hpp"
#include "Serialization/Array.inl"
#include "au/Serialization/GameCore/UnitOperationDirective.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2d4fed0
OStream& operator<<(OStream& stream, const GameCore::UnitOperationDirective& value) {
    const int raw = static_cast<int>(value);
    stream << raw;
    return stream;
}

// Linux XP2 RVA 0x2d4ff00
IStream& operator>>(IStream& stream, GameCore::UnitOperationDirective& value) {
    int raw;
    stream >> raw;
    value = static_cast<GameCore::UnitOperationDirective>(raw);
    return stream;
}

} // namespace Serialization
