#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::CombatOrders
namespace GameCore::AI {
struct CombatOrders {
public:
    // XP2 declaration 0x21a73f0
    CombatOrders(GameCore::AI::CombatOrders &&);
    // XP2 declaration 0x21a75e0
    CombatOrders(const GameCore::AI::CombatOrders &);
    // XP2 declaration 0x21a7640
    GameCore::AI::CombatOrders & operator=(const GameCore::AI::CombatOrders &);
    GameCore::Player::UnitID SourceUnit;  // offset 0x0
    GameCore::PlotCoord CurrentPosition;  // offset 0x8
    GameCore::PlotCoord MovePosition;  // offset 0x10
    GameCore::PlotCoord AttackPosition;  // offset 0x18
    int ExpectedDamage;  // offset 0x20
    int MyDamage;  // offset 0x24
    int MyDamageWithReturnStrike;  // offset 0x28
    int MoveIndex;  // offset 0x2c
    bool UnequalAttackIfStrikeback;  // offset 0x30
    bool DeathIfStrikeback;  // offset 0x31
    bool TargetIsReligious;  // offset 0x32
    bool TargetMustBeCaptured;  // offset 0x33
    bool TargetMustBePlundered;  // offset 0x34
    // XP2 declaration 0x21a7330
    CombatOrders();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::Tactical
namespace GameCore::AI {
class Tactical {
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
private:
    using UnitList = Types::Vector<const GameCore::Unit::Instance *, Types::LinearAlloc::Default<1, 0> >;
public:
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
    void Read(Serialization::IStream & stream);
    // XP2 declaration 0x2195480
    void Write(Serialization::OStream & stream) const;
    FAutoArchiveClassContainer<GameCore::AI::Tactical> m_syncArchive;  // offset 0x0
    bool m_Initialized;  // offset 0x98
    GameCore::Player::Instance * m_pPlayer;  // offset 0xa0
    FAutoVariable<GameCore::AI::MoveList, GameCore::AI::Tactical> m_prioritizedMoves;  // offset 0xa8
    FAutoVariable<unsigned int, GameCore::AI::Tactical> m_controlId;  // offset 0xe8
    GameCore::AI::TacticalAiControlCallbacks m_callbacks;  // offset 0x100
    FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::Tactical> m_controlPriority;  // offset 0x110
    GameCore::Message::Handle m_turnActivateSignal;  // offset 0x128
    GameCore::Message::Handle m_turnSignal;  // offset 0x138
    GameCore::Message::Handle m_turnEndSignal;  // offset 0x148
    GameCore::Message::Handle m_turnDeactivatedSignal;  // offset 0x158
    GameCore::IdList m_CurrentTurnUnits;  // offset 0x168
    GameCore::IdList m_usedUnits;  // offset 0x180
    Types::Vector<GameCore::AI::TacticalUnit, Types::LinearAlloc::Default<1, 0> > m_UnitsForMove;  // offset 0x198
    GameCore::UnitAITypes m_zombieType;  // offset 0x1b0
    static const uint AI_TACTICAL_LOGGING = 2776734332;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::TacticalAiControlCallbacks
namespace GameCore::AI {
class TacticalAiControlCallbacks : public GameCore::AI::Control::Callbacks {
public:
    // XP2 declaration 0x2195b40
    TacticalAiControlCallbacks(GameCore::AI::Tactical * ai);
private:
    GameCore::AI::Tactical * m_parent;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::TacticalAiRecruiter
namespace GameCore::AI {
class TacticalAiRecruiter : public GameCore::AI::Control::UnitEvaluator {
public:
    // XP2 declaration 0x21a34e0
    TacticalAiRecruiter();
    // XP2 declaration 0x21a3d10
    virtual bool ChooseUnitsFrom(Types::Vector<GameCore::Unit::Instance *, Types::LinearAlloc::Default<1, 0> > & availableUnits);  // virtual slot 0
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::TacticalUnit
namespace GameCore::AI {
class TacticalUnit {
public:
    // XP2 declaration 0x21a3990
    TacticalUnit(const GameCore::AI::TacticalUnit &);
    // XP2 declaration 0x21a68d0
    TacticalUnit(GameCore::AI::TacticalUnit &&);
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
private:
    int m_iID;  // offset 0x0
    int m_iAuxData;  // offset 0x4
    int m_iMovesToTarget;  // offset 0x8
    GameCore::PlotCoord m_intermediateLocation;  // offset 0xc
    const GameCore::Map::Plot::Instance * m_pTarget;  // offset 0x18
    GameCore::UnitTypes m_unitType;  // offset 0x20
    int m_expectedTargetDamage;  // offset 0x24
    int m_expectedSelfDamage;  // offset 0x28
};
}
#endif // XP2 scaffold
