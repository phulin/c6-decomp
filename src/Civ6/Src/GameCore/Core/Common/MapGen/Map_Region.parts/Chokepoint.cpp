#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "au/Serialization/GameCore/Map/Region/Chokepoint.cpp.h"

namespace Serialization {

static const int CurrentVersion_Map_Region_Chokepoint = 1;

// Linux XP2 RVA 0x2d028a0
OStream& operator<<(OStream& stream, const GameCore::Map::Region::Chokepoint& value) {
    stream << CurrentVersion_Map_Region_Chokepoint;
    stream << value.m_id;
    stream << value.m_initialized;
    stream << value.m_endPoints;
    stream << value.m_chokepoints;
    stream << value.m_joinedAreas;
    return stream;
}

// Linux XP2 RVA 0x2d02900
IStream& operator>>(IStream& stream, GameCore::Map::Region::Chokepoint& value) {
    value.Reset();
    int version;
    stream >> version;
    stream >> value.m_id;
    stream >> value.m_initialized;
    stream >> value.m_endPoints;
    stream >> value.m_chokepoints;
    stream >> value.m_joinedAreas;
    return stream;
}

} // namespace Serialization
