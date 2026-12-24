#include "GameCore/UnitAITypes.hpp"
#include "Serialization/Array.inl"

namespace Serialization {

// Linux XP2 RVA 0x2d4fc30
OStream& operator<<(OStream& stream, const GameCore::UnitAITypes& value) {
    const int raw = static_cast<int>(value);
    stream << raw;
    return stream;
}

// Linux XP2 RVA 0x2d4fc60
IStream& operator>>(IStream& stream, GameCore::UnitAITypes& value) {
    int raw;
    stream >> raw;
    value = static_cast<GameCore::UnitAITypes>(raw);
    return stream;
}

} // namespace Serialization
