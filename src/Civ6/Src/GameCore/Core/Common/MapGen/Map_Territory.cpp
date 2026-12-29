#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Territory.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "au/GameCore/Map/Territory/Instance.cpp.h"

namespace GameCore::Map::Territory {

const int CurrentVersion_GameCore_Map_Territory_Instance = 2;

} // namespace GameCore::Map::Territory

namespace GameCore::Map {

// Linux XP2 RVA 0x2d042f0
void Territory::Instance::ChangeCoastalPlotCount(int iChange) {
    m_iCoastalPlotCount += iChange;
}

// Linux XP2 RVA 0x2d04300
void Territory::Instance::ChangeCoastalHillMountainCount(int iChange) {
    m_iCoastalHillMtnCount += iChange;
}

// Linux XP2 RVA 0x2d04310
void Territory::Instance::ChangeRiverEdgeCount(int iChange) {
    m_iRiverEdgeCount += iChange;
}

// Linux XP2 RVA 0x2d04320
void Territory::Instance::ChangeNaturalWonderCount(int iChange) {
    m_iNaturalWonderCount += iChange;
}

// Linux XP2 RVA 0x2d04400
void Territory::Instance::SetBoundaries(const GameCore::Map::Territory::Boundaries & newBoundaries) {
    m_Boundaries = newBoundaries;
}

// Linux XP2 RVA 0x2d04530
void Territory::Instance::SetName(const Localization::String & szName) {
    m_szName = szName;
}

} // namespace GameCore::Map

namespace GameCore::Map::Territory {

// Linux XP2 RVA 0x2d03e90
bool Instance::Write(Serialization::OStream& out) const {
    out << CurrentVersion_GameCore_Map_Territory_Instance;
    out << m_iID;
    out << m_ePrimaryTerrainClass;
    out << m_iPlotCount;
    out << m_iCoastalPlotCount;
    out << m_iCoastalHillMtnCount;
    out << m_iRiverEdgeCount;
    out << m_iNaturalWonderCount;
    out << m_iFeatureCount;
    out << m_bIsLake;
    out << m_bIsSea;
    out << m_Boundaries.m_iEastEdge;
    out << m_Boundaries.m_iNorthEdge;
    out << m_Boundaries.m_iSouthEdge;
    out << m_Boundaries.m_iWestEdge;
    out << m_kCentroidDelta;
    const auto* counts = &m_aFeatureCounts.front();
    Serialization::WriteIndexHashArray(out, counts, Definitions::GetFeatureDefinitions());
    out << m_szName;
    return true;
}

// Linux XP2 RVA 0x2d03fc0
bool Instance::Read(Serialization::IStream& in) {
    Reset();
    int version;
    in >> version;
    in >> m_iID;
    in >> m_ePrimaryTerrainClass;
    in >> m_iPlotCount;
    in >> m_iCoastalPlotCount;
    in >> m_iCoastalHillMtnCount;
    in >> m_iRiverEdgeCount;
    in >> m_iNaturalWonderCount;
    in >> m_iFeatureCount;
    Serialization::ReadVersioned(in, m_bIsLake, version, 2, false);
    Serialization::ReadVersioned(in, m_bIsSea, version, 2, false);
    in >> m_Boundaries.m_iEastEdge;
    in >> m_Boundaries.m_iNorthEdge;
    in >> m_Boundaries.m_iSouthEdge;
    in >> m_Boundaries.m_iWestEdge;
    in >> m_kCentroidDelta;
    auto* counts = &m_aFeatureCounts.front();
    Serialization::ReadIndexHashArray(in, counts, Definitions::GetFeatureDefinitions());
    in >> m_szName;
    m_kCentroid.x = m_iPlotCount ? m_kCentroidDelta.x / m_iPlotCount : -1;
    m_kCentroid.y = m_iPlotCount ? m_kCentroidDelta.y / m_iPlotCount : -1;
    return true;
}

} // namespace GameCore::Map::Territory

namespace GameCore::Map::Territory {

// Linux XP2 RVA 0x2d041b0
void Instance::Initialize(uint iID, GameCore::TerrainClassTypes eType) {
    Reset();
    m_iID = iID;
    m_ePrimaryTerrainClass = eType;
    m_kCentroidDelta.x = 0;
    m_kCentroidDelta.y = 0;
    m_kCentroid.x = -1;
    m_kCentroid.y = -1;
    m_aFeatureCounts.assign(Definitions::GetFeatureDefinitions().GetCount(), 0);
}

// Linux XP2 RVA 0x2d04210
void Instance::Reset() {
    m_ePrimaryTerrainClass = static_cast<GameCore::TerrainClassTypes>(-1);
    m_iPlotCount = 0;
    m_iCoastalPlotCount = 0;
    m_iCoastalHillMtnCount = 0;
    m_iRiverEdgeCount = 0;
    m_iNaturalWonderCount = 0;
    m_iFeatureCount = 0;
    m_bIsLake = false;
    m_bIsSea = false;
    m_Boundaries.m_iNorthEdge = 0;
    m_Boundaries.m_iSouthEdge = 0;
    m_Boundaries.m_iEastEdge = 0;
    m_Boundaries.m_iWestEdge = 0;
    m_szName = Localization::String::Empty;
    m_aFeatureCounts.clear();
    m_aFeatureCounts.assign(Definitions::GetFeatureDefinitions().GetCount(), 0);
}

// Linux XP2 RVA 0x2d04290
void Instance::ChangeCentroid(const GameCore::PlotCoord & kDelta) {
    m_kCentroidDelta += kDelta;
    if (m_iPlotCount > 0) {
        m_kCentroid.x = m_kCentroidDelta.x / m_iPlotCount;
        m_kCentroid.y = m_kCentroidDelta.y / m_iPlotCount;
    }
}

// Linux XP2 RVA 0x2d042c0
void Instance::ChangePlotCount(int iChange) {
    m_iPlotCount += iChange;
    if (m_iPlotCount > 0) {
        m_kCentroid.x = m_kCentroidDelta.x / m_iPlotCount;
        m_kCentroid.y = m_kCentroidDelta.y / m_iPlotCount;
    } else {
        m_kCentroid.x = -1;
        m_kCentroid.y = -1;
    }
}

// Linux XP2 RVA 0x2d04330
int Instance::GetFeatureCount(GameCore::FeatureTypes eFeature) const {
    if (eFeature != static_cast<GameCore::FeatureTypes>(-1)) {
        const uint iIndex = static_cast<uint>(GameCore::Types::GetIndex(eFeature));
        if (iIndex < m_aFeatureCounts.size()) return m_aFeatureCounts[iIndex];
        return 0;
    }
    return 0;
}

// Linux XP2 RVA 0x2d04370
void Instance::ChangeFeatureCount(GameCore::FeatureTypes eFeature, int iChange) {
    if (eFeature == static_cast<GameCore::FeatureTypes>(-1)) return;
    const uint iIndex = static_cast<uint>(GameCore::Types::GetIndex(eFeature));
    if (iIndex >= m_aFeatureCounts.size()) return;
    m_aFeatureCounts[iIndex] += iChange;
    m_iFeatureCount += iChange;
}

// Linux XP2 RVA 0x2d043c0
void Instance::SetIsLake(bool bIsLake) {
    GameCore::Types::GetIndex(GameCore::TerrainClassTypes::TERRAIN_CLASS_WATER);
    m_bIsLake = bIsLake;
}

// Linux XP2 RVA 0x2d043e0
void Instance::SetIsSea(bool bIsSea) {
    GameCore::Types::GetIndex(GameCore::TerrainClassTypes::TERRAIN_CLASS_WATER);
    m_bIsSea = bIsSea;
}

} // namespace GameCore::Map::Territory

namespace GameCore::Map::Territory {
Instance::Instance() = default;
}

namespace GameCore::Map::Territory {
Instance::~Instance() = default;
}
