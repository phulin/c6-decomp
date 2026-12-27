#include "GameCore/Map/Terrain/NamedTerritory.hpp"
#include "Serialization/FieldStreams.inl"
#include "au/Serialization/GameCore/Map/Terrain/NamedTerritory.cpp.h"

namespace Serialization {

static const int NamedTerritory_CurrentVersion = 1;

// Linux XP2 RVA 0x2ded960
OStream& operator<<(OStream& stream, const GameCore::Map::Terrain::NamedTerritory& value) {
    stream << NamedTerritory_CurrentVersion;
    stream << value.m_eNamedTerritory;
    stream << value.m_uiDiscoveringCivHash;
    stream << value.m_iTerritory;
    stream << value.m_szCustomName;
    return stream;
}

// Linux XP2 RVA 0x2ded9c0
IStream& operator>>(IStream& stream, GameCore::Map::Terrain::NamedTerritory& value) {
    int version;
    stream >> version;
    stream >> value.m_eNamedTerritory;
    stream >> value.m_uiDiscoveringCivHash;
    stream >> value.m_iTerritory;
    stream >> value.m_szCustomName;
    return stream;
}

} // namespace Serialization
