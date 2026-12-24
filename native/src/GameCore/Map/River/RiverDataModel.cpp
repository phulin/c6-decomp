#include "FAutoVariableAccess.inl"
#include "FAutoVariableConstructor.inl"
#include "FAutoVariableDestructor.inl"
#include "FixedPointT.inl"
#include "AutoVariableString.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/NamedRiver.hpp"
#include "GameCore/Definition/RandomEvent.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/District/Instance.hpp"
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
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/River/Instance.inl"
#include "GameCore/Map/River/Manager.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/DistrictID.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Utilities/WeightedVector.hpp"
#include "Localization/Functions.hpp"
#include "Localization/String.hpp"

// SparsePlotData::Size uses this index vector in the river queries.
template unsigned Types::Vector<int, Types::LinearAlloc::Default<1, 0>>::size() const;

namespace GameCore::Map::River {

// Linux XP2 RVA 0x2de4640
bool Instance::IsPlotInFloodplain(int iPlotIndex) const {
    return eastl::find(m_aFloodplainIndices.begin(), m_aFloodplainIndices.end(), iPlotIndex) != m_aFloodplainIndices.end();
}

// Linux XP2 RVA 0x2de4c00
RiverDataModel::RiverDataModel(FAutoArchive & kParentArchive)
    : m_NextRiverID(AutoVariableString("m_NextRiverID"), kParentArchive),
      m_aRiverPlots(AutoVariableString("m_aRiverPlots"), kParentArchive),
      m_aRiverFloodPlains(AutoVariableString("m_aRiverFloodPlains"), kParentArchive) {}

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

// Linux XP2 RVA 0x2de53f0
Localization::String RiverDataModel::GetRiverNameString(int iPlotIndex) const {
    const auto & kRivers = GameCore::Definitions::GetNamedRiverDefinitions();
    Localization::String szReturnValue;
    if (iPlotIndex >= 0 && iPlotIndex < static_cast<int>(m_aRiverPlots.get().Size())) {
        const NamedRiverTypes eFloodableRiver = RiverDataModel::GetRiverForFloodplain(iPlotIndex);
        if (eFloodableRiver != NamedRiverTypes{-1}) {
            szReturnValue = Localization::Lookup(
                kRivers.Find(static_cast<uint32_t>(eFloodableRiver))->GetName());
        } else {
            bool bAddedOne = false;
            for (const RiverID & riverId : m_aRiverPlots.get()[iPlotIndex]) {
                const Instance * pkRiver = GetRiverByID(riverId);
                if (!pkRiver) continue;
                Localization::String szNextName;
                if (pkRiver->GetType() == NamedRiverTypes{-1}) continue;
                if (pkRiver->GetCustomName().GetLength()) {
                    szNextName = pkRiver->GetCustomName().c_str();
                } else {
                    const auto * pkRiverDef = kRivers.Find(static_cast<uint32_t>(pkRiver->GetType()));
                    if (pkRiverDef) {
                        szNextName = static_cast<const Localization::String &>(Localization::Lookup(pkRiverDef->GetName()));
                    }
                }

                if (!bAddedOne) {
                    bAddedOne = true;
                    szReturnValue = szNextName;
                } else {
                    Localization::String szTemp(szReturnValue);
                    szReturnValue = static_cast<const Localization::String &>(
                        Localization::Lookup("LOC_RIVER_CONCATENATION_STRING"));
                    szReturnValue << szTemp;
                    szReturnValue << szNextName;
                }
            }
        }
    }
    return szReturnValue;
}

// Linux XP2 RVA 0x2de5700
Localization::String RiverDataModel::GetRiverName(NamedRiverTypes eRiver) const {
    Localization::String szReturnValue;
    for (const Instance * pkRiver : m_aRivers) {
        if (pkRiver->GetType() == eRiver) {
            if (pkRiver->GetCustomName().GetLength()) {
                szReturnValue = pkRiver->GetCustomName().c_str();
            } else {
                const auto & kRivers = GameCore::Definitions::GetNamedRiverDefinitions();
                const auto * pkRiverDef = kRivers.Find(static_cast<uint32_t>(pkRiver->GetType()));
                if (pkRiverDef) {
                    Localization::String szTemp = Localization::Lookup(pkRiverDef->GetName());
                    szReturnValue = szTemp;
                }
            }
        }
    }
    return szReturnValue;
}

// Linux XP2 RVA 0x2de5930
GameCore::PlotCoord RiverDataModel::GetFloodplainLocation(NamedRiverTypes eRiver) const {
    GameCore::PlotCoord result;
    auto river = m_aRivers.begin();
    const auto end = m_aRivers.end();
    while (river != end) {
        const Instance * current = *river;
        if (current->GetType() == eRiver && current->GetFloodplains().size()) {
            const GameCore::Map::Instance * map = GameCore::Context::Globals::GetMap();
            result = map->GetPlot(current->GetFloodplains()[0])->GetLocation();
            break;
        }
        ++river;
    }
    return result;
}

// Linux XP2 RVA 0x2de5c70
bool RiverDataModel::HasDistrictOnFloodplain(DistrictTypes eDistrict, NamedRiverTypes eRiver,
        bool bMustBeCompleted, PlayerTypes eFilterByPlayer, PlayerTypes & eOwningPlayer) const {
    const Instance * pkRiver = GetRiver(eRiver);
    if (pkRiver) {
        if (!pkRiver->IsFloodable()) return true;

        for (int iPlotIndex : pkRiver->GetFloodplains()) {
            const auto * pkPlot = GameCore::Context::Globals::GetMap()->GetPlot(iPlotIndex);
            const DistrictTypes eRiverDistrict = pkPlot->GetDistrictType();
            if (eRiverDistrict != eDistrict) continue;
            if (eFilterByPlayer != PlayerTypes{-1} && pkPlot->GetOwner() != eFilterByPlayer) continue;

            const auto * pkDistrict = GameCore::City::CManager::GetDistrict(
                    pkPlot->GetCityAttributes().GetDistrict());
            if (!pkDistrict) continue;
            if (bMustBeCompleted) {
                if (!pkDistrict->IsComplete()) continue;
                if (pkDistrict->IsPillaged()) continue;
            }

            eOwningPlayer = pkDistrict->GetOwner();
            return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x2de5da0
bool RiverDataModel::HasWonderOnFloodplain(BuildingTypes eBuilding, NamedRiverTypes eRiver,
        bool, PlayerTypes eFilterByPlayer, PlayerTypes & eOwningPlayer) const {
    const Instance * pkRiver = GetRiver(eRiver);
    if (pkRiver) {
        if (!pkRiver->IsFloodable()) return true;

        for (int iPlotIndex : pkRiver->GetFloodplains()) {
            const auto * pkPlot = GameCore::Context::Globals::GetMap()->GetPlot(iPlotIndex);
            const BuildingTypes eRiverBuilding = pkPlot->GetCityAttributes().GetWonderType();
            if (eRiverBuilding != eBuilding) continue;
            if (eFilterByPlayer != PlayerTypes{-1} && pkPlot->GetOwner() != eFilterByPlayer) continue;

            const auto & kCityAttributes = GameCore::City::CManager::GetAttributes(pkPlot);
            const auto * pkDistrict = GameCore::City::CManager::GetDistrict(
                    pkPlot->GetCityAttributes().GetDistrict());
            if (!pkDistrict) continue;
            if (pkDistrict->IsPillaged()) continue;
            if (kCityAttributes.IsWonderComplete()) {
                eOwningPlayer = pkDistrict->GetOwner();
                return true;
            }
        }
    }
    return false;
}

// Linux XP2 RVA 0x2dea1e0
bool Manager::AvoidsRandomEvent(int iPlotIndex, GameCore::RandomEventTypes eEvent) const {
    return GetRiverModel().RiverDataModel::AvoidsRandomEvent(iPlotIndex, eEvent);
}

// Linux XP2 RVA 0x2de5ee0
bool RiverDataModel::AvoidsRandomEvent(int iPlotIndex, RandomEventTypes eEvent) const {
    const auto * definition = GameCore::Definitions::GetRandomEventDefinitions().Find(static_cast<uint32_t>(eEvent));
    if (!definition) return false;

    const auto * plot = GameCore::Context::Globals::GetMap()->GetPlot(iPlotIndex);
    if (!plot) return false;

    const auto & players = GameCore::Player::Manager::GetInstance().GetAliveMajors();
    auto player = players.begin();
    const auto end = players.end();
    while (player != end) {
        if ((*player)->GetID() == plot->GetOwner())
            return (*player)->GetAvoidedRandomEvents(eEvent);
        ++player;
    }
    return false;
}

// Linux XP2 RVA 0x2de5fe0
FixedPoint RiverDataModel::GetFloodPeriod(int iPlotIndex, int iMinSeverity) const {
    FixedPoint total(0);
    if (iPlotIndex >= 0 && iPlotIndex < static_cast<int>(m_aRiverPlots.get().Size())) {
        for (RiverID id : m_aRiverFloodPlains.get()[iPlotIndex]) {
            const Instance * river = GetRiverByID(id);
            if (!river || !river->IsPlotFloodable(iPlotIndex)) continue;

            const auto & periods = river->GetFloodPeriods();
            if (static_cast<int>(periods.size()) < iMinSeverity) continue;
            auto period = periods.begin() + iMinSeverity;
            while (period < periods.end()) {
                total += FixedPoint(100) / *period;
                ++period;
            }
        }
    }
    if (total > FixedPoint(0)) return FixedPoint(100) / total;
    return FixedPoint(-1);
}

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
        for (const RiverID & riverId : m_aRiverPlots.get()[iPlotIndex]) {
            const Instance * pkRiver = GetRiverByID(riverId);
            if (pkRiver) types.push_back(pkRiver->GetType());
        }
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
