#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "au/Serialization/GameCore/Map/Feature/Volcano.cpp.h"

namespace Serialization {

static const int Volcano_CurrentVersion = 5;

// Linux XP2 RVA 0x2dd1d20
OStream& operator<<(OStream& stream, const GameCore::Map::Feature::Volcano& value) {
    stream << Volcano_CurrentVersion;
    stream << value.m_eVolcano;
    stream << value.m_iPlotIndex;
    stream << value.m_uiDiscoveringCivHash;
    stream << value.m_iTurnActive;
    stream << value.m_szCustomName;
    stream << value.m_aEruptions;
    stream << value.m_affectedPlots;
    stream << value.m_eruptionChanceBySeverity;
    stream << value.m_eruptionPeriodsBySeverity;
    return stream;
}

// Linux XP2 RVA 0x2dd1dc0
IStream& operator>>(IStream& stream, GameCore::Map::Feature::Volcano& value) {
    int version;
    stream >> version;
    stream >> value.m_eVolcano;
    stream >> value.m_iPlotIndex;
    stream >> value.m_uiDiscoveringCivHash;
    stream >> value.m_iTurnActive;
    stream >> value.m_szCustomName;
    stream >> value.m_aEruptions;
    ReadVersioned(stream, value.m_affectedPlots, version, 3, value.m_affectedPlots);
    ReadVersioned(stream, value.m_eruptionChanceBySeverity, version, 3, value.m_eruptionChanceBySeverity);
    ReadVersioned(stream, value.m_eruptionPeriodsBySeverity, version, 3, value.m_eruptionPeriodsBySeverity);
    if (version < 3) value.StoreVolcanoData();
    return stream;
}

} // namespace Serialization
