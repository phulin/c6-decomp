#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "au/Serialization/GameCore/FreePowerSourceTypes.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2d50230
OStream& operator<<(OStream& stream, const GameCore::FreePowerSourceTypes& value) {
    const int raw = static_cast<int>(value);
    stream << raw;
    return stream;
}

// Linux XP2 RVA 0x2d50260
IStream& operator>>(IStream& stream, GameCore::FreePowerSourceTypes& value) {
    int raw;
    stream >> raw;
    value = static_cast<GameCore::FreePowerSourceTypes>(raw);
    return stream;
}

} // namespace Serialization

#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "au/Serialization/GameCore/GossipTypes.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2d50110
OStream& operator<<(OStream& stream, const GameCore::GossipTypes& value) {
    const unsigned int raw = static_cast<unsigned int>(value);
    stream << raw;
    return stream;
}

// Linux XP2 RVA 0x2d50140
IStream& operator>>(IStream& stream, GameCore::GossipTypes& value) {
    unsigned int raw;
    stream >> raw;
    value = static_cast<GameCore::GossipTypes>(raw);
    return stream;
}

} // namespace Serialization
