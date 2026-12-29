#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::AI::Operation { class Operation; }
namespace GameCore::AI::Operation { struct OperationDef; }
namespace GameCore::Player { class Instance; }

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IDType.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::AI::Operation {

class OperationEvaluator : public ::Platform::Job {
    const GameCore::AI::Operation::OperationDef * m_operation;
    const GameCore::Player::Instance * m_owner;
    const GameCore::Player::Instance * m_enemy;
    GameCore::PlotCoord m_searchPoint;
    int m_combatStrength;
    GameCore::IDType m_operationBackupId;
    bool m_isValid;
    float m_successRate;
    GameCore::FixedPoint m_presentValue;
    GameCore::PlotCoord m_rally;
    GameCore::PlotCoord m_target;
public:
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
    virtual void Execute(const uint32 threadId);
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
};

} // namespace GameCore::AI::Operation

#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.h"
inline bool GameCore::AI::Operation::OperationEvaluator::IsValid() const {
    return m_isValid;
}
inline float GameCore::AI::Operation::OperationEvaluator::GetOdds() const {
    return m_successRate;
}
inline GameCore::FixedPoint GameCore::AI::Operation::OperationEvaluator::Value() const {
    return m_presentValue;
}
namespace GameCore::AI::Operation {
inline GameCore::IDType OperationEvaluator::GetRunningOperation() const {
    return m_operationBackupId;
}
}
namespace GameCore::AI::Operation {
inline const GameCore::AI::Operation::OperationDef * OperationEvaluator::GetOp() const { return m_operation; }
}
inline const GameCore::PlotCoord & GameCore::AI::Operation::OperationEvaluator::GetTarget() const { return m_target; }
inline const GameCore::PlotCoord & GameCore::AI::Operation::OperationEvaluator::GetRally() const { return m_rally; }
