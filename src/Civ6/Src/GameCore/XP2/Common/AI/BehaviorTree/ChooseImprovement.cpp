#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/SharedData.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/ChooseImprovement.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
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
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Trade.h"
#include "Civ6/Src/GameCore/Shared/Utilities.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_BlockAllocator.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.h"
#include "CivTech/Libs/Serialization/Common/StreamOperators/Stream_TypesContainers.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/City_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Combat.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.parts/CulturalIdentity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.h"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.h"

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

#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/NodeDataStructs.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NodeDefinition.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAiInfo.h"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26de9a0
const char* ChooseImprovementNode::Log(const NodeData& data, ACTION_STATE result, const BehaviorTree&, ::String::Basic& output) {
    const auto& myData = data.ChooseImprovement;
    output = "";
    if (result == ACTION_STATE::BT_FAILURE) {
        if (myData.ImprovementList.Get() && myData.ImprovementList.Get()->size() == 0) {
            output = "No improvements to make";
        } else if (myData.ImprovementList.Get()) {
            output = "No place to make: ";
            output += Definitions::GetImprovementDefinitions().At(uint(myData.ImprovementList.Get()->at(0).Item))->GetImprovementType();
            ::String::Basic text;
            text.Format(". Checked %d improvements.", myData.ImprovementList.Get()->size());
            output += text;
        }
    } else if (myData.Improvement.Get() && myData.Improvement.Get()->size()) {
        output = "Making Improvement: ";
        output += Definitions::GetImprovementDefinitions().At(uint(myData.Improvement.Get()->at(0).Item))->GetImprovementType();
    }
    return output.c_str();
}

} // namespace GameCore::AI::BehaviorTree
