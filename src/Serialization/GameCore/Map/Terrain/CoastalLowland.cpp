#include "GameCore/Map/Terrain/CoastalLowland.hpp"
#include "Serialization/Enum.inl"
#include "Serialization/FieldStreams.inl"
#include "au/Serialization/GameCore/Map/Terrain/CoastalLowland.cpp.h"

namespace Serialization {

static const int CoastalLowland_CurrentVersion = 9;

// Linux XP2 RVA 0x2ded470
OStream& operator<<(OStream& stream, const GameCore::Map::Terrain::CoastalLowland& value) {
    stream << CoastalLowland_CurrentVersion;
    stream << value.m_eLowland;
    stream << value.m_iPlotIndex;
    stream << value.m_eStartingTerrain;
    stream << value.m_kStartingRiverInfo.m_eRiverEFlowDirection;
    stream << value.m_kStartingRiverInfo.m_eRiverSEFlowDirection;
    stream << value.m_kStartingRiverInfo.m_eRiverSWFlowDirection;
    stream << value.m_kStartingRiverInfo.m_eRiverWFlowDirection;
    stream << value.m_kStartingRiverInfo.m_eRiverNWFlowDirection;
    stream << value.m_kStartingRiverInfo.m_eRiverNEFlowDirection;
    stream << value.m_kStartingRiverInfo.m_iRiverCrossingCount;
    stream << value.m_kStartingRiverInfo.m_cRiverCrossing;
    stream << value.m_kStartingRiverInfo.m_bWOfRiver;
    stream << value.m_kStartingRiverInfo.m_bNWOfRiver;
    stream << value.m_kStartingRiverInfo.m_bNEOfRiver;
    stream << value.m_kStartingRiverInfo.m_bEOfRiver;
    stream << value.m_kStartingRiverInfo.m_bSEOfRiver;
    stream << value.m_kStartingRiverInfo.m_bSWOfRiver;
    stream << value.m_bFlooded;
    stream << value.m_bSubmerged;
    stream << value.m_bProtected;
    return stream;
}

// Linux XP2 RVA 0x2ded590
IStream& operator>>(IStream& stream, GameCore::Map::Terrain::CoastalLowland& value) {
    int version;
    stream >> version;
    if (version >= 7)
        stream >> value.m_eLowland;
    else
        EnumFromStream(stream, value.m_eLowland);

    stream >> value.m_iPlotIndex;
    ReadVersioned(stream, value.m_eStartingTerrain, version, 6, static_cast<GameCore::TerrainTypes>(-1));

    if (version == 8) {
        stream >> value.m_kStartingRiverInfo.m_eRiverEFlowDirection;
        stream >> value.m_kStartingRiverInfo.m_eRiverSEFlowDirection;
        stream >> value.m_kStartingRiverInfo.m_eRiverSWFlowDirection;
        value.m_kStartingRiverInfo.m_eRiverWFlowDirection = -1;
        value.m_kStartingRiverInfo.m_eRiverNWFlowDirection = -1;
        value.m_kStartingRiverInfo.m_eRiverNEFlowDirection = -1;
        stream >> value.m_kStartingRiverInfo.m_iRiverCrossingCount;
        stream >> value.m_kStartingRiverInfo.m_cRiverCrossing;
        stream >> value.m_kStartingRiverInfo.m_bNEOfRiver;
        stream >> value.m_kStartingRiverInfo.m_bWOfRiver;
        stream >> value.m_kStartingRiverInfo.m_bNWOfRiver;
        value.m_kStartingRiverInfo.m_bEOfRiver = false;
        value.m_kStartingRiverInfo.m_bSEOfRiver = false;
        value.m_kStartingRiverInfo.m_bSWOfRiver = false;
    }
    if (version >= 9) {
        stream >> value.m_kStartingRiverInfo.m_eRiverEFlowDirection;
        stream >> value.m_kStartingRiverInfo.m_eRiverSEFlowDirection;
        stream >> value.m_kStartingRiverInfo.m_eRiverSWFlowDirection;
        stream >> value.m_kStartingRiverInfo.m_eRiverWFlowDirection;
        stream >> value.m_kStartingRiverInfo.m_eRiverNWFlowDirection;
        stream >> value.m_kStartingRiverInfo.m_eRiverNEFlowDirection;
        stream >> value.m_kStartingRiverInfo.m_iRiverCrossingCount;
        stream >> value.m_kStartingRiverInfo.m_cRiverCrossing;
        stream >> value.m_kStartingRiverInfo.m_bWOfRiver;
        stream >> value.m_kStartingRiverInfo.m_bNWOfRiver;
        stream >> value.m_kStartingRiverInfo.m_bNEOfRiver;
        stream >> value.m_kStartingRiverInfo.m_bEOfRiver;
        stream >> value.m_kStartingRiverInfo.m_bSEOfRiver;
        stream >> value.m_kStartingRiverInfo.m_bSWOfRiver;
    }

    ReadVersioned(stream, value.m_bFlooded, version, 3, false);
    ReadVersioned(stream, value.m_bSubmerged, version, 3, false);
    ReadVersioned(stream, value.m_bProtected, version, 4, false);
    return stream;
}

} // namespace Serialization
