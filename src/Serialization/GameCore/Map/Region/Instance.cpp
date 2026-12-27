#include "GameCore/Map/Region/Instance.hpp"
#include "Serialization/FieldStreams.inl"
#include "au/Serialization/GameCore/Map/Region/Instance.cpp.h"

namespace Serialization {

static const int CurrentVersion = 1;

// Linux XP2 RVA 0x2d027d0
OStream& operator<<(OStream& stream, const GameCore::Map::Region::Instance& value) {
    stream << CurrentVersion;
    stream << value.m_id;
    stream << value.m_plotCount;
    stream << value.m_chokepoint;
    stream << value.m_area;
    stream << value.m_joinedRegions;
    return stream;
}

// Linux XP2 RVA 0x2d02830
IStream& operator>>(IStream& stream, GameCore::Map::Region::Instance& value) {
    int version;
    stream >> version;
    stream >> value.m_id;
    stream >> value.m_plotCount;
    stream >> value.m_chokepoint;
    stream >> value.m_area;
    stream >> value.m_joinedRegions;
    return stream;
}

} // namespace Serialization
