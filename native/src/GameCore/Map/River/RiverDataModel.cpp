#include "FAutoVariableAccess.inl"
#include "FAutoVariableDestructor.inl"
#include "GameCore/Map/River/RiverDataModel.hpp"
#include "GameCore/Map/SparsePlotData.inl"
#include "FAutoArchive.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/RandomEvent.hpp"
#include "GameCore/Game/RandomEvents.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/River/Instance.hpp"
#include "GameCore/Map/River/Manager.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Utilities/WeightedVector.hpp"
#include "Localization/String.hpp"

namespace GameCore::Map::River {

// Linux XP2 RVA 0x2de4d20
// Linux XP2 RVA 0x2de4dd0
RiverDataModel::~RiverDataModel() {
    ClearRivers();
}

} // namespace GameCore::Map::River

namespace GameCore::Map {

// Linux XP2 RVA 0x2de4e50
uint River::RiverDataModel::GetNumRivers() const {
    return m_aRivers.size();
}

// Linux XP2 RVA 0x2de5c40
bool River::RiverDataModel::CanBeFlooded(int iPlotIndex) const {
    return River::RiverDataModel::GetRiverForFloodplain(iPlotIndex) != NamedRiverTypes{-1};
}

} // namespace GameCore::Map

namespace GameCore::Map::River {

// Linux XP2 RVA 0x2de4d70
void RiverDataModel::ClearRivers() {
    auto river = m_aRivers.begin();
    while (river != m_aRivers.end()) {
        delete *river;
        ++river;
    }
    m_aRivers.clear();
}

// Linux XP2 RVA 0x2de4e60
NamedRiverTypes RiverDataModel::GetRiverTypeAtIndex(uint uiIndex) const {
    return uiIndex < m_aRivers.size() ? m_aRivers[uiIndex]->GetType() : NamedRiverTypes{-1};
}

// Linux XP2 RVA 0x2de4ea0
RiverID RiverDataModel::GetRiverIDAtIndex(uint uiIndex) const {
    return uiIndex < m_aRivers.size() ? m_aRivers[uiIndex]->GetID() : -1;
}

// Linux XP2 RVA 0x2de4fc0
const Instance * RiverDataModel::GetRiverByIndex(uint uiIndex) const {
    return uiIndex < m_aRivers.size() ? m_aRivers[uiIndex] : nullptr;
}

// Linux XP2 RVA 0x2de4ff0
Instance * RiverDataModel::EditRiverByIndex(uint uiIndex) {
    return uiIndex < m_aRivers.size() ? m_aRivers[uiIndex] : nullptr;
}

// Linux XP2 RVA 0x2de58b0
PlotIndexPairVectorPtr RiverDataModel::GetRiverEdgesAtIndex(uint uiIndex) const {
    return uiIndex < m_aRivers.size() ? &m_aRivers[uiIndex]->GetEdges() : nullptr;
}

// Linux XP2 RVA 0x2de58f0
PlotIndexVectorPtr RiverDataModel::GetRiverPlotsAtIndex(uint uiIndex) const {
    return uiIndex < m_aRivers.size() ? &m_aRivers[uiIndex]->GetPlots() : nullptr;
}

// Linux XP2 RVA 0x2de5a70
PlotIndexVectorPtr RiverDataModel::GetFloodplainPlotsAtIndex(uint uiIndex) const {
    return uiIndex < m_aRivers.size() ? &m_aRivers[uiIndex]->GetFloodplains() : nullptr;
}

// Linux XP2 RVA 0x2de4ee0
int RiverDataModel::GetRiverIndexByID(RiverID kID) const {
    for (uint i = 0; i < m_aRivers.size(); ++i)
        if (m_aRivers[i]->GetID() == kID) return i;
    return -1;
}

// Linux XP2 RVA 0x2de4f50
const Instance * RiverDataModel::GetRiver(NamedRiverTypes eRiver) const {
    auto river = m_aRivers.begin();
    while (river != m_aRivers.end()) {
        if ((*river)->GetType() == eRiver) return *river;
        ++river;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2de5020
const Instance * RiverDataModel::GetRiverByID(RiverID riverID) const {
    for (auto* river : m_aRivers)
        if (river->GetID() == riverID) return river;
    return nullptr;
}

// Linux XP2 RVA 0x2de5080
Instance * RiverDataModel::EditRiverByID(RiverID riverID) {
    for (auto* river : m_aRivers)
        if (river->GetID() == riverID) return river;
    return nullptr;
}

// Linux XP2 RVA 0x2de5b50
const Instance * RiverDataModel::GetRiverInstanceForFloodplain(int iPlotIndex) const {
    for (auto* river : m_aRivers)
        if (river->IsPlotInFloodplain(iPlotIndex)) return river;
    return nullptr;
}

// Linux XP2 RVA 0x2de6190
bool RiverDataModel::IsRiverInGame(NamedRiverTypes eRiver) const {
    for (auto* river : m_aRivers)
        if (river->GetType() == eRiver) return true;
    return false;
}

// Linux XP2 RVA 0x2de5830
PlotIndexPairVectorPtr RiverDataModel::GetRiverEdges(NamedRiverTypes eRiver) const {
    for (auto* river : m_aRivers)
        if (river->GetType() == eRiver && river->GetEdges().size()) return &river->GetEdges();
    return nullptr;
}

// Linux XP2 RVA 0x2de59f0
PlotIndexVectorPtr RiverDataModel::GetFloodplainPlots(NamedRiverTypes eRiver) const {
    for (auto* river : m_aRivers)
        if (river->GetType() == eRiver && river->GetFloodplains().size()) return &river->GetFloodplains();
    return nullptr;
}

// Linux XP2 RVA 0x2de50e0
NamedRiverTypesVector RiverDataModel::GetRiverTypes(int iPlotIndex) const {
    NamedRiverTypesVector types;
    if (iPlotIndex >= 0 && iPlotIndex < static_cast<int>(m_aRiverPlots.get().Size())) {
        for (auto id : m_aRiverPlots.get()[iPlotIndex])
            if (auto* river = GetRiverByID(id)) types.push_back(river->GetType());
    }
    return types;
}

// Linux XP2 RVA 0x2de51a0
const RiverIDVector & RiverDataModel::GetRiverIDs(int iPlotIndex) const {
    if (iPlotIndex >= 0 && iPlotIndex < static_cast<int>(m_aRiverPlots.get().Size()))
        return m_aRiverPlots.get()[iPlotIndex];
    static const RiverIDVector aEmptyVec;
    return aEmptyVec;
}

// Linux XP2 RVA 0x2de5f90
bool RiverDataModel::IsPlotFloodable(int plotIndex) const {
    if (plotIndex >= 0 && plotIndex < static_cast<int>(m_aRiverPlots.get().Size())) {
        if (m_aRiverFloodPlains.get()[plotIndex].size()) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2de5240
RiverID RiverDataModel::GetRiverIDAtEdge(int iPlotIndex, DirectionTypes eEdgeDirection) const {
    for (auto id : RiverDataModel::GetRiverIDs(iPlotIndex)) {
        auto* river = GetRiverByID(id);
        if (river && river->IsEdgeInRiver(iPlotIndex, eEdgeDirection)) return id;
    }
    return -1;
}

// Linux XP2 RVA 0x2de52d0
const Instance * RiverDataModel::GetRiverAtEdge(int iPlotIndex, DirectionTypes eEdgeDirection) const {
    for (auto id : RiverDataModel::GetRiverIDs(iPlotIndex)) {
        auto* river = GetRiverByID(id);
        if (river && river->IsEdgeInRiver(iPlotIndex, eEdgeDirection)) return river;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2de5360
Instance * RiverDataModel::EditRiverAtEdge(int iPlotIndex, DirectionTypes eEdgeDirection) {
    for (auto id : RiverDataModel::GetRiverIDs(iPlotIndex)) {
        auto* river = EditRiverByID(id);
        if (river && river->IsEdgeInRiver(iPlotIndex, eEdgeDirection)) return river;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2de5ab0
int RiverDataModel::GetNumFloodableRivers() const {
    uint count = 0;
    for (auto* river : m_aRivers) count += river->IsFloodable();
    return static_cast<int>(count);
}

// Linux XP2 RVA 0x2de5b00
int RiverDataModel::GetNumFloods() const {
    uint count = 0;
    for (auto* river : m_aRivers) count += river->GetNumFloods();
    return static_cast<int>(count);
}

// Linux XP2 RVA 0x2de56e0
NamedRiverTypes RiverDataModel::GetRiverForFloodplain(int iPlotIndex) const {
    const auto* river = GetRiverInstanceForFloodplain(iPlotIndex);
    return river ? river->GetType() : NamedRiverTypes{-1};
}

// Linux XP2 RVA 0x2de5c50
bool RiverDataModel::IsFlooded(int iPlotIndex, FloodInfo * pkFloodInfo) const {
    const auto* river = GetRiverInstanceForFloodplain(iPlotIndex);
    return river && river->IsFlooded(pkFloodInfo);
}

// Linux XP2 RVA 0x2de5bb0
int RiverDataModel::GetRiverEdgesAtPlot(int iPlotIndex) const {
    int count = 0;
    if (auto* river = GetRiverInstanceForFloodplain(iPlotIndex))
        for (auto edge : river->GetEdges())
            if (edge.x == iPlotIndex || edge.y == iPlotIndex) ++count;
    return count;
}

// Linux XP2 RVA 0x2de4df0
void RiverDataModel::Initialize() {
    m_NextRiverID = 1;
    ClearRivers();
    m_aRiverPlots.edit().Clear();
    m_aRiverFloodPlains.edit().Clear();
}

} // namespace GameCore::Map::River
