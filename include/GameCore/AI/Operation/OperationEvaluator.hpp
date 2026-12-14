#pragma once

#include "FixedPointT.hpp"
#include "Platform/Job.hpp"
#include "GameCore/Map/IInstance.hpp"

namespace GameCore::AI::Operation {

class OperationEvaluator : public Platform::Job {
public:
    unsigned GetRunningOperation() const;
    const GameCore::AI::Operation::OperationDef * GetOp() const;
    bool IsValid() const;
    const Simulation::PlotCoord & GetTarget() const;
    const Simulation::PlotCoord & GetRally() const;
    float GetOdds() const;
    FixedPointT<8> Value() const;
    OperationEvaluator(const GameCore::AI::Operation::OperationEvaluator &);
    // XP2 declaration 0x216fde0
    static void StartupGame();
    // XP2 declaration 0x216fdf0
    static void ShutdownGame();
    OperationEvaluator(const GameCore::Player::Instance * player);
    ~OperationEvaluator() override;
    void Reset();
    void Initialize(const GameCore::AI::Operation::OperationDef & op, GameCore::PlayerTypes enemy);
    void SetBackupTargetSearch(const Simulation::PlotCoord & searchFrom, int searchStrength, GameCore::AI::Operation::Operation * op);
    void Execute(const uint32_t threadId) override;
private:
    bool GetNextPotentialTarget(int & i, GameCore::PlotCoord & location, int & strength, FixedPointT<8> & targetValue) const;
public:
    GameCore::PlayerTypes GetEnemy() const;
private:
    // XP2 declaration 0x2171460
    bool GetNextPotentialStartPoint(unsigned int & i, GameCore::PlotCoord & location) const;
    const GameCore::AI::Operation::OperationDef * m_operation;  // 0x28
    const GameCore::Player::Instance * m_owner;  // 0x30
    const GameCore::Player::Instance * m_enemy;  // 0x38
    Simulation::PlotCoord m_searchPoint;  // 0x40
    int m_combatStrength;  // 0x48
    unsigned m_operationBackupId;  // 0x4c
    bool m_isValid;  // 0x50
    float m_successRate;  // 0x54
    FixedPointT<8> m_presentValue;  // 0x58
    Simulation::PlotCoord m_rally;  // 0x5c
    Simulation::PlotCoord m_target;  // 0x64
};

} // namespace GameCore::AI::Operation
