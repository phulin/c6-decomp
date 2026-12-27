#include "GameCore/Map/Terrain/MountainRange.hpp"
#include "Serialization/Enum.inl"
#include "Serialization/FieldStreams.inl"
#include "au/Serialization/GameCore/Map/Terrain/MountainRange.cpp.h"

namespace Serialization {

static const int MountainRange_CurrentVersion = 6;

// Linux XP2 RVA 0x2ded890
OStream& operator<<(OStream& stream, const GameCore::Map::Terrain::MountainRange& value) {
    stream << MountainRange_CurrentVersion;
    stream << value.m_eMountainRange;
    stream << value.m_uiDiscoveringCivHash;
    stream << value.m_iTerritory;
    stream << value.m_szCustomName;
    return stream;
}

// Linux XP2 RVA 0x2ded8f0
IStream& operator>>(IStream& stream, GameCore::Map::Terrain::MountainRange& value) {
    int version;
    stream >> version;
    if (version >= 6)
        stream >> value.m_eMountainRange;
    else
        EnumFromStream(stream, value.m_eMountainRange);
    stream >> value.m_uiDiscoveringCivHash;
    stream >> value.m_iTerritory;
    stream >> value.m_szCustomName;
    return stream;
}

} // namespace Serialization
