#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "au/Serialization/GameCore/DiplomaticVisibilityTypes.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2c9b040
OStream& operator<<(OStream& stream, const GameCore::DiplomaticVisibilityTypes& value) {
    const int raw = static_cast<int>(value);
    stream << raw;
    return stream;
}

// Linux XP2 RVA 0x2c9b070
IStream& operator>>(IStream& stream, GameCore::DiplomaticVisibilityTypes& value) {
    int raw;
    stream >> raw;
    value = static_cast<GameCore::DiplomaticVisibilityTypes>(raw);
    return stream;
}

} // namespace Serialization
