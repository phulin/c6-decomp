#include "GameCore/AI/BehaviorTree/SharedData.inl"
#include "RecycledIDContainer.inl"
#include "GameCore/AI/BehaviorTree/ChooseImprovementNode.hpp"
#include "GameCore/AI/BehaviorTree/ImprovementPriorityList.hpp"
#include "GameCore/AI/BehaviorTree/NodeData.hpp"
#include "GameCore/AI/BehaviorTree/UnitPriorityList.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Improvement_ValidBuildUnit.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Resources.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/AI/BehaviorTree/ChooseImprovementNode.cpp.h"

#include <algorithm>

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26de530
ACTION_STATE ChooseImprovementNode::Update(NodeData & data, ACTION_STATE currentState, bool, const Player::Instance & owner,
                                           BehaviorTree &) {
    ChooseImprovementData & myData = data.ChooseImprovement;
    if (currentState != ACTION_STATE::BT_DEFERRED && currentState != ACTION_STATE::BT_READY) return currentState;

    const ImprovementPriorityList * improvements = myData.ImprovementList.Get();
    if (!improvements) return ACTION_STATE::BT_ERROR;
    if (improvements->size() == 0) return ACTION_STATE::BT_FAILURE;

    if (myData.BuilderType == UnitTypes(0)) {
        const auto & units = Definitions::GetUnitDefinitions();
        const unsigned int builderHash = Utilities::MakeHash("UNIT_BUILDER");
        // Linux XP2 RVA 0x26deb30
        const auto builder = std::find_if(units.begin(), units.end(),
            [&](const Definition::Unit * const & unit) { return unit->GetTypeHash() == builderHash; });
        if (builder == units.end()) {
            myData.BuilderType = UnitTypes(-1);
            return ACTION_STATE::BT_ERROR;
        }
        myData.BuilderType = UnitTypes((*builder)->GetCollectionIndex());
    }

    bool found = false;
    for (auto improvement = improvements->begin(); improvement != improvements->end(); ++improvement) {
        // XP2 discards this answer, so a missing technology does not rule out the improvement.
        owner.GetTechs().HasTechFor(improvement->Item);
        for (auto city = owner.GetCities().Begin(); city != owner.GetCities().End(); ++city) {
            const Map::Plot::Instance * const plot =
                city->GetCityBuildAI().GetBestLocationFor(improvement->Item, ResourceTypes(-1), false);
            if (!plot || !Context::Globals::GetPlayer(city->GetOwner()).GetResources().IsResourceVisible(
                             plot->GetResourceType())) continue;

            found = true;
            if (myData.Improvement.Get()) {
                myData.Improvement.Get()->clear();
                myData.Improvement.Get()->push_back({improvement->Item, -1, BEHAVIOR_TREE_PRIORITY::BTP_NO_PRIORITY});
            }
            if (myData.BuilderList.Get()) {
                UnitTypes builder = myData.BuilderType;
                if (!Context::Globals::GetMap()->GetImprovementBuilder().CanBuildImprovement(
                        improvement->Item, owner.GetID(), builder, false)) {
                    builder = UnitTypes(-1);
                    found = false;
                    for (const auto & validUnit : Definitions::GetImprovementDefinitions().At(
                             static_cast<unsigned int>(improvement->Item))->GetValidBuildUnits()) {
                        if (validUnit && owner.GetUnits().CanEverTrain(
                                UnitTypes(validUnit->GetUnitReference()->GetCollectionIndex()))) {
                            builder = UnitTypes(validUnit->GetUnitReference()->GetCollectionIndex());
                            found = true;
                            break;
                        }
                    }
                }
                myData.BuilderList.Get()->clear();
                myData.BuilderList.Get()->push_back({builder, -1, BEHAVIOR_TREE_PRIORITY::BTP_NO_PRIORITY});
            }
            if (myData.ImprovementLocation.Get()) *myData.ImprovementLocation.Get() = plot->GetLocation();
            break;
        }
        if (found) break;
    }
    if (found) return ACTION_STATE::BT_SUCCESS;
    return ACTION_STATE::BT_FAILURE;
}

} // namespace GameCore::AI::BehaviorTree
