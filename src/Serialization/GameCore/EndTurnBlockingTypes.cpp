#include "GameCore/EndTurnBlockingTypes.hpp"
#include "Serialization/Array.inl"

namespace Serialization {

// Linux XP2 RVA 0x2c9af80
OStream& operator<<(OStream& stream, const GameCore::EndTurnBlockingTypes& value) {
    const int raw = static_cast<int>(value);
    stream << raw;
    return stream;
}

// Linux XP2 RVA 0x2c9afb0
IStream& operator>>(IStream& stream, GameCore::EndTurnBlockingTypes& value) {
    int raw;
    stream >> raw;
    value = static_cast<GameCore::EndTurnBlockingTypes>(raw);
    return stream;
}

} // namespace Serialization
