#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "au/Serialization/GameCore/DiplomaticYieldSources.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2d501d0
OStream& operator<<(OStream& stream, const GameCore::DiplomaticYieldSources& value) {
    const unsigned int raw = static_cast<unsigned int>(value);
    stream << raw;
    return stream;
}

// Linux XP2 RVA 0x2d50200
IStream& operator>>(IStream& stream, GameCore::DiplomaticYieldSources& value) {
    unsigned int raw;
    stream >> raw;
    value = static_cast<GameCore::DiplomaticYieldSources>(raw);
    return stream;
}

} // namespace Serialization

#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "au/Serialization/GameCore/DirectionTypes.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2d4fcf0
OStream& operator<<(OStream& stream, const GameCore::DirectionTypes& value) {
    const int raw = static_cast<int>(value);
    stream << raw;
    return stream;
}

// Linux XP2 RVA 0x2d4fd20
IStream& operator>>(IStream& stream, GameCore::DirectionTypes& value) {
    int raw;
    stream >> raw;
    value = static_cast<GameCore::DirectionTypes>(raw);
    return stream;
}

} // namespace Serialization
