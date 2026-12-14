#pragma once

#include "c6/auto_variable_string.hpp"
#include "xp2/types.hpp"

namespace GameCore::AI::Planning {

class Instance {
public:
    class MoveInformation;
    class TargetInformation;
    // XP2 declaration 0x213ca10
    // DWARF: GameCore::AI::Planning::Instance::const_iterator begin() const;
    xp2::Type<"GameCore::AI::Planning::Instance::const_iterator"> begin() const;
    // XP2 declaration 0x213ca20
    // DWARF: GameCore::AI::Planning::Instance::const_iterator end() const;
    xp2::Type<"GameCore::AI::Planning::Instance::const_iterator"> end() const;
    // XP2 declaration 0x21a36f0
    bool HasPotentialKill() const;
    // XP2 declaration 0x21a39d0
    // DWARF: const GameCore::AI::Planning::Instance::TargetPlanning & GetPotentialTargets() const;
    const xp2::Type<"GameCore::AI::Planning::Instance::TargetPlanning"> & GetPotentialTargets() const;
    // XP2 declaration 0x21b7820
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    // XP2 declaration 0x21b79b0
    Instance();
    // XP2 declaration 0x21b7a00
    ~Instance();
    // XP2 declaration 0x21b7a30
    void Initialize(GameCore::Unit::Instance * unit, const GameCore::AI::Targets & targets, int numTurns);
private:
    // XP2 declaration 0x21b7a90
    void SetupTargets(const GameCore::AI::Targets & targets);
public:
    // XP2 declaration 0x21b7c20
    void Reinitialize(const GameCore::AI::Targets & targets, int numTurns);
private:
    // XP2 declaration 0x21b7c50
    void UpdateCachedValues();
public:
    // XP2 declaration 0x21b7cc0
    void Execute();
    // XP2 declaration 0x21b7d20
    void DoCombatSimulations();
    // XP2 declaration 0x21b8200
    void AddReachablePosition(const GameCore::PlotCoord & location, const GameCore::PlotCoord & parent, unsigned int numTurns, GameCore::FixedPoint movesRemaining, bool combatOnly);
    // XP2 declaration 0x21b88f0
    bool IsUnit(GameCore::IDType id) const;
    // XP2 declaration 0x21b8910
    bool CanReach(const GameCore::PlotCoord & location, unsigned int numTurns, bool movesRemain, unsigned int distance, GameCore::PlotCoord * goodLocation) const;
    // XP2 declaration 0x21b8a70
    bool TurnsTo(const GameCore::PlotCoord & location, unsigned int & numTurns, GameCore::FixedPoint & movesLeft) const;
    // XP2 declaration 0x21b8b00
    // DWARF: const GameCore::AI::Planning::Instance::TargetInformation * TargetInfo(GameCore::Player::ComponentID id, GameCore::AI::AiTargetType targetType) const;
    const xp2::Type<"GameCore::AI::Planning::Instance::TargetInformation"> * TargetInfo(GameCore::Player::ComponentID id, GameCore::AI::AiTargetType targetType) const;
    // XP2 declaration 0x21b9d80
    const GameCore::Unit::Instance * GetUnit() const;
    // XP2 declaration 0x21b9d90
    size_t size() const;
    // XP2 declaration 0x21bbda0
    Instance(const GameCore::AI::Planning::Instance &);
    // XP2 declaration 0x294a970
    bool GetsCombatInfo() const;
private:
    GameCore::Unit::Instance * m_unit;  // 0x0
    int m_turnsToSearch;  // 0x8
    int m_combatRange;  // 0xc
    unsigned int m_uiUnitLayerID;  // 0x10
    GameCore::DomainTypes m_eUnitDomain;  // 0x14
    GameCore::PlotCoord m_kUnitLocation;  // 0x18
    GameCore::PlayerTypes m_eUnitOwner;  // 0x20
    int m_iUnitRange;  // 0x24
    bool m_bUnitCanAttackAfterMoving;  // 0x28
    bool m_bUnitIsCombat;  // 0x29
    bool m_bHasReligiousStrength;  // 0x2a
    xp2::Type<"GameCore::AI::Planning::Instance::SearchInformation"> m_availablePlots;  // 0x30
    xp2::Type<"GameCore::AI::Planning::Instance::TargetPlanning"> m_availableTargets;  // 0x48
    bool m_hasKill;  // 0x60
};

class Instance::MoveInformation {
public:
    // XP2 declaration 0x21ba120
    MoveInformation(Instance::MoveInformation &&);
    // XP2 declaration 0x21ba370
    MoveInformation();
    // XP2 declaration 0x21bbfa0
    MoveInformation(const Instance::MoveInformation &);
private:
    GameCore::PlotCoord ReachablePosition;  // 0x0
    unsigned int NumTurns;  // 0x8
    GameCore::FixedPoint MovesRemaining;  // 0xc
};

class Instance::TargetInformation {
public:
    // XP2 declaration 0x21b9870
    TargetInformation();
    // XP2 declaration 0x21ba290
    TargetInformation(Instance::TargetInformation &&);
    // XP2 declaration 0x21bc050
    TargetInformation(const Instance::TargetInformation &);
private:
    xp2::Type<"const int"> MAX_NUMBER_ATTACK_POSITIONS;
    GameCore::AI::AiTargetType TargetType;  // 0x0
    xp2::Type<"GameCore::Player::ComponentID"> TargetId;  // 0x8
    GameCore::PlotCoord TargetLocation;  // 0x10
    int NumAttackPositions;  // 0x18
    xp2::Type<"GameCore::PlotCoord[6]"> AttackPositions;  // 0x1c
    xp2::Type<"int[6]"> AttackTurn;  // 0x4c
    xp2::Type<"int[6]"> ExpectedDamage;  // 0x64
    xp2::Type<"int[6]"> ExpectedSelfDamage;  // 0x7c
    xp2::Type<"int[6]"> ExpectedReturnDamage;  // 0x94
    xp2::Type<"int[6]"> ExpectedTargetReturnDamage;  // 0xac
    xp2::Type<"bool[6]"> IsKillAttack;  // 0xc4
};

} // namespace GameCore::AI::Planning
