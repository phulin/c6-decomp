#include "FAutoVariableAccess.inl"
#include "FAutoVariableConstructor.inl"
#include "FAutoVariableDestructor.inl"
#include "FixedPointT.inl"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/InvalidID.hpp"
#include "GameCore/AI/Tactical.hpp"
#include "GameCore/AI/AiTarget.hpp"
#include "GameCore/AI/CombatOrders.hpp"
#include "GameCore/AI/Control/Manager.hpp"
#include "GameCore/AI/Move.hpp"
#include "GameCore/AI/MoveType.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/AI/InfluenceMap.hpp"
#include "GameCore/AI/Planning/Instance.hpp"
#include "GameCore/AI/TacticalAiRecruiter.hpp"
#include "GameCore/AI/TacticalUnit.hpp"
#include "GameCore/AI/TargetList.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/AI/UnitProduction.hpp"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/Barbarian/Instance.hpp"
#include "GameCore/City/Commands/RangeAttack.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Interfaces/ILogFile1.hpp"
#include "GameCore/Interfaces/ILoggingManager1.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Leader.hpp"
#include "GameCore/Definition/PseudoYield.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitAiType.hpp"
#include "GameCore/DefenseTypes.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Signals.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Rules/Players/Shared/Instance.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/CManager.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Commands/CondemnHeretic.hpp"
#include "GameCore/Unit/Commands/FormArmy.hpp"
#include "GameCore/Unit/Commands/FormCorps.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"
#include "GameCore/Unit/Commands/PlunderTradeRoute.hpp"
#include "GameCore/Unit/Commands/Request.hpp"
#include "GameCore/Unit/Operations/CoastalRaid.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"
#include "GameCore/Unit/Operations/MakeTradeRoute.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/MoveTo.hpp"
#include "GameCore/Unit/Operations/Pillage.hpp"
#include "GameCore/Unit/Operations/Request.hpp"
#include "GameCore/Unit/Operations/RestRepair.hpp"
#include "GameCore/Unit/Operations/RangeAttack.hpp"
#include "GameCore/Unit/Operations/SwapUnits.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameCore/Utilities/WeightedVector.hpp"
#include "GameCore/Utilities/WeightedVector.inl"
#include "GameCore/Unit/Placement.hpp"
#include "GameCore/GENERALIZEDASSIGNMENT_ALGORITHM/Functions.hpp"
#include "GameCore/Random.hpp"
#include "RecycledIDContainer.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/Functions.hpp"
#include "Serialization/FieldStreams.inl"
#include "Serialization/OStream.hpp"
#include "Types/Vector.inl"
#include "fastdelegate/MakeDelegate.inl"
#include <EASTL/sort.h>
#include <cstdio>

namespace GameCore::AI {
extern MoveType MOVE_ATTACK_CAMP;
extern MoveType MOVE_ATTACK_CIVILIANS;
extern MoveType MOVE_ATTACK_HIGH_PRIORITY;
extern MoveType MOVE_ATTACK_MEDIUM_PRIORITY;
extern MoveType MOVE_ATTACK_LOW_PRIORITY;
extern MoveType MOVE_CHASE_TARGET;
extern MoveType MOVE_COASTAL_RAID;
extern MoveType MOVE_DEFEND_CAMP;
extern MoveType MOVE_GATHER_GOODY_HUT;
extern MoveType MOVE_HEAL;
extern MoveType MOVE_MAKE_MILITARY_FORMATION;
extern MoveType MOVE_PILLAGE_IMPROVEMENT;
extern MoveType MOVE_PILLAGE_DISTRICT;
extern MoveType MOVE_PLUNDER_TRADER;
extern MoveType MOVE_PROMOTE_UNIT;
extern MoveType MOVE_TO_SAFETY;
extern MoveType MOVE_WANDER;
extern MoveType MOVE_WANDER_NEAR_CAMP;
extern MoveType MOVE_WANDER_NEAR_CITY;
extern MoveType MOVE_ATTACK_ENEMY_DISTRICT;
extern MoveType MOVE_AIR_ASSAULT;
extern MoveType MOVE_AIR_DEPLOY;
extern MoveType MOVE_AIR_REBASE;
extern MoveType MOVE_ATTACK_LEADER_FORMATION;
extern MoveType MOVE_ATTACK_SUPPORT_FORMATION;
extern MoveType MOVE_BARBARIAN_RAMPAGE;
extern MoveType MOVE_ZOMBIE_HORDE;
extern AiTargetType TARGET_BARBARIAN_CAMP;
extern AiTargetType TARGET_TRADER;
extern AiTargetType TARGET_CIVILIAN;
extern AiTargetType TARGET_RELIGIOUS_UNIT;
extern AiTargetType TARGET_ENEMY_IMPROVEMENT;
extern AiTargetType TARGET_ENEMY_PASSIVE_DISTRICT;
extern AiTargetType TARGET_HIGH_PRIORITY_UNIT;
extern AiTargetType TARGET_MEDIUM_PRIORITY_UNIT;
extern AiTargetType TARGET_LOW_PRIORITY_UNIT;
}

// Linux XP2 RVA 0x2196370
bool GameCore::AI::Tactical::IsInitialized() const {
    return m_Initialized;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x2197260
void Tactical::PlotChaseTargetMoves() {
    GatherUnitMoveList();
    if (m_UnitsForMove.size()) ExecuteChaseTargetMoves();
}

// Linux XP2 RVA 0x21a0970
void Tactical::RemoveUnitFromTurnList(GameCore::IDType unit) {
    if (std::find(m_CurrentTurnUnits.begin(), m_CurrentTurnUnits.end(), unit) != m_CurrentTurnUnits.end())
        m_usedUnits.push_back(unit);
}

// Linux XP2 RVA 0x2196310
void Tactical::AddPlayerAgenda(GameCore::AgendaTypes agenda) {
    m_prioritizedMoves.edit().Modify(agenda, MoveListType::TACTICAL_MOVE_LIST,
                                    m_pPlayer->GetHandicap());
    m_prioritizedMoves.edit().Update();
}

// Linux XP2 RVA 0x2195f40
void Tactical::DoTurnActivate(Control::ControlPriority priority, bool firstActivation) {
    if (priority == m_controlPriority.get() && firstActivation) EstablishPriorities();
}

// Linux XP2 RVA 0x2195f60
bool Tactical::DoTurn(Control::ControlPriority priority) {
    if (priority == m_controlPriority.get() && !m_pPlayer->IsHuman()) {
        RecruitUnits();
        AssignMoves();
    }
    return true;
}

// Linux XP2 RVA 0x2196490
void Tactical::RecruitUnits() {
    m_CurrentTurnUnits.clear();
    TacticalAiRecruiter evaluator;
    m_pPlayer->GetAiControlManager().RecruitUnits(Control::ControlPriority{3},
                                                  m_controlId.get(), &evaluator, 0, false);
    m_pPlayer->GetAiControlManager().GetMyUnits(m_controlId.get(), m_CurrentTurnUnits);
}

// Linux XP2 RVA 0x2196470
void Tactical::EstablishPriorities() {
    m_prioritizedMoves.edit().Update();
}

// Linux XP2 RVA 0x2195f90
void Tactical::DoTurnEnd(Control::ControlPriority) {
    IdList myUnits;
    m_pPlayer->GetAiControlManager().GetMyUnits(m_controlId.get(), myUnits);
    IdList::iterator it = myUnits.begin();
    for (; it != myUnits.end(); ++it) {
        Unit::Instance* unit = m_pPlayer->GetUnits().Find(*it);
        if (!unit) continue;
        unit->SetAiController(UINT32_MAX);
    }
}

// Linux XP2 RVA 0x2196510
void Tactical::AssignMoves() {
    const MoveList& moves = m_prioritizedMoves.get();
    for (auto it = moves.begin(); it != moves.end(); ++it) {
        m_UnitsForMove.clear();
        m_usedUnits.clear();
        const MoveType currentMove = it->GetType();
        if (currentMove == MOVE_ATTACK_CAMP) PlotBarbarianCampMoves();
        else if (currentMove == MOVE_ATTACK_CIVILIANS) PlotCivilianAttackMoves();
        else if (currentMove == MOVE_ATTACK_HIGH_PRIORITY) PlotAttackUnitMoves(TARGET_HIGH_PRIORITY_UNIT, true);
        else if (currentMove == MOVE_ATTACK_MEDIUM_PRIORITY) PlotAttackUnitMoves(TARGET_MEDIUM_PRIORITY_UNIT, false);
        else if (currentMove == MOVE_ATTACK_LOW_PRIORITY) PlotAttackUnitMoves(TARGET_LOW_PRIORITY_UNIT, false);
        else if (currentMove == MOVE_CHASE_TARGET) PlotChaseTargetMoves();
        else if (currentMove == MOVE_COASTAL_RAID) PlotCoastalRaids();
        else if (currentMove == MOVE_DEFEND_CAMP) PlotCampDefenseMoves();
        else if (currentMove == MOVE_GATHER_GOODY_HUT) PlotGoodyHutMoves();
        else if (currentMove == MOVE_HEAL) PlotHealMoves();
        else if (currentMove == MOVE_MAKE_MILITARY_FORMATION) PlotMakeFormationMoves();
        else if (currentMove == MOVE_PILLAGE_IMPROVEMENT) PlotPillageMoves(TARGET_ENEMY_IMPROVEMENT);
        else if (currentMove == MOVE_PILLAGE_DISTRICT) PlotPillageMoves(TARGET_ENEMY_PASSIVE_DISTRICT);
        else if (currentMove == MOVE_PLUNDER_TRADER) PlotPlunderTrader();
        else if (currentMove == MOVE_PROMOTE_UNIT) PlotPromotionMoves();
        else if (currentMove == MOVE_TO_SAFETY) PlotMoveToSafety();
        else if (currentMove == MOVE_WANDER) PlotWanderMoves();
        else if (currentMove == MOVE_WANDER_NEAR_CAMP) PlotWanderNearCampMoves();
        else if (currentMove == MOVE_WANDER_NEAR_CITY) PlotWanderNearCityMoves();
        else if (currentMove == MOVE_ATTACK_ENEMY_DISTRICT) PlotAttackDistrictMoves();
        else if (currentMove == MOVE_AIR_ASSAULT) PlotAirAssaultMoves();
        else if (currentMove == MOVE_AIR_DEPLOY) PlotAirDeployMoves();
        else if (currentMove == MOVE_AIR_REBASE) PlotAirRebaseMoves();
        else if (currentMove == MOVE_ATTACK_LEADER_FORMATION) PlotLeaderFormationMoves();
        else if (currentMove == MOVE_ATTACK_SUPPORT_FORMATION) PlotSupportFormationMoves();
        else if (currentMove == MOVE_BARBARIAN_RAMPAGE) PlotBarbarianRampageMoves();
        else if (currentMove == MOVE_ZOMBIE_HORDE) PlotZombieHordeMoves();
        for (const unsigned int id : m_usedUnits) {
            const auto found = std::find(m_CurrentTurnUnits.begin(), m_CurrentTurnUnits.end(), id);
            if (found != m_CurrentTurnUnits.end()) m_CurrentTurnUnits.erase(found);
        }
    }
}

// Linux XP2 RVA 0x21975e0
void Tactical::PlotCampDefenseMoves() {
    GameCore::Interfaces::ILogFile1* log =
        Context::Globals::GetLogging()->GetLogFile(AI_TACTICAL_LOGGING);
    auto it = m_pPlayer->GetTargets().begin();
    for (; it != m_pPlayer->GetTargets().end(); ++it) {
        if (it->TargetType != TARGET_BARBARIAN_CAMP) continue;
        const Map::Plot::Instance* plot = Context::Globals::GetMap()->GetPlot(it->Location);
        if (!FindClosestUnit(plot, 3, UnitAITypes{4})) continue;
        if (log && log->IsEnabled()) {
            log->Message("%d, %d, %s, %s, , %s (%d), AT: %d %d",
                         Context::Globals::GetGame()->GetCurrentGameTurn(), m_pPlayer->GetID(),
                         "Barb. Camp Defense", Targets::TargetName(TARGET_BARBARIAN_CAMP),
                         Definitions::GetUnitDefinitions().At(uint(m_UnitsForMove[0].GetUnitType()))
                             ->GetUnitType(),
                         m_UnitsForMove[0].GetID(), plot->GetLocation().x,
                         plot->GetLocation().y);
        }
        ExecuteCampDefense(plot->GetLocation());
    }
}

// Linux XP2 RVA 0x2198100
void Tactical::PlotPlunderTrader() {
    const int TURNS_TO_PILLAGE = 1;
    const Map::Instance* map = Context::Globals::GetMap();
    GameCore::Interfaces::ILogFile1* log =
        Context::Globals::GetLogging()->GetLogFile(AI_TACTICAL_LOGGING);
    m_UnitsForMove.clear();
    auto it = m_pPlayer->GetTargets().begin();
    for (; it != m_pPlayer->GetTargets().end(); ++it) {
        if (it->TargetType != TARGET_TRADER) continue;
        const PlotCoord& location = it->Location;
        const Map::Plot::Instance* plot = map->GetPlot(location);
        if (!FindUnitsInStrikingDistance(plot, TURNS_TO_PILLAGE, false, false, UnitAITypes{-1}))
            continue;
        if (log && log->IsEnabled()) {
            log->Message("%d, %d, %s, %s, %s, %s (%d), Available Units: %d",
                         Context::Globals::GetGame()->GetCurrentGameTurn(), m_pPlayer->GetID(),
                         "Plunder Trader", Targets::TargetName(TARGET_TRADER), "?",
                         Definitions::GetUnitDefinitions()
                             .At(uint(m_UnitsForMove[0].GetUnitType()))->GetUnitType(),
                         m_UnitsForMove[0].GetID(), m_UnitsForMove.size());
        }
        ExecutePlunder(*it);
    }
}

// Linux XP2 RVA 0x21a3520
TacticalUnit::TacticalUnit()
    : m_intermediateLocation() {
    m_iID = 0;
    m_iAuxData = 0;
    m_iMovesToTarget = -1;
    m_pTarget = nullptr;
    m_unitType = static_cast<GameCore::UnitTypes>(-1);
    m_expectedTargetDamage = 0;
    m_expectedSelfDamage = 0;
}

// Linux XP2 RVA 0x219b860
void Tactical::PlotBarbarianRampageMoves() {
    GameCore::Interfaces::ILogFile1* log =
        Context::Globals::GetLogging()->GetLogFile(AI_TACTICAL_LOGGING);
    const Map::Instance* map = Context::Globals::GetMap();
    const Barbarian::Manager& barbarianManager = Barbarian::Manager::Get();
    const Player::Units& unitList = m_pPlayer->GetUnits();
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > rampagingTribes;
    barbarianManager.GetRampagingTribes(rampagingTribes);

    for (const unsigned int& unitId : m_CurrentTurnUnits) {
        Unit::Instance* unit = unitList.Find(unitId);
        if (!unit || unit->IsDelayedDeath()) continue;
        if (unit->GetBarbarianTribeIndex() < 0 ||
            std::find(rampagingTribes.begin(), rampagingTribes.end(),
                      unit->GetBarbarianTribeIndex()) == rampagingTribes.end()) continue;
        const PlayerTypes rampageTarget =
            barbarianManager.GetRampageTarget(unit->GetBarbarianTribeIndex());
        if (rampageTarget == PlayerTypes{-1}) continue;

        const AiTarget* bestTarget = nullptr;
        int closestDistance = 0;
        bool bestTargetHasNoAttack = true;
        for (const AiTarget& target : m_pPlayer->GetTargets()) {
            if (target.TargetId.GetOwner() != rampageTarget) continue;
            if (bestTarget && !bestTargetHasNoAttack &&
                closestDistance <= map->GetPlotDistance(target.Location, unit->GetLocation()))
                continue;
            const Planning::Instance::TargetInformation* targetInfo =
                unit->GetAiPlanner()->TargetInfo(target.TargetId, target.TargetType);
            if (!targetInfo) continue;
            if (targetInfo->NumAttackPositions > 0) {
                closestDistance = map->GetPlotDistance(target.Location, unit->GetLocation());
                bestTargetHasNoAttack = false;
                bestTarget = &target;
            } else {
                if (bestTarget && (!bestTargetHasNoAttack ||
                    closestDistance <= map->GetPlotDistance(target.Location, unit->GetLocation())))
                    continue;
                closestDistance = map->GetPlotDistance(target.Location, unit->GetLocation());
                bestTarget = &target;
            }
        }

        if (bestTarget) {
            TacticalUnit tacticalUnit;
            tacticalUnit.SetID(static_cast<int>(unit->GetID()));
            tacticalUnit.SetUnitType(unit->GetType());
            const Map::Plot::Instance* plot = map->GetPlot(bestTarget->Location);
            tacticalUnit.SetTarget(plot);
            m_UnitsForMove.push_back(tacticalUnit);
            if (log && log->IsEnabled()) {
                const int turn = Context::Globals::GetGame()->GetCurrentGameTurn();
                const PlayerTypes playerId = m_pPlayer->GetID();
                const char* targetName = Targets::TargetName(bestTarget->TargetType);
                const auto* definition = Definitions::GetUnitDefinitions().At(uint(unit->GetType()));
                const char* unitType = definition->GetUnitType();
                const int id = unit->GetID();
                log->Message("%d, %d, %s, %s, %s, %s (%d), %d:%d", turn, playerId,
                             "Barbarian Rampage", targetName, "?", unitType, id,
                             bestTarget->Location.x, bestTarget->Location.y);
            }
            ExecuteAttack(*bestTarget, plot, false, false);
            continue;
        }

        if (!barbarianManager.GetClansManager().IsActive()) continue;
        const Barbarian::Instance* source =
            barbarianManager.GetTribe(unit->GetBarbarianTribeIndex());
        if (!source) continue;
        const City::Instance* city = source->GetNearestPlayerCity(16, rampageTarget);
        if (city) MoveToEmptySpaceNearTarget(unit, city->GetLocation(), false);
    }
}

// Linux XP2 RVA 0x2198bd0
void Tactical::PlotWanderNearCampMoves() {
    const int BARBARIAN_WANDER_RANGE = 5;
    const Map::Instance* const& map = Context::Globals::GetMap();
    const Player::Units& unitList = m_pPlayer->GetUnits();
    const InfluenceMap& influenceMap = m_pPlayer->GetInfluenceMap();
    const Map::Player::Visibility::Instance& visibility =
        Context::Globals::GetPlayerVisibility(m_pPlayer->GetID());
    GameCore::Random::RandomNumberDelegate fcn =
        fastdelegate::MakeDelegate(Context::Globals::GetGame(), &Game::Instance::GetRandNum);
    GameCore::Interfaces::ILogFile1* log =
        Context::Globals::GetLogging()->GetLogFile(AI_TACTICAL_LOGGING);

    for (unsigned int& unitId : m_CurrentTurnUnits) {
        Unit::Instance* unit = unitList.Find(unitId);
        if (!unit || unit->GetAIType() < UnitAITypes{3} ||
            unit->GetBarbarianTribeIndex() < 0 || !(unit->GetMovesRemaining() > FixedPoint(0)))
            continue;

        const PlotCoord campLocation = m_pPlayer->GetSignals().RequestCampLocation.Dispatch(
            PlayerTypes(m_pPlayer->GetID()), unit->GetBarbarianTribeIndex());
        if (!campLocation.IsValid()) continue;
        const IDType cityId =
            map->GetPlot(campLocation)->GetCityAttributes().GetOwningCity().GetID();
        Utilities::WeightedVector<PlotCoord, 1> kTargetList;
        const Planning::Instance* planning = unit->GetAiPlanner();
        const uint uiLayerID = unit->GetLocationLayer();
        for (const Planning::Instance::MoveInformation& goal : *planning) {
            const Map::ComponentIDFixedVector& plotUnits = Context::Globals::GetMap()
                ->GetUnits().GetUnits(goal.ReachablePosition, uiLayerID);
            if (Unit::Placement::HasVisibleEnemyUnit(m_pPlayer->GetID(), plotUnits) ||
                Unit::Placement::GetFriendlyUnitsOfTypeCount(unit->GetFormation(), plotUnits, false))
                continue;
            if (goal.NumTurns != 1 ||
                map->GetPlotDistance(campLocation, goal.ReachablePosition) > BARBARIAN_WANDER_RANGE)
                continue;
            if (cityId != IDType(-1) &&
                map->GetPlot(goal.ReachablePosition)->GetCityAttributes().GetOwningCity().GetID() != cityId)
                continue;
            int weight = 1 + (influenceMap.GetInfluence(goal.ReachablePosition) < 1);
            if (!visibility.IsRevealed(goal.ReachablePosition)) weight *= 2;
            kTargetList.push_back(goal.ReachablePosition, weight);
        }

        if (kTargetList.size() > 0) {
            const PlotCoord target = kTargetList.ChooseAtRandom(&fcn, "Random Direction");
            Unit::Operations::Manager::Edit().Add(
                unit, Unit::Operations::MoveTo::MakeRequest(target.x, target.y, 0),
                Unit::Operations::USE_REQUEST);
            if (log && log->IsEnabled()) {
                const int turn = Context::Globals::GetGame()->GetCurrentGameTurn();
                const PlayerTypes playerId = m_pPlayer->GetID();
                const auto* definition = Definitions::GetUnitDefinitions().At(uint(unit->GetType()));
                log->Message("%d, %d, %s, , , %s (%d), Move To: %d %d", turn, playerId,
                             "Wander", definition->GetUnitType(), unit->GetID(), target.x, target.y);
            }
        } else {
            Unit::Operations::Manager::Edit().Add(
                unit, Unit::Operations::MoveTo::MakeRequest(campLocation.x, campLocation.y, 0x1000),
                Unit::Operations::USE_REQUEST);
            if (log && log->IsEnabled()) {
                const int turn = Context::Globals::GetGame()->GetCurrentGameTurn();
                const PlayerTypes playerId = m_pPlayer->GetID();
                const auto* definition = Definitions::GetUnitDefinitions().At(uint(unit->GetType()));
                log->Message("%d, %d, %s, , , %s (%d), Move To: %d %d", turn, playerId,
                             "Wander Back to Camp", definition->GetUnitType(), unit->GetID(),
                             campLocation.x, campLocation.y);
            }
        }
        unit->FinishMoves();
        unit->SetProcessedTurn(true);
    }
}

// Linux XP2 RVA 0x219db00
void Tactical::PlanCombatMoves(const UnitList& units, const TargetList& targets,
                               CombatOrderVector& orders, bool mustBeEqualAttack,
                               bool maximizeSurvival) {
    if (!units.size()) return;
    orders.clear();
    orders.resize(units.size());

    struct TargetDamageInfo {
        Player::ComponentID id;
        PlotCoord location;
        int threshold;
        int damage;
        int garrisonHeal;
        bool outerDefense;
        bool capture;
        bool religious;
        bool barbarian;
        bool plunder;
        ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0>> assigned;

        TargetDamageInfo()
            : location(PlotCoord()), threshold(0), damage(0), garrisonHeal(0),
              outerDefense(false), capture(false), religious(false), barbarian(false),
              plunder(false) {}
    };
    struct AttackInfo {
        int unit;
        int target;
        int damage;
        int turn;
        int profit;

        AttackInfo(int iUnit, int iTarget, int iDamage, int iTurn)
            : unit(iUnit), target(iTarget), damage(iDamage), turn(iTurn), profit(0) {}
    };
    struct PlotInfo {
        PlotCoord location;
        ::Types::Vector<AttackInfo, ::Types::LinearAlloc::Default<1, 0>> attacks;
        int assignedUnit;
        int assignedTarget;

        PlotInfo() : location(PlotCoord()), assignedUnit(-1), assignedTarget(-1) {}
    };

    const FixedPoint excessDamageFraction(1.1f);
    ::Types::Vector<TargetDamageInfo, ::Types::LinearAlloc::Default<1, 0>> targetDamageInfo;
    targetDamageInfo.reserve(targets.size());
    ::Types::Vector<PlotInfo, ::Types::LinearAlloc::Default<1, 0>> potentialAttacks;
    int targetIndex = -1;
    for (const AiTarget& target : targets) {
        ++targetIndex;
        TargetDamageInfo& current = targetDamageInfo.emplace_back();
        current.id = target.TargetId;

        if (target.TargetId.GetType() == 1) {
            const Unit::Instance* targetUnit = Unit::CManager::GetUnit(current.id);
            if (!targetUnit) continue;
            current.threshold = (excessDamageFraction * FixedPoint(targetUnit->GetMaxDamage())).AsInt() -
                                targetUnit->GetDamage();
            current.location = targetUnit->GetLocation();
            current.capture = target.TargetType == TARGET_CIVILIAN || target.TargetType == TARGET_TRADER;
            current.religious = target.TargetType == TARGET_RELIGIOUS_UNIT;
            current.barbarian = targetUnit->IsBarbarian();
            current.plunder = target.TargetType == TARGET_TRADER;
        } else if (target.TargetId.GetType() == 3) {
            const District::Instance* district = City::CManager::GetDistrict(current.id);
            if (!district || (!district->CanAttack() && !district->IsCityCenter())) continue;
            const DefenseTypes garrison = DefenseTypes::DISTRICT_DEFENSE_GARRISON;
            const DefenseTypes outer = DefenseTypes::DISTRICT_DEFENSE_OUTER;
            current.threshold = (excessDamageFraction * FixedPoint(district->GetMaxDamage(garrison))).AsInt() -
                                district->GetDamage(garrison);
            current.location = district->GetLocation();
            current.garrisonHeal = Context::Globals::GetParameters()->COMBAT_HEAL_CITY_GARRISON();
            current.outerDefense = district->GetMaxDamage(outer) > district->GetDamage(outer);
        }

        const Map::Instance* map = Context::Globals::GetMap();
        const Map::UnitContainer& mapUnits = map->GetUnits();
        uint unitIndex = 0;
        for (const Unit::Instance* unit : units) {
            if (!(unit->GetMovesRemaining() > FixedPoint(0))) {
                ++unitIndex;
                continue;
            }
            const bool unitHasMoved = unit->HasMoved();
            if (!unit->GetAiPlanner()) continue;
            const Planning::Instance* planner = unit->GetAiPlanner();
            const uint currentUnit = unitIndex++;
            const Planning::Instance::TargetInformation* attackInfo =
                planner->TargetInfo(current.id, AiTargetType{-1});
            if (!attackInfo) continue;

            const bool highPriority = target.TargetType == TARGET_HIGH_PRIORITY_UNIT;
            const bool useMaxMelee = unit->GetDefinition()->IsUseMaxMeleeTrainedStrength();
            const uint layer = unit->GetLocationLayer();
            for (int attack = 0; attack < attackInfo->NumAttackPositions; ++attack) {
                const int cost = attackInfo->ExpectedSelfDamage[attack] +
                                 attackInfo->ExpectedReturnDamage[attack];
                if (!highPriority && !useMaxMelee &&
                    ((mustBeEqualAttack && cost > attackInfo->ExpectedDamage[attack] +
                                                 attackInfo->ExpectedTargetReturnDamage[attack]) ||
                     (maximizeSurvival && cost > unit->GetMaxDamage() - unit->GetDamage())))
                    continue;

                const int turn = attackInfo->AttackTurn[attack];
                const PlotCoord& position = attackInfo->AttackPositions[attack];
                if ((unit->GetAIType() == UnitAITypes{4} || (turn == 1 && unitHasMoved)) &&
                    position != unit->GetLocation())
                    continue;

                bool validLocation = true;
                const Map::ComponentIDFixedVector& plotUnits = mapUnits.GetUnits(position, layer);
                for (const Player::ComponentID& unitId : plotUnits) {
                    const Unit::Instance* plotUnit = Unit::CManager::GetUnit(unitId);
                    if (!plotUnit || plotUnit->IsDelayedDeath() || unitId == current.id) continue;
                    if (unitId.GetOwner() == unit->GetOwner() &&
                        plotUnit->GetAiController() == unit->GetAiController() &&
                        plotUnit->GetMovesRemaining() == FixedPoint(0))
                        continue;
                    if (plotUnit->GetFormationClass() == unit->GetFormationClass()) {
                        validLocation = false;
                        break;
                    }
                }
                if (!validLocation) continue;

                auto positionInfo = std::find_if(
                    potentialAttacks.begin(), potentialAttacks.end(),
                    [&position](const PlotInfo& plot) { return plot.location == position; });
                if (positionInfo == potentialAttacks.end()) {
                    potentialAttacks.emplace_back();
                    positionInfo = potentialAttacks.end() - 1;
                    positionInfo->location = position;
                }
                positionInfo->attacks.push_back(
                    AttackInfo(static_cast<int>(currentUnit), targetIndex,
                               attackInfo->ExpectedDamage[attack], turn));
            }
        }
    }

    using namespace GENERALIZEDASSIGNMENT_ALGORITHM;
    const auto profit = [&](unsigned int unit, unsigned int plot, int) {
        int best = 0;
        for (AttackInfo& attack : potentialAttacks[plot].attacks) {
            if (attack.unit != static_cast<int>(unit)) continue;
            TargetDamageInfo& goal = targetDamageInfo[attack.target];
            const bool enoughDamage = goal.damage >= goal.threshold;
            if (std::find(goal.assigned.begin(), goal.assigned.end(), static_cast<int>(unit)) !=
                goal.assigned.end())
                return static_cast<unsigned int>(attack.damage / attack.turn + (enoughDamage ? 100 : 0));
            attack.profit = enoughDamage ? 100 - goal.damage + goal.threshold : attack.damage / attack.turn;
            if (goal.barbarian) attack.profit = static_cast<int>(float(attack.profit) * 0.8f);
            best = std::max(best, attack.profit);
        }
        return static_cast<unsigned int>(best);
    };
    const auto setup = [](IntVector&) {};
    const auto unitWeight = [](unsigned int, unsigned int) { return 1u; };
    const auto plotCapacity = [](unsigned int) { return 1u; };
    const auto assign = [&](unsigned int unit, int plot, int oldPlot, int) {
        if (oldPlot >= 0) {
            PlotInfo& previous = potentialAttacks[static_cast<unsigned int>(oldPlot)];
            for (const AttackInfo& attack : previous.attacks) {
                if (attack.unit != static_cast<int>(unit)) continue;
                TargetDamageInfo& goal = targetDamageInfo[attack.target];
                auto assigned = std::find(goal.assigned.begin(), goal.assigned.end(), static_cast<int>(unit));
                if (assigned == goal.assigned.end()) continue;
                goal.assigned.erase(assigned);
                if (attack.turn == 1) goal.damage -= attack.damage;
            }
            previous.assignedUnit = -1;
            previous.assignedTarget = -1;
        }

        PlotInfo& destination = potentialAttacks[static_cast<unsigned int>(plot)];
        const int displaced = destination.assignedUnit;
        if (displaced >= 0) {
            for (const AttackInfo& attack : destination.attacks) {
                if (attack.unit != displaced || attack.target != destination.assignedTarget) continue;
                TargetDamageInfo& goal = targetDamageInfo[attack.target];
                auto assigned = std::find(goal.assigned.begin(), goal.assigned.end(), displaced);
                if (assigned != goal.assigned.end()) {
                    goal.assigned.erase(assigned);
                    if (attack.turn == 1) goal.damage -= attack.damage;
                }
                break;
            }
        }
        const AttackInfo* bestAttack = nullptr;
        for (const AttackInfo& attack : destination.attacks) {
            if (attack.unit == static_cast<int>(unit) &&
                (!bestAttack || bestAttack->profit < attack.profit))
                bestAttack = &attack;
        }
        if (bestAttack) {
            TargetDamageInfo& goal = targetDamageInfo[bestAttack->target];
            goal.assigned.push_back(static_cast<int>(unit));
            if (bestAttack->turn == 1) goal.damage += bestAttack->damage;
            destination.assignedUnit = static_cast<int>(unit);
            destination.assignedTarget = bestAttack->target;
        }
        return displaced;
    };
    const auto singleKnapsack = [](IntVector weights, IntVector profits, unsigned int capacity) {
        IntVector selected(weights.size(), 0);
        if (capacity) {
            const auto best = std::max_element(profits.begin(), profits.end());
            if (best != profits.end() && *best > 0) selected[best - profits.begin()] = 1;
        }
        return selected;
    };
    const IntVector assignments = generalized_assignment(
        units.size(), potentialAttacks.size(), setup, profit, unitWeight, plotCapacity,
        assign, singleKnapsack, 1);

    for (uint i = 0; i < units.size(); ++i) {
        if (assignments[i] < 0) continue;
        CombatOrders& order = orders[i];
        const PlotInfo& position = potentialAttacks[static_cast<uint>(assignments[i])];
        for (const AttackInfo& attack : position.attacks) {
            if (attack.unit != static_cast<int>(i)) continue;
            const TargetDamageInfo& goal = targetDamageInfo[attack.target];
            if (std::find(goal.assigned.begin(), goal.assigned.end(), static_cast<int>(i)) ==
                goal.assigned.end())
                continue;
            order.SourceUnit.Set(units[i]->GetComponentID());
            order.MovePosition = position.location;
            order.CurrentPosition = units[i]->GetLocation();
            order.AttackPosition = attack.turn == 1 ? goal.location : PlotCoord();
            order.MoveIndex = 1;
            order.MyDamage = units[i]->GetDamage();
            order.TargetIsReligious = goal.religious;
            order.TargetMustBeCaptured = goal.capture;
            order.TargetMustBePlundered = goal.plunder;
            break;
        }
    }

    const Map::Instance* map = Context::Globals::GetMap();
    const auto orderSort = [map](const CombatOrders& left, const CombatOrders& right) {
        if (left.MovePosition.IsValid() != right.MovePosition.IsValid())
            return left.MovePosition.IsValid();
        if (left.CurrentPosition.IsValid() != right.CurrentPosition.IsValid())
            return !left.CurrentPosition.IsValid();
        if (left.MovePosition.IsValid() && left.MovePosition == right.CurrentPosition) return false;
        if (left.CurrentPosition.IsValid() && left.CurrentPosition == right.MovePosition) return true;
        const int leftDistance = map->GetPlotDistance(left.CurrentPosition, left.MovePosition);
        const int rightDistance = map->GetPlotDistance(right.CurrentPosition, right.MovePosition);
        if (leftDistance != rightDistance) return leftDistance < rightDistance;
        if (left.MyDamage != right.MyDamage) return left.MyDamage < right.MyDamage;
        return left.SourceUnit.GetID() < right.SourceUnit.GetID();
    };
    eastl::stable_sort(orders.begin(), orders.end(), orderSort);
}

// Linux XP2 RVA 0x219e910
void Tactical::ExecuteAttack(const CombatOrderVector& orders) {
    const Map::UnitContainer& mapUnits = Context::Globals::GetMap()->GetUnits();
    const Player::Units& unitList = m_pPlayer->GetUnits();
    for (const CombatOrders& order : orders) {
        if (order.MoveIndex < 0) continue;
        Unit::Instance* unit = unitList.Find(order.SourceUnit.GetID());
        if (!unit || unit->IsDelayedDeath()) continue;
        if (unit->GetLocation() != order.MovePosition) {
            Unit::Operations::Manager::Edit().Add(
                unit, Unit::Operations::SwapUnits::MakeRequest(order.MovePosition.x, order.MovePosition.y, 0),
                Unit::Operations::USE_REQUEST);
            if (unit->GetLocation() != order.MovePosition) {
                const Map::ComponentIDFixedVector& plotUnits =
                    mapUnits.GetUnits(order.MovePosition, unit->GetLocationLayer());
                if (Unit::Placement::HasVisibleEnemyUnit(m_pPlayer->GetID(), plotUnits)) continue;
                if (Unit::Placement::GetFriendlyUnitsOfTypeCount(unit->GetFormation(), plotUnits, false)) continue;
                Unit::Operations::Request request =
                    Unit::Operations::MoveTo::MakeRequest(order.MovePosition.x, order.MovePosition.y, 0);
                Unit::Operations::Manager::Edit().Add(unit, request, Unit::Operations::USE_REQUEST);
            }
        }
    }

    for (const CombatOrders& order : orders) {
        if (order.MoveIndex < 0 || order.TargetMustBeCaptured) continue;
        Unit::Instance* unit = unitList.Find(order.SourceUnit.GetID());
        if (!unit || unit->IsDelayedDeath() || !unit->CanMove() || unit->GetBombardCombat() <= 0) continue;
        if (order.AttackPosition.IsValid()) {
            Unit::Operations::Request request;
            Unit::Operations::RangeAttack::MakeRequest(order.AttackPosition, &request);
            Unit::Operations::Manager::Edit().Add(unit, request, Unit::Operations::USE_REQUEST);
        }
        if (order.TargetMustBePlundered) {
            Unit::Commands::Request request = Unit::Commands::PlunderTradeRoute::MakeRequest();
            if (Unit::Commands::Manager::Edit().CanStart(unit, request, false, nullptr))
                Unit::Commands::Manager::Edit().Start(unit, request);
        }
        if (order.TargetIsReligious) {
            Unit::Commands::Request request = Unit::Commands::CondemnHeretic::MakeRequest();
            if (Unit::Commands::Manager::Edit().CanStart(unit, request, false, nullptr))
                Unit::Commands::Manager::Edit().Start(unit, request);
        }
        unit->FinishMoves();
        unit->SetProcessedTurn(true);
        RemoveUnitFromTurnList(unit->GetID());
    }

    for (const CombatOrders& order : orders) {
        if (order.MoveIndex < 0 || order.TargetMustBeCaptured) continue;
        Unit::Instance* unit = unitList.Find(order.SourceUnit.GetID());
        bool preferMelee = false;
        if (unit->GetCombat(false) > unit->GetRangedCombat()) {
            preferMelee = unit->GetAiPlanner() &&
                          unit->GetAiPlanner()->CanReach(order.AttackPosition, 1, false, 0, nullptr);
        }
        if (unit->IsDelayedDeath() || !unit->CanMove() || unit->GetRangedCombat() <= 0 || preferMelee)
            continue;
        if (order.AttackPosition.IsValid()) {
            Unit::Operations::Request request;
            Unit::Operations::RangeAttack::MakeRequest(order.AttackPosition, &request);
            Unit::Operations::Manager::Edit().Add(unit, request, Unit::Operations::USE_REQUEST);
        }
        if (order.TargetMustBePlundered) {
            Unit::Commands::Request request = Unit::Commands::PlunderTradeRoute::MakeRequest();
            if (Unit::Commands::Manager::Edit().CanStart(unit, request, false, nullptr))
                Unit::Commands::Manager::Edit().Start(unit, request);
        }
        if (order.TargetIsReligious) {
            Unit::Commands::Request request = Unit::Commands::CondemnHeretic::MakeRequest();
            if (Unit::Commands::Manager::Edit().CanStart(unit, request, false, nullptr))
                Unit::Commands::Manager::Edit().Start(unit, request);
        }
        unit->FinishMoves();
        unit->SetProcessedTurn(true);
        RemoveUnitFromTurnList(unit->GetID());
    }

    for (const CombatOrders& order : orders) {
        if (order.MoveIndex < 0) continue;
        Unit::Instance* unit = unitList.Find(order.SourceUnit.GetID());
        if (!unit || unit->IsDelayedDeath()) continue;
        if (order.AttackPosition.IsValid()) {
            Unit::Operations::Request request;
            Unit::Operations::MoveTo::MakeRequest(order.AttackPosition, &request);
            request.pkParameters->SetModifiers(0x10);
            Unit::Operations::Manager::Edit().Add(unit, request, Unit::Operations::USE_REQUEST);
        }
        if (order.TargetMustBePlundered) {
            Unit::Commands::Request request = Unit::Commands::PlunderTradeRoute::MakeRequest();
            if (Unit::Commands::Manager::Edit().CanStart(unit, request, false, nullptr))
                Unit::Commands::Manager::Edit().Start(unit, request);
        }
        if (order.TargetIsReligious) {
            Unit::Commands::Request request = Unit::Commands::CondemnHeretic::MakeRequest();
            if (Unit::Commands::Manager::Edit().CanStart(unit, request, false, nullptr))
                Unit::Commands::Manager::Edit().Start(unit, request);
        }
        unit->FinishMoves();
        unit->SetProcessedTurn(true);
        RemoveUnitFromTurnList(unit->GetID());
    }
}

// Linux XP2 RVA 0x2195e90
void Tactical::InitArchive() {
    m_syncArchive.SetID(m_pPlayer->IsParticipant()
        ? Player::ComponentID{m_pPlayer->GetID(), 0, Player::ComponentID::AI_TACTICAL}.GetBits()
        : UINT32_MAX);
    Context::Globals::GetLogging()->SetLogFileName(
        AI_TACTICAL_LOGGING, L"AI_Tactical.csv", 0,
        "Game Turn, Player, Category, Target Type, Target Info, Unit Info, Extra");
    Context::Globals::GetLogging()->SetTypeEnabled(
        AI_TACTICAL_LOGGING, Context::Globals::GetLogging()->IsEnabled(0x10b39140u));
}

} // namespace GameCore::AI


namespace GameCore::AI {

// Linux XP2 RVA 0x2195480
void Tactical::Write(Serialization::OStream& stream) const {
    uint version = 2;
    stream << version;
    stream << m_pPlayer->GetID();
    stream << m_controlId;
    stream << m_prioritizedMoves;
    stream << m_zombieType;
}

// Linux XP2 RVA 0x2195ab0
Tactical::~Tactical() {}

// Linux XP2 RVA 0x2196380
void Tactical::Uninitialize() {
    m_Initialized = false;
    m_syncArchive.SetID(UINT32_MAX);
    if (m_controlId != GameCore::INVALID_ID) {
        m_pPlayer->GetAiControlManager().DestroyController(m_controlId.get());
        m_controlId = GameCore::INVALID_ID;
    }
    if (m_pPlayer) {
        m_pPlayer->GetSignals().OnTurnActivate.Unsubscribe(m_turnActivateSignal);
        m_pPlayer->GetSignals().OnDoTurn.Unsubscribe(m_turnSignal);
        m_pPlayer->GetSignals().OnDoTurnEnd.Unsubscribe(m_turnEndSignal);
        m_pPlayer->GetSignals().OnDoTurnDeactivate.Unsubscribe(m_turnDeactivatedSignal);
    }
}

// Linux XP2 RVA 0x219c2d0
void Tactical::GatherUnitMoveList() {
    const Player::Units& kUnitList = m_pPlayer->EditUnits();
    m_UnitsForMove.clear();
    IdList::const_iterator it = m_CurrentTurnUnits.begin();
    for (; it != m_CurrentTurnUnits.end(); ++it) {
        Unit::Instance* pUnit = kUnitList.Find(*it);
        if (pUnit && !pUnit->HasProcessedTurn()) {
            TacticalUnit unit;
            unit.SetID(pUnit->GetID());
            unit.SetUnitType(pUnit->GetType());
            unit.SetAuxIntData(pUnit->GetCombat(false));
            m_UnitsForMove.push_back(unit);
        }
    }
}

// Linux XP2 RVA 0x21a09f0
void Tactical::ExecuteMoveToPlot(IDType id, PlotCoord kLocation, bool bSaveMoves) {
    Unit::Instance* pUnit = m_pPlayer->GetUnits().Find(id);
    if (!pUnit) return;

    if (kLocation == pUnit->GetLocation()) {
        if (pUnit->IsFortifyable()) {
            Unit::Operations::Manager::Edit().Add(
                pUnit, Unit::Operations::Fortify::MakeRequest(), Unit::Operations::USE_REQUEST);
        }
    } else {
        Unit::Operations::Manager::Edit().Add(
            pUnit, Unit::Operations::MoveTo::MakeRequest(kLocation.x, kLocation.y, 0x10),
            Unit::Operations::USE_REQUEST);
    }

    if (!bSaveMoves) pUnit->FinishMoves();
    if (pUnit->GetMovesRemaining() == FixedPointT<8u>(0))
        RemoveUnitFromTurnList(pUnit->GetID());
    pUnit->SetProcessedTurn(true);
}

// Linux XP2 RVA 0x219f5d0
void Tactical::ExecuteCoastalRaids() {
    const Player::Units& unitList = m_pPlayer->GetUnits();
    for (const TacticalUnit& tacUnit : m_UnitsForMove) {
        Unit::Instance* unit = unitList.Find(tacUnit.GetID());
        if (!unit || !unit->CanMove()) continue;

        if (tacUnit.GetIntermediateLocation().IsValid()) {
            Unit::Operations::Request request;
            Unit::Operations::MoveTo::MakeRequest(tacUnit.GetIntermediateLocation(), &request);
            request.pkParameters->SetModifiers(0x10);
            Unit::Operations::Manager::Edit().Add(
                unit, request, Unit::Operations::USE_REQUEST);
        }

        if (Unit::Operations::CoastalRaid::CanRaidPlot(unit, tacUnit.GetTarget())) {
            Unit::Operations::Request request;
            Unit::Operations::CoastalRaid::MakeRequest(
                tacUnit.GetTarget()->GetLocation(), &request);
            Unit::Operations::Manager::Edit().Add(
                unit, request, Unit::Operations::USE_REQUEST);
        }
    }
}

// Linux XP2 RVA 0x219fe60
void Tactical::ExecuteMovesToSafety() {
    const InfluenceMap& influenceMap = m_pPlayer->GetInfluenceMap();
    ::Types::Vector<PlotCoord, ::Types::LinearAlloc::Default<1, 0> > usedSafetyPoints;
    usedSafetyPoints.reserve(m_UnitsForMove.size());
    ::Types::Vector<TacticalUnit, ::Types::LinearAlloc::Default<1, 0> >::const_iterator it =
        m_UnitsForMove.begin();
    for (; it != m_UnitsForMove.end(); ++it) {
        Unit::Instance* unit = m_pPlayer->GetUnits().Find(it->GetID());
        if (!unit) continue;
        const Map::Plot::Instance* bestPlot = influenceMap.GetSafestMovePlotFor(
            unit, unit->GetFormation()->GetMovesRemaining(), &usedSafetyPoints, false, PlotCoord(), 0);
        if (bestPlot) {
            usedSafetyPoints.push_back(bestPlot->GetLocation());
            ExecuteMoveToPlot(unit->GetID(), bestPlot->GetLocation(), false);
        }
    }
}

// Linux XP2 RVA 0x219fcb0
void Tactical::ExecuteMakeFormationMoves() {
    for (const TacticalUnit& tacUnit : m_UnitsForMove) {
        Unit::Instance* unit = m_pPlayer->GetUnits().Find(tacUnit.GetID());
        Unit::Instance* pairUnit = m_pPlayer->GetUnits().Find(tacUnit.GetAuxIntData());
        if (!unit || !pairUnit || unit->IsDelayedDeath() || pairUnit->IsDelayedDeath()) continue;

        Unit::Commands::Request request;
        if (unit->GetMilitaryFormation() != GameCore::MilitaryFormationTypes{0}) {
            Unit::Commands::FormArmy::MakeRequests(
                m_pPlayer->GetID(), tacUnit.GetAuxIntData(), &request);
        } else {
            Unit::Commands::FormCorps::MakeRequests(
                m_pPlayer->GetID(), tacUnit.GetAuxIntData(), &request);
        }
        if (Unit::Commands::Manager::Edit().CanStart(unit, request, false, nullptr)) {
            Unit::Commands::Manager::Edit().Start(unit, request);
            unit->SetProcessedTurn(true);
            RemoveUnitFromTurnList(unit->GetID());
        }
    }
}

// Linux XP2 RVA 0x21a0b40
PlotCoord Tactical::FindNearbyTarget(Unit::Instance* pUnit, int iRange, AiTargetType eType) {
    const Map::Instance* pMap = Context::Globals::GetMap();
    PlotCoord kBestTarget;
    const Planning::Instance* const& reachblePoints = pUnit->GetAiPlanner();
    int iBestValue = INT_MAX;
    auto it = m_pPlayer->GetTargets().begin();
    for (; it != m_pPlayer->GetTargets().end(); ++it) {
        bool bTypeMatch;
        if (eType == AiTargetType{-1}) {
            bTypeMatch = it->TargetType == TARGET_HIGH_PRIORITY_UNIT ||
                         it->TargetType == TARGET_MEDIUM_PRIORITY_UNIT ||
                         it->TargetType == TARGET_LOW_PRIORITY_UNIT;
        } else {
            bTypeMatch = it->TargetType == eType;
        }
        if (!bTypeMatch) continue;

        PlotCoord kLocation = it->Location;
        const int iDistance = pMap->GetPlotDistance(pUnit->GetLocation(), kLocation);
        if (iDistance == 0) return kLocation;
        if (iDistance >= iRange) continue;
        if (iBestValue >= 2) {
            if (reachblePoints->CanReach(kLocation, 2, false, 0, nullptr)) {
                kBestTarget = kLocation;
                iBestValue = 2;
            }
        } else if (iBestValue == 1) {
            iBestValue = 1;
            if (reachblePoints->CanReach(kLocation, 1, false, 0, nullptr))
                kBestTarget = kLocation;
        }
    }
    return kBestTarget;
}

// Linux XP2 RVA 0x2197f40
void Tactical::PlotPillageMoves(AiTargetType targetType) {
    const Map::Instance* map = Context::Globals::GetMap();
    Interfaces::ILogFile1* log = Context::Globals::GetLogging()->GetLogFile(AI_TACTICAL_LOGGING);
    m_UnitsForMove.clear();
    auto it = m_pPlayer->GetTargets().begin();
    for (; it != m_pPlayer->GetTargets().end(); ++it) {
        if (it->TargetType != targetType) continue;
        const PlotCoord& location = it->Location;
        const Map::Plot::Instance* plot = map->GetPlot(location);
        if (!FindUnitsInStrikingDistance(plot, 1, false, false, m_zombieType)) continue;
        if (log && log->IsEnabled()) {
            log->Message("%d, %d, %s, %s, %s, %s (%d), Available Units: %d",
                         Context::Globals::GetGame()->GetCurrentGameTurn(), m_pPlayer->GetID(),
                         "Pillage Improvement", Targets::TargetName(targetType), "?",
                         Definitions::GetUnitDefinitions()
                             .At(uint(m_UnitsForMove[0].GetUnitType()))->GetUnitType(),
                         m_UnitsForMove[0].GetID(), m_UnitsForMove.size());
        }
        ExecutePillage(*it);
    }
}

// Linux XP2 RVA 0x21982e0
void Tactical::PlotPromotionMoves() {
    m_UnitsForMove.clear();
    Interfaces::ILogFile1* log = Context::Globals::GetLogging()->GetLogFile(AI_TACTICAL_LOGGING);
    IdList::iterator it = m_CurrentTurnUnits.begin();
    for (; it != m_CurrentTurnUnits.end(); ++it) {
        Unit::Instance* pUnit = m_pPlayer->GetUnits().Find(*it);
        if (!pUnit || pUnit->IsDelayedDeath() || !pUnit->GetExperience().CanPromote()) continue;
        TacticalUnit tacUnit;
        tacUnit.SetID(pUnit->GetID());
        tacUnit.SetUnitType(pUnit->GetType());
        tacUnit.SetAuxIntData(pUnit->GetCombat(false));
        m_UnitsForMove.push_back(tacUnit);
        if (log && log->IsEnabled()) {
            log->Message("%d, %d, %s, , , %s (%d), ",
                         Context::Globals::GetGame()->GetCurrentGameTurn(), m_pPlayer->GetID(),
                         "Promote", Definitions::GetUnitDefinitions()
                             .At(uint(pUnit->GetType()))->GetUnitType(), pUnit->GetID());
        }
    }
    if (m_UnitsForMove.size()) ExecutePromotions();
}

// Linux XP2 RVA 0x2197a00
void Tactical::PlotHealMoves() {
    m_UnitsForMove.clear();
    Interfaces::ILogFile1* log = Context::Globals::GetLogging()->GetLogFile(AI_TACTICAL_LOGGING);
    IdList::iterator it = m_CurrentTurnUnits.begin();
    for (; it != m_CurrentTurnUnits.end(); ++it) {
        Unit::Instance* pUnit = m_pPlayer->GetUnits().Find(*it);
        if (!pUnit || pUnit->IsDelayedDeath() || pUnit->GetDamage() <= 0 || pUnit->IsEmbarked())
            continue;
        const InfluenceMap& influenceMap = m_pPlayer->GetInfluenceMap();
        const Map::Plot::Instance* plot = pUnit->GetPlot();
        if (influenceMap.GetInfluence(plot->GetIndex()) > 0) continue;
        TacticalUnit tacUnit;
        tacUnit.SetID(pUnit->GetID());
        tacUnit.SetUnitType(pUnit->GetType());
        tacUnit.SetAuxIntData(pUnit->GetCombat(false));
        m_UnitsForMove.push_back(tacUnit);
        if (log && log->IsEnabled()) {
            log->Message("%d, %d, %s, , , %s (%d), ",
                         Context::Globals::GetGame()->GetCurrentGameTurn(), m_pPlayer->GetID(),
                         "Heal", Definitions::GetUnitDefinitions()
                             .At(uint(pUnit->GetType()))->GetUnitType(), pUnit->GetID());
        }
    }
    if (m_UnitsForMove.size()) ExecuteHealMoves();
}

// Linux XP2 RVA 0x219d260
bool Tactical::MoveToEmptySpaceNearTarget(Unit::Instance* pUnit, PlotCoord kTarget, bool) {
    const Map::Instance* pMap = Context::Globals::GetMap();
    PlotCoord kBestDest;
    const Map::Plot::Instance* plot = pMap->GetPlot(kTarget);
    if (plot) {
        const int range = pUnit->GetRange() < 2 ? 1 : pUnit->GetRange();
        const Planning::Instance* unitPlanning = pUnit->GetAiPlanner();
        if (unitPlanning) {
            const uint uiLayerID = pUnit->GetLocationLayer();
            const Map::UnitContainer& mapUnits = pMap->GetUnits();
            for (const Planning::Instance::MoveInformation& movePlot : *unitPlanning) {
                if (movePlot.NumTurns != 1) continue;
                if (pMap->GetPlotDistance(plot->GetLocation(), movePlot.ReachablePosition) > range)
                    continue;
                const Map::ComponentIDFixedVector& plotUnits =
                    mapUnits.GetUnits(movePlot.ReachablePosition, uiLayerID);
                const int friendlyUnits = Unit::Placement::GetFriendlyUnitsOfTypeCount(
                    pUnit->GetFormation(), plotUnits, false);
                if (friendlyUnits != static_cast<int>(movePlot.ReachablePosition == pUnit->GetLocation()))
                    continue;
                kBestDest = movePlot.ReachablePosition;
                break;
            }
        }
    }
    if (!kBestDest.IsValid()) return false;

    ExecuteMoveToPlot(pUnit->GetID(), kBestDest, false);
    ::fprintf(stdout,
              "Chasing target at: %d, %d. Moving Unit ID: %d. Adjacent hex is: %d, %d. Distance: %d",
              kTarget.x, kTarget.y, pUnit->GetID(), kBestDest.x, kBestDest.y, 0x7fffffff);
    return true;
}

} // namespace GameCore::AI
