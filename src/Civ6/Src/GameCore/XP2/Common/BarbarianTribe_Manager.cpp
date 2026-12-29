#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "au/Serialization/GameCore/Barbarian/CampLocation.cpp.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/BarbarianCampParameters.inl"
#include "Reconstruction/inc/c6elems.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe.parts/BarbarianTribe.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribeName.parts/BarbarianTribeName.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.parts/ParentPtr.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.parts/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorEraseRange.inl"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Area_Container.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Region_Container.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include <algorithm>
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.parts/RegionEvaluator.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/Core/Common/Game_IInstance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribeName.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Shared/Tag_Repository.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.parts/WeightedVector.inl"
#include "Reconstruction/src/ASL/StdLib/Lower_bound.inl"
#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.parts/Type.inl"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/inc/Platform/Functions.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/String/Base.inl"
#include "CivTech/Libs/String/Common/String_Base.h"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate2.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/MakeDelegate.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiScoutUse.h"
#include "au/GameCore/Barbarian/Manager.cpp.h"
#include "au/GameCore/Barbarian/CampLocation.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x282d290
OStream& operator<<(OStream& stream, const GameCore::Barbarian::CampLocation& value) {
    const int version = 1;
    stream << version;
    stream << value.GetPlotIndex();
    return stream;
}

// Linux XP2 RVA 0x282d2d0
IStream& operator>>(IStream& stream, GameCore::Barbarian::CampLocation& value) {
    int version;
    stream >> version;
    int index;
    stream >> index;
    value.SetPlotIndex(index);
    return stream;
}

} // namespace Serialization

#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableCopy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Reconstruction/inc/GameCore/Definitions/GetImprovementDefinitions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/Enum.inl"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "au/Serialization/GameCore/Barbarian/Manager.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x282d310
OStream& operator<<(OStream& stream, const GameCore::Barbarian::Manager& value) {
    const int version = 5;
    stream << version;
    const int playerId = value.m_player ? static_cast<int>(value.m_player->GetID()) : -1;
    stream << playerId;
    stream << value.m_desiredCamps;
    stream << value.m_numCamps;
    stream << value.m_totalCampsPlaced;
    EnumToStream(stream, value.m_priority.get());
    WriteIndexToHash(stream, static_cast<unsigned int>(value.m_campImprovement.get()),
                     GameCore::Definitions::GetImprovementDefinitions());
    stream << value.m_managingCampsDirectly;
    stream << value.m_allowedRaidOnPlayerTurn;
    stream << value.m_tribes;
    stream << value.m_aCampLocations;
    stream << value.m_kClansManager;
    return stream;
}

// Linux XP2 RVA 0x282d410
IStream& operator>>(IStream& stream, GameCore::Barbarian::Manager& value) {
    int version;
    stream >> version;
    int playerId;
    stream >> playerId;
    if (playerId != -1) {
        value.m_player = &GameCore::Player::Manager::GetInstance().GetPlayer(
            static_cast<GameCore::PlayerTypes>(playerId));
    }
    stream >> value.m_desiredCamps;
    stream >> value.m_numCamps;
    stream >> value.m_totalCampsPlaced;
    EnumFromStream(stream, value.m_priority.edit());
    value.m_campImprovement = static_cast<GameCore::ImprovementTypes>(
        ReadHashToIndex(stream, GameCore::Definitions::GetImprovementDefinitions()));
    ReadVersioned(stream, value.m_managingCampsDirectly, version, 2, false);
    value.m_allowedRaidOnPlayerTurn.edit().assign(64, 0);
    ReadVersioned(stream, value.m_allowedRaidOnPlayerTurn, version, 3,
                  value.m_allowedRaidOnPlayerTurn);
    stream >> value.m_tribes;
    ReadVersioned(stream, value.m_aCampLocations, version, 4, value.m_aCampLocations);
    ReadVersioned(stream, value.m_kClansManager, version, 5, value.m_kClansManager);
    if (value.m_player) {
        value.InitializeSignals();
        value.InitializeCampEvaluators();
    }
    return stream;
}

} // namespace Serialization

namespace GameCore::Barbarian {

uint Manager::ms_uiComponentIndex = ~0u;
uint Manager::ms_uiComponentID;

// Linux XP2 RVA 0x282ddc0
Manager* Manager::CreateComponent() {
    return new (Platform::GetMemBlockType(),
        C6_SRC_XP2_COMMON("BarbarianTribe_Manager.cpp"),
        0x8e, 0x33, 0) Manager();
}

// Linux XP2 RVA 0x282de30
Manager::Manager()
    : m_syncArchive(*this, AutoVariableString("Barbarian:Manager"), AutoVariable::GetSyncManager()),
      m_player(nullptr),
      m_desiredCamps(AutoVariableString("m_desiredCamps"), m_syncArchive, 0u, false),
      m_numCamps(AutoVariableString("m_numCamps"), m_syncArchive, 0u, false),
      m_totalCampsPlaced(AutoVariableString("m_totalCampsPlaced"), m_syncArchive, 0u, false),
      m_priority(AutoVariableString("m_priority"), m_syncArchive, AI::Control::ControlPriority(4), false),
      m_campImprovement(AutoVariableString("m_campImprovement"), m_syncArchive, ImprovementTypes(-1), false),
      m_defenderTypes(AutoVariableString("m_defenderTypes"), m_syncArchive),
      m_managingCampsDirectly(AutoVariableString("m_managingCampsDirectly"), m_syncArchive, false, false),
      m_tribes(AutoVariableString("m_tribes"), m_syncArchive),
      m_allowedRaidOnPlayerTurn(AutoVariableString("m_allowedRaidOnPlayerTurn"), m_syncArchive),
      m_aCampLocations(AutoVariableString("m_aCampLocations"), m_syncArchive),
      m_kClansManager(AutoVariableString("m_kClansManager"), m_syncArchive),
      m_campEvaluators(),
      m_behaviorTreeHandle(),
      m_campLocationHandle(),
      m_combatOccurredHandle(),
      m_gameStartedHandle(),
      m_improvementCreatedHandle(),
      m_improvementDestroyedHandle(),
      m_plotVisibilityHandle(),
      m_turnActivatedHandle(),
      m_pillageHandle() {}

// Linux XP2 RVA 0x282e610
void Manager::Initialize(Game::IInstance* pkParent) {
    m_pkParent = pkParent;
    m_kClansManager.edit().Initialize(this);

    ::String::Basic logHeader(
        "Turn, Num Camps, Desired Camps, Added This Turn, Land Plots, No Visibility, Tribes");
    Context::Globals::GetLogging()->SetLogFileName(0xde69960a, L"Barbarians.csv", 0, logHeader.c_str());
    Context::Globals::GetLogging()->SetTypeEnabled(0xde69960a, true);
    logHeader = "Turn, TribeIndex, Unit Spawned";
    Context::Globals::GetLogging()->SetLogFileName(0x94da6ae3, L"Barbarians_Units.csv", 0,
        logHeader.c_str());
    Context::Globals::GetLogging()->SetTypeEnabled(0x94da6ae3, true);
}

// Linux XP2 RVA 0x282e4b0
void Manager::InitializePlayer(Player::Instance* pkBarbarianPlayer) {
    if (!pkBarbarianPlayer->IsBarbarian()) return;

    m_player = pkBarbarianPlayer;
    m_totalCampsPlaced = 0u;
    m_allowedRaidOnPlayerTurn.edit().assign(64, 0);

    for (auto* const& improvement : Definitions::GetImprovementDefinitions()) {
        if (improvement->IsBarbarianCamp())
            m_campImprovement = ImprovementTypes(improvement->GetCollectionIndex());
    }

    m_desiredCamps = Player::Manager::GetInstance().GetAliveMajorsCount() *
        Context::Globals::GetParameters()->BARBARIAN_CAMP_MAX_PER_MAJOR_CIV();
    if (m_player->GetConfiguration().GetAgendaTypeID() ==
        static_cast<AgendaTypes>(Utilities::MakeHash("NO_BARBARIAN_TRIBES")))
        m_desiredCamps = 0u;
    InitializeSignals();
}

// Linux XP2 RVA 0x282efc0
void Manager::OnCombatOccurred(const Combat::Results& combat) {
    auto* attacker = combat.GetUnit(Combat::MEMBER_ATTACKER);
    auto* defender = combat.GetUnit(Combat::MEMBER_DEFENDER);
    if (!attacker || !defender) return;

    if (attacker->GetOwner() != m_player->GetID() &&
        defender->GetOwner() != m_player->GetID()) return;

    if (defender->IsDead()) {
        if (attacker->GetOwner() == m_player->GetID()) {
            if (attacker->GetBarbarianTribeIndex() != -1)
                m_tribes.edit()[attacker->GetBarbarianTribeIndex()].OnUnitDied(defender);
        } else if (defender->GetBarbarianTribeIndex() != -1) {
            m_tribes.edit()[defender->GetBarbarianTribeIndex()].OnUnitDied(defender);
        }
    } else if (attacker->IsDead()) {
        if (attacker->GetOwner() == m_player->GetID()) {
            if (attacker->GetBarbarianTribeIndex() != -1)
                m_tribes.edit()[attacker->GetBarbarianTribeIndex()].OnUnitDied(attacker);
        } else if (defender->GetBarbarianTribeIndex() != -1) {
            m_tribes.edit()[defender->GetBarbarianTribeIndex()].OnUnitDied(attacker);
        }
    }
}

// Linux XP2 RVA 0x282dae0
void Manager::InitializeCampEvaluators() {
    const auto* map = Context::Globals::GetMap();
    const auto& regions = map->GetRegions();
    m_campEvaluators.reserve(regions.GetCount());
    for (const auto& region : regions) {
        const auto* area = map->GetAreas().Get(region.GetArea());
        if (region.GetPlotCount() > 10 || (area && area->GetPlotCount() > 10)) {
            m_campEvaluators.push_back();
            m_campEvaluators.back().Initialize(m_player->GetID(), region.GetID(),
                // Linux XP2 RVA 0x28317f0
                [this](const Map::Plot::Instance* plot, CampLocationEvaluation& eval, int&) {
                    return EvaluateCampLocation(plot, eval);
                }, nullptr);
        }
    }
}

// Linux XP2 RVA 0x282dd00
const Manager & Manager::Get() {
    return *static_cast<const Manager*>(Game::GetInstance().GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x282dd20
Manager & Manager::Edit() {
    return *static_cast<Manager*>(Game::GetInstance().EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x282dd40
void Manager::RegisterComponent(const char * pszComponentID, Game::CreateComponentFunc kFunc) {
    ms_uiComponentIndex = Game::GetInstance().RegisterComponent(pszComponentID, kFunc);
    ms_uiComponentID = Utilities::MakeHash(pszComponentID);
}

// Linux XP2 RVA 0x282e950
BarbarianNameTypes Manager::GetTribeType(int tribe) const {
    if (tribe < 0 || tribe >= int(m_tribes.get().size())) return BarbarianNameTypes(-1);
    return m_tribes.get()[tribe].m_tribeName;
}

// Linux XP2 RVA 0x282ef30
PlotCoord Manager::GetCampForTribe(PlayerTypes player, int tribeIndex) {
    if (player != m_player->GetID() || tribeIndex < 0 || tribeIndex >= int(m_tribes.get().size())) return PlotCoord();
    if (!m_tribes.get()[tribeIndex].IsAlive()) return PlotCoord();
    return m_tribes.get()[tribeIndex].m_campLocation;
}

// Linux XP2 RVA 0x282ec50
bool Manager::IsDefender(UnitTypes unitType) const {
    return std::find(m_defenderTypes.get().begin(), m_defenderTypes.get().end(), unitType) !=
           m_defenderTypes.get().end();
}

// Linux XP2 RVA 0x282e8e0
void Manager::Uninitialize() {
    m_kClansManager.edit().Uninitialize();
    Reset();
    m_syncArchive.SetID(0xffffffffu);
}

// Linux XP2 RVA 0x282e720
void Manager::Reset() {
    if (Context::Globals::GetGame()) {
        m_combatOccurredHandle.Unsubscribe();
        m_gameStartedHandle.Unsubscribe();
        m_improvementCreatedHandle.Unsubscribe();
        m_improvementDestroyedHandle.Unsubscribe();
        m_pillageHandle.Unsubscribe();
        m_plotVisibilityHandle.Unsubscribe();
    }
    if (m_player && m_player->IsInitialized()) {
        m_behaviorTreeHandle.Unsubscribe();
        m_campLocationHandle.Unsubscribe();
        m_turnActivatedHandle.Unsubscribe();
    } else {
        m_behaviorTreeHandle.clear();
        m_campLocationHandle.clear();
        m_turnActivatedHandle.clear();
    }
    for (auto& tribe : m_tribes.edit()) tribe.Uninitialize();
    m_tribes.edit().clear();
    m_kClansManager.edit().Reset();
    m_campEvaluators.clear();
    m_aCampLocations.edit().clear();
    m_defenderTypes.edit().clear();
    m_numCamps = 0u;
    m_totalCampsPlaced = 0u;
    m_campImprovement = ImprovementTypes(-1);
    m_player = nullptr;
}

// Linux XP2 RVA 0x282f980
void Manager::DoTurnActivate(AI::Control::ControlPriority priority, bool firstActivation) {
    if (!firstActivation || priority != m_priority.get() || !m_player) return;
    AcquireTechsAndCivics();
    CreateCamps();
    for (auto& tribe : m_tribes.edit()) tribe.OnTurnActivate();
    EditClansManager().DoTurnActivate(firstActivation);
}

// Linux XP2 RVA 0x282eaa0
int Manager::GetRaidScoreForTribe(int tribe) const {
    return m_tribes.get()[tribe].GetRaidScore();
}

// Linux XP2 RVA 0x282eb60
void Manager::GetRampagingTribes(::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > & tribeNumbers) const {
    tribeNumbers.clear();
    tribeNumbers.reserve(m_tribes.get().size());
    for (const auto& tribe : m_tribes.get())
        if (!tribe.IsAlive() && tribe.GetRampageTarget() != PlayerTypes::NO_PLAYER)
            tribeNumbers.push_back(tribe.GetTribeIndex());
}

// Linux XP2 RVA 0x282ec00
PlayerTypes Manager::GetRampageTarget(int tribeNumber) const {
    if (tribeNumber < 0 || tribeNumber >= int(m_tribes.get().size())) return PlayerTypes::NO_PLAYER;
    return m_tribes.get().at(tribeNumber).GetRampageTarget();
}

// Linux XP2 RVA 0x282e990
void Manager::ChangeSpawnRate(int tribe, int rate) {
    if (tribe < 0 || tribe >= int(m_tribes.get().size())) return;
    m_tribes.edit()[tribe].SetWarriorSpawnRate(rate);
}

// Linux XP2 RVA 0x282e9e0
void Manager::SetNeededSpawns(int tribe, const ::Types::Vector<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, ::Types::LinearAlloc::Default<1, 0> > & neededUnitTags) {
    if (tribe < 0 || tribe >= int(m_tribes.get().size())) return;
    m_tribes.edit()[tribe].SetRequiredSpawn(neededUnitTags);
}

// Linux XP2 RVA 0x282ea30
void Manager::AdjustForceNeeded(int tribe, uint & numMelee, uint & numRanged, uint & numSiege, uint & numSupport, HandicapTypes handicap, bool raidingForce) const {
    if (tribe < 0 || tribe >= int(m_tribes.get().size())) return;
    m_tribes.get()[tribe].AdjustForceNeeded(numMelee, numRanged, numSiege, numSupport, handicap, raidingForce);
}

// Linux XP2 RVA 0x282eee0
void Manager::OnBehaviorTreeNotice(IDType treeId, int tribeId) {
    if (tribeId < 0 || tribeId >= int(m_tribes.get().size())) return;
    m_tribes.edit()[tribeId].OnBehaviorTreeNotice(treeId);
}

// Linux XP2 RVA 0x282eb00
Definition::BarbarianAttackForceReference Manager::GetAttackForceForTribe(int tribe, HandicapTypes targetHandicap, bool raidingForce) const {
    if (tribe < 0 || tribe >= int(m_tribes.get().size())) return nullptr;
    return m_tribes.get()[tribe].GetAttackForceForTribe(targetHandicap, raidingForce);
}

// Linux XP2 RVA 0x2830b00
bool Manager::CreateTribeUnits(int tribe, const char * tag, int number, int plotIndex, int range) {
    if (tribe < 0 || tribe >= int(m_tribes.get().size())) return false;
    const auto* plot = Context::Globals::GetMap()->GetPlot(plotIndex);
    if (!plot && m_tribes.get()[tribe].m_campLocation.IsValid())
        plot = Context::Globals::GetMap()->GetPlot(m_tribes.get()[tribe].m_campLocation);
    if (!plot) return false;
    return m_tribes.edit()[tribe].CreateUnits(tag, plot->GetLocation(), range, number, false).size() == uint(number);
}

// Linux XP2 RVA 0x282f740
void Manager::OnCitySpotted(const Unit::Instance * unit, const Map::Plot::Instance * plot) {
    if (unit->GetOwner() != m_player->GetID() || unit->GetBarbarianTribeIndex() < 0 ||
        plot->GetOwner() == PlayerTypes::NO_PLAYER) return;
    auto& tribe = m_tribes.edit()[unit->GetBarbarianTribeIndex()];
    if (GetClansManager().IsActive()) tribe.AddInciteTarget(plot->GetOwner());
    if (unit->GetAIType() != UnitAITypes::UNITAI_EXPLORE) return;
    const int turn = Context::Globals::GetGame()->GetCurrentGameTurn();
    if (turn < m_allowedRaidOnPlayerTurn.get()[int(plot->GetOwner())]) return;
    if (int(plot->GetImprovementType()) == -1 && int(plot->GetCityAttributes().GetDistrictType()) == -1) return;
    tribe.OnCitySpotted(unit, City::CManager::GetCity(plot->GetCityAttributes().GetOwningCity()));
    const auto difficulty = Player::Manager::GetInstance().GetPlayer(plot->GetOwner()).GetHandicap();
    const int current = Context::Globals::GetGame()->GetCurrentGameTurn();
    const int maxDelay = Context::Globals::GetParameters()->BARBARIAN_MAX_THROTTLE_PER_RAID();
    const int reduction = Context::Globals::GetParameters()->BARBARIAN_LOWER_THROTTLE_PER_DIFFICULTY();
    const int delay = int(unsigned(maxDelay) - unsigned(reduction) * unsigned(difficulty));
    m_allowedRaidOnPlayerTurn.edit()[int(plot->GetOwner())] = current + (delay < 0 ? 0 : delay);
}

// Linux XP2 RVA 0x28312a0
bool Manager::EvaluateCampLocation(const Map::Plot::Instance* plot, CampLocationEvaluation& eval) const {
    auto* const game = Context::Globals::GetGame();
    auto& map = game->GetMap();
    const auto& playerVisibility = map.GetPlayerVisibility();
    auto& builder = map.GetImprovementBuilder();
    eval.Location = plot->GetLocation();
    if (plot->IsOwned() || playerVisibility.IsVisibleToAnyPlayer(plot->GetIndex()) ||
        !builder.CanHaveImprovement(plot, m_campImprovement.get(), PlayerTypes::NO_PLAYER, false))
        return false;

    const int cityMinDistance = Context::Globals::GetParameters()->BARBARIAN_CAMP_MINIMUM_DISTANCE_CITY();
    const int campMinDistance = Context::Globals::GetParameters()->BARBARIAN_CAMP_MINIMUM_DISTANCE_ANOTHER_CAMP();
    auto lowestHumanHandicap = HandicapTypes::NO_HANDICAP;
    for (const auto& player : Player::Manager::GetInstance().GetAliveMajors()) {
        if (player->IsHuman()) {
            if (lowestHumanHandicap == HandicapTypes::NO_HANDICAP)
                lowestHumanHandicap = player->GetHandicap();
            else
                lowestHumanHandicap = std::min(lowestHumanHandicap, player->GetHandicap());
        }
    }
    constexpr HandicapTypes PRINCE_DIFFICULTY = static_cast<HandicapTypes>(3);
    const int humanCityMinDistance = cityMinDistance +
        (lowestHumanHandicap != HandicapTypes::NO_HANDICAP && lowestHumanHandicap < PRINCE_DIFFICULTY
            ? Context::Globals::GetParameters()->BARBARIAN_CAMP_EXTRA_DISTANCE_PER_LOW_DIFFICULTY() *
                  (int(PRINCE_DIFFICULTY) - int(lowestHumanHandicap))
            : 0);
    const int checkDistance = std::max(humanCityMinDistance, campMinDistance);

    bool somethingTooClose = false;
    int majorCityDist = 0;
    const auto& baseLocation = plot->GetLocation();
    const ImprovementTypes campType = m_campImprovement.get();
    // Linux XP2 RVA 0x2831be0
    auto plotDistanceCheck = [&somethingTooClose, &majorCityDist, &map, humanCityMinDistance,
                              cityMinDistance, campMinDistance, campType, baseLocation](const Map::Plot::Instance* neighbor) {
        const int distance = map.GetPlotDistance(baseLocation, neighbor->GetLocation());
        if (neighbor->IsCity() && Player::Manager::GetInstance().GetPlayer(neighbor->GetOwner()).IsMajor()) {
            majorCityDist = std::max(majorCityDist, distance);
            somethingTooClose |= distance < cityMinDistance;
            if (!somethingTooClose && humanCityMinDistance > cityMinDistance &&
                Player::Manager::GetInstance().GetPlayer(neighbor->GetOwner()).IsHuman())
                somethingTooClose |= distance < humanCityMinDistance;
        }
        if (distance <= campMinDistance && neighbor->GetImprovementType() == campType)
            somethingTooClose = true;
    };
    map.IterateNeighbors(plot, checkDistance, plotDistanceCheck);
    if (somethingTooClose) return false;

    int closestCamp = -1;
    int nextClosestCamp = -1;
    for (const auto& tribe : m_tribes.get()) {
        const int dist = map.GetPlotDistance(eval.Location, tribe.m_campLocation);
        if (closestCamp < 0 || dist < closestCamp) {
            nextClosestCamp = closestCamp;
            closestCamp = dist;
        } else if (nextClosestCamp < 0 || dist < nextClosestCamp) {
            nextClosestCamp = dist;
        }
    }
    const int historicalDistance = GetPreviousCampDistanceFromPlot(plot->GetIndex());
    eval.Score = std::max(0, closestCamp + nextClosestCamp + historicalDistance);
    eval.Score += majorCityDist;
    return true;
}

// Linux XP2 RVA 0x2831640
int Manager::GetPreviousCampDistanceFromPlot(int iPlotIndex) const {
    int closest = 0;
    bool found = false;
    const auto* map = Context::Globals::GetMap();
    for (const auto& camp : m_aCampLocations.get()) {
        const int index = camp.GetPlotIndex();
        if (index < 0) continue;
        const int distance = map->GetPlotDistance(iPlotIndex, index);
        if (found && distance >= closest) continue;
        closest = distance;
        found = true;
    }
    return closest;
}

// Linux XP2 RVA 0x2831180
bool Manager::IsCoastalPlot(const Map::Plot::Instance * plot) const {
    if (plot->GetArea()) {
        if (plot->GetArea()->GetPlotCount() < 15) return true;
        if (!plot->IsCoastalLand(-1)) return false;
        int count = 0;
        bool sea = false;
        Context::Globals::GetMap()->IterateRing(plot, 1,
            // Linux XP2 RVA 0x28319e0
            [&](const Map::Plot::Instance* neighbor) {
                if (neighbor->IsWater() && !neighbor->IsImpassable()) {
                    ++count;
                    sea |= !neighbor->IsLake();
                }
            });
        return count >= 4 && sea;
    }
    return false;
}

// Linux XP2 RVA 0x282d5a0
void Manager::InitializeSignals() {
    m_syncArchive.SetID(Player::ComponentID(m_player->GetID(), 0,
        Player::ComponentID::BARBARIAN_MANAGER).GetBits());
    auto& gameSignals = Context::Globals::GetGame()->GetSignals();
    auto& playerSignals = m_player->GetSignals();
    m_behaviorTreeHandle = playerSignals.BehaviorTreeNotification.Subscribe(
        Message::Slot(this, &Manager::OnBehaviorTreeNotice));
    m_campLocationHandle = playerSignals.RequestCampLocation.Subscribe(
        Message::Slot(this, &Manager::GetCampForTribe));
    m_combatOccurredHandle = gameSignals.OnCombatOccurred.Subscribe(
        Message::Slot(this, &Manager::OnCombatOccurred));
    m_gameStartedHandle = gameSignals.OnGameStarted.Subscribe(
        Message::Slot(this, &Manager::OnGameStarted));
    m_improvementCreatedHandle = gameSignals.OnImprovementConstructed.Subscribe(
        Message::Slot(this, &Manager::OnImprovementCreated));
    m_improvementDestroyedHandle = gameSignals.OnImprovementDestroyed.Subscribe(
        Message::Slot(this, &Manager::OnImprovementDestroyed));
    m_plotVisibilityHandle = gameSignals.OnPlotRevealed.Subscribe(
        Message::Slot(this, &Manager::OnCitySpotted));
    m_pillageHandle = gameSignals.OnPillage.Subscribe(
        Message::Slot(this, &Manager::OnPillage));
    m_turnActivatedHandle = playerSignals.OnTurnActivate.Subscribe(
        Message::Slot(this, &Manager::DoTurnActivate));

    const auto* const& globalTags = Context::Globals::GetTags();
    for (auto* const& unitDef : Definitions::GetUnitDefinitions()) {
        if (globalTags->HasTag(unitDef->GetTypeHash(), "CLASS_ANTI_CAVALRY"))
            m_defenderTypes.edit().push_back(UnitTypes(unitDef->GetCollectionIndex()));
    }
}

// Linux XP2 RVA 0x282f190
void Manager::OnImprovementCreated(Map::Plot::Instance* plot,
                                   const ImprovementInitializationParameters& params) {
    if (m_managingCampsDirectly.get() || params.m_eType != m_campImprovement.get()) return;

    BarbarianTribeTypes tribeType = BarbarianTribeTypes(-1);
    bool allowDuplicate = true;
    if (m_kClansManager.get().IsActive()) {
        tribeType = m_kClansManager.get().SelectTribeTypeForPlot(plot);
        allowDuplicate = false;
    }
    if (int(tribeType) == -1) {
        for (auto* const& tribe : Definitions::GetBarbarianTribeDefinitions()) {
            if (tribe->IsIsCoastal() && !IsCoastalPlot(plot)) continue;
            if (tribe->GetRequiredResourceReference()) {
                const auto& map = Context::Globals::GetMap();
                ResourceTypes resource = static_cast<ResourceTypes>(
                    tribe->GetRequiredResourceReference()->GetCollectionIndex());
                bool hasResource = false;
                const Map::Plot::Instance* resourcePlot = nullptr;
                // Linux XP2 RVA 0x28318d0
                auto resourceCheck = [&hasResource, &resourcePlot, resource](
                    const Map::Plot::Instance* neighbor) {
                    if (neighbor->GetResourceType() == resource &&
                        neighbor->GetOwner() == PlayerTypes::NO_PLAYER) {
                        hasResource = true;
                        resourcePlot = neighbor;
                    }
                };
                map->IterateNeighbors(plot, tribe->GetResourceRange(), resourceCheck);
                if (hasResource && resourcePlot && resourcePlot->GetOwner() == PlayerTypes::NO_PLAYER) {
                    tribeType = BarbarianTribeTypes(tribe->GetCollectionIndex());
                    break;
                }
            } else {
                tribeType = BarbarianTribeTypes(tribe->GetCollectionIndex());
                break;
            }
        }
    }

    BarbarianNameTypes newTribe = FindTribeOfType(tribeType, allowDuplicate);
    if (int(newTribe) != -1) {
        ++m_numCamps;
        ++m_totalCampsPlaced;
        CampLocation campLocation;
        campLocation.SetPlotIndex(plot->GetIndex());
        m_aCampLocations.edit().push_back(campLocation);

        int index = int(m_tribes.get().size());
        m_tribes.edit().push_back();
        m_tribes.edit().back().Initialize(m_player, index, newTribe, plot->GetLocation());
        auto* pkNewTribe = &m_tribes.edit()[index];
        Context::Globals::GetGame()->GetSignals().OnBarbarianTribeCreated.Dispatch(pkNewTribe);
    } else {
        m_managingCampsDirectly = true;
        Context::Globals::EditMap()->GetImprovementBuilder().SetImprovementType(
            plot, ImprovementTypes(-1), PlayerTypes::NO_PLAYER, DirectionTypes(-1), false);
        m_managingCampsDirectly = false;
    }
}

// Linux XP2 RVA 0x282fa50
void Manager::AcquireTechsAndCivics() {
    int possibleCount = int(Context::Globals::GetPlayerManager().GetAliveMajors().size());
    const int techPercent = Context::Globals::GetParameters()->BARBARIAN_TECH_PERCENT();
    int teamsNeeded = std::max(1, (possibleCount * techPercent + 50) / 100);

    for (auto* const& tech : Definitions::GetTechnologyDefinitions()) {
        TechTypes techType = static_cast<TechTypes>(tech->GetCollectionIndex());
        if (m_player->GetTechs().HasTech(techType)) continue;
        int count = 0;
        for (auto* player : Context::Globals::GetPlayerManager().GetAliveMajors())
            if (player->GetTechs().HasTech(techType)) ++count;
        if (count >= teamsNeeded || tech->IsBarbarianFree())
            m_player->EditTechs().SetTech(techType, true);
    }

    for (auto* const& civic : Definitions::GetCivicDefinitions()) {
        CivicTypes civicType = static_cast<CivicTypes>(civic->GetCollectionIndex());
        if (m_player->GetCulture().HasCivic(civicType)) continue;
        int count = 0;
        for (auto* player : Context::Globals::GetPlayerManager().GetAliveMajors())
            if (player->GetCulture().HasCivic(civicType)) ++count;
        if (count >= teamsNeeded || civic->IsBarbarianFree())
            m_player->EditCulture().SetCivic(civicType, true);
    }
}

// Linux XP2 RVA 0x2830640
BarbarianNameTypes Manager::FindTribeOfType(BarbarianTribeTypes tribeType,
                                             bool allowDuplicate) const {
    const auto& tribeDefs = Definitions::GetBarbarianTribeNameDefinitions();
    ::Types::Vector<BarbarianNameTypes, ::Types::LinearAlloc::Default<1, 0> > deadTribes;
    ::Types::Vector<BarbarianNameTypes, ::Types::LinearAlloc::Default<1, 0> > livingTribes;
    ::Types::Vector<BarbarianNameTypes, ::Types::LinearAlloc::Default<1, 0> > choiceTribes;

    deadTribes.reserve(m_tribes.get().size());
    const auto& tribesOfType = Definitions::GetBarbarianTribeDefinitions().At(uint(tribeType))->GetTribeNames();
    for (const auto& tribe : tribesOfType)
        choiceTribes.push_back(BarbarianNameTypes(tribe->GetCollectionIndex()));

    for (const auto& tribe : m_tribes.get()) {
        const auto* def = tribeDefs.At(uint(tribe.GetTribeNameType()));
        if (def->GetTribeTypeReference()->GetCollectionIndex() != int(tribeType)) continue;
        const BarbarianNameTypes eTribeName = tribe.GetTribeNameType();
        choiceTribes.erase(std::remove(choiceTribes.begin(), choiceTribes.end(), eTribeName), choiceTribes.end());
        if (!tribe.IsAlive()) deadTribes.push_back(eTribeName);
        else livingTribes.push_back(eTribeName);
    }

    int numChoices = int(choiceTribes.size());
    if (numChoices > 0) {
        const uint16 tribeIndex = Context::Globals::GetGame()->GetRandNum(
            uint16(numChoices), "Barb Tribe Roll");
        return choiceTribes[tribeIndex];
    }
    for (const auto& eLivingTribe : livingTribes) {
        deadTribes.erase(std::remove(deadTribes.begin(), deadTribes.end(), eLivingTribe), deadTribes.end());
    }
    numChoices = int(deadTribes.size());
    if (numChoices > 0) {
        const uint16 tribeIndex = Context::Globals::GetGame()->GetRandNum(
            uint16(numChoices), "Barb Tribe Roll");
        return deadTribes[tribeIndex];
    }
    if (allowDuplicate) {
        numChoices = tribesOfType.GetCount();
        if (numChoices > 0) {
            const uint16 tribeIndex = Context::Globals::GetGame()->GetRandNum(
                uint16(numChoices), "Barb Tribe Roll");
            return BarbarianNameTypes(tribesOfType.At(tribeIndex)->GetCollectionIndex());
        }
    }
    return BarbarianNameTypes(-1);
}

// Linux XP2 RVA 0x28304b0
int Manager::CreateTribeOfType(BarbarianTribeTypes tribeType, int plotIndex) {
    PlotCoord tribeLocation;
    if (plotIndex >= 0) {
        auto* tribePlot = Context::Globals::EditMap()->EditPlot(plotIndex);
        if (!tribePlot || tribePlot->GetImprovementType() != ImprovementTypes(-1)) return -1;
        tribeLocation = tribePlot->GetLocation();
        m_managingCampsDirectly = true;
        Context::Globals::EditMap()->GetImprovementBuilder().SetImprovementType(
            tribePlot, m_campImprovement.get(), m_player->GetID(), DirectionTypes(-1), false);
        m_managingCampsDirectly = false;
    }

    const BarbarianNameTypes tribeName = FindTribeOfType(tribeType, true);
    if (int(tribeName) != -1) {
        const int index = int(m_tribes.get().size());
        m_tribes.edit().push_back();
        m_tribes.edit().back().Initialize(m_player, index, tribeName, tribeLocation);
        auto* pkNewTribe = &m_tribes.edit()[index];
        Context::Globals::GetGame()->GetSignals().OnBarbarianTribeCreated.Dispatch(pkNewTribe);
        return index;
    }
    return -1;
}

// Linux XP2 RVA 0x2830990
int Manager::CreateSpecificTribe(BarbarianNameTypes tribeType, int plotIndex) {
    PlotCoord tribeLocation;
    if (plotIndex >= 0) {
        auto* tribePlot = Context::Globals::EditMap()->EditPlot(plotIndex);
        if (!tribePlot) return -1;
        if (tribePlot->GetImprovementType() != ImprovementTypes(-1)) return -1;
        tribeLocation = tribePlot->GetLocation();
        m_managingCampsDirectly = true;
        Context::Globals::EditMap()->GetImprovementBuilder().SetImprovementType(
            tribePlot, m_campImprovement.get(), m_player->GetID(), DirectionTypes(-1), false);
        m_managingCampsDirectly = false;
    }

    const int index = int(m_tribes.get().size());
    m_tribes.edit().push_back();
    m_tribes.edit().back().Initialize(m_player, index, tribeType, tribeLocation);
    auto* pkNewTribe = &m_tribes.edit()[index];
    Context::Globals::GetGame()->GetSignals().OnBarbarianTribeCreated.Dispatch(pkNewTribe);
    return index;
}

// Linux XP2 RVA 0x2830c30
bool Manager::StartOperationWithCityTarget(int tribe, const char* operationName,
                                            PlayerTypes cityOwner, IDType cityIdNum) {
    if (tribe < 0 || tribe >= int(m_tribes.get().size())) return false;

    const Player::CityID cityId(cityOwner, cityIdNum);
    const City::Instance* const city = City::CManager::GetCity(cityId);
    if (city) {
        auto& militaryAi = m_player->GetMilitaryAI();
        const unsigned int opHash = Utilities::MakeHash(operationName);
        AI::Operation::Operation* op = militaryAi.StartMilitaryOperation(opHash, city->GetLocation(), true);
        if (!op && !militaryAi.HasAnalyzedForces()) {
            militaryAi.EvaluateNewOps();
            Context::Globals::GetGame()->GetGlobalAi().WaitForJobs();
            op = militaryAi.StartMilitaryOperation(opHash, city->GetLocation(), true);
        }
        if (!op) return false;

        PlotCoord tribeLocation = m_tribes.get()[tribe].m_campLocation;
        op->SetTargetAndRallyPoints(city->GetLocation(), tribeLocation);
        op->SetEnemyPlayer(city->GetOwner());
        auto* tree = m_player->GetBehaviorTreeManager().FindById(op->GetTreeManagerId());
        if (tree) {
            const auto& opponent = Player::Manager::GetInstance().GetPlayer(city->GetOwner());
            AI::GameModifierAnalysis trigger;
            trigger.City = city;
            trigger.Count = tribe;
            trigger.Handicap = opponent.IsHuman() ? opponent.GetHandicap() : HandicapTypes(3);
            tree->AssignTrigger(trigger);
            ::String::Basic treeOwner;
            treeOwner.Format("Tribe %d", tribe);
            tree->ChangeOwnerName(treeOwner);
        }
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x282fcb0
void Manager::CreateCamps() {
    if (m_campImprovement == ImprovementTypes(-1) || m_numCamps.get() >= m_desiredCamps.get()) return;

    Game::Instance* const game = Context::Globals::GetGame();
    auto& map = game->GetMap();
    auto& globalAi = game->GetGlobalAi();
    const auto& playerVisibility = map.GetPlayerVisibility();
    auto& builder = map.GetImprovementBuilder();

    for (auto& campEval : m_campEvaluators)
        globalAi.SubmitJob(campEval, "Barbarian Camp Evaluation");
    globalAi.RunJobs();

    [[maybe_unused]] const int numPlots = map.GetPlotCount();
    int numLandPlots = 0;
    int numNotVisiblePlots = 0;
    const Map::Plot::Instance* loopPlot = nullptr;
    for (int i = 0; i < map.GetPlotCount(); ++i) {
        loopPlot = map.GetPlotUnchecked(i);
        if (loopPlot->IsWater()) continue;
        ++numLandPlots;
        if (!playerVisibility.IsVisibleToPlayerOfCivLevel(
                i, CivilizationLevelTypes::CIVILIZATION_LEVEL_FULL_CIV))
            ++numNotVisiblePlots;
    }

    int desiredNumCamps = m_desiredCamps.get() * numNotVisiblePlots / std::max(numLandPlots, 1);
    desiredNumCamps -= m_numCamps.get();
    if (desiredNumCamps > 0) {
        if (m_totalCampsPlaced.get() == 0) {
            desiredNumCamps = desiredNumCamps * Context::Globals::GetParameters()
                ->BARBARIAN_CAMP_FIRST_TURN_PERCENT_OF_TARGET_TO_ADD() / 100;
        } else {
            desiredNumCamps = 1;
        }
    }

    globalAi.WaitForJobs();
    int iAddedThisTurn = 0;
    if (desiredNumCamps > 0) {
        Utilities::WeightedVector<AI::RegionEvaluator<CampLocationEvaluation, int>*, 1>
            chosenRegion;
        GameCore::Random::RandomNumberDelegate random =
            fastdelegate::MakeDelegate(Context::Globals::GetGame(), &Game::Instance::GetRandNum);
        FixedPoint bestScore(-1);
        for (const auto& eval : m_campEvaluators) {
            if (eval.HasLocation()) bestScore = std::max(bestScore, eval.back().Score);
        }
        if (bestScore < FixedPoint(0)) return;
        chosenRegion.reserve(uint(m_campEvaluators.size()));
        auto scoreCompare = [](const CampLocationEvaluation& a,
                               const CampLocationEvaluation& b) {
            return a.Score < b.Score;
        };
        int totalWeight = 0;
        for (auto& eval : m_campEvaluators) {
            if (eval.back().Score == bestScore) {
                const int count = int(eval.end() - ASL::StdLib::Lower_bound::lower_bound(
                    eval.begin(), eval.end(), eval.back(), scoreCompare));
                chosenRegion.push_back(&eval, count);
                totalWeight += count;
            }
        }

        for (int i = 0; i < desiredNumCamps && totalWeight; ++i) {
            auto* campRegion = chosenRegion.ChooseByWeight(
                &random, "Barbarian camp region placement");
            for (auto& weightedRegion : chosenRegion) {
                if (weightedRegion.m_Element == campRegion) {
                    totalWeight -= weightedRegion.m_iWeight;
                    weightedRegion.m_iWeight = 0;
                    break;
                }
            }

            auto firstPossibleSpot = ASL::StdLib::Lower_bound::lower_bound(
                campRegion->begin(), campRegion->end(), campRegion->back(),
                scoreCompare);
            const int numPossibleSpots = int(campRegion->end() - firstPossibleSpot);
            const int spotIndex = random(uint16(numPossibleSpots), "Barbarian camp location");
            PlotCoord chosenLocation = (firstPossibleSpot + spotIndex)->Location;
            bool placeCamp = true;
            if (desiredNumCamps > 1) {
                for (const auto& tribe : m_tribes.get()) {
                    if (map.GetPlotDistance(chosenLocation, tribe.m_campLocation) <=
                        Context::Globals::GetParameters()
                    ->BARBARIAN_CAMP_MINIMUM_DISTANCE_ANOTHER_CAMP()) {
                        placeCamp = false;
                        break;
                    }
                }
            }
            if (placeCamp) {
                builder.SetImprovementType(chosenLocation.x, chosenLocation.y,
                    m_campImprovement.get(), m_player->GetID(), DirectionTypes(-1), false);
                Localization::String message =
                    Localization::Lookup("LOC_NOTIFICATION_NEW_BARBARIAN_CAMP_MESSAGE");
                Localization::String summary =
                    Localization::Lookup("LOC_NOTIFICATION_NEW_BARBARIAN_CAMP_SUMMARY");
                for (auto* const& player : Player::Manager::GetInstance().GetAliveMajors()) {
                    if (player->GetVisibility().IsRevealed(chosenLocation))
                        Reporting::Notification::Send(player->GetID(),
                            0xe8dc0076, chosenLocation,
                            message, summary);
                }
                ++iAddedThisTurn;
            }
        }
    }

    auto* logFile = Context::Globals::GetLogging()->GetLogFile(0xde69960a);
    if (logFile && logFile->IsEnabled()) {
        const int turn = Context::Globals::GetGame()->GetCurrentGameTurn();
        ::String::Basic logString("");
        logString.Format("%d, %d, %d, %d, %d, %d, %d", turn, m_numCamps.get(),
            m_desiredCamps.get(), iAddedThisTurn, numLandPlots, numNotVisiblePlots,
            int(m_tribes.get().size()));
        logFile->Message(logString.c_str());
    }
}

} // namespace GameCore::Barbarian

#include "Reconstruction/inc/AutoVariableBodies.hpp"

namespace GameCore::Barbarian {

GameCore::Barbarian::Instance * Manager::GetTribe(int index) {
    return EditTribe(index);
}

const Instance * Manager::GetTribe(int iTribeIndex) const {
    if (iTribeIndex < 0 || iTribeIndex >= int(m_tribes.get().size())) return nullptr;
    return &m_tribes.get()[iTribeIndex];
}

Instance * Manager::EditTribeByCampLocation(PlotCoord kLocation) {
    if (!kLocation.IsValid()) return nullptr;
    for (auto& tribe : m_tribes.edit())
        if (tribe.GetCampLocation() == kLocation) return &tribe;
    return nullptr;
}

void Manager::OnPillage(const Unit::Instance * unit, ImprovementTypes improvement, BuildingTypes bulding, DistrictTypes district, int plotIndex) {
    if (unit && unit->GetOwner() == m_player->GetID() && unit->GetBarbarianTribeIndex() >= 0)
        m_tribes.edit()[unit->GetBarbarianTribeIndex()].m_raidingScore += 5;
}

Instance * Manager::EditTribe(int iTribeIndex) {
    if (iTribeIndex < 0 || iTribeIndex >= int(m_tribes.get().size())) return nullptr;
    return &m_tribes.edit()[iTribeIndex];
}

} // namespace GameCore::Barbarian

// Linux XP2 RVA 0x28316d0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Barbarian::CampLocation & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
