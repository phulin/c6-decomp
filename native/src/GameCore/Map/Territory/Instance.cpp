#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Feature.hpp"
#include "Serialization/FieldStreams.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/Map/Territory/Instance.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"

// Linux XP2 RVA 0x2ccf6f0
int GameCore::Map::Territory::Instance::GetID() const {
    return m_iID;
}

// Linux XP2 RVA 0x2ccf710
int GameCore::Map::Territory::Instance::GetPlotCount() const {
    return m_iPlotCount;
}

// Linux XP2 RVA 0x2ccf720
int GameCore::Map::Territory::Instance::GetRiverEdgeCount() const {
    return m_iRiverEdgeCount;
}

// Linux XP2 RVA 0x2ccf730
int GameCore::Map::Territory::Instance::GetTotalNaturalWonders() const {
    return m_iNaturalWonderCount;
}

// Linux XP2 RVA 0x2ccf740
bool GameCore::Map::Territory::Instance::IsLake() const {
    return m_bIsLake;
}

// Linux XP2 RVA 0x2ccf750
bool GameCore::Map::Territory::Instance::IsSea() const {
    return m_bIsSea;
}

// Linux XP2 RVA 0x2ccf760
int GameCore::Map::Territory::Instance::GetTotalFeatures() const {
    return m_iFeatureCount;
}

namespace GameCore::Map::Territory {

// Linux XP2 RVA 0x2d04280
void Instance::Uninitialize() { Reset(); }

// Linux XP2 RVA 0x2d044f0
int Instance::GetMaxLatitude() const {
    int top, bottom;
    GetTopAndBottomLatitudes(&top, &bottom);
    return std::max(top, bottom);
}

// Linux XP2 RVA 0x2d04510
int Instance::GetMinLatitude() const {
    int top, bottom;
    GetTopAndBottomLatitudes(&top, &bottom);
    return std::min(top, bottom);
}

} // namespace GameCore::Map::Territory

namespace GameCore::Map::Territory {

// Linux XP2 RVA 0x2d04130
Instance::Instance() = default;

// Linux XP2 RVA 0x2d04190
Instance::~Instance() = default;

} // namespace GameCore::Map::Territory

namespace GameCore::Map {

// Linux XP2 RVA 0x2ccf700
GameCore::TerrainClassTypes Territory::Instance::GetPrimaryTerrainClass() const {
    return m_ePrimaryTerrainClass;
}

// Linux XP2 RVA 0x2ccf780
const GameCore::PlotCoord & Territory::Instance::GetCentroid() const {
    return m_kCentroid;
}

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

// Linux XP2 RVA 0x2ccf770
const GameCore::Map::Territory::Boundaries & Territory::Instance::GetBoundaries() const {
    return m_Boundaries;
}

// Linux XP2 RVA 0x2d04400
void Territory::Instance::SetBoundaries(const GameCore::Map::Territory::Boundaries & newBoundaries) {
    m_Boundaries = newBoundaries;
}

// Linux XP2 RVA 0x2bf1f60
const Localization::String & Territory::Instance::GetName() const {
    return m_szName;
}

// Linux XP2 RVA 0x2d04530
void Territory::Instance::SetName(const Localization::String & szName) {
    m_szName = szName;
}

} // namespace GameCore::Map

namespace GameCore::Map::Territory {

void Instance::SetID(int id) { m_iID = id; }

} // namespace GameCore::Map::Territory

namespace GameCore::Map::Territory {

// Linux XP2 RVA 0x2d03e90
bool Instance::Write(Serialization::OStream& out) const {
    out << 2 << m_iID << m_ePrimaryTerrainClass;
    out << m_iPlotCount << m_iCoastalPlotCount << m_iCoastalHillMtnCount;
    out << m_iRiverEdgeCount << m_iNaturalWonderCount << m_iFeatureCount;
    out << m_bIsLake << m_bIsSea;
    out << m_Boundaries.m_iEastEdge << m_Boundaries.m_iNorthEdge;
    out << m_Boundaries.m_iSouthEdge << m_Boundaries.m_iWestEdge << m_kCentroidDelta;
    const auto* counts = &m_aFeatureCounts.front();
    Serialization::WriteIndexHashArray(out, counts, Definitions::GetFeatureDefinitions());
    out << m_szName;
    return true;
}

// Linux XP2 RVA 0x2d03fc0
bool Instance::Read(Serialization::IStream& in) {
    Reset();
    int version;
    in >> version >> m_iID >> m_ePrimaryTerrainClass;
    in >> m_iPlotCount >> m_iCoastalPlotCount >> m_iCoastalHillMtnCount;
    in >> m_iRiverEdgeCount >> m_iNaturalWonderCount >> m_iFeatureCount;
    Serialization::ReadVersioned(in, m_bIsLake, version, 2, false);
    Serialization::ReadVersioned(in, m_bIsSea, version, 2, false);
    in >> m_Boundaries.m_iEastEdge >> m_Boundaries.m_iNorthEdge;
    in >> m_Boundaries.m_iSouthEdge >> m_Boundaries.m_iWestEdge >> m_kCentroidDelta;
    auto* counts = &m_aFeatureCounts.front();
    Serialization::ReadIndexHashArray(in, counts, Definitions::GetFeatureDefinitions());
    in >> m_szName;
    m_kCentroid.x = m_iPlotCount ? m_kCentroidDelta.x / m_iPlotCount : -1;
    m_kCentroid.y = m_iPlotCount ? m_kCentroidDelta.y / m_iPlotCount : -1;
    return true;
}

} // namespace GameCore::Map::Territory
