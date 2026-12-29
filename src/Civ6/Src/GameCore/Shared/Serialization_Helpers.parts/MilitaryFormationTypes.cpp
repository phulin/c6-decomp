#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "au/Serialization/GameCore/MilitaryFormationTypes.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2d4fc90
OStream& operator<<(OStream& stream, const GameCore::MilitaryFormationTypes& value) {
    const int raw = static_cast<int>(value);
    stream << raw;
    return stream;
}

// Linux XP2 RVA 0x2d4fcc0
IStream& operator>>(IStream& stream, GameCore::MilitaryFormationTypes& value) {
    int raw;
    stream >> raw;
    value = static_cast<GameCore::MilitaryFormationTypes>(raw);
    return stream;
}

} // namespace Serialization
