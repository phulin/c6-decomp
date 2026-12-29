#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "au/Serialization/GameCore/MomentTypes.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2bf6d80
OStream& operator<<(OStream& stream, const GameCore::MomentTypes& value) {
    const unsigned int raw = static_cast<unsigned int>(value);
    stream << raw;
    return stream;
}

// Linux XP2 RVA 0x2bf6db0
IStream& operator>>(IStream& stream, GameCore::MomentTypes& value) {
    unsigned int raw;
    stream >> raw;
    value = static_cast<GameCore::MomentTypes>(raw);
    return stream;
}

} // namespace Serialization
