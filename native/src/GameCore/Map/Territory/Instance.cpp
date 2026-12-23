#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Feature.hpp"
#include "Serialization/FieldStreams.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Territory/Instance.inl"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"

// Linux XP2 RVA 0x2ccf6f0
int GameCore::Map::Territory::Instance::GetID() const {
    return m_iID;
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

const int CurrentVersion = 2;

// Linux XP2 RVA 0x2d04280
void Instance::Uninitialize() { Reset(); }

// Linux XP2 RVA 0x2d044f0
int Instance::GetMaxLatitude() const {
    int top, bottom;
    GetTopAndBottomLatitudes(&top, &bottom);
    return top <= bottom ? bottom : top;
}

// Linux XP2 RVA 0x2d04510
int Instance::GetMinLatitude() const {
    int top, bottom;
    GetTopAndBottomLatitudes(&top, &bottom);
    return std::min(bottom, top);
}

} // namespace GameCore::Map::Territory

namespace GameCore::Map::Territory {

// Linux XP2 RVA 0x2d04130
Instance::Instance() = default;

// Linux XP2 RVA 0x2d04190
Instance::~Instance() = default;

} // namespace GameCore::Map::Territory

namespace GameCore::Map {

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

// Linux XP2 RVA 0x2d03e90
bool Instance::Write(Serialization::OStream& out) const {
    out << CurrentVersion;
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
    if (eFeature == static_cast<GameCore::FeatureTypes>(-1)) return 0;
    const uint iIndex = static_cast<uint>(GameCore::Types::GetIndex(eFeature));
    if (iIndex < m_aFeatureCounts.size()) return m_aFeatureCounts[iIndex];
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

// Linux XP2 RVA 0x2d04410
void Instance::GetTopAndBottomLatitudes(int * piTopLatitude, int * piBottomLatitude) const {
    const GameCore::Map::Instance & map = GameCore::Map::GetInstance();
    const int iGridHeight = map.GetGridHeight();
    const bool bVertical = !map.IsWrapX() && map.IsWrapY();
    const int iTopEdge = bVertical ? m_Boundaries.m_iEastEdge : m_Boundaries.m_iNorthEdge;
    const int iBottomEdge = bVertical ? m_Boundaries.m_iWestEdge : m_Boundaries.m_iSouthEdge;
    int iTopPercent = iTopEdge * 100;
    int iBottomPercent = iBottomEdge * 100;
    iTopPercent /= iGridHeight;
    iBottomPercent /= iGridHeight;
    const int iTopMapLatitude = map.GetTopLatitude();
    const int iBottomMapLatitude = map.GetBottomLatitude();
    const int iLatitudeRange = iTopMapLatitude - iBottomMapLatitude;
    const int iTopValue = iBottomMapLatitude + iTopPercent * iLatitudeRange / 100;
    const int iBottomValue = iBottomMapLatitude + iBottomPercent * iLatitudeRange / 100;
    const int iTopAbsLatitude = iTopValue < 0 ? -iTopValue : iTopValue;
    const int iBottomAbsLatitude = iBottomValue < 0 ? -iBottomValue : iBottomValue;
    if (piTopLatitude) *piTopLatitude = iTopAbsLatitude;
    if (piBottomLatitude) *piBottomLatitude = iBottomAbsLatitude;
}

} // namespace GameCore::Map::Territory
