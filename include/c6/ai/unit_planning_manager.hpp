#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::Planning::Instance
namespace GameCore::AI::Planning {
class Instance {
public:
    // XP2 declaration 0x21bbda0
    Instance(const GameCore::AI::Planning::Instance &);
    // XP2 declaration 0x21b79b0
    Instance();
    // XP2 declaration 0x21b7a00
    ~Instance();
    // XP2 declaration 0x21b7a30
    void Initialize(GameCore::Unit::Instance * unit, const GameCore::AI::Targets & targets, int numTurns);
    // XP2 declaration 0x21b7c20
    void Reinitialize(const GameCore::AI::Targets & targets, int numTurns);
    // XP2 declaration 0x21b7cc0
    void Execute();
    // XP2 declaration 0x21b8200
    void AddReachablePosition(const GameCore::PlotCoord & location, const GameCore::PlotCoord & parent, uint numTurns, GameCore::FixedPoint movesRemaining, bool combatOnly);
    // XP2 declaration 0x21b88f0
    bool IsUnit(GameCore::IDType id) const;
    // XP2 declaration 0x21b8910
    bool CanReach(const GameCore::PlotCoord & location, uint numTurns, bool movesRemain, uint distance, GameCore::PlotCoord * goodLocation) const;
    // XP2 declaration 0x21b8a70
    bool TurnsTo(const GameCore::PlotCoord & location, uint & numTurns, GameCore::FixedPoint & movesLeft) const;
    // XP2 declaration 0x21a36f0
    bool HasPotentialKill() const;
    // XP2 declaration 0x294a970
    bool GetsCombatInfo() const;
private:
    struct MoveInformation;
    struct TargetInformation;
    using SearchInformation = Types::Vector<GameCore::AI::Planning::Instance::MoveInformation, Types::LinearAlloc::Default<1, 0> >;
    using iterator = Types::Vector<GameCore::AI::Planning::Instance::MoveInformation, Types::LinearAlloc::Default<1, 0> >::iterator;
    using const_iterator = Types::Vector<GameCore::AI::Planning::Instance::MoveInformation, Types::LinearAlloc::Default<1, 0> >::const_iterator;
public:
    // No separate body
    GameCore::AI::Planning::Instance::iterator begin();
    // XP2 declaration 0x213ca10
    GameCore::AI::Planning::Instance::const_iterator begin() const;
    // No separate body
    GameCore::AI::Planning::Instance::iterator end();
    // XP2 declaration 0x213ca20
    GameCore::AI::Planning::Instance::const_iterator end() const;
    // XP2 declaration 0x21b9d90
    size_t size() const;
private:
    using TargetPlanning = Types::Vector<GameCore::AI::Planning::Instance::TargetInformation, Types::LinearAlloc::Default<1, 0> >;
public:
    // XP2 declaration 0x21b9d80
    const GameCore::Unit::Instance * GetUnit() const;
    // XP2 declaration 0x21a39d0
    const GameCore::AI::Planning::Instance::TargetPlanning & GetPotentialTargets() const;
    // No separate body
    const GameCore::AI::Planning::Instance::TargetInformation & TargetInfo(uint) const;
    // XP2 declaration 0x21b8b00
    const GameCore::AI::Planning::Instance::TargetInformation * TargetInfo(GameCore::Player::ComponentID id, GameCore::AI::AiTargetType targetType) const;
    // XP2 declaration 0x21b7820
    AutoVariableString toString() const;
    // XP2 declaration 0x21b7d20
    void DoCombatSimulations();
private:
    // XP2 declaration 0x21b7c50
    void UpdateCachedValues();
    // XP2 declaration 0x21b7a90
    void SetupTargets(const GameCore::AI::Targets & targets);
    GameCore::Unit::Instance * m_unit;  // offset 0x0
    int m_turnsToSearch;  // offset 0x8
    int m_combatRange;  // offset 0xc
    uint m_uiUnitLayerID;  // offset 0x10
    GameCore::DomainTypes m_eUnitDomain;  // offset 0x14
    GameCore::PlotCoord m_kUnitLocation;  // offset 0x18
    GameCore::PlayerTypes m_eUnitOwner;  // offset 0x20
    int m_iUnitRange;  // offset 0x24
    bool m_bUnitCanAttackAfterMoving;  // offset 0x28
    bool m_bUnitIsCombat;  // offset 0x29
    bool m_bHasReligiousStrength;  // offset 0x2a
    GameCore::AI::Planning::Instance::SearchInformation m_availablePlots;  // offset 0x30
    GameCore::AI::Planning::Instance::TargetPlanning m_availableTargets;  // offset 0x48
    bool m_hasKill;  // offset 0x60
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::Planning::Instance::MoveInformation
namespace GameCore::AI::Planning {
struct Instance::MoveInformation {
public:
    // XP2 declaration 0x21ba120
    MoveInformation(GameCore::AI::Planning::Instance::MoveInformation &&);
    // XP2 declaration 0x21ba370
    MoveInformation();
    // XP2 declaration 0x21bbfa0
    MoveInformation(const GameCore::AI::Planning::Instance::MoveInformation &);
    GameCore::PlotCoord ReachablePosition;  // offset 0x0
    uint NumTurns;  // offset 0x8
    GameCore::FixedPoint MovesRemaining;  // offset 0xc
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::Planning::Instance::TargetInformation
namespace GameCore::AI::Planning {
struct Instance::TargetInformation {
public:
    // XP2 declaration 0x21ba290
    TargetInformation(GameCore::AI::Planning::Instance::TargetInformation &&);
    // XP2 declaration 0x21bc050
    TargetInformation(const GameCore::AI::Planning::Instance::TargetInformation &);
    static const int MAX_NUMBER_ATTACK_POSITIONS = 6;
    GameCore::AI::AiTargetType TargetType;  // offset 0x0
    GameCore::Player::ComponentID TargetId;  // offset 0x8
    GameCore::PlotCoord TargetLocation;  // offset 0x10
    int NumAttackPositions;  // offset 0x18
    GameCore::PlotCoord AttackPositions[6];  // offset 0x1c
    int AttackTurn[6];  // offset 0x4c
    int ExpectedDamage[6];  // offset 0x64
    int ExpectedSelfDamage[6];  // offset 0x7c
    int ExpectedReturnDamage[6];  // offset 0x94
    int ExpectedTargetReturnDamage[6];  // offset 0xac
    bool IsKillAttack[6];  // offset 0xc4
    // XP2 declaration 0x21b9870
    TargetInformation();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::Planning::Manager
namespace GameCore::AI::Planning {
class Manager {
public:
    // XP2 declaration 0x21b8b80
    Manager();
    // XP2 declaration 0x21b8ce0
    ~Manager();
    static const uint AI_PLANNING_LOG = 1519005902;
    // XP2 declaration 0x21b8d20
    bool Initialize(GameCore::Player::Instance * player);
    // XP2 declaration 0x21b8d50
    bool IsInitialized() const;
    // XP2 declaration 0x21b8d60
    void Uninitialize();
    // XP2 declaration 0x21b9280
    void DoTurnActivate(GameCore::AI::Control::ControlPriority priority, bool firstActivation);
    // XP2 declaration 0x21b9400
    void DoTurnDeactivate(GameCore::AI::Control::ControlPriority priority);
    // XP2 declaration 0x21b94b0
    void OnWarDeclared();
private:
    // XP2 declaration 0x21b7720
    void InitArchive();
    // XP2 declaration 0x21b7600
    void InitializeSignals();
    // XP2 declaration 0x21b8de0
    void RunPlanningJobs();
    // XP2 declaration 0x21b9040
    void LogPlanningOutput() const;
    FAutoArchiveClassContainer<GameCore::AI::Planning::Manager> m_syncArchive;  // offset 0x0
    bool m_Initialized;  // offset 0x98
    GameCore::Player::Instance * m_player;  // offset 0xa0
    FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::Planning::Manager> m_priority;  // offset 0xa8
    GameCore::Message::Handle m_turnActivatedSignal;  // offset 0xc0
    GameCore::Message::Handle m_turnDeactivatedSignal;  // offset 0xd0
    FAutoVariable<Types::Vector<GameCore::AI::Planning::Instance, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::Planning::Manager> m_unitPlanners;  // offset 0xe0
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::Planning::UnitPlanningJob
namespace GameCore::AI::Planning {
class UnitPlanningJob : public Platform::Job {
public:
    // XP2 declaration 0x21bc6c0
    UnitPlanningJob(GameCore::AI::Planning::UnitPlanningJob &&);
    // XP2 declaration 0x21bc6f0
    virtual ~UnitPlanningJob();  // virtual slot 0
    // XP2 declaration 0x21bc630
    UnitPlanningJob();
    // XP2 declaration 0x21b9ce0
    void Intialize(GameCore::AI::Planning::InstanceArray * planners, GameCore::AI::Planning::PlannerInUseVector * availablePlanners);
    // XP2 declaration 0x21bc710
    virtual void Execute(const uint32 nThreadID);  // virtual slot 2
private:
    GameCore::AI::Planning::InstanceArray * m_planners;  // offset 0x28
    GameCore::AI::Planning::PlannerInUseVector * m_availablePlanners;  // offset 0x30
};
}
#endif // XP2 scaffold
