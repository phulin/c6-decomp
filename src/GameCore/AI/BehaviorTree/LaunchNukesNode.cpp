#include "Types/Vector.inl"
#include "GameCore/AI/BehaviorTree/SharedData.inl"
#include "GameCore/AI/BehaviorTree/LaunchNukesNode.hpp"
#include "GameCore/AI/BehaviorTree/BehaviorTree.hpp"
#include "GameCore/AI/BehaviorTree/NodeData.hpp"
#include "GameCore/AI/Operation/Operation.hpp"
#include "GameCore/AI/Operation/OperationTeam.hpp"
#include "GameCore/AI/AiTarget.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/WMD.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/UnitContainer.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Player/WMDs.hpp"
#include "GameCore/Rules/Combat/Functions.hpp"
#include "GameCore/Rules/Combat/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/Request.hpp"
#include "GameCore/Unit/Operations/WMDStrike.hpp"
#include "au/GameCore/AI/BehaviorTree/LaunchNukesNode.cpp.h"

#include <functional>

namespace GameCore::AI {
extern AiTargetType TARGET_CIVILIAN;
extern AiTargetType TARGET_HIGH_PRIORITY_UNIT;
}

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26f0b40
ACTION_STATE LaunchNukesNode::Update(NodeData &, const Player::Instance & owner, BehaviorTree & currentTree) {
    const Operation::Operation * op = currentTree.GetOperation();
    if (!op) return ACTION_STATE::BT_FAILURE;
    for (const Operation::OperationTeam & team : *op) {
        for (const unsigned int & unitId : team) {
            const Unit::Instance * unit = owner.GetUnits().Find(unitId);
            if (unit && !unit->IsDelayedDeath() && Rules::Combat::Get().CanUseWMD(unit, nullptr))
                return ACTION_STATE::BT_SUCCESS;
        }
    }
    return ACTION_STATE::BT_FAILURE;
}

// Linux XP2 RVA 0x26f0c30
void LaunchNukesNode::Execute(NodeData & data, BehaviorTree & currentTree, Manager &, Player::Instance & player) {
    LaunchNukesData & myData = data.LaunchNukes;
    const Operation::Operation * op = currentTree.GetOperation();
    if (!op) return;

    PlotCoord target = op->GetTargetPoint();
    for (const Operation::OperationTeam & team : *op) {
        for (const unsigned int & unitId : team) {
            Unit::Instance * unit = player.GetUnits().Find(unitId);
            if (!unit || unit->IsDelayedDeath() || !Rules::Combat::Get().CanUseWMD(unit, nullptr)) continue;

            WMDTypes bestWeapon = WMDTypes(-1);
            int bestRadius = 0;
            for (const auto & weapon : Definitions::GetWMDDefinitions()) {
                const int radius = weapon->GetBlastRadius();
                if (radius > bestRadius && player.GetWMDs().CanDeployWMD(WMDTypes(weapon->GetCollectionIndex()))) {
                    if (myData.TargetUnits.Get() && *myData.TargetUnits.Get()) {
                        const Map::Instance * map = Context::Globals::GetMap();
                        int bestValue = 0;
                        for (const AiTarget & candidate : player.GetTargets()) {
                            if (candidate.TargetType >= TARGET_CIVILIAN &&
                                candidate.TargetType <= TARGET_HIGH_PRIORITY_UNIT) {
                                int value = 0;
                                auto visit = [&map, &value, unit](const Map::Plot::Instance * plot) {
                                        for (const auto & other : map->GetUnits().GetUnits(plot->GetLocation(), 0u))
                                            if (other.GetOwner() == unit->GetOwner()) value -= 5;
                                            else value += 1;
                                    };
                                map->IterateNeighbors(map->GetPlot(candidate.Location), radius, visit);
                                if (value > bestValue) {
                                    target = candidate.Location;
                                    bestValue = value;
                                    bestRadius = radius;
                                    bestWeapon = WMDTypes(weapon->GetCollectionIndex());
                                }
                            }
                        }
                    } else {
                        bestWeapon = WMDTypes(weapon->GetCollectionIndex());
                        bestRadius = radius;
                    }
                }
            }
            if (bestWeapon != WMDTypes(-1)) {
                Unit::Operations::Request request;
                Unit::Operations::WMDStrike::MakeRequest(bestWeapon, target, &request);
                Unit::Operations::Manager::Edit().Add(unit, request, Unit::Operations::USE_REQUEST);
            }
        }
    }
}

} // namespace GameCore::AI::BehaviorTree
