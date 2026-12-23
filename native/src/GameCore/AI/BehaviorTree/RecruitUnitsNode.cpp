#include "GameCore/AI/BehaviorTree/SharedData.inl"
#include "FixedPointT.inl"
#include "GameCore/AI/BehaviorTree/RecruitUnitsNode.hpp"
#include "GameCore/AI/BehaviorTree/RecruitUnitsData.hpp"
#include "GameCore/AI/BehaviorTree/NodeData.hpp"
#include "GameCore/AI/BehaviorTree/BehaviorTree.hpp"
#include "GameCore/AI/BehaviorTree/OpRecruitEvaluator.hpp"
#include "GameCore/AI/Control/Contract.hpp"
#include "GameCore/AI/Control/Handle.hpp"
#include "GameCore/AI/Control/Handle.inl"
#include "GameCore/AI/Control/Manager.hpp"
#include "GameCore/AI/Control/ContractType.hpp"
#include "GameCore/AI/Control/UnitRequestContract.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/AI/Military.hpp"
#include "GameCore/AI/Operation/Operation.hpp"
#include "GameCore/AI/UnitProduction.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Interfaces/ILogFile1.hpp"
#include "GameCore/Interfaces/ILoggingManager1.hpp"
#include "GameCore/Messages/PlayerOperation.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Player/Operations/Manager.hpp"
#include "GameCore/Player/Operations/ParameterMap.hpp"
#include "GameCore/Player/Operations/Parameters/ParameterTypes.hpp"
#include "GameCore/Player/Operations/Request.hpp"
#include "GameCore/Player/Operations/Types/TypeHash.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/IdList.hpp"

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
            for (unsigned int & unitId : myUnits) {
                GameCore::Unit::Instance * unit = owner.GetUnits().Find(unitId);
                if (unit) operation->AssignToTeam(unit, 0);
            }
            numUnitsChanged = true;
            operation->UpdateUnits(false, false);
        }
        myData.LastNumUnits = int(myUnits.size());
        myData.UnitToMake = GameCore::UnitTypes(-1);
    }

    bool allowStealing = false;
    if (myData.AllowStealing.Get()) {
        allowStealing = *myData.AllowStealing.Get();
    }
    bool ongoing = false;
    if (myData.OperationInProgress.Get()) {
        ongoing = *myData.OperationInProgress.Get();
    }
    bool allowCreation = true;
    if (myData.AllowCreation.Get()) {
        allowCreation = *myData.AllowCreation.Get();
    }
    int range = -1;
    if (myData.AllowedRange.Get()) {
        range = *myData.AllowedRange.Get();
    }

    GameCore::AI::BehaviorTree::OpRecruitEvaluator evaluator(*operation, ongoing, range);
    owner.GetAiControlManager().RecruitUnits(
        currentTree.GetRecruitPriority(), currentTree.GetControlId(), &evaluator,
        currentTree.GetPresentValue().AsInt(), allowStealing);

    GameCore::IdList myUnits;
    owner.GetAiControlManager().GetMyUnits(currentTree.GetControlId(), myUnits);
    myData.CurNumUnits = int(myUnits.size());
    for (unsigned int & unitId : myUnits) {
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
        const int currentTurn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
        const GameCore::PlayerTypes ownerId = owner.GetID();
        const char * neededUnitName;
        const GameCore::UnitTypes neededUnit = operation->GetNeededUnit();
        if (neededUnit != GameCore::UnitTypes(-1)) {
            neededUnitName = GameCore::Definitions::GetUnitDefinitions()
                .At(static_cast<unsigned int>(operation->GetNeededUnit()))->GetUnitType();
        } else {
            neededUnitName = "NONE";
        }
        log->Message("%d, %d, %s, Operation Recruit, %d units, Recruited %d, Contract for: %s",
                     currentTurn, ownerId, operation->GetOpDef().OpName.c_str(),
                     myData.CurNumUnits, myData.CurNumUnits - myData.LastNumUnits,
                     neededUnitName);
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
    }
    ACTION_STATE result = ACTION_STATE::BT_FAILURE;
    if (hasContract) {
        result = ACTION_STATE::BT_RUNNING;
    } else if (allowCreation && myData.UnitToMake != GameCore::UnitTypes(-1)) {
        result = ACTION_STATE::BT_RUNNING;
    }
    return result;
}

// Linux XP2 RVA 0x26f9ba0
void RecruitUnitsNode::Execute(
    NodeData & data, BehaviorTree & currentTree, Manager &, GameCore::Player::Instance & player) {
    auto & myData = data.RecruitUnits;

    if (!player.IsHuman() && myData.UnitToMake != GameCore::UnitTypes(-1) &&
        myData.UnitContract.Get()) {
        GameCore::AI::Control::UnitRequestContract * unitContract;
        {
            GameCore::AI::Control::Handle existingContract = currentTree.GetContract(
                static_cast<unsigned int>(*myData.UnitContract.Get()));
            unitContract = existingContract.As<GameCore::AI::Control::UnitRequestContract>();
        }
        if (unitContract) {
            if (unitContract->GetProgress() ==
                GameCore::AI::Control::Contract::ContractProgress::CP_ACCEPTED ||
                unitContract->GetProgress() ==
                GameCore::AI::Control::Contract::ContractProgress::CP_IN_PROGRESS) {
                if (unitContract->GetUnit() == myData.UnitToMake) goto levy_units;
                unitContract->CancelContract();
            }
            currentTree.RemoveContract(unitContract->GetId());
        }

        {
            int value = 0;
            if (myData.RecruitValue.Get()) value = *myData.RecruitValue.Get();
            GameCore::AI::Control::Handle contract =
                GameCore::Context::Globals::GetGame()->GetGlobalAi().GetControlFactory()
                    .CreateContract(GameCore::AI::Control::ContractType::CreateUnit);
            GameCore::AI::Control::UnitRequestContract * request =
                contract.As<GameCore::AI::Control::UnitRequestContract>();
            if (request) {
                const GameCore::UnitTypes unit = myData.UnitToMake;
                const GameCore::Definition::Unit * definition =
                    GameCore::Definitions::GetUnitDefinitions().At(
                        static_cast<unsigned int>(unit));
                if (definition->GetBombard() > 0) value = int(3u * unsigned(value));

                contract = request->Initialize(
                    unit, player.GetID(), currentTree.GetControlId(),
                    currentTree.GetRequestPriority(), value, GameCore::IDType(-1), true);
                int timeLimit;
                if (myData.TimeLimit.Get()) {
                    timeLimit = *myData.TimeLimit.Get();
                } else {
                    timeLimit = -1;
                }
                request->SetTimeLimit(timeLimit);
                currentTree.ManageContract(contract);
                player.GetAiControlManager().SubmitContract(contract);
                *myData.UnitContract.Get() = int(contract->GetId());
            }
        }
    }

levy_units:
    if (!player.IsHuman()) {
        if (myData.AllowLevying.Get()) {
            if (*myData.AllowLevying.Get()) {
                GameCore::AI::Operation::Operation * operation = currentTree.EditOperation();
                if (!operation->IsFullStrength()) {
                    const GameCore::AI::Military & military = player.GetMilitaryAI();
                    const auto & costs = military.GetLevyCosts();
                    const auto & values = military.GetLevyValues();
                    const GameCore::Player::Influence & playerInfluence = player.GetInfluence();
                    for (unsigned int i = 0; i < costs.size(); ++i) {
                        if (!(values[i] > GameCore::FixedPoint(0))) continue;
                        if (!(values[i] + currentTree.GetPresentValue() > costs[i])) continue;
                        if (!playerInfluence.CanLevyMilitary(GameCore::PlayerTypes(i))) continue;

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

                        GameCore::Player::Units & units = player.EditUnits();
                        for (GameCore::Unit::Instance & unit : units) {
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
            } else {
                currentTree.EditOperation();
            }
        } else {
            currentTree.EditOperation();
        }
    }

    myData.UnitToMake = GameCore::UnitTypes(-1);
}

} // namespace GameCore::AI::BehaviorTree
