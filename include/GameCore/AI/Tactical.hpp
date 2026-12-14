#pragma once

#include "FAutoArchive.hpp"
#include "FAutoVariable.hpp"
#include "GameCore/Message/Handle.hpp"
#include "XP2/Types.hpp"
#include "Types/Vector.hpp"
#include "GameCore/AI/MoveList.hpp"
#include "GameCore/AI/TacticalAiControlCallbacks.hpp"
#include "GameCore/AI/TacticalUnit.hpp"
#include <vector>

namespace GameCore::AI {

class Tactical {
    using UnitList = ::Types::Vector<const GameCore::Unit::Instance*, ::Types::LinearAlloc::Default<1, 0>>;
    // XP2 declaration 0x2195480
    void Write(Serialization::OStream & stream) const;
    // XP2 declaration 0x2195510
    void Read(Serialization::IStream & stream);
public:
    // XP2 declaration 0x2195820
    Tactical();
    // XP2 declaration 0x2195ab0
    ~Tactical();
    // XP2 declaration 0x2195b70
    bool Initialize(GameCore::Player::Instance * pPlayer);
private:
    // XP2 declaration 0x2195e90
    void InitArchive();
public:
    // XP2 declaration 0x2195f40
    void DoTurnActivate(GameCore::AI::Control::ControlPriority priority, bool firstActivation);
    // XP2 declaration 0x2195f60
    bool DoTurn(GameCore::AI::Control::ControlPriority priority);
    // XP2 declaration 0x2195f90
    void DoTurnEnd(GameCore::AI::Control::ControlPriority priority);
private:
    // XP2 declaration 0x2196060
    void OnTurnDeactivate(GameCore::AI::Control::ControlPriority);
public:
    // XP2 declaration 0x2196310
    void AddPlayerAgenda(GameCore::AgendaTypes agenda);
    // XP2 declaration 0x2196370
    bool IsInitialized() const;
    // XP2 declaration 0x2196380
    void Uninitialize();
private:
    // XP2 declaration 0x2196470
    void EstablishPriorities();
    // XP2 declaration 0x2196490
    void RecruitUnits();
    // XP2 declaration 0x2196510
    void AssignMoves();
    // XP2 declaration 0x2196920
    void PlotBarbarianCampMoves();
    // XP2 declaration 0x2196b40
    void PlotCivilianAttackMoves();
    // XP2 declaration 0x2196d80
    void PlotAttackUnitMoves(GameCore::AI::AiTargetType targetType, bool allowPoorOdds);
    // XP2 declaration 0x2197260
    void PlotChaseTargetMoves();
    // XP2 declaration 0x2197290
    void PlotCoastalRaids();
    // XP2 declaration 0x21975e0
    void PlotCampDefenseMoves();
    // XP2 declaration 0x21977f0
    void PlotGoodyHutMoves();
    // XP2 declaration 0x2197a00
    void PlotHealMoves();
    // XP2 declaration 0x2197c00
    void PlotMakeFormationMoves();
    // XP2 declaration 0x2197f40
    void PlotPillageMoves(GameCore::AI::AiTargetType targetType);
    // XP2 declaration 0x2198100
    void PlotPlunderTrader();
    // XP2 declaration 0x21982e0
    void PlotPromotionMoves();
    // XP2 declaration 0x21984a0
    void PlotMoveToSafety();
    // XP2 declaration 0x21987b0
    void PlotWanderMoves();
    // XP2 declaration 0x2198bd0
    void PlotWanderNearCampMoves();
    // XP2 declaration 0x21991a0
    void PlotWanderNearCityMoves();
    // XP2 declaration 0x21998f0
    void PlotAttackDistrictMoves();
    // XP2 declaration 0x2199cf0
    void PlotAirAssaultMoves();
    // XP2 declaration 0x219a1e0
    void PlotAirDeployMoves();
    // XP2 declaration 0x219a540
    void PlotAirRebaseMoves();
    // XP2 declaration 0x219aba0
    void PlotLeaderFormationMoves();
    // XP2 declaration 0x219b040
    void PlotSupportFormationMoves();
    // XP2 declaration 0x219b860
    void PlotBarbarianRampageMoves();
    // XP2 declaration 0x219bdc0
    void PlotZombieHordeMoves();
    // XP2 declaration 0x219c2d0
    void GatherUnitMoveList();
    // XP2 declaration 0x219c3c0
    bool FindUnitsInStrikingDistance(const GameCore::Map::Plot::Instance * plot, int numTurns, bool allowRangeFire, bool ignoreMeleeInCombatDistrict, GameCore::UnitAITypes excludedUnits);
    // XP2 declaration 0x219c720
    bool FindClosestUnit(const GameCore::Map::Plot::Instance * pPlot, int iNumTurnsAway, GameCore::UnitAITypes requiredType);
    // XP2 declaration 0x219c9d0
    void ExecuteMoveToPlot(GameCore::PlotCoord kLocation, bool bSaveMoves);
    // XP2 declaration 0x219ca30
    void ExecuteAttack(const GameCore::AI::AiTarget & target, const GameCore::Map::Plot::Instance * plot, bool mustBeEqualAttack, bool mustSurvive);
    // XP2 declaration 0x219d260
    bool MoveToEmptySpaceNearTarget(GameCore::Unit::Instance * pUnit, GameCore::PlotCoord kTarget, bool bLand);
    // XP2 declaration 0x219d470
    void ExecuteCampDefense(const GameCore::PlotCoord & campLocation);
public:
    // XP2 declaration 0x219db00
    // DWARF: void PlanCombatMoves(const GameCore::AI::Tactical::UnitList & units, const GameCore::AI::TargetList & targets, GameCore::AI::CombatOrderVector & orders, bool mustBeEqualAttack, bool maximizeSurvival);
    void PlanCombatMoves(const GameCore::AI::Tactical::UnitList & units, const GameCore::AI::TargetList & targets, GameCore::AI::CombatOrderVector & orders, bool mustBeEqualAttack, bool maximizeSurvival);
    // XP2 declaration 0x219e910
    void ExecuteAttack(const GameCore::AI::CombatOrderVector & orders);
private:
    // XP2 declaration 0x219f0f0
    void ExecuteChaseTargetMoves();
    // XP2 declaration 0x219f320
    void ExecuteCivilianAttack(const GameCore::AI::AiTarget & target);
    // XP2 declaration 0x219f5d0
    void ExecuteCoastalRaids();
    // XP2 declaration 0x219f750
    void ExecuteHealMoves();
    // XP2 declaration 0x219fa50
    void ExecuteLeaderFormationMoves();
    // XP2 declaration 0x219fcb0
    void ExecuteMakeFormationMoves();
    // XP2 declaration 0x219fe60
    void ExecuteMovesToSafety();
    // XP2 declaration 0x219fff0
    void ExecutePillage(const GameCore::AI::AiTarget & target);
    // XP2 declaration 0x21a0300
    void ExecutePlunder(const GameCore::AI::AiTarget & target);
    // XP2 declaration 0x21a0590
    void ExecutePromotions();
    // XP2 declaration 0x21a0970
    void RemoveUnitFromTurnList(GameCore::IDType unit);
    // XP2 declaration 0x21a09f0
    void ExecuteMoveToPlot(GameCore::IDType id, GameCore::PlotCoord kLocation, bool bSaveMoves);
    // XP2 declaration 0x21a0b40
    GameCore::PlotCoord FindNearbyTarget(GameCore::Unit::Instance * pUnit, int iRange, GameCore::AI::AiTargetType eType);
    // XP2 declaration 0x21a1020
    int EstimateDamageToTarget(const GameCore::AI::AiTarget & target, const GameCore::Map::Plot::Instance * plot);
    ::FAutoArchiveClassContainer<GameCore::AI::Tactical> m_syncArchive{*this, "AI::Tactical"};  // 0x0
    bool m_Initialized;  // 0x98
    GameCore::Player::Instance * m_pPlayer;  // 0xa0
    FAutoVariable<MoveList, Tactical> m_prioritizedMoves;  // 0xa8
    ::FAutoVariable<unsigned int, GameCore::AI::Tactical> m_controlId;  // 0xe8
    GameCore::AI::TacticalAiControlCallbacks m_callbacks{this};  // 0x100
    ::FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::Tactical> m_controlPriority;  // 0x110
    GameCore::Message::Handle m_turnActivateSignal;  // 0x128
    GameCore::Message::Handle m_turnSignal;  // 0x138
    GameCore::Message::Handle m_turnEndSignal;  // 0x148
    GameCore::Message::Handle m_turnDeactivatedSignal;  // 0x158
    GameCore::IdList m_CurrentTurnUnits;  // 0x168
    GameCore::IdList m_usedUnits;  // 0x180
    std::vector<GameCore::AI::TacticalUnit> m_UnitsForMove;  // 0x198
    GameCore::UnitAITypes m_zombieType;  // 0x1b0
    static const unsigned int AI_TACTICAL_LOGGING = 2776734332U;
};

} // namespace GameCore::AI
