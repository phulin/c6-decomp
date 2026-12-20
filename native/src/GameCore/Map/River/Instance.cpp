#include "GameCore/Map/River/Instance.hpp"

namespace GameCore::Map {

// Linux XP2 RVA 0x2d61470
int River::Instance::GetID() const {
    return m_iRiverID;
}

// Linux XP2 RVA 0x2d66ff0
GameCore::NamedRiverTypes River::Instance::GetType() const {
    return m_eRiver;
}

// Linux XP2 RVA 0x2d67020
void River::Instance::SetType(GameCore::NamedRiverTypes eType) {
    m_eRiver = eType;
}

// Linux XP2 RVA 0x2de9d20
uint River::Instance::GetNumFloods() const {
    return m_aFloods.size();
}

// Linux XP2 RVA 0x2d67000
GameCore::CivilizationTypes River::Instance::GetDiscoveringCiv() const {
    return static_cast<CivilizationTypes>(m_uiDiscoveringCivHash);
}

// Linux XP2 RVA 0x2d67030
void River::Instance::SetDiscoveringCiv(GameCore::CivilizationTypes eCiv) {
    m_uiDiscoveringCivHash = static_cast<uint>(eCiv);
}

// Linux XP2 RVA 0x2d67010
const String::Basic & River::Instance::GetCustomName() const {
    return m_szCustomName;
}

// Linux XP2 RVA 0x2de9d90
const GameCore::Map::River::FloodPeriodVector & River::Instance::GetFloodPeriods() const {
    return m_floodPeriodsBySeverity;
}

// Linux XP2 RVA 0x2d724f0
const GameCore::Map::River::PlotIndexVector & River::Instance::GetPlots() const {
    return m_aPlotIndices;
}

// Linux XP2 RVA 0x2d72510
GameCore::Map::River::PlotIndexVector & River::Instance::EditPlots() {
    return m_aPlotIndices;
}

// Linux XP2 RVA 0x21d5a00
const GameCore::Map::River::PlotIndexVector & River::Instance::GetRiverFloodplains() const {
    return m_aFloodplainIndices;
}

// Linux XP2 RVA 0x2a13660
const GameCore::Map::River::PlotIndexVector & River::Instance::GetFloodplains() const {
    return m_aFloodplainIndices;
}

// Linux XP2 RVA 0x2de9cf0
const GameCore::Map::River::PlotIndexPairVector & River::Instance::GetEdges() const {
    return m_aRiverEdgeList;
}

// Linux XP2 RVA 0x2d61460
int River::Instance::GetEdgeCount() const {
    return m_aRiverEdgeList.size();
}

} // namespace GameCore::Map

namespace GameCore::Map {

// Linux XP2 RVA 0x2d67040
void River::Instance::SetCustomName(const String::Basic & kStr) {
    m_szCustomName = kStr;
}

} // namespace GameCore::Map
