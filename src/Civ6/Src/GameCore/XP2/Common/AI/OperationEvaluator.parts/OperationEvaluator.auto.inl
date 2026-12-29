#pragma once
#include "Civ6/Src/GameCore/XP2/Common/AI/OperationEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.h"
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
inline void GameCore::AI::Operation::OperationEvaluator::StartupGame() {
}
namespace GameCore::AI::Operation {
inline void OperationEvaluator::Reset() {
    m_operation = nullptr;
    m_enemy = nullptr;
    m_operationBackupId = UINT32_MAX;
}
}
