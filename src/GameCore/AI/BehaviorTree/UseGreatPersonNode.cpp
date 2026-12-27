#include "Types/Vector.inl"
#include "GameCore/AI/BehaviorTree/UseGreatPersonNode.hpp"
#include "GameCore/AI/BehaviorTree/BehaviorTree.hpp"
#include "GameCore/AI/BehaviorTree/NodeData.hpp"
#include "GameCore/AI/Control/Manager.hpp"
#include "GameCore/IdList.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Unit/Commands/ActivateGreatPerson.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"
#include "GameCore/Unit/Commands/Request.hpp"
#include "GameCore/Unit/GreatPerson.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/FoundReligion.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/Request.hpp"
#include "au/GameCore/AI/BehaviorTree/UseGreatPersonNode.cpp.h"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26d6e50
ACTION_STATE UseGreatPersonNode::Update(NodeData & data, const Player::Instance &, BehaviorTree &) {
    data.UseGreatPerson.GreatPersonClass = GreatPersonClassTypes(-1);
    return ACTION_STATE::BT_SUCCESS;
}

// Linux XP2 RVA 0x26d6e60
void UseGreatPersonNode::Execute(NodeData & data, BehaviorTree & currentTree, Manager &, Player::Instance & player) {
    UseGreatPersonData & myData = data.UseGreatPerson;
    if (player.IsHuman()) return;

    IdList myUnits;
    player.GetAiControlManager().GetMyUnits(currentTree.GetControlId(), myUnits);
    for (unsigned int unitId : myUnits) {
        Unit::Instance * const & unit = player.GetUnits().Find(unitId);
        if (!unit || unit->IsDelayedDeath() || !unit->IsGreatPerson()) continue;
        myData.GreatPersonClass = unit->GetGreatPerson().GetClass();

        Unit::Commands::Request request = Unit::Commands::ActivateGreatPerson::MakeRequest();
        Unit::Operations::Request religionRequest = Unit::Operations::FoundReligion::MakeRequest();
        if (Unit::Commands::Manager::Edit().CanStart(unit, request, false, nullptr)) {
            Unit::Commands::Manager::Edit().Start(unit, request);
        } else if (Unit::Operations::Manager::Get().CanStart(unit, religionRequest, nullptr, false, nullptr)) {
            Unit::Operations::Manager::Edit().Add(unit, religionRequest, Unit::Operations::USE_REQUEST);
        }
    }
}

} // namespace GameCore::AI::BehaviorTree
