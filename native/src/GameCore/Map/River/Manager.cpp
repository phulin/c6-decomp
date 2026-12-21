#include "FAutoVariableAccess.inl"
#include "Serialization/FieldStreams.inl"
#include "GameCore/Map/River/Manager.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/RandomEvent.hpp"
#include "GameCore/Game/HistoricalEvent.hpp"
#include "GameCore/Game/PossibleEvent.hpp"
#include "GameCore/Game/RandomEvents.hpp"
#include "GameCore/Map/IInstance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/River/Flood.hpp"
#include "GameCore/Map/River/Instance.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Utilities/WeightedVector.hpp"
#include "GameCore/XP2/Map/Instance.hpp"
#include "Localization/String.hpp"
#include "Platform/Memory.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"

// Linux XP2 RVA 0x2de6430
void GameCore::Map::River::Manager::Uninitialize() {
}

namespace GameCore::Map::River {

// Linux XP2 RVA 0x2d66fc0
uint Manager::GetNumRivers() const { return GetRiverModel().GameCore::Map::River::RiverDataModel::GetNumRivers(); }

// Linux XP2 RVA 0x2d66fd0
const GameCore::Map::River::Instance * Manager::GetRiverByIndex(uint i) const {
    return GetRiverModel().GetRiverByIndex(i);
}

// Linux XP2 RVA 0x2de6300
GameCore::Map::River::Manager * Manager::CreateComponent(GameCore::Map::IInstance * owner) {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.cpp",
        1059, 51, 0) Manager(owner);
}

} // namespace GameCore::Map::River

namespace GameCore::Map {

// Linux XP2 RVA 0x2de6420
void River::Manager::Initialize(GameCore::Map::IInstance * pkParent) {
    m_pkParent = pkParent;
}

// Linux XP2 RVA 0x2de6440
void River::Manager::Reset() {
    m_kValues.Initialize();
}

// Linux XP2 RVA 0x2de67b0
void River::Manager::DoTurn() {
    UpdateFloods();
}

// Linux XP2 RVA 0x21d6940
const GameCore::Map::River::RiverDataModel & River::Manager::GetRiverModel() const {
    return m_kValues;
}

// Linux XP2 RVA 0x2a13550
int River::Manager::GetNumFloodableRivers() const {
    return GetRiverModel().GameCore::Map::River::RiverDataModel::GetNumFloodableRivers();
}

// Linux XP2 RVA 0x2a13560
int River::Manager::GetNumFloods() const {
    return GetRiverModel().GameCore::Map::River::RiverDataModel::GetNumFloods();
}

// Linux XP2 RVA 0x2de9790
void River::Manager::OnPostWorldBuilderMapLoad() {
    RestoreFloodplains();
}

// Linux XP2 RVA 0x2d626c0
GameCore::Map::River::RiverDataModel & River::Manager::EditRiverModel() {
    return m_kValues;
}

// Linux XP2 RVA 0x2de9780
int River::Manager::GetDefaultFloodDuration(GameCore::RandomEventSeverityTypes eSeverity) {
    return 1;
}

} // namespace GameCore::Map

#include "GameCore/Map/Functions.hpp"

namespace GameCore::Map {

// Linux XP2 RVA 0x2de46c0
const GameCore::Map::River::Manager & River::Manager::Get() {
    return *static_cast<const River::Manager*>(Map::GetInstance().GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2de61f0
const GameCore::Map::River::Manager & River::Manager::Get(const GameCore::Map::IInstance * pkParent) {
    return *static_cast<const River::Manager*>(pkParent->GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2de6210
const GameCore::Map::River::Manager & River::Manager::Get(const GameCore::Map::IInstance & kParent) {
    return *static_cast<const River::Manager*>(kParent.GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2de6230
GameCore::Map::River::Manager & River::Manager::Edit() {
    return *static_cast<River::Manager*>(Map::EditInstance().EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2de6250
GameCore::Map::River::Manager & River::Manager::Edit(GameCore::Map::IInstance * pkParent) {
    return *static_cast<River::Manager*>(pkParent->EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2de6270
GameCore::Map::River::Manager & River::Manager::Edit(GameCore::Map::IInstance & kParent) {
    return *static_cast<River::Manager*>(kParent.EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2de6e30
void River::Manager::InsertRiverEdge(int iPlotIndex, GameCore::DirectionTypes eDirection, int iRiverID, int iIndex) {
    InsertRiverEdge(iPlotIndex, Map::Get().GetAdjacentPlotIndex(iPlotIndex, eDirection), iRiverID, iIndex);
}

// Linux XP2 RVA 0x2de7190
void River::Manager::RemoveRiverEdge(int iPlotIndex, GameCore::DirectionTypes eDirection, int iRiverID) {
    RemoveRiverEdge(iPlotIndex, Map::Get().GetAdjacentPlotIndex(iPlotIndex, eDirection), iRiverID);
}

// Linux XP2 RVA 0x2d724d0
GameCore::Map::River::Instance * River::Manager::EditRiverByID(GameCore::Map::River::RiverID riverID) {
    return EditRiverModel().EditRiverByID(riverID);
}

// Linux XP2 RVA 0x21d59e0
const GameCore::Map::River::Instance * River::Manager::GetRiver(GameCore::NamedRiverTypes eRiver) const {
    return GetRiverModel().GetRiver(eRiver);
}

// Linux XP2 RVA 0x21d5990
GameCore::Map::River::NamedRiverTypesVector River::Manager::GetRiverTypes(int iPlotIndex) const {
    return GetRiverModel().GameCore::Map::River::RiverDataModel::GetRiverTypes(iPlotIndex);
}

// Linux XP2 RVA 0x2d72880
const GameCore::Map::River::RiverIDVector & River::Manager::GetRiverIDs(int iPlotIndex) const {
    return GetRiverModel().GameCore::Map::River::RiverDataModel::GetRiverIDs(iPlotIndex);
}

// Linux XP2 RVA 0x2cce6b0
GameCore::Map::River::RiverID River::Manager::GetRiverIDAtEdge(int iPlotIndex, GameCore::DirectionTypes eEdgeDirection) const {
    return GetRiverModel().GameCore::Map::River::RiverDataModel::GetRiverIDAtEdge(iPlotIndex, eEdgeDirection);
}

// Linux XP2 RVA 0x2d61500
const GameCore::Map::River::Instance * River::Manager::GetRiverAtEdge(int iPlotIndex, GameCore::DirectionTypes eEdgeDirection) const {
    return GetRiverModel().GetRiverAtEdge(iPlotIndex, eEdgeDirection);
}

// Linux XP2 RVA 0x2d61440
GameCore::Map::River::Instance * River::Manager::EditRiverAtEdge(int iPlotIndex, GameCore::DirectionTypes eEdgeDirection) {
    return EditRiverModel().EditRiverAtEdge(iPlotIndex, eEdgeDirection);
}

// Linux XP2 RVA 0x2dea0a0
Localization::String River::Manager::GetRiverName(GameCore::NamedRiverTypes eRiver) const {
    return GetRiverModel().GameCore::Map::River::RiverDataModel::GetRiverName(eRiver);
}

// Linux XP2 RVA 0x2dea170
GameCore::PlotCoord River::Manager::GetFloodplainLocation(GameCore::NamedRiverTypes eRiver) const {
    return GetRiverModel().GameCore::Map::River::RiverDataModel::GetFloodplainLocation(eRiver);
}

// Linux XP2 RVA 0x285fe70
GameCore::NamedRiverTypes River::Manager::GetRiverForFloodplain(int iPlotIndex) const {
    return GetRiverModel().GameCore::Map::River::RiverDataModel::GetRiverForFloodplain(iPlotIndex);
}

// Linux XP2 RVA 0x2a13640
const GameCore::Map::River::Instance * River::Manager::GetRiverInstanceForFloodplain(int iPlotIndex) const {
    return GetRiverModel().GetRiverInstanceForFloodplain(iPlotIndex);
}

// Linux XP2 RVA 0x2a3e2c0
int River::Manager::GetRiverEdgesAtPlot(int iPlotIndex) const {
    return GetRiverModel().GameCore::Map::River::RiverDataModel::GetRiverEdgesAtPlot(iPlotIndex);
}

// Linux XP2 RVA 0x29efc10
bool River::Manager::CanBeFlooded(int iPlotIndex) const {
    return GetRiverModel().GameCore::Map::River::RiverDataModel::CanBeFlooded(iPlotIndex);
}

// Linux XP2 RVA 0x2dea1a0
bool River::Manager::HasWonderOnFloodplain(GameCore::BuildingTypes eBuilding, GameCore::NamedRiverTypes eRiver, bool bMustBeCompleted, GameCore::PlayerTypes eFilterByPlayer, GameCore::PlayerTypes & eOwningPlayer) const {
    return GetRiverModel().GameCore::Map::River::RiverDataModel::HasWonderOnFloodplain(eBuilding, eRiver, false, eFilterByPlayer, eOwningPlayer);
}

// Linux XP2 RVA 0x2dea1e0
bool River::Manager::AvoidsRandomEvent(int iPlotIndex, GameCore::RandomEventTypes eEvent) const {
    return GetRiverModel().GameCore::Map::River::RiverDataModel::AvoidsRandomEvent(iPlotIndex, eEvent);
}

// Linux XP2 RVA 0x21d5730
bool River::Manager::IsPlotFloodable(int plotIndex) const {
    return GetRiverModel().GameCore::Map::River::RiverDataModel::IsPlotFloodable(plotIndex);
}

// Linux XP2 RVA 0x21d5750
GameCore::FixedPoint River::Manager::GetFloodPeriod(int plotIndex, int minSeverity) const {
    return GetRiverModel().GameCore::Map::River::RiverDataModel::GetFloodPeriod(plotIndex, minSeverity);
}

// Linux XP2 RVA 0x2dea260
bool River::Manager::IsRiverInGame(GameCore::NamedRiverTypes eRiver) const {
    return GetRiverModel().GameCore::Map::River::RiverDataModel::IsRiverInGame(eRiver);
}

} // namespace GameCore::Map

namespace GameCore::Map::River {

const int RiverManager_CurrentVersion = 4;

// Linux XP2 RVA 0x2de46e0
bool Manager::IsPlotInRiverID(RiverID riverID, int iPlotIndex) const {
    for (auto id : GetRiverIDs(iPlotIndex))
        if (id == riverID) return true;
    return false;
}

// Linux XP2 RVA 0x2de9f60
const XP2::Map::Instance & Manager::GetParent() const {
    return *static_cast<const XP2::Map::Instance*>(m_pkParent);
}

// Linux XP2 RVA 0x2de6830
void Manager::InitializeModel() {
    auto& model = EditRiverModel();
    auto* plots = &model.m_aRiverPlots;
    if (!plots->get().IsEmpty()) return;
    RiverIDVector empty;
    const int count = Context::Globals::GetMap()->GetPlotCount();
    plots->edit().Initialize(count, empty);
    model.m_aRiverFloodPlains.edit().Initialize(count, empty);
}

// Linux XP2 RVA 0x2de68c0
Instance * Manager::AppendRiver() {
    InitializeModel();
    auto& next = EditRiverModel().m_NextRiverID;
    const int id = next.get();
    next.edit() = static_cast<int>(static_cast<uint>(id) + 1);
    return AddRiver(id);
}

// Linux XP2 RVA 0x2de6bf0
void Manager::AddRiverEdge(int iPlotIndexA, int iPlotIndexB, int iRiverID) {
    if (auto* river = EditRiverByID(iRiverID))
        InsertRiverEdge(iPlotIndexA, iPlotIndexB, iRiverID, river->m_aRiverEdgeList.size());
}

// Linux XP2 RVA 0x2de6dd0
void Manager::AddRiverEdge(int iPlotIndex, DirectionTypes eDirection, int iRiverID) {
    if (auto* river = EditRiverByID(iRiverID))
        InsertRiverEdge(iPlotIndex, eDirection, iRiverID, river->m_aRiverEdgeList.size());
}

// Linux XP2 RVA 0x2de6e70
void Manager::AddRiverEdge(PlotCoord kCoordA, PlotCoord kCoordB, int iRiverID) {
    const int a = GetParent().GetPlotIndex(kCoordA);
    const int b = GetParent().GetPlotIndex(kCoordB);
    AddRiverEdge(a, b, iRiverID);
}

// Linux XP2 RVA 0x2de6f40
void Manager::InsertRiverEdge(PlotCoord kCoordA, PlotCoord kCoordB, int iRiverID, int iIndex) {
    const int a = GetParent().GetPlotIndex(kCoordA);
    const int b = GetParent().GetPlotIndex(kCoordB);
    InsertRiverEdge(a, b, iRiverID, iIndex);
}

// Linux XP2 RVA 0x2de7130
void Manager::RemoveRiverEdge(PlotCoord kCoordA, PlotCoord kCoordB, int iRiverID) {
    const int a = GetParent().GetPlotIndex(kCoordA);
    const int b = GetParent().GetPlotIndex(kCoordB);
    RemoveRiverEdge(a, b, iRiverID);
}

// Linux XP2 RVA 0x2de6ed0
void Manager::AddRiverEdge(PlotCoord kCoord, DirectionTypes eDirection, int iRiverID) {
    AddRiverEdge(kCoord, GetParent().GetAdjacentPlotLocation(kCoord, eDirection), iRiverID);
}

// Linux XP2 RVA 0x2de67c0
void Manager::UpdateFloods() {
    const int turn = GetParent().GetGame()->GetCurrentGameTurn();
    for (auto* river : EditRiverModel().m_aRivers) river->DoTurn(turn);
}

// Linux XP2 RVA 0x2de71d0
void Manager::DiscoverRiver(int iPlotIndex, CivilizationTypes eDiscoveringCiv) {
    for (auto id : GetRiverModel().m_aRiverPlots.get()[iPlotIndex]) {
        auto* river = EditRiverByID(id);
        if (!river) continue;
        if (river->GetDiscoveringCiv() != CivilizationTypes{0} && river->GetType() != NamedRiverTypes{-1}) continue;
        river->m_uiDiscoveringCivHash = static_cast<uint>(eDiscoveringCiv);
        river->m_eRiver = ChooseRiverName(eDiscoveringCiv);
    }
}

} // namespace GameCore::Map::River

namespace GameCore::Map::River {

// Linux XP2 RVA 0x2de6c50
void Manager::InsertRiverEdge(int a, int b, int riverID, int index) {
    auto* river = EditRiverByID(riverID);
    if (!river || !river->InsertEdge(a, b, index)) return;
    const int size = EditRiverModel().m_aRiverPlots.get().Size();
    if (a >= 0 && a < size) {
        const auto& ids = EditRiverModel().m_aRiverPlots.get()[a];
        auto it = ids.begin();
        const auto end = ids.end();
        for (; it != end && *it != riverID; ++it) {}
        if (it == ids.end()) EditRiverModel().m_aRiverPlots.edit()[a].push_back(riverID);
    }
    if (b >= 0 && b < size) {
        const auto& ids = EditRiverModel().m_aRiverPlots.get()[b];
        auto it = ids.begin();
        const auto end = ids.end();
        for (; it != end && *it != riverID; ++it) {}
        if (it == ids.end()) EditRiverModel().m_aRiverPlots.edit()[b].push_back(riverID);
    }
}

// Linux XP2 RVA 0x2de6fa0
void Manager::RemoveRiverEdge(int a, int b, int riverID) {
    auto* river = EditRiverModel().EditRiverByID(riverID);
    if (!river || !river->RemoveEdge(a, b)) return;
    if (!river->ValidatePlotInRiver(a) && EditRiverModel().m_aRiverPlots.get().IsAllocated(a)) {
        auto& ids = EditRiverModel().m_aRiverPlots.edit()[a];
        auto it = ids.begin();
        const auto end = ids.end();
        for (; it != end && *it != riverID; ++it) {}
        if (it != ids.end()) ids.erase(it);
    }
    if (!river->ValidatePlotInRiver(b) && EditRiverModel().m_aRiverPlots.get().IsAllocated(b)) {
        auto& ids = EditRiverModel().m_aRiverPlots.edit()[b];
        auto it = ids.begin();
        const auto end = ids.end();
        for (; it != end && *it != riverID; ++it) {}
        if (it != ids.end()) ids.erase(it);
    }
}

// Linux XP2 RVA 0x2de66e0
bool Manager::Write(Serialization::OStream& out) const {
    out << GameCore::Map::River::RiverManager_CurrentVersion << GetRiverModel().m_NextRiverID;
    out << static_cast<unsigned>(GetRiverModel().m_aRivers.size());
    for (const auto* river : GetRiverModel().m_aRivers) out << *river;
    out << GetRiverModel().m_aRiverPlots << GetRiverModel().m_aRiverFloodPlains;
    return true;
}

} // namespace GameCore::Map::River
