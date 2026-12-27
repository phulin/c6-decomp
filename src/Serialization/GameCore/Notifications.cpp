#include "GameCore/Notifications/Severity/Types.hpp"
#include "GameCore/Notifications/Types.hpp"
#include "Serialization/Array.inl"
#include "au/Serialization/GameCore/Notifications.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2d2d580
OStream& operator<<(OStream& stream, const GameCore::Notifications::Types& value) {
    const int raw = static_cast<int>(value);
    stream << raw;
    return stream;
}

// Linux XP2 RVA 0x2d2d5b0
IStream& operator>>(IStream& stream, GameCore::Notifications::Types& value) {
    int raw;
    stream >> raw;
    value = static_cast<GameCore::Notifications::Types>(raw);
    return stream;
}

// Linux XP2 RVA 0x2d2d5e0
OStream& operator<<(OStream& stream, const GameCore::Notifications::Severity::Types& value) {
    const int raw = static_cast<int>(value);
    stream << raw;
    return stream;
}

// Linux XP2 RVA 0x2d2d610
IStream& operator>>(IStream& stream, GameCore::Notifications::Severity::Types& value) {
    int raw;
    stream >> raw;
    value = static_cast<GameCore::Notifications::Severity::Types>(raw);
    return stream;
}

} // namespace Serialization
