#include "GameCore/Context/Instance.inl"
#include "GameCore/Player/Manager.inl"
#include "FAutoVariableCopy.inl"
#include "FAutoArchiveClassContainer.inl"
#include "String/BasicT.inl"
#include "Serialization/FieldStreams.inl"
#include "GameCore/Map/River/Manager.inl"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Climate/AtmosphereModel.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Game/PlayerRandomDamageArray.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/RandomEvent.hpp"
#include "GameCore/Definition/Building_XP2.hpp"
#include "GameCore/Definition/District_XP2.hpp"
#include "GameCore/Definition/Civilization.hpp"
#include "GameCore/Definition/NamedRiver.hpp"
#include "GameCore/Definition/NamedRiverCivilization.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Definition/Feature_Floodplain.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/RandomEvent_Damage.hpp"
#include "GameCore/Definition/RandomEvent_Yield.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/HistoricalEvent.hpp"
#include "GameCore/Game/PossibleEvent.hpp"
#include "GameCore/Game/RandomEvents.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Configuration/Player/Instance.hpp"
#include "GameCore/Context/Instance.hpp"
#include "GameCore/Interfaces/ILogFile1.hpp"
#include "GameCore/Interfaces/ILoggingManager1.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Reporting/Notification/Functions.hpp"
#include "GameCore/Reporting/Notification/Type.inl"
#include "GameCore/Reporting/Value.hpp"
#include "Localization/Functions.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Types/Functions.hpp"
#include "AutoVariable/Functions.hpp"
#include "GameCore/Map/Feature/Manager.hpp"
#include "GameCore/Map/IInstance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/River/Flood.hpp"
#include "GameCore/Map/River/Instance.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Utilities/WeightedVector.hpp"
#include "GameCore/Utilities/WeightedVector.inl"
#include "fastdelegate/MakeDelegate.inl"
#include "GameCore/XP2/Map/Instance.hpp"
#include "Localization/String.hpp"
#include "Platform/Memory.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"
#include <algorithm>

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
    return AddRiver(EditRiverModel().m_NextRiverID++);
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
        if (std::find(ids.begin(), ids.end(), riverID) == ids.end())
            EditRiverModel().m_aRiverPlots.edit()[a].push_back(riverID);
    }
    if (b >= 0 && b < size) {
        const auto& ids = EditRiverModel().m_aRiverPlots.get()[b];
        if (std::find(ids.begin(), ids.end(), riverID) == ids.end())
            EditRiverModel().m_aRiverPlots.edit()[b].push_back(riverID);
    }
}

// Linux XP2 RVA 0x2de6fa0
void Manager::RemoveRiverEdge(int a, int b, int riverID) {
    auto* river = EditRiverModel().EditRiverByID(riverID);
    if (!river || !river->RemoveEdge(a, b)) return;
    if (!river->ValidatePlotInRiver(a) && EditRiverModel().m_aRiverPlots.get().IsAllocated(a)) {
        auto& ids = EditRiverModel().m_aRiverPlots.edit()[a];
        auto it = std::find(ids.begin(), ids.end(), riverID);
        if (it != ids.end()) ids.erase(it);
    }
    if (!river->ValidatePlotInRiver(b) && EditRiverModel().m_aRiverPlots.get().IsAllocated(b)) {
        auto& ids = EditRiverModel().m_aRiverPlots.edit()[b];
        auto it = std::find(ids.begin(), ids.end(), riverID);
        if (it != ids.end()) ids.erase(it);
    }
}

// Linux XP2 RVA 0x2de66e0
bool Manager::Write(Serialization::OStream& out) const {
    out << GameCore::Map::River::RiverManager_CurrentVersion;
    out << GetRiverModel().m_NextRiverID;
    out << static_cast<unsigned>(GetRiverModel().m_aRivers.size());
    for (const auto* river : GetRiverModel().m_aRivers) out << *river;
    out << GetRiverModel().m_aRiverPlots;
    out << GetRiverModel().m_aRiverFloodPlains;
    return true;
}

} // namespace GameCore::Map::River


namespace GameCore::Map::River {

// Linux XP2 RVA 0x2a3e2e0
bool Manager::HasDistrictOnFloodplain(GameCore::DistrictTypes eDistrict,
                                      GameCore::NamedRiverTypes eRiver,
                                      bool bMustBeCompleted,
                                      GameCore::PlayerTypes eFilterByPlayer,
                                      GameCore::PlayerTypes & eOwningPlayer) const {
    return GetRiverModel().GameCore::Map::River::RiverDataModel::HasDistrictOnFloodplain(
        eDistrict, eRiver, bMustBeCompleted, eFilterByPlayer, eOwningPlayer);
}

// Linux XP2 RVA 0x2de6290
void Manager::RegisterComponent(const char * pszComponentID,
                                GameCore::Map::CreateComponentFunc kFunc) {
    ms_uiComponentIndex = GameCore::Map::EditInstance().RegisterComponent(pszComponentID, kFunc);
}

// Linux XP2 RVA 0x2de6380
Manager::Manager(GameCore::Map::IInstance * pkParent)
    : GameCore::Map::Component::IInstance(pkParent),
      m_syncArchive(*this, AutoVariableString("River::Manager"),
                    AutoVariable::GetSyncManager()),
      m_kValues(m_syncArchive) {}

// Linux XP2 RVA 0x2de91a0
GameCore::DistrictTypes Manager::GetFloodPreventionDistrict() const {
    const auto & districts = GameCore::Definitions::GetDistrictDefinitions();
    const auto & districtsXP2 = GameCore::Definitions::GetDistrict_XP2Definitions();
    for (auto * const & kXP2District : districtsXP2) {
        if (!kXP2District->IsPreventsFloods()) continue;
        const auto * pkDistrictInfo = districts.Find(kXP2District->GetDistrictTypeHash());
        if (pkDistrictInfo) return static_cast<GameCore::DistrictTypes>(pkDistrictInfo->GetCollectionIndex());
    }
    return GameCore::DistrictTypes{-1};
}

// Linux XP2 RVA 0x2de9220
GameCore::BuildingTypes Manager::GetFloodPreventionBuilding() const {
    const auto & buildings = GameCore::Definitions::GetBuildingDefinitions();
    const auto & buildingsXP2 = GameCore::Definitions::GetBuilding_XP2Definitions();
    for (auto * const & kXP2Building : buildingsXP2) {
        if (!kXP2Building->IsPreventsFloods()) continue;
        const auto * pkBuildingInfo = buildings.Find(kXP2Building->GetBuildingTypeHash());
        if (pkBuildingInfo) return static_cast<GameCore::BuildingTypes>(pkBuildingInfo->GetCollectionIndex());
    }
    return GameCore::BuildingTypes{-1};
}

// Linux XP2 RVA 0x2de92a0
void Manager::MarkFlooded(GameCore::NamedRiverTypes eRiver, int iSeverity, int iTurn,
                          bool bMitigated) {
    auto & aRivers = EditRiverModel().m_aRivers;
    for (auto * pkRiver : aRivers) {
        if (pkRiver->m_eRiver != eRiver) continue;
        GameCore::Map::River::Flood kFlood;
        kFlood.m_eSeverity = static_cast<GameCore::RandomEventSeverityTypes>(iSeverity);
        kFlood.m_iTurn = iTurn;
        kFlood.m_iDuration = 1;
        kFlood.m_bMitigated = bMitigated;
        pkRiver->SetFlooded(kFlood);
    }
}

// Linux XP2 RVA 0x2de95e0
void Manager::DamageAllStructures(GameCore::NamedRiverTypes eRiver) {
    auto & kRandEvts = GameCore::Game::RandomEvents::Edit();
    const auto * pkRiver = GetRiver(eRiver);
    const auto & aPlots = pkRiver->m_aFloodplainIndices;
    auto itr = aPlots.begin();
    const auto end = aPlots.end();
    while (itr != end) {
        const int iPlotIndex = *itr;
        auto * pkPlot = GameCore::Context::Globals::EditMap()->EditPlot(iPlotIndex);
        if (pkPlot->GetDistrictType() != GameCore::DistrictTypes{-1})
            kRandEvts.PillageDistrict(iPlotIndex);
        if (pkPlot->GetImprovementType() != GameCore::ImprovementTypes{-1})
            kRandEvts.PillageImprovement(iPlotIndex);
        ++itr;
    }
}

// Linux XP2 RVA 0x2de9690
bool Manager::IsFloodplainRevealed(GameCore::NamedRiverTypes eRiver,
                                   GameCore::PlayerTypes ePlayer) const {
    const GameCore::Player::Instance & kPlayer = GameCore::Context::Globals::GetPlayer(ePlayer);
    const GameCore::Map::River::Instance * pkRiver = GetRiver(eRiver);
    if (!pkRiver) return false;
    const auto & floodplains = pkRiver->m_aFloodplainIndices;
    auto itr = floodplains.begin();
    const auto end = floodplains.end();
    bool bReturnValue = false;
    while (itr != end) {
        const int iPlotIndex = *itr;
        if (kPlayer.GetVisibility().IsRevealed(static_cast<uint>(iPlotIndex))) {
            bReturnValue = true;
            break;
        }
        ++itr;
    }
    return bReturnValue;
}

// Linux XP2 RVA 0x2de9720
GameCore::FeatureTypes Manager::HasFloodplainFeature(int iPlotIndex) const {
    const GameCore::Map::Instance & kMap = GameCore::Map::GetInstance();
    const GameCore::Map::Plot::Instance * pkPlot = kMap.GetPlot(iPlotIndex);
    if (pkPlot) {
        GameCore::FeatureTypes eFeature = pkPlot->GetFeatureType();
        if (eFeature != GameCore::FeatureTypes{-1}) {
            const uint uiFeatureHash = GameCore::Types::GetHash(eFeature);
            const auto * pkFloodplainInfo =
                GameCore::Definitions::GetFeature_FloodplainDefinitions().Find(uiFeatureHash);
            if (pkFloodplainInfo) return eFeature;
        }
    }
    return GameCore::FeatureTypes{-1};
}

} // namespace GameCore::Map::River


namespace GameCore::Map::River {

// Linux XP2 RVA 0x2de6450
bool Manager::Read(Serialization::IStream & loadFrom, uint uiBlockSize) {
    bool bSuccess = true;
    uint uiRiverCount;
    int iVersion;
    loadFrom >> iVersion;
    if (iVersion >= 4) {
        loadFrom >> EditRiverModel().m_NextRiverID;
    } else {
        EditRiverModel().m_NextRiverID = 0;
    }

    loadFrom >> uiRiverCount;
    while (uiRiverCount--) {
        Instance * pkRiver = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.cpp",
            0x454, 0x33, 0) Instance();
        loadFrom >> *pkRiver;
        EditRiverModel().m_aRivers.push_back(pkRiver);
    }

    Serialization::ReadVersioned(loadFrom, EditRiverModel().m_aRiverPlots, iVersion, 3,
                                 EditRiverModel().m_aRiverPlots);
    Serialization::ReadVersioned(loadFrom, EditRiverModel().m_aRiverFloodPlains, iVersion, 3,
                                 EditRiverModel().m_aRiverFloodPlains);
    if (EditRiverModel().m_NextRiverID == 0) {
        GameCore::Map::River::RiverID kLargestID = 0;
        for (auto * pkRiver : EditRiverModel().m_aRivers) {
            if (pkRiver->GetID() > kLargestID) kLargestID = pkRiver->GetID();
        }
        EditRiverModel().m_NextRiverID = kLargestID + 1;
    }
    (void)uiBlockSize;
    return bSuccess;
}

// Linux XP2 RVA 0x2de6920
Instance * Manager::AddRiver(int iRiverID) {
    InitializeModel();
    auto & kModel = EditRiverModel();
    Instance * pkRiver = EditRiverByID(iRiverID);
    if (pkRiver) return pkRiver;
    if (kModel.m_NextRiverID.get() <= iRiverID) kModel.m_NextRiverID = iRiverID + 1;
    pkRiver = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.cpp",
        0x4c6, 0x33, 0) Instance();
    kModel.m_aRivers.push_back(pkRiver);
    pkRiver->m_uiDiscoveringCivHash = 0;
    pkRiver->m_eRiver = static_cast<GameCore::NamedRiverTypes>(-1);
    pkRiver->m_szCustomName = "";
    pkRiver->m_iRiverID = iRiverID;
    return pkRiver;
}

// Linux XP2 RVA 0x2de6a80
bool Manager::RemoveRiver(int iRiverID) {
    auto & kModel = EditRiverModel();
    Instance * pkRiver = EditRiverByID(iRiverID);
    if (!pkRiver) return false;
    const auto & kPlots = pkRiver->GetPlots();
    for (int iPlotIndex : kPlots) {
        if (EditRiverModel().m_aRiverPlots.get().IsAllocated(iPlotIndex)) {
            auto & kRiverIDs = EditRiverModel().m_aRiverPlots.edit()[iPlotIndex];
            auto itr = kRiverIDs.begin();
            const auto end = kRiverIDs.end();
            while (itr != end && *itr != iRiverID) ++itr;
            if (itr != kRiverIDs.end()) kRiverIDs.erase(itr);
        }
    }
    auto & aRivers = kModel.m_aRivers;
    auto it = aRivers.begin();
    while (it != aRivers.end()) {
        Instance * pkCurrentRiver = *it;
        if (pkCurrentRiver->m_iRiverID == iRiverID) {
            delete pkCurrentRiver;
            aRivers.erase(it);
            break;
        }
        ++it;
    }
    return true;
}

// Linux XP2 RVA 0x2de7260
GameCore::NamedRiverTypes Manager::ChooseRiverName(GameCore::CivilizationTypes eDiscoveringCiv) {
    GameCore::NamedRiverTypes eReturnValue;
    GameCore::Utilities::WeightedVector<GameCore::NamedRiverTypes, 1> aRiverCandidates;
    const GameCore::Definition::NamedRiverCollection & kRivers =
        GameCore::Definitions::GetNamedRiverDefinitions();
    const GameCore::Definition::NamedRiverCivilizationCollection & kRiverCivs =
        GameCore::Definitions::GetNamedRiverCivilizationDefinitions();
    for (auto * const & kRecord : kRiverCivs) {
        const GameCore::Definition::Civilization * civDefinition =
            GameCore::Definitions::GetCivilizationDefinitions().Find(kRecord->GetCivilizationType());
        if (civDefinition && civDefinition->GetCivilizationTypeHash() ==
                                 static_cast<uint>(eDiscoveringCiv)) {
            if (kRecord->GetNamedRiverReference()) {
                const GameCore::NamedRiverTypes eCandidate =
                    static_cast<GameCore::NamedRiverTypes>(
                        kRecord->GetNamedRiverReference()->GetCollectionIndex());
                if (!IsRiverInGame(eCandidate)) aRiverCandidates.push_back(eCandidate, 1);
            }
        }
    }
    if (aRiverCandidates.size() == 0) {
        GameCore::Player::Manager & playerManager =
            GameCore::Context::Globals::GetGame()->GetPlayerManager();
        const eastl::fixed_vector<GameCore::Player::Instance *, 64, true,
                                  eastl::allocator> & wasEverAliveCivilizations =
            playerManager.GetWasEverAliveMajors();
        for (auto * const & kRecord : kRivers) {
            const GameCore::NamedRiverTypes eCandidate =
                static_cast<GameCore::NamedRiverTypes>(kRecord->GetCollectionIndex());
            if (!IsRiverInGame(eCandidate)) {
                const GameCore::Definition::DefinitionReferenceCollection<
                    GameCore::Definition::Civilization> & kCivs = kRecord->GetRiverCivilizations();
                bool bUsable = true;
                for (const auto * kCiv : kCivs) {
                    const GameCore::Definition::Civilization * civDefinition =
                        GameCore::Definitions::GetCivilizationDefinitions().Find(
                            kCiv->GetCivilizationType());
                    if (civDefinition && civDefinition->GetCivilizationTypeHash() !=
                                             static_cast<uint>(eDiscoveringCiv)) {
                        for (GameCore::Player::Instance * const & aliveCiv : wasEverAliveCivilizations) {
                            if (static_cast<uint>(aliveCiv->GetCivilizationType()) ==
                                civDefinition->GetCivilizationTypeHash()) {
                                bUsable = false;
                                break;
                            }
                        }
                    }
                    if (!bUsable) break;
                }
                if (bUsable) aRiverCandidates.push_back(eCandidate, 1);
            }
        }
    }
    if (aRiverCandidates.size() > 0) {
        GameCore::Random::RandomNumberDelegate fcn = fastdelegate::MakeDelegate(
            GameCore::Context::Globals::GetGame(), &GameCore::Game::Instance::GetRandNum);
        eReturnValue = aRiverCandidates.ChooseAtRandom(&fcn, "Random River");
    } else {
        eReturnValue = static_cast<GameCore::NamedRiverTypes>(-1);
    }
    return eReturnValue;
}

} // namespace GameCore::Map::River


namespace GameCore::Map::River {

// Linux XP2 RVA 0x2de7960
GameCore::FeatureTypes Manager::GetValidFloodplain(int iPlotIndex) const {
    const GameCore::Map::Instance & kMap = GameCore::Map::GetInstance();
    const GameCore::Map::Terrain::Builder & kTerrainBuilder = kMap.GetTerrainBuilder();
    const GameCore::Definition::FeatureCollection & kFeatureDefs =
        GameCore::Definitions::GetFeatureDefinitions();
    for (GameCore::Definition::Feature * const & kFeature : kFeatureDefs) {
        const GameCore::FeatureTypes eFeature =
            static_cast<GameCore::FeatureTypes>(kFeature->GetCollectionIndex());
        const auto * pkFloodplainInfo =
            GameCore::Definitions::GetFeature_FloodplainDefinitions().Find(
                kFeature->GetFeatureTypeHash());
        if (!pkFloodplainInfo) continue;
        const GameCore::Map::Plot::Instance * pkPlot = kMap.GetPlot(iPlotIndex);
        if (pkPlot && (pkPlot->GetFeatureType() == eFeature ||
                       kTerrainBuilder.CanHaveFeature(pkPlot, eFeature)))
            return eFeature;
    }
    return GameCore::FeatureTypes{-1};
}

// Linux XP2 RVA 0x2de7750
GameCore::Map::River::PlotIndexVector Manager::GenerateOneFloodplain(
    const GameCore::Map::River::Instance & river, bool bRiversStartInland,
    int iMinSize, int iMaxSize) {
    GameCore::Map::River::PlotIndexVector aReturnPlotIndices;
    const GameCore::Map::River::PlotIndexVector & aRiverPlots = river.m_aPlotIndices;
    GameCore::Map::River::PlotIndexVector aIndicesStartingAtMouth;
    if (bRiversStartInland) {
        auto itr = aRiverPlots.rbegin();
        const auto end = aRiverPlots.rend();
        while (itr != end) {
            aIndicesStartingAtMouth.push_back(*itr);
            ++itr;
        }
    } else {
        auto itr = aRiverPlots.begin();
        const auto end = aRiverPlots.end();
        while (itr != end) {
            aIndicesStartingAtMouth.push_back(*itr);
            ++itr;
        }
    }

    GameCore::Map::River::PlotIndexVector aCurrentFloodplainHexes;
    auto itr = aIndicesStartingAtMouth.begin();
    const auto end = aIndicesStartingAtMouth.end();
    while (itr != end) {
        const int iPlotIndex = *itr;
        GameCore::FeatureTypes eFeature = GetValidFloodplain(iPlotIndex);
        if (eFeature != GameCore::FeatureTypes{-1}) {
            aCurrentFloodplainHexes.push_back(iPlotIndex);
            if (static_cast<int>(aCurrentFloodplainHexes.size()) >= iMaxSize) break;
        } else {
            if (static_cast<int>(aCurrentFloodplainHexes.size()) >= iMinSize) break;
            aCurrentFloodplainHexes.clear();
        }
        ++itr;
    }
    if (static_cast<int>(aCurrentFloodplainHexes.size()) >= iMinSize) {
        auto current = aCurrentFloodplainHexes.begin();
        const auto currentEnd = aCurrentFloodplainHexes.end();
        while (current != currentEnd) {
            aReturnPlotIndices.push_back(*current);
            ++current;
        }
    }
    return aReturnPlotIndices;
}

// Linux XP2 RVA 0x2de7b70
bool Manager::FindFloodplain(const GameCore::Map::River::Instance & river,
                             GameCore::Map::River::PlotIndexVector & aReturnPlotIndices) {
    aReturnPlotIndices.clear();
    int iBreakCount = 0;
    GameCore::Map::River::PlotIndexVector::const_reverse_iterator itr =
        river.m_aPlotIndices.rbegin();
    while (itr != river.m_aPlotIndices.rend()) {
        const int iPlotIndex = *itr;
        GameCore::FeatureTypes eFeature = HasFloodplainFeature(iPlotIndex);
        if (eFeature != GameCore::FeatureTypes{-1}) {
            aReturnPlotIndices.push_back(*itr);
            iBreakCount = 0;
        } else {
            ++iBreakCount;
            if (iBreakCount > 1) {
                if (aReturnPlotIndices.size() > 2) break;
                aReturnPlotIndices.clear();
            }
        }
        ++itr;
    }
    return !aReturnPlotIndices.empty();
}

// Linux XP2 RVA 0x2de7a40
void Manager::RestoreFloodplains() {
    GameCore::Map::River::RiverDataModel & kRiverModel = EditRiverModel();
    auto & aRivers = kRiverModel.m_aRivers;
    for (auto * pkRiver : aRivers) {
        if (FindFloodplain(*pkRiver, pkRiver->m_aFloodplainIndices)) {
            if (pkRiver->m_aFloodplainIndices.size() > 32)
                pkRiver->m_aFloodplainIndices.resize(32);
            for (int iPlotIndex : pkRiver->m_aFloodplainIndices) {
                if (iPlotIndex < 0 || iPlotIndex >= static_cast<int>(
                        EditRiverModel().m_aRiverFloodPlains.get().Size()))
                    continue;
                kRiverModel.m_aRiverFloodPlains.edit()[iPlotIndex].push_back(pkRiver->GetID());
            }
        }
        pkRiver->StoreRiverFloodingData();
    }
}

// Linux XP2 RVA 0x2de7540
void Manager::GenerateFloodplains(bool bRiversStartInland, int iMinSize, int iMaxSize,
                                  GameCore::Map::River::PlotIndexVector * pkOutput) {
    GameCore::Map::Terrain::Builder & kTerrainBuilder =
        GameCore::Context::Globals::EditMap()->GetTerrainBuilder();
    if (pkOutput) pkOutput->clear();
    auto & aRivers = EditRiverModel().m_aRivers;
    for (auto * pkRiver : aRivers) {
        eastl::vector<int> aFloodPlainHexes =
            GenerateOneFloodplain(*pkRiver, bRiversStartInland, iMinSize, iMaxSize);
        for (int iPlotIndex : aFloodPlainHexes) {
            GameCore::Map::Plot::Instance * pkPlot = GameCore::Map::Edit().EditPlot(iPlotIndex);
            GameCore::FeatureTypes eFloodplain = GetValidFloodplain(iPlotIndex);
            if (pkPlot) kTerrainBuilder.SetFeatureType(
                pkPlot, eFloodplain, static_cast<GameCore::DirectionTypes>(-1));
            pkRiver->m_aFloodplainIndices.push_back(iPlotIndex);
            if (iPlotIndex >= 0 &&
                iPlotIndex < EditRiverModel().m_aRiverFloodPlains.get().Size()) {
                EditRiverModel().m_aRiverFloodPlains.edit()[iPlotIndex].push_back(pkRiver->GetID());
            }
            if (pkOutput) pkOutput->push_back(iPlotIndex);
        }
        pkRiver->StoreRiverFloodingData();
    }
}

} // namespace GameCore::Map::River


namespace GameCore::Map::River {

// Linux XP2 RVA 0x2de7c60
int Manager::PopulatePossibleEvents(
    GameCore::RealismSettingTypes eRealism, GameCore::RandomEventTypes eEvent,
    float fOccurrences, GameCore::Game::PossibleEventList * pkEventList,
    GameCore::Utilities::WeightedVector<int, 1> * pkWeightedList,
    int & iClimateIncreasedWeight) {
    int iWeightAllocated = 0;
    int iGameTurn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
    const auto & pRandomEvents = GameCore::Definitions::GetRandomEventDefinitions();
    const auto * pkEvent = pRandomEvents.Find(static_cast<unsigned>(eEvent));
    if (pkEvent) {
        int iSeverity = pkEvent->GetSeverity();
        auto & aRivers = EditRiverModel().m_aRivers;
        auto itr = aRivers.begin();
        const auto end = aRivers.end();
        if (itr != end) {
            const int iOccurrences = static_cast<int>(fOccurrences * 10.0f);
            for (; itr != end; ++itr) {
                const auto * pkRiver = *itr;
                if (!pkRiver->IsFloodable()) continue;
                int iPreviousOccurrences = pkRiver->GetFloods(
                    static_cast<GameCore::RandomEventSeverityTypes>(iSeverity));
                int iFirstTimeOccurrenceBoost =
                    GameCore::Context::Globals::GetParameters()->
                        RANDOM_EVENT_FIRST_TIME_OCCURRENCE_BOOST();
                GameCore::Game::PossibleEvent kNewEvent;
                kNewEvent.m_eRandomEvent = eEvent;
                kNewEvent.m_eRiver = pkRiver->m_eRiver;
                kNewEvent.m_eVolcano = GameCore::NamedVolcanoTypes(-1);
                kNewEvent.m_eNaturalWonderVolcano = GameCore::FeatureTypes(-1);
                kNewEvent.m_eSeverity =
                    static_cast<GameCore::RandomEventSeverityTypes>(iSeverity);
                pkEventList->push_back(kNewEvent);
                int iWeight = (iPreviousOccurrences > 0 ? 100 :
                               iFirstTimeOccurrenceBoost + 100) * iOccurrences / 100;
                const float fWeight = static_cast<float>(iWeight);
                int iThisClimateBoost = static_cast<int>(
                    static_cast<float>(pkEvent->GetChanceIncreasePerDegree()) * fWeight *
                    GameCore::Game::Climate::Manager::Get().GetTemperatureChange());
                iThisClimateBoost /= 100;
                iWeight += iThisClimateBoost;
                GameCore::Game::PossibleEvent * pkMostRecentEvent = &pkEventList->back();
                const int iEventIndex = static_cast<int>(pkEventList->size()) - 1;
                pkWeightedList->push_back(iEventIndex, iWeight);
                iWeightAllocated += iWeight;
                iClimateIncreasedWeight += iThisClimateBoost;
            }
        }
    }
    (void)eRealism;
    (void)iGameTurn;
    return iWeightAllocated;
}

// Linux XP2 RVA 0x2de7e60
void Manager::TriggerEvent(GameCore::Game::PossibleEvent & kEvent,
                           GameCore::Game::HistoricalEvent & kThisTurnEvent) {
    GameCore::PlayerTypes eMitigatingPlayer = GameCore::PlayerTypes{-1};
    int iTilesDamaged = 0;
    int iPopLost = 0;
    int iFertilityAdded = 0;
    int iUnitsLost = 0;
    const bool bMitigated = FloodRiver(kEvent.m_eRiver, kEvent.m_eRandomEvent,
                                       eMitigatingPlayer, iTilesDamaged, iPopLost,
                                       iUnitsLost);
    const auto & kClimateManager = GameCore::Game::Climate::Manager::Get();
    if (!kClimateManager.GetClimateModel().HaltFloodFertility())
        SpreadYields(kEvent.m_eRiver, kEvent.m_eRandomEvent, bMitigated, iFertilityAdded);
    SendNotification(kEvent.m_eRiver, kEvent.m_eRandomEvent, eMitigatingPlayer !=
                     GameCore::PlayerTypes{-1}, iTilesDamaged, iPopLost,
                     iUnitsLost, iFertilityAdded);
    const auto * kRiver = GetRiver(kEvent.m_eRiver);
    const int iPlotIndex = kRiver->GetFloodplains()[0];
    kThisTurnEvent.m_iStartPlot = iPlotIndex;
    kThisTurnEvent.m_iCurrentPlot = iPlotIndex;
    kThisTurnEvent.m_eCurrentDirection = static_cast<GameCore::DirectionTypes>(-1);
    kThisTurnEvent.m_iTilesDamaged += iTilesDamaged;
    kThisTurnEvent.m_iPopLost += iPopLost;
    kThisTurnEvent.m_iUnitsLost += iUnitsLost;
    kThisTurnEvent.m_iFertilityAdded += iFertilityAdded;
    {
        Localization::String szRiverName = GetRiverName(kEvent.m_eRiver);
        kThisTurnEvent.m_szName = szRiverName.toUTF8();
    }
    if (eMitigatingPlayer != GameCore::PlayerTypes{-1}) {
        GameCore::Game::Instance * pkGame = GameCore::Context::Globals::EditGame();
        if (pkGame) {
            pkGame->GetSignals().OnRiverFloodMitigated.Dispatch(
                eMitigatingPlayer, kEvent.m_eRiver, kEvent.m_eRandomEvent);
        }
    }
}

// Linux XP2 RVA 0x2de8010
bool Manager::FloodRiver(GameCore::NamedRiverTypes eRiver,
                         GameCore::RandomEventTypes eEvent,
                         GameCore::PlayerTypes & eMitigatingPlayer,
                         int & iTilesDamaged, int & iPopLost, int & iUnitsLost) {
    auto & kRandEvts = GameCore::Game::RandomEvents::Edit();
    const auto & pRandomEvents = GameCore::Definitions::GetRandomEventDefinitions();
    const auto * pEvent = pRandomEvents.Find(static_cast<unsigned>(eEvent));
    const auto * pkRiver = GetRiver(eRiver);
    GameCore::PlotCoord kLocation = GetFloodplainLocation(eRiver);
    int gameTurn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
    if (!pEvent || !pkRiver) return false;

    GameCore::DistrictTypes eFloodPreventionDistrict = GetFloodPreventionDistrict();
    GameCore::BuildingTypes eFloodPreventionBuilding = GetFloodPreventionBuilding();
    bool bMitigated = false;
    if (eFloodPreventionDistrict != GameCore::DistrictTypes{-1}) {
        bMitigated = HasDistrictOnFloodplain(eFloodPreventionDistrict, eRiver, true,
                                             GameCore::PlayerTypes{-1}, eMitigatingPlayer);
    }
    if (!bMitigated && eFloodPreventionBuilding != GameCore::BuildingTypes{-1}) {
        bMitigated = HasWonderOnFloodplain(eFloodPreventionBuilding, eRiver, true,
                                           GameCore::PlayerTypes{-1}, eMitigatingPlayer);
    }
    int iSeverity = pEvent->GetSeverity();
    MarkFlooded(eRiver, iSeverity, gameTurn, bMitigated);
    GameCore::Reporting::Event::Send(
        GameCore::Reporting::Event::Type(0xe869c8ffu, static_cast<unsigned>(eEvent)),
        GameCore::Reporting::Value(0x8c468e3cu, kLocation),
        GameCore::Reporting::Value(0x5a38d38cu, pEvent->GetSeverity()),
        GameCore::Reporting::Value(0x892b274au, static_cast<int>(bMitigated)));
    if (bMitigated) return true;

    const auto & pEventDamages = pEvent->GetDamageCollection();
    GameCore::Game::PlayerRandomDamageArray allDamageDealt;
    bool bAvoidRandomEventNotification = false;
    for (const auto * kDamage : pEventDamages) {
        int iPercentChance = kDamage->GetPercentage();
        const auto & aPlots = pkRiver->m_aFloodplainIndices;
        for (int iPlotIndex : aPlots) {
            if (AvoidsRandomEvent(iPlotIndex, eEvent)) {
                if (!bAvoidRandomEventNotification) {
                    AvoidsRandomEventNotification(iPlotIndex, eEvent);
                    bAvoidRandomEventNotification = true;
                }
                continue;
            }
            int iDiceRoll = GameCore::Context::Globals::GetGame()->GetRandNum(
                100, "Pillage Improvement Chance");
            if (iPercentChance > iDiceRoll)
                kRandEvts.DealEventDamage(kDamage->GetCollectionIndex(), iPlotIndex,
                                          allDamageDealt);
        }
    }
    allDamageDealt.SendSignal(eEvent);
    const auto & alivePlayers = GameCore::Player::Manager::GetInstance().GetAliveIDs();
    for (GameCore::PlayerTypes ePlayer : alivePlayers) {
        iTilesDamaged += allDamageDealt.GetAffectedTilesCount(ePlayer);
        iPopLost += allDamageDealt.GetKilledPopCount(ePlayer);
        iUnitsLost += allDamageDealt.GetKilledUnitsCount(ePlayer);
    }
    return false;
}

// Linux XP2 RVA 0x2de8410
void Manager::SpreadYields(GameCore::NamedRiverTypes eRiver,
                           GameCore::RandomEventTypes eEvent, bool bMitigated,
                           int & iFertilityAdded) {
    const auto & pRandomEvents = GameCore::Definitions::GetRandomEventDefinitions();
    const auto * pEvent = pRandomEvents.Find(static_cast<unsigned>(eEvent));
    const auto * pkRiver = GetRiver(eRiver);
    if (!pEvent || !pkRiver) return;
    const auto & pEventYields = pEvent->GetYieldCollection();
    for (const auto * kYield : pEventYields) {
        int iPercentChance = kYield->GetPercentage();
        if (bMitigated) {
            const int iReduction = pEvent->GetMitigatedYieldReduction();
            iPercentChance = (iPercentChance * (100 - iReduction)) / 100;
        }
        const auto * pYieldRef = GameCore::Definitions::GetYieldDefinitions().Find(
            kYield->GetYieldTypeHash());
        if (!pYieldRef) continue;
        GameCore::YieldTypes eYield =
            static_cast<GameCore::YieldTypes>(pYieldRef->GetCollectionIndex());
        const auto * pFeatureRef = GameCore::Definitions::GetFeatureDefinitions().Find(
            kYield->GetFeatureTypeHash());
        if (!pFeatureRef) continue;
        GameCore::FeatureTypes eResultingFeature =
            static_cast<GameCore::FeatureTypes>(pFeatureRef->GetCollectionIndex());
        for (int iPlotIndex : pkRiver->m_aFloodplainIndices) {
            int iDiceRoll = GameCore::Context::Globals::GetGame()->GetRandNum(
                100, "Boosted Yield Chance");
            if (iPercentChance <= iDiceRoll) continue;
            GameCore::Map::Plot::Instance * pkPlot =
                GameCore::Context::Globals::EditMap()->EditPlot(iPlotIndex);
            if (pkPlot->GetFeatureType() != eResultingFeature) continue;
            GameCore::Map::Feature::Manager::Edit().AddPlotYield(iPlotIndex, eYield, 1);
            ++iFertilityAdded;
        }
    }
}

// Linux XP2 RVA 0x2de9340
void Manager::AvoidsRandomEventNotification(int iPlotIndex,
                                            GameCore::RandomEventTypes eEvent) {
    const auto & pRandomEvents = GameCore::Definitions::GetRandomEventDefinitions();
    const auto * pEvent = pRandomEvents.Find(static_cast<unsigned>(eEvent));
    if (!pEvent) return;
    int gameTurn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
    const GameCore::Map::Plot::Instance * pkPlot =
        GameCore::Context::Globals::GetMap()->GetPlot(iPlotIndex);
    if (!pkPlot) return;
    GameCore::PlotCoord kLocation = pkPlot->GetLocation();
    for (GameCore::Player::Instance * const & kPlayer :
         GameCore::Player::Manager::GetInstance().GetAliveMajors()) {
        if (kPlayer->GetID() != pkPlot->GetOwner()) continue;
        if (!kPlayer->GetAvoidedRandomEvents(eEvent)) continue;
        Localization::String szMessage;
        Localization::String szSummary;
        szMessage = static_cast<const Localization::String &>(
            Localization::Lookup("LOC_NOTIFICATION_EVENT_AVOIDED_MESSAGE"));
        szSummary = static_cast<const Localization::String &>(
            Localization::Lookup("LOC_NOTIFICATION_EVENT_AVOIDED_SUMMARY"));
        szSummary << pEvent->GetName();
        const auto & kGameConfig =
            GameCore::Context::Globals::GetContext()->GetConfiguration();
        szSummary << kGameConfig.GetPlayerConfiguration(static_cast<uint>(kPlayer->GetID()))
                         .GetCivilizationShortDescription();
        for (GameCore::Player::Instance * const & pkPlayer :
             GameCore::Player::Manager::GetInstance().GetAliveMajors()) {
            if (pkPlayer->GetVisibility().IsRevealed(kLocation))
                GameCore::Reporting::Notification::Send(
                    pkPlayer->GetID(), GameCore::Reporting::Notification::Type(0x2dbbe750u),
                    kLocation, szMessage, szSummary);
        }
    }
    (void)gameTurn;
}

// Linux XP2 RVA 0x2de8600
void Manager::SendNotification(GameCore::NamedRiverTypes eRiver,
                               GameCore::RandomEventTypes eEvent, bool bMitigated,
                               int iTilesDamaged, int iPopLost, int iUnitsLost,
                               int iFertilityAdded) {
    const auto & pRandomEvents = GameCore::Definitions::GetRandomEventDefinitions();
    const auto * pEvent = pRandomEvents.Find(static_cast<unsigned>(eEvent));
    const auto * pkRiver = GetRiver(eRiver);
    GameCore::PlotCoord kLocation = GetFloodplainLocation(eRiver);
    int gameTurn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
    if (!pEvent || !pkRiver) return;
    Localization::String szMessage;
    Localization::String szSummary;
    if (bMitigated) {
        GameCore::DistrictTypes eFloodPreventionDistrict = GetFloodPreventionDistrict();
        GameCore::BuildingTypes eFloodPreventionBuilding = GetFloodPreventionBuilding();
        GameCore::PlayerTypes eOwningPlayer = GameCore::PlayerTypes{-1};
        if (eFloodPreventionDistrict != GameCore::DistrictTypes{-1} &&
            HasDistrictOnFloodplain(eFloodPreventionDistrict, eRiver, true,
                                    GameCore::PlayerTypes{-1}, eOwningPlayer)) {
            const GameCore::Definition::District * pDistrictInfo =
                GameCore::Definitions::GetDistrictDefinitions().Find(
                static_cast<unsigned>(eFloodPreventionDistrict));
            szMessage = static_cast<const Localization::String &>(Localization::Lookup(
                "LOC_NOTIFICATION_RIVER_FLOOD_MITIGATED_MESSAGE"));
            szSummary = static_cast<const Localization::String &>(Localization::Lookup(
                "LOC_NOTIFICATION_RIVER_FLOOD_MITIGATED_SUMMARY"));
            szSummary << GetRiverName(eRiver);
            szSummary << pDistrictInfo->GetName();
            szSummary << iFertilityAdded;
            for (GameCore::Player::Instance * const & kPlayer :
                 GameCore::Player::Manager::GetInstance().GetAliveMajors()) {
                if (IsFloodplainRevealed(eRiver, kPlayer->GetID()))
                    GameCore::Reporting::Notification::Send(
                        kPlayer->GetID(), GameCore::Reporting::Notification::Type(0x2dbbe750u),
                        kLocation, szMessage, szSummary);
            }
        } else if (eFloodPreventionBuilding != GameCore::BuildingTypes{-1} &&
                   HasWonderOnFloodplain(eFloodPreventionBuilding, eRiver, true,
                                         GameCore::PlayerTypes{-1}, eOwningPlayer)) {
            const GameCore::Definition::Building * pBuildingInfo =
                GameCore::Definitions::GetBuildingDefinitions().Find(
                static_cast<unsigned>(eFloodPreventionBuilding));
            szMessage = static_cast<const Localization::String &>(Localization::Lookup(
                "LOC_NOTIFICATION_RIVER_FLOOD_MITIGATED_MESSAGE"));
            szSummary = static_cast<const Localization::String &>(Localization::Lookup(
                "LOC_NOTIFICATION_RIVER_FLOOD_MITIGATED_SUMMARY"));
            szSummary << GetRiverName(eRiver);
            szSummary << pBuildingInfo->GetName();
            szSummary << iFertilityAdded;
            for (GameCore::Player::Instance * const & kPlayer :
                 GameCore::Player::Manager::GetInstance().GetAliveMajors()) {
                if (IsFloodplainRevealed(eRiver, kPlayer->GetID()))
                    GameCore::Reporting::Notification::Send(
                        kPlayer->GetID(), GameCore::Reporting::Notification::Type(0x2dbbe750u),
                        kLocation, szMessage, szSummary);
            }
        }
    } else if (pEvent->GetSeverity() == 0) {
        szMessage = static_cast<const Localization::String &>(
            Localization::Lookup("LOC_NOTIFICATION_RIVER_FLOODS_SEV0_MESSAGE"));
        szSummary = static_cast<const Localization::String &>(
            Localization::Lookup("LOC_NOTIFICATION_RIVER_FLOODS_SEV0_SUMMARY"));
        szSummary << GetRiverName(eRiver);
        szSummary << iTilesDamaged;
        szSummary << iPopLost;
        szSummary << iUnitsLost;
        szSummary << iFertilityAdded;
        for (GameCore::Player::Instance * const & kPlayer :
             GameCore::Player::Manager::GetInstance().GetAliveMajors()) {
            if (IsFloodplainRevealed(eRiver, kPlayer->GetID()))
                GameCore::Reporting::Notification::Send(
                    kPlayer->GetID(), GameCore::Reporting::Notification::Type(0x25508c39u),
                    kLocation, szMessage, szSummary);
        }
    } else if (pEvent->GetSeverity() == 1) {
        szMessage = static_cast<const Localization::String &>(
            Localization::Lookup("LOC_NOTIFICATION_RIVER_FLOODS_SEV1_MESSAGE"));
        szSummary = static_cast<const Localization::String &>(
            Localization::Lookup("LOC_NOTIFICATION_RIVER_FLOODS_SEV1_SUMMARY"));
        szSummary << GetRiverName(eRiver);
        szSummary << iTilesDamaged;
        szSummary << iPopLost;
        szSummary << iUnitsLost;
        szSummary << iFertilityAdded;
        for (GameCore::Player::Instance * const & kPlayer :
             GameCore::Player::Manager::GetInstance().GetAliveMajors()) {
            if (IsFloodplainRevealed(eRiver, kPlayer->GetID()))
                GameCore::Reporting::Notification::Send(
                    kPlayer->GetID(), GameCore::Reporting::Notification::Type(0x5257bcafu),
                    kLocation, szMessage, szSummary);
        }
    } else if (pEvent->GetSeverity() == 2) {
        szMessage = static_cast<const Localization::String &>(
            Localization::Lookup("LOC_NOTIFICATION_RIVER_FLOODS_SEV2_MESSAGE"));
        szSummary = static_cast<const Localization::String &>(
            Localization::Lookup("LOC_NOTIFICATION_RIVER_FLOODS_SEV2_SUMMARY"));
        szSummary << GetRiverName(eRiver);
        szSummary << iTilesDamaged;
        szSummary << iPopLost;
        szSummary << iUnitsLost;
        szSummary << iFertilityAdded;
        for (GameCore::Player::Instance * const & kPlayer :
             GameCore::Player::Manager::GetInstance().GetAliveMajors()) {
            if (IsFloodplainRevealed(eRiver, kPlayer->GetID()))
                GameCore::Reporting::Notification::Send(
                    kPlayer->GetID(), GameCore::Reporting::Notification::Type(0xcb5eed15u),
                    kLocation, szMessage, szSummary);
        }
    }

    GameCore::Interfaces::ILogFile1 * log =
        GameCore::Context::Globals::GetLogging()->GetLogFile(0x139cb572u);
    if (log) {
        ::String::Basic logMessage;
        logMessage.Reserve(128);
        int iSeverity = pEvent->GetSeverity();
        if (bMitigated) {
            Localization::String szRiverName = GetRiverName(eRiver);
            logMessage.Format("%d, FLOOD MITIGATED, Severity=%d, %s, Floodplain at: (%d - %d)",
                              gameTurn, iSeverity, szRiverName.toUTF8(),
                              kLocation.x, kLocation.y);
        } else {
            Localization::String szRiverName = GetRiverName(eRiver);
            logMessage.Format("%d, FLOOD, Severity = %d, %s, Floodplain at: (%d - %d), Tiles Damaged = %d, Pop Lost = %d, Units Killed = %d, Fertility Added = %d",
                              gameTurn, iSeverity, szRiverName.toUTF8(),
                              kLocation.x, kLocation.y, iTilesDamaged, iPopLost,
                              iUnitsLost, iFertilityAdded);
        }
        log->Message(logMessage.c_str());
    }
}

} // namespace GameCore::Map::River
