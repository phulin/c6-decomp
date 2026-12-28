#include "Types/Vector.inl"
#include "FixedPointT.inl"
#include "GameCore/AI/BehaviorTree/NavalPatrolNode.hpp"

#include "GameCore/AI/BehaviorTree/BehaviorTree.hpp"
#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "GameCore/AI/Control/Manager.hpp"
#include "GameCore/AI/Homeland.hpp"
#include "GameCore/IdList.hpp"
#include "GameCore/Player/Instance.inl"
#include "GameCore/Player/Units.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/InsertMode.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/MoveTo.hpp"
#include "GameCore/Unit/Operations/Request.hpp"
#include "String/Basic.hpp"
#include "au/GameCore/AI/BehaviorTree/NavalPatrolNode.cpp.h"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26e9580
ACTION_STATE NavalPatrolNode::Update(NodeData &, const Player::Instance & owner,
                                    BehaviorTree & currentTree) {
    GameCore::IdList myUnits;
    owner.GetAiControlManager().GetMyUnits(currentTree.GetControlId(), myUnits);
    return myUnits.size() == 0 ? ACTION_STATE::BT_FAILURE : ACTION_STATE::BT_RUNNING;
}

// Linux XP2 RVA 0x26e9600
const char * NavalPatrolNode::Log(const NodeData &, ACTION_STATE,
                                  const BehaviorTree &, ::String::Basic & output) {
    return output.c_str();
}

// Linux XP2 RVA 0x26e9610
void NavalPatrolNode::Execute(NodeData &, BehaviorTree & currentTree, Manager &,
                              Player::Instance & player) {
    GameCore::IdList myUnits;
    player.GetAiControlManager().GetMyUnits(currentTree.GetControlId(), myUnits);

    for (unsigned int & unitId : myUnits) {
        GameCore::Unit::Instance * unit = player.GetUnits().Find(unitId);
        ::Types::Vector<GameCore::PlotCoord, ::Types::LinearAlloc::Default<1, 0> > usedLocations;
        if (!unit || unit->IsDelayedDeath() || !unit->GetLocation().IsValid()) continue;
        if (!(unit->GetMovesRemaining() > FixedPoint(0))) continue;

        GameCore::PlotCoord moveLocation = GameCore::AI::Homeland::FindExplorationPoint(
            unit, 0, player, usedLocations, true, nullptr);
        unit->SetProcessedTurn(true);
        if (moveLocation.IsValid()) {
            GameCore::Unit::Operations::Manager::Edit().Add(
                unit, GameCore::Unit::Operations::MoveTo::MakeRequest(
                          moveLocation.x, moveLocation.y, 0),
                GameCore::Unit::Operations::USE_REQUEST);
        }
    }
}

} // namespace GameCore::AI::BehaviorTree
