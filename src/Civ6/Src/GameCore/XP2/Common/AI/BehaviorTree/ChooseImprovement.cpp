#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/SharedData.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/ChooseImprovement.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidBuildUnit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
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
