#include "GameCore/AI/Operation/OperationEvaluator.hpp"
#include "Data/TypedVariantManager.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/AI/Military.hpp"
#include "GameCore/AI/Operation/Operation.hpp"
#include "GameCore/AI/Operation/OperationDef.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/Game/Fallout/Manager.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/WMDs.hpp"

// Linux XP2 RVA 0x214ebc0
bool GameCore::AI::Operation::OperationEvaluator::IsValid() const {
    return m_isValid;
}

// Linux XP2 RVA 0x214f0e0
float GameCore::AI::Operation::OperationEvaluator::GetOdds() const {
    return m_successRate;
}

// Linux XP2 RVA 0x216fde0
void GameCore::AI::Operation::OperationEvaluator::StartupGame() {
}

namespace GameCore::AI::Operation {

// Linux XP2 RVA 0x214ebb0
const GameCore::AI::Operation::OperationDef * OperationEvaluator::GetOp() const { return m_operation; }

// Linux XP2 RVA 0x216fec0
void OperationEvaluator::Reset() {
    m_operation = nullptr;
    m_enemy = nullptr;
    m_operationBackupId = UINT32_MAX;
}

} // namespace GameCore::AI::Operation

// Linux XP2 RVA 0x214ed30
const GameCore::PlotCoord & GameCore::AI::Operation::OperationEvaluator::GetTarget() const { return m_target; }

// Linux XP2 RVA 0x214ed40
const GameCore::PlotCoord & GameCore::AI::Operation::OperationEvaluator::GetRally() const { return m_rally; }
