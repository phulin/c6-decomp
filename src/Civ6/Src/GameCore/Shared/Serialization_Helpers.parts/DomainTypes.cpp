#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "au/Serialization/GameCore/DomainTypes.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2d4f270
OStream& operator<<(OStream& stream, const GameCore::DomainTypes& value) {
    const int raw = static_cast<int>(value);
    stream << raw;
    return stream;
}

// Linux XP2 RVA 0x2d4f2a0
IStream& operator>>(IStream& stream, GameCore::DomainTypes& value) {
    int raw;
    stream >> raw;
    value = static_cast<GameCore::DomainTypes>(raw);
    return stream;
}

} // namespace Serialization
