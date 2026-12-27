#include "GameCore/DiplomaticYieldSources.hpp"
#include "Serialization/Array.inl"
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
