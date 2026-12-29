#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore { struct PlotCoord; }

#include "CivTech/Libs/Types/Types_Vector.h"

namespace GameCore::AI {

using PlotCoordVector = ::Types::Vector<GameCore::PlotCoord, ::Types::LinearAlloc::Default<1, 0> >;

} // namespace GameCore::AI

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::AI {

struct CombatOrders {
    GameCore::Player::UnitID SourceUnit;
    GameCore::PlotCoord CurrentPosition;
    GameCore::PlotCoord MovePosition;
    GameCore::PlotCoord AttackPosition;
    int ExpectedDamage;
    int MyDamage;
    int MyDamageWithReturnStrike;
    int MoveIndex;
    bool UnequalAttackIfStrikeback;
    bool DeathIfStrikeback;
    bool TargetIsReligious;
    bool TargetMustBeCaptured;
    bool TargetMustBePlundered;
    // XP2 declaration 0x21a7330
    CombatOrders();
};

} // namespace GameCore::AI

namespace GameCore::AI { struct CombatOrders; }

namespace GameCore::AI {

using CombatOrderVector = ::Types::Vector<GameCore::AI::CombatOrders, ::Types::LinearAlloc::Default<1, 0> >;

} // namespace GameCore::AI

namespace GameCore::Map::Plot { class Instance; }

namespace GameCore::AI {

class TacticalUnit {
    int m_iID;
    int m_iAuxData;
    int m_iMovesToTarget;
    GameCore::PlotCoord m_intermediateLocation;
    const GameCore::Map::Plot::Instance * m_pTarget;
    GameCore::UnitTypes m_unitType;
    int m_expectedTargetDamage;
    int m_expectedSelfDamage;
public:
    // XP2 declaration 0x21a3520
    TacticalUnit();
    // XP2 declaration 0x21a6d10
    bool operator<(const GameCore::AI::TacticalUnit & unit) const;
    // XP2 declaration 0x21a3560
    void SetID(int iID);
    // XP2 declaration 0x21a36a0
    int GetID() const;
    // XP2 declaration 0x21a3bb0
    void SetMovesToTarget(int iMoves);
    // XP2 declaration 0x21a6d40
    int GetMovesToTarget() const;
    // XP2 declaration 0x21a3600
    void SetTarget(const GameCore::Map::Plot::Instance * pPlot);
    // XP2 declaration 0x21a3a20
    const GameCore::Map::Plot::Instance * GetTarget() const;
    // XP2 declaration 0x21a3a60
    int GetAuxIntData() const;
    // XP2 declaration 0x21a3580
    void SetAuxIntData(int iAuxData);
    // XP2 declaration 0x21a36d0
    void SetIntermediateLocation(const GameCore::PlotCoord & loc);
    // XP2 declaration 0x21a3a10
    const GameCore::PlotCoord & GetIntermediateLocation() const;
    // XP2 declaration 0x21a3570
    void SetUnitType(GameCore::UnitTypes type);
    // XP2 declaration 0x21a3690
    GameCore::UnitTypes GetUnitType() const;
    // XP2 declaration 0x21a3c10
    void SetExpectedTargetDamage(int damage);
    // XP2 declaration 0x21a3940
    int GetExpectedTargetDamage() const;
    // XP2 declaration 0x21a3c20
    void SetExpectedSelfDamage(int damage);
    // XP2 declaration 0x21a3930
    int GetExpectedSelfDamage() const;
};

} // namespace GameCore::AI

namespace GameCore::AI { class Tactical; }

#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"

namespace GameCore::AI {

class TacticalAiControlCallbacks : public GameCore::AI::Control::Callbacks {
    GameCore::AI::Tactical * m_parent;
public:
    // XP2 declaration 0x2195b40
    TacticalAiControlCallbacks(GameCore::AI::Tactical * ai);
};

} // namespace GameCore::AI

namespace GameCore::AI { struct AiTarget; }
namespace GameCore::AI { class TacticalUnit; }
namespace GameCore::AI { class TargetList; }
namespace GameCore::Map::Plot { class Instance; }
namespace GameCore::Player { class Instance; }
namespace GameCore { struct PlotCoord; }
namespace GameCore::Unit { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/Moves.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_IDType.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IDList.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::AI { class Tactical; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::AI::Tactical &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::AI::Tactical &);
}

namespace GameCore::AI {

class Tactical {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::AI::Tactical &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::AI::Tactical &);
    using UnitList = ::Types::Vector<const GameCore::Unit::Instance *, ::Types::LinearAlloc::Default<1, 0> >;
    FAutoArchiveClassContainer<GameCore::AI::Tactical> m_syncArchive;
    bool m_Initialized;
    GameCore::Player::Instance * m_pPlayer;
    FAutoVariable<GameCore::AI::MoveList, GameCore::AI::Tactical> m_prioritizedMoves;
    FAutoVariable<unsigned int, GameCore::AI::Tactical> m_controlId;
    GameCore::AI::TacticalAiControlCallbacks m_callbacks;
    FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::Tactical> m_controlPriority;
    GameCore::Message::Handle m_turnActivateSignal;
    GameCore::Message::Handle m_turnSignal;
    GameCore::Message::Handle m_turnEndSignal;
    GameCore::Message::Handle m_turnDeactivatedSignal;
    GameCore::IdList m_CurrentTurnUnits;
    GameCore::IdList m_usedUnits;
    ::Types::Vector<GameCore::AI::TacticalUnit, ::Types::LinearAlloc::Default<1, 0> > m_UnitsForMove;
    GameCore::UnitAITypes m_zombieType;
    static const uint AI_TACTICAL_LOGGING = 2776734332;
public:
    // XP2 declaration 0x2195820
    Tactical();
    // XP2 declaration 0x2195ab0
    ~Tactical();
    // XP2 declaration 0x2195b70
    bool Initialize(GameCore::Player::Instance * pPlayer);
    // XP2 declaration 0x2196310
    void AddPlayerAgenda(GameCore::AgendaTypes agenda);
    // XP2 declaration 0x2196370
    bool IsInitialized() const;
    // XP2 declaration 0x2196380
    void Uninitialize();
    // XP2 declaration 0x2195f40
    void DoTurnActivate(GameCore::AI::Control::ControlPriority priority, bool firstActivation);
    // XP2 declaration 0x2195f60
    bool DoTurn(GameCore::AI::Control::ControlPriority priority);
    // XP2 declaration 0x2195f90
    void DoTurnEnd(GameCore::AI::Control::ControlPriority priority);
    // XP2 declaration 0x219db00
    void PlanCombatMoves(const GameCore::AI::Tactical::UnitList & units, const GameCore::AI::TargetList & targets, GameCore::AI::CombatOrderVector & orders, bool mustBeEqualAttack, bool maximizeSurvival);
    // XP2 declaration 0x219e910
    void ExecuteAttack(const GameCore::AI::CombatOrderVector & orders);
private:
    // XP2 declaration 0x2196490
    void RecruitUnits();
    // XP2 declaration 0x2196470
    void EstablishPriorities();
    // XP2 declaration 0x2196510
    void AssignMoves();
    // XP2 declaration 0x219c2d0
    void GatherUnitMoveList();
    // XP2 declaration 0x219c3c0
    bool FindUnitsInStrikingDistance(const GameCore::Map::Plot::Instance * plot, int numTurns, bool allowRangeFire, bool ignoreMeleeInCombatDistrict, GameCore::UnitAITypes excludedUnits);
    // XP2 declaration 0x2196d80
    void PlotAttackUnitMoves(GameCore::AI::AiTargetType targetType, bool allowPoorOdds);
    // XP2 declaration 0x21998f0
    void PlotAttackDistrictMoves();
    // XP2 declaration 0x2196920
    void PlotBarbarianCampMoves();
    // XP2 declaration 0x219b860
    void PlotBarbarianRampageMoves();
    // XP2 declaration 0x21975e0
    void PlotCampDefenseMoves();
    // XP2 declaration 0x2197260
    void PlotChaseTargetMoves();
    // XP2 declaration 0x2196b40
    void PlotCivilianAttackMoves();
    // XP2 declaration 0x2197290
    void PlotCoastalRaids();
    // XP2 declaration 0x21977f0
    void PlotGoodyHutMoves();
    // XP2 declaration 0x2197a00
    void PlotHealMoves();
    // XP2 declaration 0x219aba0
    void PlotLeaderFormationMoves();
    // XP2 declaration 0x219b040
    void PlotSupportFormationMoves();
    // XP2 declaration 0x2197c00
    void PlotMakeFormationMoves();
    // XP2 declaration 0x21984a0
    void PlotMoveToSafety();
    // XP2 declaration 0x2197f40
    void PlotPillageMoves(GameCore::AI::AiTargetType targetType);
    // XP2 declaration 0x2198100
    void PlotPlunderTrader();
    // XP2 declaration 0x21982e0
    void PlotPromotionMoves();
    // XP2 declaration 0x21987b0
    void PlotWanderMoves();
    // XP2 declaration 0x2198bd0
    void PlotWanderNearCampMoves();
    // XP2 declaration 0x21991a0
    void PlotWanderNearCityMoves();
    // XP2 declaration 0x219bdc0
    void PlotZombieHordeMoves();
    // XP2 declaration 0x219a1e0
    void PlotAirDeployMoves();
    // XP2 declaration 0x219a540
    void PlotAirRebaseMoves();
    // XP2 declaration 0x2199cf0
    void PlotAirAssaultMoves();
    // XP2 declaration 0x219ca30
    void ExecuteAttack(const GameCore::AI::AiTarget & target, const GameCore::Map::Plot::Instance * plot, bool mustBeEqualAttack, bool mustSurvive);
    // XP2 declaration 0x219d470
    void ExecuteCampDefense(const GameCore::PlotCoord & campLocation);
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
    // XP2 declaration 0x219fff0
    void ExecutePillage(const GameCore::AI::AiTarget & target);
    // XP2 declaration 0x21a0300
    void ExecutePlunder(const GameCore::AI::AiTarget & target);
    // XP2 declaration 0x21a0590
    void ExecutePromotions();
    // XP2 declaration 0x219c9d0
    void ExecuteMoveToPlot(GameCore::PlotCoord kLocation, bool bSaveMoves);
    // XP2 declaration 0x21a09f0
    void ExecuteMoveToPlot(GameCore::IDType id, GameCore::PlotCoord kLocation, bool bSaveMoves);
    // XP2 declaration 0x219fe60
    void ExecuteMovesToSafety();
    // XP2 declaration 0x219c720
    bool FindClosestUnit(const GameCore::Map::Plot::Instance * pPlot, int iNumTurnsAway, GameCore::UnitAITypes requiredType);
    // XP2 declaration 0x21a0b40
    GameCore::PlotCoord FindNearbyTarget(GameCore::Unit::Instance * pUnit, int iRange, GameCore::AI::AiTargetType eType);
    // XP2 declaration 0x219d260
    bool MoveToEmptySpaceNearTarget(GameCore::Unit::Instance * pUnit, GameCore::PlotCoord kTarget, bool bLand);
    // XP2 declaration 0x21a0970
    void RemoveUnitFromTurnList(GameCore::IDType unit);
    // XP2 declaration 0x21a1020
    int EstimateDamageToTarget(const GameCore::AI::AiTarget & target, const GameCore::Map::Plot::Instance * plot);
    // XP2 declaration 0x2196060
    void OnTurnDeactivate(GameCore::AI::Control::ControlPriority);
    // XP2 declaration 0x2195e90
    void InitArchive();
    // XP2 declaration 0x2195510
    void Read(::Serialization::IStream & stream);
    // XP2 declaration 0x2195480
    void Write(::Serialization::OStream & stream) const;
};

// Linux XP2 RVA 0x21a7330
inline CombatOrders::CombatOrders()
    : ExpectedDamage(0), MyDamage(0), MoveIndex(-1), UnequalAttackIfStrikeback(false),
      DeathIfStrikeback(false), TargetMustBeCaptured(false), TargetMustBePlundered(false) {}

// Linux XP2 RVA 0x21a3520
inline TacticalUnit::TacticalUnit()
    : m_intermediateLocation() {
    m_iID = 0;
    m_iAuxData = 0;
    m_iMovesToTarget = -1;
    m_pTarget = nullptr;
    m_unitType = static_cast<GameCore::UnitTypes>(-1);
    m_expectedTargetDamage = 0;
    m_expectedSelfDamage = 0;
}

// Linux XP2 RVA 0x21a3600
inline void TacticalUnit::SetTarget(const GameCore::Map::Plot::Instance* pPlot) {
    m_pTarget = pPlot;
}

// Linux XP2 RVA 0x21a36a0
inline int TacticalUnit::GetID() const {
    return m_iID;
}

// Linux XP2 RVA 0x21a3a60
inline int TacticalUnit::GetAuxIntData() const {
    return m_iAuxData;
}

} // namespace GameCore::AI

#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
inline void GameCore::AI::TacticalUnit::SetID(int iID) {
    this->m_iID = iID;
}
inline void GameCore::AI::TacticalUnit::SetAuxIntData(int iAuxData) {
    this->m_iAuxData = iAuxData;
}
inline int GameCore::AI::TacticalUnit::GetExpectedSelfDamage() const {
    return m_expectedSelfDamage;
}
inline int GameCore::AI::TacticalUnit::GetExpectedTargetDamage() const {
    return m_expectedTargetDamage;
}
inline void GameCore::AI::TacticalUnit::SetMovesToTarget(int iMoves) {
    this->m_iMovesToTarget = iMoves;
}
namespace GameCore::AI {
inline void TacticalUnit::SetUnitType(GameCore::UnitTypes type) { this->m_unitType = type; }
}
namespace GameCore::AI {
inline GameCore::UnitTypes TacticalUnit::GetUnitType() const { return m_unitType; }
}
namespace GameCore::AI {
inline void TacticalUnit::SetIntermediateLocation(const GameCore::PlotCoord & loc) {
    m_intermediateLocation = loc;
}
}
namespace GameCore::AI {
inline const GameCore::PlotCoord & TacticalUnit::GetIntermediateLocation() const {
    return m_intermediateLocation;
}
}
namespace GameCore::AI {
inline const GameCore::Map::Plot::Instance * TacticalUnit::GetTarget() const { return m_pTarget; }
}
namespace GameCore::AI {
inline bool TacticalUnit::operator<(const GameCore::AI::TacticalUnit & unit) const {
    return GetMovesToTarget() < unit.GetMovesToTarget();
}
}
inline void GameCore::AI::TacticalUnit::SetExpectedTargetDamage(int damage) {
    this->m_expectedTargetDamage = damage;
}
inline void GameCore::AI::TacticalUnit::SetExpectedSelfDamage(int damage) {
    this->m_expectedSelfDamage = damage;
}
inline int GameCore::AI::TacticalUnit::GetMovesToTarget() const {
    return m_iMovesToTarget;
}

namespace GameCore::AI {
inline void Tactical::ExecuteMoveToPlot(PlotCoord kLocation, bool bSaveMoves) {
    ExecuteMoveToPlot(m_UnitsForMove[0].GetID(), kLocation, bSaveMoves);
}
}
