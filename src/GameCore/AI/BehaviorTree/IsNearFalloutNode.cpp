#include "GameCore/AI/BehaviorTree/SharedData.inl"
#include "GameCore/AI/BehaviorTree/IsNearFalloutNode.hpp"
#include "GameCore/AI/BehaviorTree/BehaviorTree.hpp"
#include "GameCore/AI/BehaviorTree/NodeData.hpp"
#include "GameCore/AI/Operation/Operation.hpp"
#include "GameCore/AI/Operation/OperationTeam.hpp"
#include "GameCore/Game/Fallout/Manager.hpp"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "au/GameCore/AI/BehaviorTree/IsNearFalloutNode.cpp.h"

#include <functional>

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26d6580
ACTION_STATE IsNearFalloutNode::Update(NodeData & data, ACTION_STATE, bool, const Player::Instance & owner,
                                       BehaviorTree & currentTree) {
    const IsNearFalloutData & myData = data.IsNearFallout;
    const int range = myData.Range.Get() ? *myData.Range.Get() : 1;
    const Game::Fallout::Manager & fallout = Game::Fallout::Manager::Get();
    Operation::Operation * op = currentTree.EditOperation();
    if (!op) return ACTION_STATE::BT_FAILURE;

    bool isNearFallout = false;
    const Map::Instance & map = Map::GetInstance();
    for (Operation::OperationTeam & team : *op) {
        for (const unsigned int & unitId : team) {
            const Unit::Instance * unit = owner.GetUnits().Find(unitId);
            if (unit && !unit->IsDelayedDeath()) {
                map.IterateNeighbors(unit->GetPlot(), range,
                    // Linux XP2 RVA 0x26d7130
                    [&isNearFallout, &team, &fallout, unitId](const Map::Plot::Instance * plot) {
                        if (fallout.HasFallout(plot->GetIndex())) {
                            isNearFallout = true;
                            team.AddEndangeredUnit(unitId);
                        }
                    });
            }
        }
    }
    return isNearFallout ? ACTION_STATE::BT_SUCCESS : ACTION_STATE::BT_FAILURE;
}

} // namespace GameCore::AI::BehaviorTree
