#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "au/Serialization/GameCore/GovernmentSlotTypes.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2c9ac00
OStream& operator<<(OStream& stream, const GameCore::GovernmentSlotTypes& value) {
    const int raw = static_cast<int>(value);
    stream << raw;
    return stream;
}

// Linux XP2 RVA 0x2c9ac30
IStream& operator>>(IStream& stream, GameCore::GovernmentSlotTypes& value) {
    int raw;
    stream >> raw;
    value = static_cast<GameCore::GovernmentSlotTypes>(raw);
    return stream;
}

} // namespace Serialization
