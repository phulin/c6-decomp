#include "GameCore/Map/Region/Container.hpp"
#include "Serialization/FieldStreams.inl"
#include "au/Serialization/GameCore/Map/Region/Container.cpp.h"

namespace Serialization {

static const int CurrentVersion = 1;

// Linux XP2 RVA 0x2d09830
OStream& operator<<(OStream& stream, const GameCore::Map::Region::Container& value) {
    stream << CurrentVersion;
    stream << value.m_regions;
    stream << value.m_chokepoints;
    return stream;
}

// Linux XP2 RVA 0x2d09870
IStream& operator>>(IStream& stream, GameCore::Map::Region::Container& value) {
    int version;
    stream >> version;
    stream >> value.m_regions;
    stream >> value.m_chokepoints;
    return stream;
}

} // namespace Serialization
