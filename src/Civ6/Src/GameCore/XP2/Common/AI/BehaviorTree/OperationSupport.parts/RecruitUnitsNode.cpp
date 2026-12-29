#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/SharedData.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/OperationSupport.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/NodeDataStructs.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/OperationSupport.parts/OpRecruitEvaluator.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Handle.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Factory.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Contracts.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitProduction.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_PlayerOperations.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Operations_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Operations_Types.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerOperations.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IDList.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "au/GameCore/AI/BehaviorTree/RecruitUnitsNode.cpp.h"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26f9550
ACTION_STATE RecruitUnitsNode::Update(
    NodeData & data, ACTION_STATE currentState, bool,
    const GameCore::Player::Instance & owner, BehaviorTree & currentTree) {
    auto & myData = data.RecruitUnits;
    GameCore::AI::Operation::Operation * operation = currentTree.EditOperation();
    if (!operation) return ACTION_STATE::BT_ERROR;

    bool numUnitsChanged = false;
    if (currentState == ACTION_STATE::BT_READY) {
        GameCore::IdList myUnits;
        owner.GetAiControlManager().GetMyUnits(currentTree.GetControlId(), myUnits);
        if (int(myUnits.size()) != myData.LastNumUnits) {
            for (GameCore::IDType unitId : myUnits) {
                GameCore::Unit::Instance * unit = owner.GetUnits().Find(unitId);
                if (unit) operation->AssignToTeam(unit, 0);
            }
            numUnitsChanged = true;
            operation->UpdateUnits(false, false);
        }
        myData.LastNumUnits = int(myUnits.size());
        myData.UnitToMake = GameCore::UnitTypes(-1);
    }

    bool allowStealing = myData.AllowStealing.Get() ? *myData.AllowStealing.Get() : false;
    bool ongoing = myData.OperationInProgress.Get() ? *myData.OperationInProgress.Get() : false;
    bool allowCreation = myData.AllowCreation.Get() ? *myData.AllowCreation.Get() : true;
    int range = myData.AllowedRange.Get() ? *myData.AllowedRange.Get() : -1;

    GameCore::AI::BehaviorTree::OpRecruitEvaluator evaluator(*operation, ongoing, range);
    owner.GetAiControlManager().RecruitUnits(
        currentTree.GetRecruitPriority(), currentTree.GetControlId(), &evaluator,
        currentTree.GetPresentValue().AsInt(), allowStealing);

    GameCore::IdList myUnits;
    owner.GetAiControlManager().GetMyUnits(currentTree.GetControlId(), myUnits);
    myData.CurNumUnits = int(myUnits.size());
    for (GameCore::IDType unitId : myUnits) {
        GameCore::Unit::Instance * unit = owner.GetUnits().Find(unitId);
        if (unit) {
            unit->SetAIType(GameCore::AI::UnitProduction::DefaultUnitAi(
                static_cast<GameCore::UnitTypes>(unit->GetType())));
        }
    }

    if (numUnitsChanged || myData.CurNumUnits > myData.LastNumUnits) {
        operation->UpdateUnits(true, false);
    }

    GameCore::Interfaces::ILogFile1 * log =
        GameCore::Context::Globals::GetLogging()->GetLogFile(0x52137a3fu);
    if (log) {
        log->Message("%d, %d, %s, Operation Recruit, %d units, Recruited %d, Contract for: %s",
                     GameCore::Context::Globals::GetGame()->GetCurrentGameTurn(), owner.GetID(), operation->GetOpDef().OpName.c_str(),
                     myData.CurNumUnits, myData.CurNumUnits - myData.LastNumUnits,
                     operation->GetNeededUnit() != GameCore::UnitTypes(-1)
                         ? GameCore::Definitions::GetUnitDefinitions()
                               .At(static_cast<unsigned int>(operation->GetNeededUnit()))->GetUnitType()
                         : "NONE");
    }

    if (myData.RecruitedToReady) {
        if (myUnits.size() == 0) {
            if (myUnits.size() == 0) return ACTION_STATE::BT_FAILURE;
            if (!ongoing && !operation->IsReady()) myData.RecruitedToReady = false;
        }
    }

    bool hasContract = false;
    if (myData.UnitContract.Get()) {
        const GameCore::AI::Control::Handle contract =
            currentTree.GetContract(static_cast<unsigned int>(*myData.UnitContract.Get()));
        if (contract.get()) {
            if (contract->GetProgress() ==
                GameCore::AI::Control::Contract::ContractProgress::CP_FAILED) {
                return ACTION_STATE::BT_FAILURE;
            }
            hasContract = true;
            if (contract->GetProgress() ==
                GameCore::AI::Control::Contract::ContractProgress::CP_COMPLETED) {
                currentTree.RemoveContract(static_cast<unsigned int>(*myData.UnitContract.Get()));
            }
        }
    }

    if (allowCreation && operation->GetNeededUnit() != GameCore::UnitTypes(-1)) {
        myData.UnitToMake = operation->GetNeededUnit();
    }
    if (myData.RecruitedToReady || operation->IsReady() || ongoing) {
        myData.RecruitedToReady = true;
        return ACTION_STATE::BT_SUCCESS;
    } else if (!hasContract && (!allowCreation || myData.UnitToMake == GameCore::UnitTypes(-1))) {
        return ACTION_STATE::BT_FAILURE;
    }
    return ACTION_STATE::BT_RUNNING;
}

// Linux XP2 RVA 0x26f9ba0
void RecruitUnitsNode::Execute(
    NodeData & data, BehaviorTree & currentTree, Manager &, GameCore::Player::Instance & player) {
    auto & myData = data.RecruitUnits;

    if (!player.IsHuman() && myData.UnitToMake != GameCore::UnitTypes(-1) &&
        myData.UnitContract.Get()) {
        auto * unitContract = currentTree.GetContract(static_cast<unsigned int>(*myData.UnitContract.Get()))
                                 .As<GameCore::AI::Control::UnitRequestContract>();
        if (unitContract) {
            if (unitContract->GetProgress() !=
                    GameCore::AI::Control::Contract::ContractProgress::CP_ACCEPTED &&
                unitContract->GetProgress() !=
                    GameCore::AI::Control::Contract::ContractProgress::CP_IN_PROGRESS) {
                currentTree.RemoveContract(unitContract->GetId());
                unitContract = nullptr;
            } else if (unitContract->GetUnit() != myData.UnitToMake) {
                unitContract->CancelContract();
                currentTree.RemoveContract(unitContract->GetId());
                unitContract = nullptr;
            }
        }

        if (!unitContract) {
            int value = myData.RecruitValue.Get() ? *myData.RecruitValue.Get() : 0;
            GameCore::AI::Control::Handle contract =
                GameCore::Context::Globals::GetGame()->GetGlobalAi().GetControlFactory()
                    .CreateContract(GameCore::AI::Control::ContractType::CreateUnit);
            unitContract = contract.As<GameCore::AI::Control::UnitRequestContract>();
            if (!unitContract) return;
            const GameCore::UnitTypes unit = myData.UnitToMake;
            if (GameCore::Definitions::GetUnitDefinitions().At(static_cast<unsigned int>(unit))->GetBombard() > 0)
                value = int(3u * unsigned(value));

            contract = unitContract->Initialize(
                unit, player.GetID(), currentTree.GetControlId(),
                currentTree.GetRequestPriority(), value, GameCore::IDType(-1), true);
            int timeLimit;
            if (myData.TimeLimit.Get()) {
                timeLimit = *myData.TimeLimit.Get();
            } else {
                timeLimit = -1;
            }
            unitContract->SetTimeLimit(timeLimit);
            currentTree.ManageContract(contract);
            player.GetAiControlManager().SubmitContract(contract);
            *myData.UnitContract.Get() = int(contract->GetId());
        }
    }

    if (!player.IsHuman()) {
        bool allowLevying = myData.AllowLevying.Get() ? *myData.AllowLevying.Get() : false;
        GameCore::AI::Operation::Operation * operation = currentTree.EditOperation();
        if (allowLevying && !operation->IsFullStrength()) {
            const GameCore::AI::Military & military = player.GetMilitaryAI();
            const auto & costs = military.GetLevyCosts();
            const auto & values = military.GetLevyValues();
            const GameCore::Player::Influence & playerInfluence = player.GetInfluence();
            for (unsigned int i = 0; i < costs.size(); ++i) {
                if (values[i] > GameCore::FixedPoint(0) &&
                    values[i] + currentTree.GetPresentValue() > costs[i] &&
                    playerInfluence.CanLevyMilitary(GameCore::PlayerTypes(i))) {
                    GameCore::Player::Operations::Request request;
                    GameCore::Player::Operations::ParameterMap parameters;
                    parameters.SetVariant(
                        GameCore::Player::Operations::Parameters::PARAM_PLAYER_ONE, i);
                    GameCore::Player::Operations::Manager::MakeRequest(
                        player.GetID(), GameCore::Player::Operations::Types::LEVY_MILITARY,
                        parameters, &request);
                    if (GameCore::Player::Operations::Manager::CanStart(
                            player.GetID(), request, false, nullptr)) {
                        GameCore::Messages::PlayerOperation levyOperation(player.GetID(), request);
                        levyOperation.Execute();
                    }

                    for (GameCore::Unit::Instance & unit : player.EditUnits()) {
                        if (unit.IsLevied() && unit.GetOriginalOwner() == GameCore::PlayerTypes(i)) {
                            unit.SetAiController(currentTree.GetControlId());
                        }
                    }

                    GameCore::Interfaces::ILogFile1 * log =
                        GameCore::Context::Globals::GetLogging()->GetLogFile(0x52137a3fu);
                    if (log) {
                        log->Message("%d, %d, %s, Operation Recruit, LEVIED FROM %d",
                                     GameCore::Context::Globals::GetGame()->GetCurrentGameTurn(),
                                     player.GetID(), operation->GetOpDef().OpName.c_str(), i);
                    }
                    break;
                }
            }
        }
    }

    myData.UnitToMake = GameCore::UnitTypes(-1);
}

} // namespace GameCore::AI::BehaviorTree
