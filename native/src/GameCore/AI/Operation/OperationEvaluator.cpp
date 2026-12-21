#include "GameCore/Player/Manager.hpp"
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

namespace GameCore::AI::Operation {

// Linux XP2 RVA 0x216fee0
void OperationEvaluator::Initialize(const GameCore::AI::Operation::OperationDef & op, GameCore::PlayerTypes enemy) {
    m_operation = &op;
    m_enemy = Player::Manager::GetInstance().GetValidPlayer(enemy);
    m_isValid = false;
    m_operationBackupId = UINT32_MAX;
}

// Linux XP2 RVA 0x216ff20
void OperationEvaluator::SetBackupTargetSearch(const GameCore::PlotCoord & searchFrom, int searchStrength, GameCore::AI::Operation::Operation * op) {
    m_searchPoint = searchFrom;
    m_combatStrength = searchStrength;
    m_operationBackupId = op->GetControlId();
}

// Linux XP2 RVA 0x2171420
GameCore::PlayerTypes OperationEvaluator::GetEnemy() const {
    return m_enemy ? m_enemy->GetID() : PlayerTypes::NO_PLAYER;
}

} // namespace GameCore::AI::Operation
