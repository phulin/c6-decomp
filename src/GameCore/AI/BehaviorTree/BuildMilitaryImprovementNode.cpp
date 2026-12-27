#include "GameCore/PlotCoordOperations.inl"
#include "GameCore/Definition/ImprovementTerritory.inl"
#include "GameCore/Definition/Improvement.inl"
#include "GameCore/Definition/ImprovementBuild.inl"
#include "GameCore/Definition/ImprovementDefense.inl"
#include "GameCore/Definition/Improvement_ValidBuildUnit.inl"
#include "GameCore/Definition/Unit.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndexIterators.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/AI/BehaviorTree/BehaviorTreePriority.inl"
#include "GameCore/Player/Instance.inl"
#include "Types/Vector.inl"
#include "GameCore/AI/BehaviorTree/SharedData.inl"
#include "GameCore/AI/BehaviorTree/BuildMilitaryImprovementNode.hpp"
#include "GameCore/AI/BehaviorTree/BehaviorTree.hpp"
#include "GameCore/AI/BehaviorTree/ImprovementPriorityList.hpp"
#include "GameCore/AI/BehaviorTree/NodeData.hpp"
#include "GameCore/AI/Control/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Improvement_ValidBuildUnit.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/IdList.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/BuildImprovement.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/Request.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/AI/BehaviorTree/BuildMilitaryImprovementNode.cpp.h"

#include <algorithm>

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26d3980
ACTION_STATE BuildMilitaryImprovementNode::Update(NodeData & data, const Player::Instance & owner, BehaviorTree & currentTree) {
    BuildMilitaryImprovementData & myData = data.BuildMilitaryImprovement;
    const bool anyDefensive = myData.DefensiveBuilding.Get() && *myData.DefensiveBuilding.Get();
    const ::String::Basic improvementName =
        myData.ImprovementName.Get() ? *myData.ImprovementName.Get() : ::String::Basic("");
    myData.SpecificWorker = UINT32_MAX;
    myData.SpecificImprovement = ImprovementTypes(-1);
    if (!anyDefensive && improvementName.IsEmpty()) return ACTION_STATE::BT_ERROR;

    ImprovementPriorityList improvements;
    if (improvements.size() == 0) {
        if (anyDefensive) {
            for (const auto & improvement : Definitions::GetImprovementDefinitions()) {
                if (improvement->IsCanBuildOutsideTerritory() && improvement->GetDefenseModifier() > 0)
                    improvements.push_back({ImprovementTypes(improvement->GetCollectionIndex()), -1,
                                            BEHAVIOR_TREE_PRIORITY::BTP_NO_PRIORITY});
            }
        }
        if (!improvementName.IsEmpty()) {
            const Definition::Improvement * improvement =
                Definitions::GetImprovementDefinitions().Find(Utilities::MakeHash(improvementName.c_str()));
            if (improvement)
                improvements.push_back({ImprovementTypes(improvement->GetCollectionIndex()), -1,
                                        BEHAVIOR_TREE_PRIORITY::BTP_NO_PRIORITY});
        }
    }
    if (improvements.size() > 0) {
        IdList myUnits;
        owner.GetAiControlManager().GetMyUnits(currentTree.GetControlId(), myUnits);
        if (myUnits.size() > 0) {
            ::Types::Vector<const Unit::Instance *, ::Types::LinearAlloc::Default<1, 0>> builders;
            builders.reserve(myUnits.size());
            for (const unsigned int & unitId : myUnits) {
                Unit::Instance * unit = owner.GetUnits().Find(unitId);
                if (unit && !unit->IsDelayedDeath() && unit->GetLocation().IsValid() && unit->GetBuildCharges() > 0)
                    builders.push_back(unit);
            }

            const Map::Improvement::Builder & improvementBuilder = Context::Globals::GetMap()->GetImprovementBuilder();
            for (const auto & entry : improvements) {
                const Definition::Improvement * improvement =
                    Definitions::GetImprovementDefinitions().At(static_cast<unsigned int>(entry.Item));
                ::Types::Vector<UnitTypes, ::Types::LinearAlloc::Default<1, 0>> validTypes;
                for (const auto & validUnit : improvement->GetValidBuildUnits()) {
                    if (validUnit) validTypes.push_back(UnitTypes(validUnit->GetUnitReference()->GetCollectionIndex()));
                }
                for (const Unit::Instance * const & builder : builders) {
                    if (std::find(validTypes.begin(), validTypes.end(), builder->GetType()) != validTypes.end()) {
                        if (improvementBuilder.CanBuildImprovement(ImprovementTypes(improvement->GetCollectionIndex()),
                                                                   owner.GetID(), builder->GetType(), false)) {
                            myData.SpecificWorker = builder->GetID();
                            myData.SpecificImprovement = ImprovementTypes(improvement->GetCollectionIndex());
                            return ACTION_STATE::BT_SUCCESS;
                        }
                    }
                }
            }
        }
    }
    return ACTION_STATE::BT_SUCCESS;
}

// Linux XP2 RVA 0x26d3f20
void BuildMilitaryImprovementNode::Execute(NodeData & data, BehaviorTree &, Manager &, Player::Instance & player) {
    BuildMilitaryImprovementData & myData = data.BuildMilitaryImprovement;
    if (player.IsHuman()) return;
    Unit::Instance * unit = player.GetUnits().Find(myData.SpecificWorker);
    if (unit && !unit->IsDelayedDeath() && myData.SpecificImprovement != ImprovementTypes(-1)) {
        Unit::Operations::Request request;
        Unit::Operations::BuildImprovement::MakeRequest(myData.SpecificImprovement, &request);
        Unit::Operations::Manager::Edit().Add(unit, request, Unit::Operations::USE_REQUEST);
    }
}

} // namespace GameCore::AI::BehaviorTree
