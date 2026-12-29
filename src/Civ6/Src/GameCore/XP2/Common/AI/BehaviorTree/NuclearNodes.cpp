#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/NuclearNodes.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "Reconstruction/inc/String/Base.hpp"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_Buffer.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.h"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/SharedData.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_WMD.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_WMDs.h"
#include "Reconstruction/inc/GameCore/Rules/Combat/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Combat.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_WMDStrike.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Shared/Signals.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"
#include "Reconstruction/src/GameCore/Unit/HeroAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"
#include "CivTech/Libs/Types/Types_BlockAllocator.h"
#include "CivTech/Libs/Types/Types_HashTable.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.h"
#include "CivTech/Libs/Serialization/Common/StreamOperators/Stream_TypesContainers.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Combat.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_CombatProposals.h"
#include <functional>

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26f0ab0
ACTION_STATE WillUseNukesNode::Update(NodeData &, ACTION_STATE, bool, const Player::Instance & owner,
                                      BehaviorTree & currentTree) {
    const Operation::Operation * op = currentTree.GetOperation();
    if (!op) return ACTION_STATE::BT_FAILURE;
    const PlayerTypes enemy = op->GetEnemyPlayer();
    if (enemy != PlayerTypes::NO_PLAYER && owner.GetDiplomaticAI().WillUseNukesAgainst(enemy))
        return ACTION_STATE::BT_SUCCESS;
    return ACTION_STATE::BT_FAILURE;
}

} // namespace GameCore::AI::BehaviorTree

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
                                    bestValue = value;
                                    target = candidate.Location;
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

#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/NodeDataStructs.h"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26f0b10
const char* WillUseNukesNode::Log(const NodeData&, ACTION_STATE result, const BehaviorTree&, ::String::Basic& output) {
    output = result == ACTION_STATE::BT_SUCCESS ? "Will use nukes" : "Will not use nukes";
    return output.c_str();
}

// Linux XP2 RVA 0x26f0c20
const char* LaunchNukesNode::Log(const NodeData&, ACTION_STATE, const BehaviorTree&, ::String::Basic& output) {
    return output.c_str();
}

} // namespace GameCore::AI::BehaviorTree
