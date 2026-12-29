#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "au/Serialization/GameCore/MomentDataTypes.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2bf6de0
OStream& operator<<(OStream& stream, const GameCore::MomentDataTypes& value) {
    const unsigned int raw = static_cast<unsigned int>(value);
    stream << raw;
    return stream;
}

// Linux XP2 RVA 0x2bf6e10
IStream& operator>>(IStream& stream, GameCore::MomentDataTypes& value) {
    unsigned int raw;
    stream >> raw;
    value = static_cast<GameCore::MomentDataTypes>(raw);
    return stream;
}

} // namespace Serialization
