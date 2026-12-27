#include "Types/Vector.inl"
#include "GameCore/AI/BehaviorTree/SharedData.inl"
#include "GameCore/AI/BehaviorTree/HasGreatPersonNode.hpp"
#include "GameCore/AI/BehaviorTree/BehaviorTree.hpp"
#include "GameCore/AI/BehaviorTree/NodeData.hpp"
#include "GameCore/AI/Control/Manager.hpp"
#include "GameCore/Definition/GreatPersonClass.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/IdList.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Unit/GreatPerson.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/AI/BehaviorTree/HasGreatPersonNode.cpp.h"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26d6c70
ACTION_STATE HasGreatPersonNode::Update(NodeData & data, ACTION_STATE, bool, const Player::Instance & owner,
                                        BehaviorTree & currentTree) {
    HasGreatPersonData & myData = data.HasGreatPerson;
    if (myData.GreatPersonClass == GreatPersonClassTypes(0)) {
        myData.GreatPersonClass = myData.GreatPerson.Get() && !myData.GreatPerson.Get()->IsEmpty()
            ? GreatPersonClassTypes(Definitions::GetGreatPersonClassDefinitions().Find(
                  Utilities::MakeHash(myData.GreatPerson.Get()->c_str()))->GetCollectionIndex())
            : GreatPersonClassTypes(-1);
    }

    IdList myUnits;
    owner.GetAiControlManager().GetMyUnits(currentTree.GetControlId(), myUnits);
    for (unsigned int unitId : myUnits) {
        const Unit::Instance * const & unit = owner.GetUnits().Find(unitId);
        if (unit && !unit->IsDelayedDeath()) {
            if (unit->GetGreatPerson().GetClass() == myData.GreatPersonClass ||
                (myData.GreatPersonClass == GreatPersonClassTypes(-1) &&
                 unit->GetGreatPerson().GetClass() != GreatPersonClassTypes(-1)))
                return ACTION_STATE::BT_SUCCESS;
        }
    }
    return ACTION_STATE::BT_FAILURE;
}

} // namespace GameCore::AI::BehaviorTree
