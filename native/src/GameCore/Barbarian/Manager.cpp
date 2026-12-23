#include "GameCore/Context/Logging.inl"
#include "FixedPointT.inl"
#include "GameCore/ParentPtr.inl"
#include "FAutoArchiveClassContainer.inl"
#include "FAutoVariableConstructor.inl"
#include "FAutoVariableDestructor.inl"
#include "Types/Vector.inl"
#include "AutoVariable/Functions.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/Message/Functions.inl"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Definition/Unit_XP2.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Map/Area/Instance.hpp"
#include "GameCore/Map/Area/Container.hpp"
#include "GameCore/Map/Region/Container.hpp"
#include "GameCore/Map/Region/Instance.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Manager.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Player/List.hpp"
#include <algorithm>
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "FAutoVariableAccess.inl"
#include "GameCore/Barbarian/Manager.inl"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Barbarian/CampLocationEvaluation.hpp"
#include "GameCore/AI/RegionEvaluator.inl"
#include "RecycledIDContainer.inl"
#include "GameCore/Barbarian/Instance.hpp"
#include "GameCore/Combat/Results.hpp"
#include "GameCore/Game/Capabilities/Manager.hpp"
#include "GameCore/Game/IInstance.hpp"
#include "GameCore/ImprovementInitializationParameters.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Signals.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/AI/Military.hpp"
#include "GameCore/AI/Operation/Operation.hpp"
#include "GameCore/City/IInstance.hpp"
#include "GameCore/Definition/BarbarianTribe.hpp"
#include "GameCore/Definition/BarbarianTribeName.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Configuration/Player/Instance.hpp"
#include "GameCore/Interfaces/ILogFile1.hpp"
#include "GameCore/Interfaces/ILoggingManager1.hpp"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/Map/UnitContainer.hpp"
#include "GameCore/Tag/Repository.hpp"
#include "GameCore/Unit/CManager.hpp"
#include "GameCore/AI/BehaviorTree/BehaviorTree.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Utilities/WeightedVector.hpp"
#include "GameCore/Utilities/WeightedVector.inl"
#include "ASL/StdLib/Lower_bound.inl"
#include "GameCore/Reporting/Notification/Functions.hpp"
#include "GameCore/Reporting/Notification/Type.inl"
#include "Localization/Functions.hpp"
#include "Platform/Functions.hpp"
#include "Platform/Memory.hpp"
#include "String/Functions.hpp"
#include "fastdelegate/FastDelegate2.inl"
#include "fastdelegate/MakeDelegate.inl"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Unit/Instance.hpp"

namespace GameCore::Barbarian {

// Linux XP2 RVA 0x263cf10
GameCore::Barbarian::Instance * Manager::GetTribe(int index) {
    return EditTribe(index);
}

uint Manager::ms_uiComponentIndex;
uint Manager::ms_uiComponentID;

// Linux XP2 RVA 0x282ddc0
Manager* Manager::CreateComponent() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.cpp",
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
            m_tribes.edit()[defender->GetBarbarianTribeIndex()].OnUnitDied(attacker);
        }
    } else if (attacker->IsDead()) {
        if (attacker->GetOwner() == m_player->GetID()) {
            if (attacker->GetBarbarianTribeIndex() != -1)
                m_tribes.edit()[attacker->GetBarbarianTribeIndex()].OnUnitDied(defender);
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

// Linux XP2 RVA 0x263d3e0
const TribeInstanceVector & Manager::GetTribes() const {
    return m_tribes.get();
}

// Linux XP2 RVA 0x263d340
const Player::Instance * Manager::GetPlayer() const {
    return m_player;
}

// Linux XP2 RVA 0x2830fe0
const Instance * Manager::GetTribe(int iTribeIndex) const {
    if (iTribeIndex < 0 || iTribeIndex >= int(m_tribes.get().size())) return nullptr;
    return &m_tribes.get()[iTribeIndex];
}

// Linux XP2 RVA 0x2831070
const Instance * Manager::GetTribeByCampLocation(PlotCoord kLocation) const {
    if (!kLocation.IsValid()) return nullptr;
    for (auto& tribe : m_tribes.get())
        if (tribe.GetCampLocation() == kLocation) return &tribe;
    return nullptr;
}

// Linux XP2 RVA 0x2831020
Instance * Manager::EditTribe(int iTribeIndex) {
    if (iTribeIndex < 0 || iTribeIndex >= int(m_tribes.get().size())) return nullptr;
    return &m_tribes.edit()[iTribeIndex];
}

// Linux XP2 RVA 0x28310f0
Instance * Manager::EditTribeByCampLocation(PlotCoord kLocation) {
    if (!kLocation.IsValid()) return nullptr;
    for (auto& tribe : m_tribes.edit())
        if (tribe.GetCampLocation() == kLocation) return &tribe;
    return nullptr;
}

// Linux XP2 RVA 0x263d2a0
Instance* Manager::GetTribeByCampLocation(PlotCoord location) {
    return EditTribeByCampLocation(location);
}

// Linux XP2 RVA 0x282ee00
const Instance * Manager::GetRaidingTribe(PlayerTypes player) const {
    for (const auto& tribe : m_tribes.get())
        if (tribe.GetRaidingTarget() == player) return &tribe;
    return nullptr;
}

// Linux XP2 RVA 0x282ee60
const Instance * Manager::GetAttackingTribe(PlayerTypes player) const {
    for (const auto& tribe : m_tribes.get())
        if (tribe.GetAttackTarget() == player) return &tribe;
    return nullptr;
}

// Linux XP2 RVA 0x282e950
BarbarianNameTypes Manager::GetTribeType(int tribe) const {
    if (tribe < 0 || tribe >= int(m_tribes.get().size())) return BarbarianNameTypes(-1);
    return m_tribes.get()[tribe].m_tribeName;
}

// Linux XP2 RVA 0x282ef30
PlotCoord Manager::GetCampForTribe(PlayerTypes player, int tribeIndex) {
    if (m_player->GetID() != player) return PlotCoord();
    if (tribeIndex < 0 || tribeIndex >= int(m_tribes.get().size())) return PlotCoord();
    if (!m_tribes.get()[tribeIndex].IsAlive()) return PlotCoord();
    return m_tribes.get()[tribeIndex].m_campLocation;
}

// Linux XP2 RVA 0x282ec50
bool Manager::IsDefender(UnitTypes unitType) const {
    return std::find(m_defenderTypes.get().begin(), m_defenderTypes.get().end(), unitType) !=
           m_defenderTypes.get().end();
}

// Linux XP2 RVA 0x282eec0
const bool Manager::IsPlotBarbarianCamp(const Map::Plot::Instance * pkPlot) const {
    return pkPlot && pkPlot->GetImprovementType() == m_campImprovement.get();
}

// Linux XP2 RVA 0x282f160
void Manager::OnGameStarted() {
    InitializeCampEvaluators();
    if (GetClansManager().IsActive()) EditClansManager().OnGameStarted();
}

// Linux XP2 RVA 0x282e920
void Manager::InitializePostLoad() {
    if (GetClansManager().IsActive()) EditClansManager().InitializePostLoad();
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
    if (!firstActivation || m_priority.get() != priority || !m_player) return;
    AcquireTechsAndCivics();
    CreateCamps();
    for (auto& tribe : m_tribes.edit()) tribe.OnTurnActivate();
    EditClansManager().DoTurnActivate(firstActivation);
}

// Linux XP2 RVA 0x282f910
void Manager::OnPillage(const Unit::Instance * unit, ImprovementTypes improvement, BuildingTypes bulding, DistrictTypes district, int plotIndex) {
    if (unit && unit->GetOwner() == m_player->GetID() && unit->GetBarbarianTribeIndex() >= 0)
        m_tribes.edit()[unit->GetBarbarianTribeIndex()].m_raidingScore += 5;
}

// Linux XP2 RVA 0x282eaa0
int Manager::GetRaidScoreForTribe(int tribe) const {
    return m_tribes.get()[tribe].GetRaidScore();
}

// Linux XP2 RVA 0x282eac0
void Manager::IncrementTurnsInTerritory(int tribe, bool resetToZero) {
    auto& turns = m_tribes.edit()[tribe].m_turnsInEnemyTerritory;
    turns = resetToZero ? 0 : int(unsigned(turns) + 1u);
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

// Linux XP2 RVA 0x2830ec0
void Manager::RemoveTribe(int iTribeIndex) {
    if (iTribeIndex < 0 || iTribeIndex >= int(m_tribes.get().size())) return;
    for (auto& tribe : m_tribes.edit()) {
        if (tribe.GetTribeIndex() != iTribeIndex) continue;
        auto* plot = Context::Globals::EditMap()->EditPlot(tribe.m_campLocation);
        m_managingCampsDirectly = true;
        Context::Globals::EditMap()->GetImprovementBuilder().SetImprovementType(
            plot, ImprovementTypes(-1), PlayerTypes::NO_PLAYER, DirectionTypes(-1), false);
        m_numCamps = m_numCamps.get() - 1u;
        m_managingCampsDirectly = false;
        tribe.SetAlive(false);
        break;
    }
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

// Linux XP2 RVA 0x282eca0
bool Manager::CanTribeTrainUnitNow(int iTribeIndex, UnitTypes eUnitType) const {
    if (iTribeIndex < 0 || iTribeIndex >= int(m_tribes.get().size())) return false;
    const auto& tribe = m_tribes.get()[iTribeIndex];
    if (int(eUnitType) == -1) return false;
    const auto* unit = Definitions::GetUnitDefinitions().At(uint(eUnitType));
    if (!unit || !m_player->GetUnits().CanEverTrain(eUnitType)) return false;
    const auto* expansion = Definitions::GetUnit_XP2Definitions().Find(unit->GetTypeHash());
    if (expansion && expansion->IsMajorCivOnly()) return false;
    if (unit->GetPrereqTechReference()) {
        const auto tech = TechTypes(unit->GetPrereqTechReference()->GetCollectionIndex());
        if (!m_player->GetTechs().HasTech(tech) && !(GetClansManager().IsActive() && tribe.HasClanTech(tech)))
            return false;
    }
    if (unit->GetPrereqCivicReference()) {
        if (!m_player->GetCulture().HasCivic(CivicTypes(unit->GetPrereqCivicReference()->GetCollectionIndex())))
            return false;
    }
    return true;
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
    constexpr HandicapTypes PRINCE_DIFFICULTY{3};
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
    const auto* map = Context::Globals::GetMap();
    int closest = 0;
    bool found = false;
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
    if (!plot->GetArea()) return false;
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
    return count > 3 && sea;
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
                const auto* map = Context::Globals::GetMap();
                bool hasResource = false;
                const Map::Plot::Instance* resourcePlot = nullptr;
                ResourceTypes resource = static_cast<ResourceTypes>(
                    tribe->GetRequiredResourceReference()->GetCollectionIndex());
                const auto resourceCheck = [&hasResource, &resourcePlot, resource](
                    const Map::Plot::Instance* neighbor) {
                    if (neighbor->GetResourceType() == resource &&
                        neighbor->GetOwner() == PlayerTypes::NO_PLAYER) {
                        hasResource = true;
                        resourcePlot = neighbor;
                    }
                };
                map->IterateNeighbors(plot, tribe->GetResourceRange(), resourceCheck);
                if (!hasResource || !resourcePlot ||
                    resourcePlot->GetOwner() != PlayerTypes::NO_PLAYER) continue;
            }
            tribeType = BarbarianTribeTypes(tribe->GetCollectionIndex());
            break;
        }
    }

    BarbarianNameTypes newTribe = FindTribeOfType(tribeType, allowDuplicate);
    if (int(newTribe) == -1) {
        m_managingCampsDirectly = true;
        Context::Globals::EditMap()->GetImprovementBuilder().SetImprovementType(
            plot, ImprovementTypes(-1), PlayerTypes::NO_PLAYER, DirectionTypes(-1), false);
        m_managingCampsDirectly = false;
        return;
    }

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
}

// Linux XP2 RVA 0x282f500
void Manager::OnImprovementDestroyed(Map::Plot::Instance* plot, PlayerTypes,
                                     ImprovementTypes improvement, bool) {
    if (m_managingCampsDirectly.get() || improvement != m_campImprovement.get()) return;

    --m_numCamps;
    for (auto& tribe : m_tribes.edit()) {
        if (tribe.m_campLocation == plot->GetLocation()) {
            tribe.SetAlive(false);

            const auto& unitIDs = Map::GetInstance().GetUnits().GetUnits(plot->GetLocation(), uint(0));
            for (const auto& unitId : unitIDs) {
                const auto* const unit = Unit::CManager::GetUnit(unitId);
                if (unit && unit->GetOwner() != m_player->GetID()) {
                    tribe.m_rampageTarget = unit->GetOwner();
                    break;
                }
            }

            auto& units = m_player->EditUnits();
            for (auto& unit : units) {
                if (unit.GetAIType() == UnitAITypes::UNITAI_DEFENDER &&
                    unit.GetBarbarianTribeIndex() == tribe.GetTribeIndex())
                    unit.SetAIType(UnitAITypes::UNITAI_COMBAT);
            }
            Context::Globals::GetGame()->GetSignals().OnBarbarianTribeDestroyed.Dispatch(&tribe);
        }
    }
}

// Linux XP2 RVA 0x282fa50
void Manager::AcquireTechsAndCivics() {
    const auto& players = Context::Globals::GetPlayerManager().GetAliveMajors();
    int possibleCount = int(players.size());
    const int techPercent = Context::Globals::GetParameters()->BARBARIAN_TECH_PERCENT();
    int teamsNeeded = (possibleCount * techPercent + 50) / 100;
    if (teamsNeeded < 1) teamsNeeded = 1;

    for (const auto* tech : Definitions::GetTechnologyDefinitions()) {
        TechTypes techType = static_cast<TechTypes>(tech->GetCollectionIndex());
        if (m_player->GetTechs().HasTech(techType)) continue;
        int count = 0;
        for (auto* player : Context::Globals::GetPlayerManager().GetAliveMajors())
            if (player->GetTechs().HasTech(techType)) ++count;
        if (count >= teamsNeeded || tech->IsBarbarianFree())
            m_player->EditTechs().SetTech(techType, true);
    }

    for (const auto* civic : Definitions::GetCivicDefinitions()) {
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
    const auto* typeDefinition = Definitions::GetBarbarianTribeDefinitions().At(uint(tribeType));
    const auto& tribesOfType = typeDefinition->GetTribeNames();
    for (const auto* tribe : tribesOfType)
        choiceTribes.push_back(BarbarianNameTypes(tribe->GetCollectionIndex()));

    for (const auto& tribe : m_tribes.get()) {
        const auto* def = tribeDefs.At(uint(tribe.GetTribeNameType()));
        if (def->GetTribeTypeReference()->GetCollectionIndex() != int(tribeType)) continue;
        const BarbarianNameTypes eTribeName = tribe.GetTribeNameType();
        auto first = std::remove(choiceTribes.begin(), choiceTribes.end(), eTribeName);
        choiceTribes.erase(first, choiceTribes.end());
        if (tribe.IsAlive()) livingTribes.push_back(eTribeName);
        else deadTribes.push_back(eTribeName);
    }

    const int numChoices = int(choiceTribes.size());
    if (numChoices > 0) {
        const uint16 tribeIndex = Context::Globals::GetGame()->GetRandNum(
            uint16(numChoices), "Barb Tribe Roll");
        return choiceTribes[tribeIndex];
    }
    for (auto eLivingTribe : livingTribes) {
        auto first = std::remove(deadTribes.begin(), deadTribes.end(), eLivingTribe);
        deadTribes.erase(first, deadTribes.end());
    }
    if (deadTribes.size() > 0) {
        const uint16 tribeIndex = Context::Globals::GetGame()->GetRandNum(
            uint16(deadTribes.size()), "Barb Tribe Roll");
        return deadTribes[tribeIndex];
    }
    if (allowDuplicate && tribesOfType.GetCount() > 0) {
        const uint16 tribeIndex = Context::Globals::GetGame()->GetRandNum(
            uint16(tribesOfType.GetCount()), "Barb Tribe Roll");
        return BarbarianNameTypes(tribesOfType.At(tribeIndex)->GetCollectionIndex());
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
    if (int(tribeName) == -1) return -1;
    const int index = int(m_tribes.get().size());
    m_tribes.edit().push_back();
    m_tribes.edit().back().Initialize(m_player, index, tribeName, tribeLocation);
    auto* pkNewTribe = &m_tribes.edit()[index];
    Context::Globals::GetGame()->GetSignals().OnBarbarianTribeCreated.Dispatch(pkNewTribe);
    return index;
}

// Linux XP2 RVA 0x2830990
int Manager::CreateSpecificTribe(BarbarianNameTypes tribeType, int plotIndex) {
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
    if (!city) return false;

    auto& militaryAi = m_player->GetMilitaryAI();
    const unsigned int opHash = Utilities::MakeHash(operationName);
    PlotCoord cityLocation = city->GetLocation();
    AI::Operation::Operation* op = militaryAi.StartMilitaryOperation(opHash, cityLocation, true);
    if (!op && !militaryAi.HasAnalyzedForces()) {
        militaryAi.EvaluateNewOps();
        Context::Globals::GetGame()->GetGlobalAi().WaitForJobs();
        cityLocation = city->GetLocation();
        op = militaryAi.StartMilitaryOperation(opHash, cityLocation, true);
    }
    if (!op) return false;

    const PlotCoord& tribeLocation = m_tribes.get()[tribe].m_campLocation;
    op->SetTargetAndRallyPoints(city->GetLocation(), tribeLocation);
    op->SetEnemyPlayer(city->GetOwner());
    auto& behaviorTrees = m_player->GetBehaviorTreeManager();
    auto* tree = behaviorTrees.FindById(op->GetTreeManagerId());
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

// Linux XP2 RVA 0x282fcb0
void Manager::CreateCamps() {
    const ImprovementTypes noImprovement = static_cast<ImprovementTypes>(-1);
    if (m_campImprovement == noImprovement || m_numCamps.get() >= m_desiredCamps.get()) return;

    Game::Instance* const game = Context::Globals::GetGame();
    auto& map = game->GetMap();
    auto& globalAi = game->GetGlobalAi();
    const auto& playerVisibility = map.GetPlayerVisibility();
    auto& builder = map.GetImprovementBuilder();

    for (auto& campEval : m_campEvaluators)
        globalAi.SubmitJob(campEval, "Barbarian Camp Evaluation");
    globalAi.RunJobs();

    int numLandPlots = 0;
    int numNotVisiblePlots = 0;
    map.GetPlotCount();
    for (int i = 0; i < map.GetPlotCount(); ++i) {
        const auto* loopPlot = map.GetPlot(i);
        if (loopPlot->IsWater()) continue;
        ++numLandPlots;
        if (!playerVisibility.IsVisibleToPlayerOfCivLevel(
                i, CivilizationLevelTypes::CIVILIZATION_LEVEL_FULL_CIV))
            ++numNotVisiblePlots;
    }

    int desiredNumCamps =
        int(m_desiredCamps.get()) * numNotVisiblePlots / std::max(1, numLandPlots) -
        int(m_numCamps.get());
    int iAddedThisTurn = 0;
    if (desiredNumCamps > 0) {
        if (m_totalCampsPlaced.get() != 0) {
            iAddedThisTurn = 1;
        } else {
            const int firstTurnPercent =
                Context::Globals::GetParameters()->BARBARIAN_CAMP_FIRST_TURN_PERCENT_OF_TARGET_TO_ADD();
            const int amount = firstTurnPercent * desiredNumCamps;
            if (amount >= 100) iAddedThisTurn = amount / 100;
        }

        globalAi.WaitForJobs();
        if (iAddedThisTurn > 0) {
            Utilities::WeightedVector<AI::RegionEvaluator<CampLocationEvaluation, int>*, 1>
                chosenRegion;
            GameCore::Random::RandomNumberDelegate random =
                fastdelegate::MakeDelegate(Context::Globals::GetGame(), &Game::Instance::GetRandNum);
            FixedPoint bestScore(-1);
            for (const auto& eval : m_campEvaluators) {
                if (eval.HasLocation()) {
                    const auto& lastEvaluation = eval.back();
                    if (bestScore < lastEvaluation.Score) bestScore = lastEvaluation.Score;
                }
            }

            if (!(bestScore < FixedPoint(0))) {
                chosenRegion.reserve(uint(m_campEvaluators.size()));
                int totalWeight = 0;
                auto scoreCompare = [](const CampLocationEvaluation& a,
                                       const CampLocationEvaluation& b) {
                    return a.Score < b.Score;
                };
                for (auto& eval : m_campEvaluators) {
                    if (eval.back().Score == bestScore) {
                        auto firstPossibleSpot = ASL::StdLib::Lower_bound::lower_bound(
                            eval.begin(), eval.end(), eval.back(), scoreCompare);
                        const int numPossibleSpots = int(eval.end() - firstPossibleSpot);
                        chosenRegion.push_back(&eval, numPossibleSpots);
                        totalWeight += numPossibleSpots;
                    }
                }

                int i = 0;
                while (i < iAddedThisTurn && totalWeight > 0) {
                    auto* campRegion = chosenRegion.ChooseByWeight(
                        &random, "Barbarian camp region placement");
                    auto weightedRegion = chosenRegion.begin();
                    const auto weightedRegionsEnd = chosenRegion.end();
                    while (weightedRegion != weightedRegionsEnd &&
                           weightedRegion->m_Element != campRegion) ++weightedRegion;
                    totalWeight -= weightedRegion->m_iWeight;
                    weightedRegion->m_iWeight = 0;

                    auto firstPossibleSpot = ASL::StdLib::Lower_bound::lower_bound(
                        campRegion->begin(), campRegion->end(), campRegion->back(),
                        scoreCompare);
                    const int numPossibleSpots = int(campRegion->end() - firstPossibleSpot);
                    const uint16 spotIndex = random(uint16(numPossibleSpots), "Barbarian camp location");
                    PlotCoord chosenLocation = (firstPossibleSpot + spotIndex)->Location;

                    bool placeCamp = true;
                    if (iAddedThisTurn >= 2) {
                        int campMinDistance = Context::Globals::GetParameters()
                            ->BARBARIAN_CAMP_MINIMUM_DISTANCE_ANOTHER_CAMP();
                        for (const auto& tribe : m_tribes.get()) {
                            if (map.GetPlotDistance(chosenLocation, tribe.m_campLocation) <=
                                campMinDistance) {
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
                        for (auto* player : Player::Manager::GetInstance().GetAliveMajors()) {
                            if (player->GetVisibility().IsRevealed(chosenLocation))
                                Reporting::Notification::Send(player->GetID(),
                                    Reporting::Notification::Type(0xe8dc0076), chosenLocation,
                                    message, summary);
                        }
                    }
                    ++i;
                }
            }
        }
    } else {
        globalAi.WaitForJobs();
    }

    auto* logFile = Context::Globals::GetLogging()->GetLogFile(0xde69960a);
    if (logFile && logFile->IsEnabled()) {
        const int turn = Context::Globals::GetGame()->GetCurrentGameTurn();
        ::String::Basic logString(
            "Turn, Num Camps, Desired Camps, Added This Turn, Land Plots, No Visibility, Tribes");
        logString.Format("%d, %d, %d, %d, %d, %d, %d", turn, m_numCamps.get(),
            m_desiredCamps.get(), iAddedThisTurn, numLandPlots, numNotVisiblePlots,
            int(m_tribes.get().size()));
        logFile->MessageP(logString.c_str());
    }
}

} // namespace GameCore::Barbarian
