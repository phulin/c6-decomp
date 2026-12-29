#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitPlanning_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "au/Serialization/GameCore/AI/Planning/Instance.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x21b7420
OStream& operator<<(OStream& stream, const GameCore::AI::Planning::Instance& value) {
    const unsigned int version = 2;
    stream << version;
    stream << value.m_unit->GetOwner();
    stream << value.m_unit->GetID();
    stream << value.m_turnsToSearch;
    stream << value.m_combatRange;
    stream << value.m_hasKill;
    return stream;
}

// Linux XP2 RVA 0x21b74b0
IStream& operator>>(IStream& stream, GameCore::AI::Planning::Instance& value) {
    unsigned int version;
    stream >> version;
    GameCore::PlayerTypes player;
    ReadVersioned(stream, player, version, 2, GameCore::PlayerTypes(-1));
    int unitId;
    stream >> unitId;
    if (player != GameCore::PlayerTypes(-1)) {
        value.m_unit = GameCore::Unit::CManager::EditUnit(
            GameCore::Player::ComponentID(player, unitId, GameCore::Player::ComponentID::UNIT));
    }
    stream >> value.m_turnsToSearch;
    stream >> value.m_combatRange;
    stream >> value.m_hasKill;
    return stream;
}

} // namespace Serialization

#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "au/Serialization/GameCore/AI/Planning/Manager.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x21b7560
OStream& operator<<(OStream& stream, const GameCore::AI::Planning::Manager& value) {
    const unsigned int version = 1;
    stream << version;
    stream << value.m_player->GetID();
    return stream;
}

// Linux XP2 RVA 0x21b75b0
IStream& operator>>(IStream& stream, GameCore::AI::Planning::Manager& value) {
    unsigned int version;
    stream >> version;
    int player;
    stream >> player;
    value.m_player = &GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes(player));
    value.InitializeSignals();
    value.InitArchive();
    value.m_Initialized = true;
    return stream;
}

} // namespace Serialization

#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorLifetime.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Movement.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Route_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Movement.h"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Player_Shared.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Fortify.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "au/GameCore/AI/Planning/PlotsOnly.cpp.h"

namespace GameCore::AI::Planning {

// Linux XP2 RVA 0x21b78d0
void PlotsOnly::Initialize(const GameCore::Unit::Instance* unit, bool requireMovesRemaining, int numTurns) {
    m_mustHaveMovesRemaining = requireMovesRemaining;
    unit->GetRange();
    const int moves = unit->GetMaxMoves() * numTurns;
    m_plots.reserve(3 * moves * (moves + 1) + 1);
}

// Linux XP2 RVA 0x21b7910
void PlotsOnly::AddReachablePosition(const GameCore::PlotCoord& location, const GameCore::PlotCoord&,
                                     uint, GameCore::FixedPoint movesRemaining, bool combatOnly) {
    if (combatOnly) return;
    if (m_mustHaveMovesRemaining) {
        const GameCore::FixedPoint zero(0);
        if (movesRemaining == zero) return;
    }

    bool exists = false;
    for (const auto& plot : m_plots) {
        if (plot == location) {
            exists = true;
            break;
        }
    }
    if (!exists) m_plots.push_back(location);
}

} // namespace GameCore::AI::Planning

namespace GameCore::AI::Planning {
PlotsOnly::PlotsOnly() = default;
}

namespace GameCore::AI::Planning {
PlotsOnly::~PlotsOnly() = default;
}

#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.parts/AttackType.inl"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.parts/Results.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "au/GameCore/AI/Planning/Instance.cpp.h"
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

// Linux XP2 RVA 0x21b9870
Instance::TargetInformation::TargetInformation() : NumAttackPositions(0) {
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
        m_availableTargets.back().TargetType = target->TargetType;
        m_availableTargets.back().TargetLocation = target->Location;
        m_availableTargets.back().TargetId = target->TargetId;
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
        if (targetInfo.TargetType >= GameCore::AI::TARGET_CIVILIAN &&
            targetInfo.TargetType <= GameCore::AI::TARGET_HIGH_PRIORITY_UNIT) {
            GameCore::Unit::Instance * defendingUnit = GameCore::Unit::CManager::EditUnit(targetInfo.TargetId);
            if (!defendingUnit) continue;
            if (defendingUnit->IsDelayedDeath()) continue;
            simulatedCombat.SetUnit(GameCore::Combat::MEMBER_DEFENDER, defendingUnit);
            hitPointsToKill = defendingUnit->GetMaxDamage() - defendingUnit->GetDamage();
        } else if (targetInfo.TargetType == GameCore::AI::TARGET_ENEMY_COMBAT_DISTRICT) {
            GameCore::District::Instance * defendingDistrict =
                GameCore::City::CManager::EditDistrict(targetInfo.TargetId);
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
        if (targetInfo.TargetType == GameCore::AI::TARGET_CIVILIAN || targetInfo.TargetType == GameCore::AI::TARGET_TRADER) attackDamage = 150;

        const int attackSelfDamage = simulatedCombat.GetDamageTo(GameCore::Combat::MEMBER_ATTACKER);
        const bool simulatedReligiousCombat = simulatedCombat.GetType() == GameCore::CombatTypes::COMBAT_RELIGIOUS;
        if (!simulatedReligiousCombat) {
            if (targetInfo.TargetType == GameCore::AI::TARGET_RELIGIOUS_UNIT || targetInfo.TargetType == GameCore::AI::TARGET_TRADER) attackDamage = static_cast<int>(static_cast<float>(hitPointsToKill) * 1.5f);
        }

        targetInfo.ExpectedDamage[0] = attackDamage;
        targetInfo.ExpectedSelfDamage[0] = attackSelfDamage;
        targetInfo.IsKillAttack[0] = attackDamage >= hitPointsToKill;
        if (attackDamage > hitPointsToKill) m_hasKill = true;
        for (uint uiTargetIndex = 1; uiTargetIndex < static_cast<uint>(targetInfo.NumAttackPositions); ++uiTargetIndex) {
            targetInfo.ExpectedDamage[uiTargetIndex] = targetInfo.ExpectedDamage[uiTargetIndex - 1];
            targetInfo.ExpectedSelfDamage[uiTargetIndex] = targetInfo.ExpectedSelfDamage[uiTargetIndex - 1];
            targetInfo.IsKillAttack[uiTargetIndex] = targetInfo.IsKillAttack[uiTargetIndex - 1];
        }

        const bool isReligiousCombat = targetInfo.TargetType == GameCore::AI::TARGET_RELIGIOUS_UNIT &&
            m_unit->GetReligion().GetReligiousStrength() > 0;
        if ((targetInfo.TargetType >= GameCore::AI::TARGET_LOW_PRIORITY_UNIT &&
             targetInfo.TargetType <= GameCore::AI::TARGET_HIGH_PRIORITY_UNIT) || isReligiousCombat) {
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
        bool alreadyOnList = false;
        for (MoveInformation & move : m_availablePlots) {
            if (move.ReachablePosition == location) {
                if (move.NumTurns - 1u >= numTurns ||
                    (move.NumTurns == numTurns && movesRemaining > move.MovesRemaining)) {
                    move.NumTurns = numTurns;
                    move.MovesRemaining = movesRemaining;
                }
                alreadyOnList = true;
                break;
            }
        }

        if (!alreadyOnList) {
            m_availablePlots.push_back();
            m_availablePlots.back().ReachablePosition = location;
            m_availablePlots.back().NumTurns = numTurns;
            m_availablePlots.back().MovesRemaining = movesRemaining;
        }
    } else {
        const bool bPlotIsWater = plot->IsWater();
        const bool bPlotIsCity = plot->IsCity();
        for (GameCore::AI::Planning::Instance::TargetInformation & targetInfo : m_availableTargets) {
            GameCore::PlotCoord moveLocation(location);
            GameCore::PlotCoord targetLocation(targetInfo.TargetLocation);
            int distance = map->GetPlotDistance(moveLocation, targetInfo.TargetLocation);
            int attackTurn = static_cast<int>(numTurns);
            if (targetInfo.TargetType == GameCore::AI::TARGET_ENEMY_COMBAT_DISTRICT ||
                (targetInfo.TargetType >= GameCore::AI::TARGET_CIVILIAN &&
                 targetInfo.TargetType <= GameCore::AI::TARGET_HIGH_PRIORITY_UNIT)) {
                bool checkForNextTurnAttack = true;
                if (!m_combatRange || (targetInfo.TargetType == GameCore::AI::TARGET_CIVILIAN && !distance)) {
                    switch (distance) {
                    case 0:
                        if (m_eUnitDomain == static_cast<GameCore::DomainTypes>(2) && bPlotIsWater) continue;
                        if (m_eUnitDomain == static_cast<GameCore::DomainTypes>(0) && !bPlotIsWater && !bPlotIsCity)
                            continue;
                        moveLocation = parent;
                        checkForNextTurnAttack = false;
                        break;
                    case 1:
                        if (movesRemaining == GameCore::FixedPoint(0) || moveLocation == m_kUnitLocation) {
                            bool canMoveAndAttack = true;
                            const GameCore::Map::ComponentIDFixedVector & mapLayerUnits =
                                map->GetUnits().GetUnits(targetLocation, m_uiUnitLayerID);
                            for (const GameCore::Player::ComponentID & plotUnit : mapLayerUnits) {
                                if (plotUnit.GetOwner() != m_eUnitOwner) {
                                    canMoveAndAttack = false;
                                    break;
                                }
                            }
                            if (canMoveAndAttack) {
                                distance = 0;
                                checkForNextTurnAttack = movesRemaining == GameCore::FixedPoint(0);
                            }
                        }
                        break;
                    }
                }
                if (checkForNextTurnAttack && (movesRemaining == GameCore::FixedPoint(0) ||
                    (moveLocation != m_kUnitLocation && !m_bUnitCanAttackAfterMoving)))
                    ++attackTurn;
            }

            if (distance <= m_combatRange && targetInfo.NumAttackPositions <
                GameCore::AI::Planning::Instance::TargetInformation::MAX_NUMBER_ATTACK_POSITIONS) {
                if (m_eUnitDomain == static_cast<GameCore::DomainTypes>(2)) {
                    if (!m_iUnitRange && map->GetPlotUnchecked(targetLocation)->IsWater()) continue;
                    if (m_iUnitRange > 0 && map->GetPlotUnchecked(moveLocation)->IsWater()) continue;
                }
                if (distance > 0 && (targetInfo.TargetType == GameCore::AI::TARGET_CIVILIAN ||
                                     targetInfo.TargetType == GameCore::AI::TARGET_RELIGIOUS_UNIT ||
                                     targetInfo.TargetType == GameCore::AI::TARGET_TRADER)) continue;

                bool alreadyOnList = false;
                for (int i = 0; i < targetInfo.NumAttackPositions; ++i) {
                    if (targetInfo.AttackPositions[i] == moveLocation) {
                        alreadyOnList = true;
                        break;
                    }
                }
                if (!alreadyOnList) {
                    const bool isReligiousCombat = targetInfo.TargetType == GameCore::AI::TARGET_RELIGIOUS_UNIT &&
                        m_bHasReligiousStrength;
                    if (!m_bUnitIsCombat && !isReligiousCombat) continue;
                    if (targetInfo.TargetType == GameCore::AI::TARGET_RELIGIOUS_UNIT &&
                        !isReligiousCombat && m_bUnitIsCombat) {
                        if (GameCore::Game::DiplomaticRelations::Get().GetWarType(
                                m_eUnitOwner, targetInfo.TargetId.GetOwner()) == static_cast<GameCore::WarTypes>(-1))
                            continue;
                    }
                    if (targetInfo.TargetType >= GameCore::AI::TARGET_CIVILIAN &&
                        targetInfo.TargetType <= GameCore::AI::TARGET_HIGH_PRIORITY_UNIT) {
                        const GameCore::Unit::Instance * defendingUnit =
                            GameCore::Unit::CManager::GetUnit(targetInfo.TargetId);
                        if (!defendingUnit || defendingUnit->IsDelayedDeath()) continue;
                    } else if (targetInfo.TargetType == GameCore::AI::TARGET_ENEMY_COMBAT_DISTRICT) {
                        GameCore::District::Instance * defendingDistrict =
                            GameCore::City::CManager::EditDistrict(targetInfo.TargetId);
                        if (!defendingDistrict) continue;
                    } else {
                        continue;
                    }
                    if (m_combatRange > 1 && distance > 1) {
                        if (!GameCore::Unit::Sight::Manager::CanSeePlot(
                                m_unit, m_eUnitOwner, distance, moveLocation, targetLocation)) continue;
                    }

                    targetInfo.AttackPositions[targetInfo.NumAttackPositions] = moveLocation;
                    targetInfo.AttackTurn[targetInfo.NumAttackPositions] = attackTurn;
                    targetInfo.ExpectedDamage[targetInfo.NumAttackPositions] = 0;
                    targetInfo.ExpectedSelfDamage[targetInfo.NumAttackPositions] = 0;
                    targetInfo.ExpectedReturnDamage[targetInfo.NumAttackPositions] = 0;
                    targetInfo.ExpectedTargetReturnDamage[targetInfo.NumAttackPositions] = 0;
                    targetInfo.IsKillAttack[targetInfo.NumAttackPositions] = false;
                    ++targetInfo.NumAttackPositions;
                }
            }
        }
    }
    (void)mapWidth;
}

} // namespace GameCore::AI::Planning

// Linux XP2 RVA 0x21b77d0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::Planning::Instance & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
