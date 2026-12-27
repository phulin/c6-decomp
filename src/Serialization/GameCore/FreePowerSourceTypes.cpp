#include "GameCore/FreePowerSourceTypes.hpp"
#include "Serialization/Array.inl"
#include "au/Serialization/GameCore/FreePowerSourceTypes.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2d50230
OStream& operator<<(OStream& stream, const GameCore::FreePowerSourceTypes& value) {
    const int raw = static_cast<int>(value);
    stream << raw;
    return stream;
}

// Linux XP2 RVA 0x2d50260
IStream& operator>>(IStream& stream, GameCore::FreePowerSourceTypes& value) {
    int raw;
    stream >> raw;
    value = static_cast<GameCore::FreePowerSourceTypes>(raw);
    return stream;
}

} // namespace Serialization
