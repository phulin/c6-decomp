#include "FixedPointT.inl"
#include "Types/Vector.inl"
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
#include "GameCore/Player/Processor.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Unit/Instance.hpp"

namespace GameCore::Barbarian {

// Linux XP2 RVA 0x263cf10
GameCore::Barbarian::Instance * Manager::GetTribe(int index) {
    return EditTribe(index);
}

uint Manager::ms_uiComponentIndex;
uint Manager::ms_uiComponentID;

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

} // namespace GameCore::Barbarian
