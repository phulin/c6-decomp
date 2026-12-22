#include "GameCore/Map/Terrain/CoastalLowland.hpp"
#include "Serialization/FieldStreams.inl"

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

} // namespace Serialization
