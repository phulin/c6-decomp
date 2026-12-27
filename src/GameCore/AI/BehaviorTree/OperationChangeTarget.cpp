#include "GameCore/AI/BehaviorTree/OperationChangeTarget.hpp"
#include "GameCore/AI/BehaviorTree/OperationChangeTargetData.hpp"
#include "GameCore/AI/BehaviorTree/SharedData.inl"
#include "GameCore/AI/BehaviorTree/BehaviorTree.hpp"
#include "GameCore/AI/BehaviorTree/NodeData.hpp"
#include "GameCore/AI/GrandStrategicUnitProduction.inl"
#include "GameCore/AI/Military.hpp"
#include "GameCore/AI/Operation/Operation.hpp"
#include "GameCore/AI/Operation/OperationTeam.hpp"
#include "GameCore/AI/Planning/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"
#include "GameCore/Definition/UnitAiType.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Interfaces/ILogFile1.hpp"
#include "GameCore/Interfaces/ILoggingManager1.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "FixedPointT.inl"
#include <algorithm>
#include "RecycledIDContainer.hpp"
#include "au/GameCore/AI/BehaviorTree/OperationChangeTarget.cpp.h"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26fdac0
GameCore::AI::BehaviorTree::ACTION_STATE OperationChangeTarget::Update(
    GameCore::AI::BehaviorTree::NodeData & data,
    const GameCore::Player::Instance & owner,
    GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
    auto & myData = data.OperationChangeTarget;
    myData.Fighting = myData.SwapTarget = false;

    auto * op = currentTree.EditOperation();
    auto * log = GameCore::Context::Globals::GetLogging()->GetLogFile(0x52137a3fu);

    if (!op->IsTargetValid(false) ||
        (myData.AlwaysSwap.Get() && *myData.AlwaysSwap.Get() && op->HasBackupTarget())) {
        myData.SwapTarget = op->HasBackupTarget();
        if (log) {
            log->Message("%d, %d, %s, Operation Change Target INVALID, %s",
                         GameCore::Context::Globals::GetGame()->GetCurrentGameTurn(),
                         owner.GetID(), op->GetOpDef().OpName.c_str(),
                         myData.SwapTarget ? "Changing to backup" : "No backup");
        }
        if (myData.SwapTarget) {
            op->SwitchToBackupTarget();
            return ACTION_STATE::BT_SUCCESS;
        }
        return ACTION_STATE::BT_FAILURE;
    }

    if (myData.FailOnInvalid.Get() && *myData.FailOnInvalid.Get() &&
        !op->MeetsMinimumRequirements()) {
        if (log) {
            log->Message("%d, %d, %s, Operation Change Target INVALID TEAM",
                         GameCore::Context::Globals::GetGame()->GetCurrentGameTurn(),
                         owner.GetID(), op->GetOpDef().OpName.c_str());
        }
        return ACTION_STATE::BT_FAILURE;
    }

    if (myData.RequiredAiTag.Get()) {
        unsigned int leaderHash;
        if (myData.RequiredAiTag.Get()) {
            leaderHash = GameCore::Utilities::MakeHash(myData.RequiredAiTag.Get()->c_str());
        } else {
            leaderHash = UINT32_MAX;
        }
        GameCore::UnitAITypes requiredType = static_cast<GameCore::UnitAITypes>(-1);
        const auto & aiTypes = GameCore::Definitions::GetUnitAiTypeDefinitions();
        const auto aiTypeRef = std::find_if(aiTypes.begin(), aiTypes.end(),
            [&leaderHash](const GameCore::Definition::UnitAiType * const & type) {
                return type->GetAiTypeHash() == leaderHash;
            });
        if (aiTypeRef != aiTypes.end())
            requiredType = GameCore::UnitAITypes((*aiTypeRef)->GetCollectionIndex());

        bool hasRequiredUnit = false;
        for (const auto & team : *op) {
            for (const auto & unitId : team) {
                auto * unit = owner.GetUnits().Find(unitId);
                if (!unit) continue;
                if (!owner.GetGrandStrategicAI().GetUnitProduction().HasUnitAiType(
                        unit->GetType(), requiredType)) continue;
                hasRequiredUnit = true;
                if (unit->GetAiPlanner() &&
                    unit->GetAiPlanner()->CanReach(op->GetTargetPoint(), 1, true, 0, nullptr))
                    return ACTION_STATE::BT_SUCCESS;
            }
        }
        if (!hasRequiredUnit) {
            if (log) {
                log->Message("%d, %d, %s, Operation Change Target MISSING REQURED UNIT",
                             GameCore::Context::Globals::GetGame()->GetCurrentGameTurn(),
                             owner.GetID(), op->GetOpDef().OpName.c_str());
            }
            return ACTION_STATE::BT_FAILURE;
        }
    }

    const GameCore::Player::Instance * const enemyPlayer =
        op->GetEnemyPlayer() == GameCore::PlayerTypes(-1) ? nullptr :
        &GameCore::Player::Manager::GetInstance().GetPlayer(op->GetEnemyPlayer());

    const auto swapAdvantage = owner.GetMilitaryAI().GetOperationAdvantage(
        myData.StrengthWithBackup.Get() ? *myData.StrengthWithBackup.Get() : GameCore::FixedPoint(0),
        enemyPlayer, GameCore::FixedPoint(op->GetTargetStrength()));
    const auto failAdvantage = owner.GetMilitaryAI().GetOperationAdvantage(
        myData.StrengthForFailure.Get() ? *myData.StrengthForFailure.Get() : GameCore::FixedPoint(-1),
        enemyPlayer, GameCore::FixedPoint(op->GetTargetStrength()));

    if (op->GetTargetStrength() <= 0) return ACTION_STATE::BT_SUCCESS;

    const int combatStrength = op->GetCombatStrength();
    const int swapAdjustment = swapAdvantage.AsInt();
    if (combatStrength < op->GetTargetStrength() + swapAdjustment && op->HasBackupTarget()) {
        myData.SwapTarget = true;
        if (log) {
            log->Message("%d, %d, %s, Operation Change Target WEAK, %s",
                         GameCore::Context::Globals::GetGame()->GetCurrentGameTurn(),
                         owner.GetID(), op->GetOpDef().OpName.c_str(),
                         myData.SwapTarget ? "Changing to backup" : "No backup");
        }
        op->SwitchToBackupTarget();
        return ACTION_STATE::BT_SUCCESS;
    }

    if (!op->HasBackupTarget()) {
        const int failedCombatStrength = op->GetCombatStrength();
        const int failAdjustment = failAdvantage.AsInt();
        if (failedCombatStrength < op->GetTargetStrength() + failAdjustment) {
            if (log) {
                log->Message("%d, %d, %s, Operation Change Target TOO WEAK",
                             GameCore::Context::Globals::GetGame()->GetCurrentGameTurn(),
                             owner.GetID(), op->GetOpDef().OpName.c_str());
            }
            return ACTION_STATE::BT_FAILURE;
        }
    }
    return ACTION_STATE::BT_SUCCESS;
}

// Linux XP2 RVA 0x26fe1f0
void OperationChangeTarget::Execute(GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::BehaviorTree & currentTree, GameCore::AI::BehaviorTree::Manager &, GameCore::Player::Instance &) {
    currentTree.GetOperation();
}

} // namespace GameCore::AI::BehaviorTree
