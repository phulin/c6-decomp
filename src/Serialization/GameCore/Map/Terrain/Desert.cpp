#include "GameCore/Map/Terrain/Desert.hpp"
#include "Serialization/Enum.inl"
#include "Serialization/FieldStreams.inl"
#include "au/Serialization/GameCore/Map/Terrain/Desert.cpp.h"

namespace Serialization {

static const int Desert_CurrentVersion = 6;

// Linux XP2 RVA 0x2ded7c0
OStream& operator<<(OStream& stream, const GameCore::Map::Terrain::Desert& value) {
    stream << Desert_CurrentVersion;
    stream << value.m_eDesert;
    stream << value.m_uiDiscoveringCivHash;
    stream << value.m_iTerritory;
    stream << value.m_szCustomName;
    return stream;
}

// Linux XP2 RVA 0x2ded820
IStream& operator>>(IStream& stream, GameCore::Map::Terrain::Desert& value) {
    int version;
    stream >> version;
    if (version >= 6)
        stream >> value.m_eDesert;
    else
        EnumFromStream(stream, value.m_eDesert);
    stream >> value.m_uiDiscoveringCivHash;
    stream >> value.m_iTerritory;
    stream >> value.m_szCustomName;
    return stream;
}

} // namespace Serialization
