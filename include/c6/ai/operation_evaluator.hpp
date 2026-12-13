#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::Operation::OperationEvaluator
namespace GameCore::AI::Operation {
class OperationEvaluator : public Platform::Job {
public:
    // XP2 declaration 0x2159710
    OperationEvaluator(const GameCore::AI::Operation::OperationEvaluator &);
    // XP2 declaration 0x216fe00
    OperationEvaluator(const GameCore::Player::Instance * player);
    // XP2 declaration 0x216fe90
    // XP2 declaration 0x216fea0
    virtual ~OperationEvaluator();  // virtual slot 0
    // XP2 declaration 0x216fec0
    void Reset();
    // XP2 declaration 0x216fee0
    void Initialize(const GameCore::AI::Operation::OperationDef & op, GameCore::PlayerTypes enemy);
    // XP2 declaration 0x216ff20
    void SetBackupTargetSearch(const GameCore::PlotCoord & searchFrom, int searchStrength, GameCore::AI::Operation::Operation * op);
    // XP2 declaration 0x216ff40
    virtual void Execute(const uint32 threadId);  // virtual slot 2
    // XP2 declaration 0x214ebc0
    bool IsValid() const;
    // XP2 declaration 0x214eba0
    GameCore::IDType GetRunningOperation() const;
    // XP2 declaration 0x214f0e0
    float GetOdds() const;
    // XP2 declaration 0x214f0f0
    GameCore::FixedPoint Value() const;
    // XP2 declaration 0x214ebb0
    const GameCore::AI::Operation::OperationDef * GetOp() const;
    // XP2 declaration 0x214ed30
    const GameCore::PlotCoord & GetTarget() const;
    // XP2 declaration 0x214ed40
    const GameCore::PlotCoord & GetRally() const;
    // XP2 declaration 0x2171420
    GameCore::PlayerTypes GetEnemy() const;
    // XP2 declaration 0x216fde0
    static void StartupGame();
    // XP2 declaration 0x216fdf0
    static void ShutdownGame();
private:
    // XP2 declaration 0x2170530
    bool GetNextPotentialTarget(int & i, GameCore::PlotCoord & location, int & strength, GameCore::FixedPoint & targetValue) const;
    // XP2 declaration 0x2171460
    bool GetNextPotentialStartPoint(uint & i, GameCore::PlotCoord & location) const;
    const GameCore::AI::Operation::OperationDef * m_operation;  // offset 0x28
    const GameCore::Player::Instance * m_owner;  // offset 0x30
    const GameCore::Player::Instance * m_enemy;  // offset 0x38
    GameCore::PlotCoord m_searchPoint;  // offset 0x40
    int m_combatStrength;  // offset 0x48
    GameCore::IDType m_operationBackupId;  // offset 0x4c
    bool m_isValid;  // offset 0x50
    float m_successRate;  // offset 0x54
    GameCore::FixedPoint m_presentValue;  // offset 0x58
    GameCore::PlotCoord m_rally;  // offset 0x5c
    GameCore::PlotCoord m_target;  // offset 0x64
};
}
#endif // XP2 scaffold
