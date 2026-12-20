#include "GameCore/Map/River/Manager.hpp"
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
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"

// Linux XP2 RVA 0x2de6430
void GameCore::Map::River::Manager::Uninitialize() {
}

namespace GameCore::Map::River {

// Linux XP2 RVA 0x2d66fc0
uint Manager::GetNumRivers() const { return GetRiverModel().GetNumRivers(); }

// Linux XP2 RVA 0x2d66fd0
const GameCore::Map::River::Instance * Manager::GetRiverByIndex(uint i) const {
    return GetRiverModel().GetRiverByIndex(i);
}

// Linux XP2 RVA 0x2de6300
GameCore::Map::River::Manager * Manager::CreateComponent(GameCore::Map::IInstance * owner) {
    return new Manager(owner);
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
    return GetRiverModel().GetNumFloodableRivers();
}

// Linux XP2 RVA 0x2a13560
int River::Manager::GetNumFloods() const {
    return GetRiverModel().GetNumFloods();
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
    return GetRiverModel().GetRiverTypes(iPlotIndex);
}

// Linux XP2 RVA 0x2d72880
const GameCore::Map::River::RiverIDVector & River::Manager::GetRiverIDs(int iPlotIndex) const {
    return GetRiverModel().GetRiverIDs(iPlotIndex);
}

// Linux XP2 RVA 0x2cce6b0
GameCore::Map::River::RiverID River::Manager::GetRiverIDAtEdge(int iPlotIndex, GameCore::DirectionTypes eEdgeDirection) const {
    return GetRiverModel().GetRiverIDAtEdge(iPlotIndex, eEdgeDirection);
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
    return GetRiverModel().GetRiverName(eRiver);
}

// Linux XP2 RVA 0x2dea170
GameCore::PlotCoord River::Manager::GetFloodplainLocation(GameCore::NamedRiverTypes eRiver) const {
    return GetRiverModel().GetFloodplainLocation(eRiver);
}

// Linux XP2 RVA 0x285fe70
GameCore::NamedRiverTypes River::Manager::GetRiverForFloodplain(int iPlotIndex) const {
    return GetRiverModel().GetRiverForFloodplain(iPlotIndex);
}

// Linux XP2 RVA 0x2a13640
const GameCore::Map::River::Instance * River::Manager::GetRiverInstanceForFloodplain(int iPlotIndex) const {
    return GetRiverModel().GetRiverInstanceForFloodplain(iPlotIndex);
}

// Linux XP2 RVA 0x2a3e2c0
int River::Manager::GetRiverEdgesAtPlot(int iPlotIndex) const {
    return GetRiverModel().GetRiverEdgesAtPlot(iPlotIndex);
}

// Linux XP2 RVA 0x29efc10
bool River::Manager::CanBeFlooded(int iPlotIndex) const {
    return GetRiverModel().CanBeFlooded(iPlotIndex);
}

// Linux XP2 RVA 0x2dea1a0
bool River::Manager::HasWonderOnFloodplain(GameCore::BuildingTypes eBuilding, GameCore::NamedRiverTypes eRiver, bool bMustBeCompleted, GameCore::PlayerTypes eFilterByPlayer, GameCore::PlayerTypes & eOwningPlayer) const {
    return GetRiverModel().HasWonderOnFloodplain(eBuilding, eRiver, false, eFilterByPlayer, eOwningPlayer);
}

// Linux XP2 RVA 0x2dea1e0
bool River::Manager::AvoidsRandomEvent(int iPlotIndex, GameCore::RandomEventTypes eEvent) const {
    return GetRiverModel().AvoidsRandomEvent(iPlotIndex, eEvent);
}

// Linux XP2 RVA 0x21d5730
bool River::Manager::IsPlotFloodable(int plotIndex) const {
    return GetRiverModel().IsPlotFloodable(plotIndex);
}

// Linux XP2 RVA 0x21d5750
GameCore::FixedPoint River::Manager::GetFloodPeriod(int plotIndex, int minSeverity) const {
    return GetRiverModel().GetFloodPeriod(plotIndex, minSeverity);
}

// Linux XP2 RVA 0x2dea260
bool River::Manager::IsRiverInGame(GameCore::NamedRiverTypes eRiver) const {
    return GetRiverModel().IsRiverInGame(eRiver);
}

} // namespace GameCore::Map
