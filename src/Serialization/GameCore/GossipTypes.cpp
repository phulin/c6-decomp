#include "GameCore/GossipTypes.hpp"
#include "Serialization/Array.inl"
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
