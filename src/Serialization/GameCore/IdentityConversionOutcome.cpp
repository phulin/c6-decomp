#include "GameCore/IdentityConversionOutcome.hpp"
#include "Serialization/Array.inl"
#include "au/Serialization/GameCore/IdentityConversionOutcome.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2bf6d20
OStream& operator<<(OStream& stream, const GameCore::IdentityConversionOutcome& value) {
    const int raw = static_cast<int>(value);
    stream << raw;
    return stream;
}

// Linux XP2 RVA 0x2bf6d50
IStream& operator>>(IStream& stream, GameCore::IdentityConversionOutcome& value) {
    int raw;
    stream >> raw;
    value = static_cast<GameCore::IdentityConversionOutcome>(raw);
    return stream;
}

} // namespace Serialization
