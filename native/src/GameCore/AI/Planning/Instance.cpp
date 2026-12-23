#include "GameCore/Player/ComponentID.inl"
#include "Types/VectorCapacity.inl"
#include "FixedPointT.inl"
#include "Types/Vector.inl"
#include "GameCore/AI/Planning/Instance.hpp"
#include "GameCore/AI/AiTarget.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/Combat/Manager.hpp"
#include "GameCore/Combat/Results.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/DefenseTypes.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Formation/Movement.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/UnitContainer.hpp"
#include "GameCore/Unit/CManager.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Placement.hpp"
#include "GameCore/Unit/Sight/Manager.hpp"
#include <algorithm>
#include <utility>

namespace GameCore::AI {
extern AiTargetType TARGET_CIVILIAN;
extern AiTargetType TARGET_ENEMY_COMBAT_DISTRICT;
extern AiTargetType TARGET_HIGH_PRIORITY_UNIT;
extern AiTargetType TARGET_LOW_PRIORITY_UNIT;
extern AiTargetType TARGET_RELIGIOUS_UNIT;
extern AiTargetType TARGET_TRADER;
} // namespace GameCore::AI

namespace GameCore::AI::Planning {

// Linux XP2 RVA 0x213ca10
Instance::const_iterator Instance::begin() const {
    return m_availablePlots.begin();
}

// Linux XP2 RVA 0x213ca20
Instance::const_iterator Instance::end() const {
    return m_availablePlots.end();
}

// Linux XP2 RVA 0x21b9870
Instance::TargetInformation::TargetInformation() : NumAttackPositions(0) {
}

// Linux XP2 RVA 0x21b79b0
Instance::Instance() : m_unit(nullptr), m_kUnitLocation(), m_hasKill(false) {
}

// Linux XP2 RVA 0x21b7a30
void Instance::Initialize(GameCore::Unit::Instance * unit, const GameCore::AI::Targets & targets, int numTurns) {
    m_unit = unit;
    m_combatRange = unit->GetRange();
    m_hasKill = false;
    m_turnsToSearch = numTurns;
    const int radius = m_unit->GetMaxMoves() * numTurns;
    m_availablePlots.reserve(1 + 3 * radius * (radius + 1));
    SetupTargets(targets);
}

// Linux XP2 RVA 0x21b7a90
void Instance::SetupTargets(const GameCore::AI::Targets & targets) {
    const int range = m_unit->GetMaxMoves() * m_turnsToSearch;
    const int maxTargetDistance = range + m_unit->GetRange();
    const GameCore::Map::Instance & map = GameCore::Map::GetInstance();
    const GameCore::PlotCoord unitLocation(m_unit->GetLocation());

    m_availableTargets.clear();
    const uint uiSourceListSize = targets.GetTargetList().size();
    if (!uiSourceListSize) return;

    uint uiAvailableTargetCount = 0;
    auto target = targets.begin();
    const auto targetEnd = targets.end();
    for (; target != targetEnd; ++target) {
        if (map.GetPlotDistance(unitLocation, target->Location) <= maxTargetDistance)
            ++uiAvailableTargetCount;
    }
    if (!uiAvailableTargetCount) return;

    m_availableTargets.reserve(uiAvailableTargetCount);
    target = targets.begin();
    const auto end = targets.end();
    for (; target != end; ++target) {
        if (map.GetPlotDistance(unitLocation, target->Location) > maxTargetDistance) continue;
        GameCore::AI::Planning::Instance::TargetInformation targetInfo;
        m_availableTargets.push_back(std::move(targetInfo));
        GameCore::AI::Planning::Instance::TargetInformation & targetPlan = m_availableTargets.back();
        targetPlan.TargetType = target->TargetType;
        targetPlan.TargetLocation = target->Location;
        targetPlan.TargetId = target->TargetId;
    }
}

// Linux XP2 RVA 0x21b7c50
void Instance::UpdateCachedValues() {
    m_uiUnitLayerID = m_unit->GetLocationLayer();
    m_eUnitDomain = m_unit->GetDomain();
    m_kUnitLocation = m_unit->GetLocation();
    m_eUnitOwner = m_unit->GetOwner();
    m_iUnitRange = m_unit->GetRange();
    m_bUnitCanAttackAfterMoving = m_unit->GetCanAttackAfterMoving();
    m_bUnitIsCombat = m_unit->IsCombat();
    m_bHasReligiousStrength = m_unit->GetReligion().GetReligiousStrength() > 0;
}

// Linux XP2 RVA 0x21b7cc0
void Instance::Execute() {
    if (!m_unit || m_unit->IsDelayedDeath() || m_unit->GetDomain() == static_cast<GameCore::DomainTypes>(1)) return;
    UpdateCachedValues();
    if (m_unit->GetFormation())
        GameCore::Formation::Movement::BreadthFirstSearch(m_unit->GetFormation(), *this, true, m_turnsToSearch, 0x115);
}

// Linux XP2 RVA 0x21b7d20
void Instance::DoCombatSimulations() {
    uint uiTotal = 0;
    for (GameCore::AI::Planning::Instance::TargetInformation & targetInfo : m_availableTargets)
        uiTotal += targetInfo.NumAttackPositions;
    if (!uiTotal) return;

    for (TargetPlanning::iterator itr = m_availableTargets.begin(); itr != m_availableTargets.end(); ++itr) {
        GameCore::AI::Planning::Instance::TargetInformation & targetInfo = *itr;
        if (targetInfo.NumAttackPositions <= 0) continue;

        for (uint uiPosition = 0; uiPosition < static_cast<uint>(targetInfo.NumAttackPositions); ++uiPosition) {
            targetInfo.ExpectedDamage[uiPosition] = 0;
            targetInfo.ExpectedSelfDamage[uiPosition] = 0;
            targetInfo.IsKillAttack[uiPosition] = false;
            targetInfo.ExpectedReturnDamage[uiPosition] = 0;
            targetInfo.ExpectedTargetReturnDamage[uiPosition] = 0;
        }

        GameCore::Combat::Results simulatedCombat;
        simulatedCombat.SetUnit(GameCore::Combat::MEMBER_ATTACKER, m_unit);

        int hitPointsToKill;
        GameCore::Unit::Instance * defendingUnit = nullptr;
        GameCore::District::Instance * defendingDistrict = nullptr;
        if (targetInfo.TargetType >= GameCore::AI::TARGET_CIVILIAN &&
            targetInfo.TargetType <= GameCore::AI::TARGET_HIGH_PRIORITY_UNIT) {
            defendingUnit = GameCore::Unit::CManager::EditUnit(targetInfo.TargetId);
            if (!defendingUnit || defendingUnit->IsDelayedDeath()) continue;
            simulatedCombat.SetUnit(GameCore::Combat::MEMBER_DEFENDER, defendingUnit);
            hitPointsToKill = defendingUnit->GetMaxDamage() - defendingUnit->GetDamage();
        } else if (targetInfo.TargetType == GameCore::AI::TARGET_ENEMY_COMBAT_DISTRICT) {
            defendingDistrict = GameCore::City::CManager::EditDistrict(targetInfo.TargetId);
            if (!defendingDistrict) continue;
            simulatedCombat.SetDistrict(GameCore::Combat::MEMBER_DEFENDER, defendingDistrict);
            hitPointsToKill = defendingDistrict->GetMaxDamage(GameCore::DefenseTypes::DISTRICT_DEFENSE_GARRISON) -
                defendingDistrict->GetDamage(GameCore::DefenseTypes::DISTRICT_DEFENSE_GARRISON);
        } else {
            continue;
        }

        simulatedCombat.SetLocation(targetInfo.TargetLocation);
        GameCore::Combat::Manager::SetCombatTypeFromMembers(&simulatedCombat);
        GameCore::Combat::Manager::AddSupportMembers(&simulatedCombat, 0x40);
        GameCore::Combat::Manager::GenerateCombatResults(&simulatedCombat, true, true);

        int attackDamage = std::max(
            simulatedCombat.GetDamageTo(GameCore::Combat::MEMBER_DEFENDER),
            simulatedCombat.GetDefenseDamageTo(GameCore::Combat::MEMBER_DEFENDER));
        if (targetInfo.TargetType == GameCore::AI::TARGET_CIVILIAN) attackDamage = 150;
        if (targetInfo.TargetType == GameCore::AI::TARGET_TRADER) attackDamage = 150;

        const int attackSelfDamage = simulatedCombat.GetDamageTo(GameCore::Combat::MEMBER_ATTACKER);
        const bool isReligiousCombat = simulatedCombat.GetType() == GameCore::CombatTypes::COMBAT_RELIGIOUS;
        if (!isReligiousCombat) {
            const int religiousDamage = static_cast<int>(static_cast<float>(hitPointsToKill) * 1.5f);
            if (targetInfo.TargetType == GameCore::AI::TARGET_RELIGIOUS_UNIT) attackDamage = religiousDamage;
            if (targetInfo.TargetType == GameCore::AI::TARGET_TRADER) attackDamage = religiousDamage;
        }

        targetInfo.ExpectedDamage[0] = attackDamage;
        targetInfo.ExpectedSelfDamage[0] = attackSelfDamage;
        targetInfo.IsKillAttack[0] = attackDamage >= hitPointsToKill;
        if (attackDamage > hitPointsToKill) m_hasKill = true;
        for (uint uiTargetIndex = 1; uiTargetIndex < static_cast<uint>(targetInfo.NumAttackPositions); ++uiTargetIndex) {
            targetInfo.ExpectedDamage[uiTargetIndex] = targetInfo.ExpectedDamage[0];
            targetInfo.ExpectedSelfDamage[uiTargetIndex] = targetInfo.ExpectedSelfDamage[0];
            targetInfo.IsKillAttack[uiTargetIndex] = targetInfo.IsKillAttack[0];
        }

        const bool religiousAttacker = targetInfo.TargetType == GameCore::AI::TARGET_RELIGIOUS_UNIT &&
            m_unit->GetReligion().GetReligiousStrength() > 0;
        const bool priorityUnit = targetInfo.TargetType >= GameCore::AI::TARGET_LOW_PRIORITY_UNIT &&
            targetInfo.TargetType <= GameCore::AI::TARGET_HIGH_PRIORITY_UNIT;
        if (religiousAttacker || priorityUnit) {
            simulatedCombat.SetUnit(GameCore::Combat::MEMBER_ATTACKER,
                simulatedCombat.GetUnit(GameCore::Combat::MEMBER_DEFENDER));
        } else {
            if (targetInfo.TargetType != GameCore::AI::TARGET_ENEMY_COMBAT_DISTRICT) continue;
            if (simulatedCombat.GetDistrict(GameCore::Combat::MEMBER_DEFENDER)->GetAttackStrength(false) ==
                GameCore::FixedPoint(0)) continue;
            simulatedCombat.SetDistrict(GameCore::Combat::MEMBER_ATTACKER,
                simulatedCombat.GetDistrict(GameCore::Combat::MEMBER_DEFENDER));
        }
        simulatedCombat.SetUnit(GameCore::Combat::MEMBER_DEFENDER, m_unit);
        for (uint uiPosition = 0; uiPosition < static_cast<uint>(targetInfo.NumAttackPositions); ++uiPosition) {
            simulatedCombat.SetLocation(targetInfo.AttackPositions[uiPosition]);
            GameCore::Combat::Manager::SetCombatTypeFromMembers(&simulatedCombat);
            GameCore::Combat::Manager::AddSupportMembers(&simulatedCombat, 0x40);
            GameCore::Combat::Manager::GenerateCombatResults(&simulatedCombat, true, true);
            targetInfo.ExpectedReturnDamage[uiPosition] =
                simulatedCombat.GetDamageTo(GameCore::Combat::MEMBER_DEFENDER);
            targetInfo.ExpectedTargetReturnDamage[uiPosition] =
                simulatedCombat.GetDamageTo(GameCore::Combat::MEMBER_ATTACKER);
        }
    }
}

// Linux XP2 RVA 0x21b8200
void Instance::AddReachablePosition(const GameCore::PlotCoord & location, const GameCore::PlotCoord & parent,
                                    uint numTurns, GameCore::FixedPoint movesRemaining, bool combatOnly) {
    if (!combatOnly && m_availablePlots.size() >= m_availablePlots.capacity()) return;

    const GameCore::Map::Instance * map = GameCore::Context::Globals::GetMap();
    const int mapWidth = map->GetGridWidth();
    const GameCore::Map::Plot::Instance * plot = map->GetPlot(location);
    if (!GameCore::Unit::Placement::IsValidLocation(m_unit->GetFormation(), location, 1, nullptr, INT32_MAX, {})) return;

    if (!combatOnly) {
        iterator itr = m_availablePlots.begin();
        const iterator end = m_availablePlots.end();
        for (; itr != end; ++itr) {
            GameCore::AI::Planning::Instance::MoveInformation & move = *itr;
            if (move.ReachablePosition == location) {
                if (move.NumTurns - 1u >= numTurns ||
                    (move.NumTurns == numTurns && movesRemaining > move.MovesRemaining)) {
                    move.NumTurns = numTurns;
                    move.MovesRemaining = movesRemaining;
                }
                return;
            }
        }

        m_availablePlots.push_back();
        m_availablePlots.back().ReachablePosition = location;
        m_availablePlots.back().NumTurns = numTurns;
        m_availablePlots.back().MovesRemaining = movesRemaining;
        return;
    }

    const bool bPlotIsWater = plot->IsWater();
    const bool bPlotIsCity = plot->IsCity();
    for (GameCore::AI::Planning::Instance::TargetInformation & targetInfo : m_availableTargets) {
        GameCore::PlotCoord moveLocation(location);
        const GameCore::PlotCoord targetLocation(targetInfo.TargetLocation);
        int distance = map->GetPlotDistance(moveLocation, targetLocation);
        const GameCore::AI::AiTargetType targetType = targetInfo.TargetType;
        if (targetType != GameCore::AI::TARGET_ENEMY_COMBAT_DISTRICT &&
            (targetType < GameCore::AI::TARGET_CIVILIAN ||
             targetType > GameCore::AI::TARGET_HIGH_PRIORITY_UNIT)) continue;

        int attackTurn = static_cast<int>(numTurns);
        if (!distance && (!m_combatRange || targetType == GameCore::AI::TARGET_CIVILIAN)) {
            if ((m_eUnitDomain == static_cast<GameCore::DomainTypes>(2) && bPlotIsWater) ||
                (m_eUnitDomain == static_cast<GameCore::DomainTypes>(0) && !bPlotIsWater && !bPlotIsCity))
                continue;
            moveLocation = parent;
        } else {
            const bool checkForNextTurnAttack = !m_combatRange && distance == 1 &&
                (movesRemaining == GameCore::FixedPoint(0) || moveLocation == m_kUnitLocation);
            if (checkForNextTurnAttack) {
                const GameCore::Map::ComponentIDFixedVector & mapLayerUnits =
                    map->GetUnits().GetUnits(targetLocation, m_uiUnitLayerID);
                bool canMoveAndAttack = true;
                for (const GameCore::Player::ComponentID & plotUnit : mapLayerUnits) {
                    if (plotUnit.GetOwner() != m_eUnitOwner) {
                        canMoveAndAttack = false;
                        break;
                    }
                }
                if (canMoveAndAttack) distance = 0;
            }
            if (movesRemaining == GameCore::FixedPoint(0) ||
                (moveLocation != m_kUnitLocation && !m_bUnitCanAttackAfterMoving))
                ++attackTurn;
        }

        if (distance > m_combatRange || targetInfo.NumAttackPositions >=
            GameCore::AI::Planning::Instance::TargetInformation::MAX_NUMBER_ATTACK_POSITIONS)
            continue;
        if (m_eUnitDomain == static_cast<GameCore::DomainTypes>(2)) {
            if (!m_iUnitRange && map->GetPlotUnchecked(targetLocation)->IsWater()) continue;
            if (m_iUnitRange > 0 && map->GetPlotUnchecked(moveLocation)->IsWater()) continue;
        }
        if (distance > 0 && (targetType == GameCore::AI::TARGET_CIVILIAN ||
                             targetType == GameCore::AI::TARGET_RELIGIOUS_UNIT ||
                             targetType == GameCore::AI::TARGET_TRADER)) continue;

        bool alreadyOnList = false;
        for (int i = 0; i < targetInfo.NumAttackPositions; ++i) {
            if (targetInfo.AttackPositions[i] == moveLocation) {
                alreadyOnList = true;
                break;
            }
        }
        if (alreadyOnList) continue;

        const bool isReligiousCombat = targetType == GameCore::AI::TARGET_RELIGIOUS_UNIT &&
            m_bHasReligiousStrength;
        if (!isReligiousCombat && !m_bUnitIsCombat) continue;
        if (targetType == GameCore::AI::TARGET_RELIGIOUS_UNIT && !isReligiousCombat &&
            GameCore::Game::DiplomaticRelations::Get().GetWarType(
                m_eUnitOwner, targetInfo.TargetId.GetOwner()) == static_cast<GameCore::WarTypes>(-1)) continue;
        if (targetType >= GameCore::AI::TARGET_CIVILIAN &&
            targetType <= GameCore::AI::TARGET_HIGH_PRIORITY_UNIT) {
            const GameCore::Unit::Instance * defendingUnit =
                GameCore::Unit::CManager::GetUnit(targetInfo.TargetId);
            if (!defendingUnit || defendingUnit->IsDelayedDeath()) continue;
        } else if (targetType == GameCore::AI::TARGET_ENEMY_COMBAT_DISTRICT) {
            if (!GameCore::City::CManager::EditDistrict(targetInfo.TargetId)) continue;
        }
        if (distance >= 2 && m_combatRange >= 2 &&
            !GameCore::Unit::Sight::Manager::CanSeePlot(
                m_unit, m_eUnitOwner, distance, moveLocation, targetLocation)) continue;

        targetInfo.AttackPositions[targetInfo.NumAttackPositions] = moveLocation;
        targetInfo.AttackTurn[targetInfo.NumAttackPositions] = attackTurn;
        targetInfo.ExpectedDamage[targetInfo.NumAttackPositions] = 0;
        targetInfo.ExpectedSelfDamage[targetInfo.NumAttackPositions] = 0;
        targetInfo.ExpectedReturnDamage[targetInfo.NumAttackPositions] = 0;
        targetInfo.ExpectedTargetReturnDamage[targetInfo.NumAttackPositions] = 0;
        targetInfo.IsKillAttack[targetInfo.NumAttackPositions] = false;
        ++targetInfo.NumAttackPositions;
    }
    (void)mapWidth;
}

} // namespace GameCore::AI::Planning
