#include "GameCore/UnitAutomateTypes.hpp"
#include "Serialization/Array.inl"
#include "au/Serialization/GameCore/UnitAutomateTypes.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2d4fe10
OStream& operator<<(OStream& stream, const GameCore::UnitAutomateTypes& value) {
    const int raw = static_cast<int>(value);
    stream << raw;
    return stream;
}

// Linux XP2 RVA 0x2d4fe40
IStream& operator>>(IStream& stream, GameCore::UnitAutomateTypes& value) {
    int raw;
    stream >> raw;
    value = static_cast<GameCore::UnitAutomateTypes>(raw);
    return stream;
}

} // namespace Serialization
