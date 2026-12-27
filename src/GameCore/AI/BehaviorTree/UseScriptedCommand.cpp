#include "GameCore/Unit/Commands/ExecuteScript.inl"
#include "GameCore/Player/Instance.inl"
#include "Types/Vector.inl"
#include "GameCore/AI/BehaviorTree/UseScriptedCommand.hpp"
#include "GameCore/AI/BehaviorTree/BehaviorTree.hpp"
#include "GameCore/AI/Control/Manager.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/IdList.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"
#include "GameCore/Unit/Commands/Request.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "au/GameCore/AI/BehaviorTree/UseScriptedCommand.cpp.h"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26fe200
ACTION_STATE UseScriptedCommand::Update(NodeData &, const Player::Instance &, BehaviorTree &) {
    return ACTION_STATE::BT_SUCCESS;
}

// Linux XP2 RVA 0x26fe220
void UseScriptedCommand::Execute(NodeData &, BehaviorTree & currentTree, Manager &, Player::Instance & player) {
    for (const auto & command : player.GetGrandStrategicAI().GetScriptedUnitCommands()) {
        IdList myUnits;
        player.GetAiControlManager().GetMyUnits(currentTree.GetControlId(), myUnits);
        Unit::Commands::Request request;
        for (unsigned int unitId : myUnits) {
            Unit::Instance * unit = player.GetUnits().Find(unitId);
            if (!unit || unit->IsDelayedDeath()) continue;
            Unit::Commands::ExecuteScript::MakeRequests(player.GetID(), unit->GetID(), &request);
            Unit::Commands::ExecuteScript::EditParameters(request.pkParameters)->sFunctionName = command.first.c_str();
            if (Unit::Commands::Manager::Edit().CanStart(unit, request, false, nullptr))
                Unit::Commands::Manager::Edit().Start(unit, request);
        }
    }
}

} // namespace GameCore::AI::BehaviorTree
