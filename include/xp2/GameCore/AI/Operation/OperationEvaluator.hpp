#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::AI::Operation {

// Native base: public Platform::Job
class OperationEvaluator {
public:
    // XP2 declaration 0x214eba0
    GameCore::IDType GetRunningOperation() const;
    // XP2 declaration 0x214ebb0
    const GameCore::AI::Operation::OperationDef * GetOp() const;
    // XP2 declaration 0x214ebc0
    bool IsValid() const;
    // XP2 declaration 0x214ed30
    const GameCore::PlotCoord & GetTarget() const;
    // XP2 declaration 0x214ed40
    const GameCore::PlotCoord & GetRally() const;
    // XP2 declaration 0x214f0e0
    float GetOdds() const;
    // XP2 declaration 0x214f0f0
    GameCore::FixedPoint Value() const;
    // XP2 declaration 0x2159710
    OperationEvaluator(const GameCore::AI::Operation::OperationEvaluator &);
    // XP2 declaration 0x216fde0
    static void StartupGame();
    // XP2 declaration 0x216fdf0
    static void ShutdownGame();
    // XP2 declaration 0x216fe00
    OperationEvaluator(const GameCore::Player::Instance * player);
    // XP2 declaration 0x216fe90
    // XP2 declaration 0x216fea0
    virtual ~OperationEvaluator();
    // XP2 declaration 0x216fec0
    void Reset();
    // XP2 declaration 0x216fee0
    void Initialize(const GameCore::AI::Operation::OperationDef & op, GameCore::PlayerTypes enemy);
    // XP2 declaration 0x216ff20
    void SetBackupTargetSearch(const GameCore::PlotCoord & searchFrom, int searchStrength, GameCore::AI::Operation::Operation * op);
    // XP2 declaration 0x216ff40
    virtual void Execute(const uint32_t threadId);
private:
    // XP2 declaration 0x2170530
    bool GetNextPotentialTarget(int & i, GameCore::PlotCoord & location, int & strength, GameCore::FixedPoint & targetValue) const;
public:
    // XP2 declaration 0x2171420
    GameCore::PlayerTypes GetEnemy() const;
private:
    // XP2 declaration 0x2171460
    bool GetNextPotentialStartPoint(unsigned int & i, GameCore::PlotCoord & location) const;
    const GameCore::AI::Operation::OperationDef * m_operation;  // 0x28
    const GameCore::Player::Instance * m_owner;  // 0x30
    const GameCore::Player::Instance * m_enemy;  // 0x38
    GameCore::PlotCoord m_searchPoint;  // 0x40
    int m_combatStrength;  // 0x48
    GameCore::IDType m_operationBackupId;  // 0x4c
    bool m_isValid;  // 0x50
    float m_successRate;  // 0x54
    GameCore::FixedPoint m_presentValue;  // 0x58
    GameCore::PlotCoord m_rally;  // 0x5c
    GameCore::PlotCoord m_target;  // 0x64
};

} // namespace xp2::GameCore::AI::Operation
