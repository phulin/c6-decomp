#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_ExecuteScript.parts/ExecuteScript.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/OperationSupport.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IDList.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Request.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "au/GameCore/AI/BehaviorTree/UseScriptedCommand.cpp.h"

namespace GameCore::AI::BehaviorTree {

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
