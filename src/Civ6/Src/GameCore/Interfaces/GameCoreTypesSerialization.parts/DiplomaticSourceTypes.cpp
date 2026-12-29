#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "au/Serialization/GameCore/DiplomaticSourceTypes.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2c9b0a0
OStream& operator<<(OStream& stream, const GameCore::DiplomaticSourceTypes& value) {
    const int raw = static_cast<int>(value);
    stream << raw;
    return stream;
}

// Linux XP2 RVA 0x2c9b0d0
IStream& operator>>(IStream& stream, GameCore::DiplomaticSourceTypes& value) {
    int raw;
    stream >> raw;
    value = static_cast<GameCore::DiplomaticSourceTypes>(raw);
    return stream;
}

} // namespace Serialization
