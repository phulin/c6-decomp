#include "Reconstruction/src/GameCore/Definition/TechGoalPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_Harvest.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidResource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/SharedData.inl"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "Reconstruction/src/ASL/StdLib/Sort.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BtAddGoalTech.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/NodeDataStructs.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Contracts.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Factory.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BoostSupport.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Utilities_ListManagement.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/AiTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Shared/Random.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "Reconstruction/src/MSVC2012.inl"
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/Types/Types_BlockAllocator.h"
#include "CivTech/Libs/Types/Types_BitField.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.h"
#include "CivTech/Libs/Serialization/Common/StreamOperators/Stream_TypesContainers.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/EspionageManager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/ReligiousManager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitProduction.h"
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
#include "CivTech/Libs/Platform/Common/Platform_JobManager.h"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26d0000
ACTION_STATE AddGoalTechNode::Update(NodeData& data, const Player::Instance& owner, BehaviorTree& tree) {
    AddGoalTechData& myData = data.AddGoalTech;
    const UnitPriorityList* neededUnits = myData.GoalUnits.Get();
    const BuildingPriorityList* neededBuildings = myData.GoalBuildings.Get();
    const ImprovementPriorityList* neededImprovements = myData.GoalImprovements.Get();
    const GameCore::PlotCoord* neededPlot = myData.GoalPlot.Get();
    const TechPriorityList* neededTechs = myData.GoalTechs.Get();
    const CivicPriorityList* neededCivics = myData.GoalCivics.Get();
    const bool mustPassAll = myData.PassAll.Get() != nullptr ? *myData.PassAll.Get() : true;

    myData.PresentValueAlreadyIncluded = false;
    myData.ContractOwner = owner.GetID();

    using Progress = Control::Contract::ContractProgress;
    Control::Handle contract = tree.GetContract(myData.TechContract);
    if (contract != nullptr) {
        const Progress progress = contract->GetProgress();
        if (progress == Progress::CP_INVALID || progress == Progress::CP_SUBMITTED ||
            progress == Progress::CP_FAILED || progress == Progress::CP_COMPLETED) {
            tree.RemoveContract(contract->GetId());
            contract.Release();
            myData.TechContract = 0;
        } else if (progress == Progress::CP_IN_PROGRESS) {
            return ACTION_STATE::BT_RUNNING;
        }
    }

    contract = tree.GetContract(myData.CivicContract);
    if (contract != nullptr) {
        const Progress progress = contract->GetProgress();
        if (progress == Progress::CP_INVALID || progress == Progress::CP_SUBMITTED ||
            progress == Progress::CP_FAILED || progress == Progress::CP_COMPLETED) {
            tree.RemoveContract(contract->GetId());
            contract.Release();
            myData.CivicContract = 0;
        } else if (progress == Progress::CP_IN_PROGRESS) {
            return ACTION_STATE::BT_RUNNING;
        }
    }

    if (myData.TechToResearch == TechTypes(0)) myData.TechToResearch = TechTypes(-1);
    if (myData.CivicToResearch == CivicTypes(0)) myData.CivicToResearch = CivicTypes(-1);

    if (!neededUnits && !neededBuildings && !neededImprovements && !neededPlot && !neededTechs)
        return ACTION_STATE::BT_ERROR;

    TechPriorityList currentTechList;
    if (neededTechs) {
        for (const auto& tech : *neededTechs) {
            if (!owner.GetTechs().HasTech(tech.Item)) currentTechList.push_back(tech);
        }
    }

    CivicPriorityList currentCivicList;
    if (neededCivics) {
        for (const auto& civic : *neededCivics) {
            if (!owner.GetCulture().HasCivic(civic.Item)) currentCivicList.push_back(civic);
        }
    }

    const auto& technologyDefinitions = Definitions::GetTechnologyDefinitions();
    (void)technologyDefinitions;
    const Player::Techs& playerTechs = owner.GetTechs();
    const Player::Culture& playerCivics = owner.GetCulture();
    const Player::Resources& playerResources = owner.GetResources();

    if (neededUnits) {
        for (auto unitIt = neededUnits->begin(); unitIt != neededUnits->end(); ++unitIt) {
            const auto& unit = *unitIt;
            const Definition::Unit* const unitRef =
                Definitions::GetUnitDefinitions().At(static_cast<unsigned int>(unit.Item));
            bool hasPrereq = false;
            const Definition::Technology* const prereqTechRef = unitRef->GetPrereqTechReference();
            if (prereqTechRef) {
                const TechTypes prereqTech = static_cast<TechTypes>(prereqTechRef->GetCollectionIndex());
                if (prereqTech != TechTypes(-1) && !playerTechs.HasTech(prereqTech)) {
                    currentTechList.push_back(BehaviorTreePriority<TechTypes>(
                        prereqTech, unit.NumTurns, unit.Priority));
                    hasPrereq = true;
                }
            }

            const Definition::Civic* const prereqCivicRef = unitRef->GetPrereqCivicReference();
            if (prereqCivicRef) {
                const CivicTypes civic = static_cast<CivicTypes>(prereqCivicRef->GetCollectionIndex());
                if (civic != CivicTypes(-1) && !playerCivics.HasCivic(civic)) {
                    currentCivicList.push_back(BehaviorTreePriority<CivicTypes>(
                        civic, unit.NumTurns, unit.Priority));
                    hasPrereq = true;
                }
            }
            if (hasPrereq && !mustPassAll) return ACTION_STATE::BT_SUCCESS;
        }
    }

    if (neededBuildings) {
        for (auto buildingIt = neededBuildings->begin(); buildingIt != neededBuildings->end(); ++buildingIt) {
            const auto& building = *buildingIt;
            if (building.Item == BuildingTypes(-1)) continue;
            const Definition::Building* const buildingRef =
                Definitions::GetBuildingDefinitions().At(static_cast<unsigned int>(building.Item));
            bool hasPrereq = false;
            const Definition::Technology* const prereqTechRef = buildingRef->GetPrereqTechReference();
            if (prereqTechRef) {
                const TechTypes prereqTech = static_cast<TechTypes>(prereqTechRef->GetCollectionIndex());
                if (prereqTech != TechTypes(-1) && !playerTechs.HasTech(prereqTech)) {
                    currentTechList.push_back(BehaviorTreePriority<TechTypes>(
                        prereqTech, building.NumTurns, building.Priority));
                    hasPrereq = true;
                }
            }

            const Definition::Civic* const prereqCivicRef = buildingRef->GetPrereqCivicReference();
            if (prereqCivicRef) {
                const CivicTypes civic = static_cast<CivicTypes>(prereqCivicRef->GetCollectionIndex());
                if (civic != CivicTypes(-1) && !playerCivics.HasCivic(civic)) {
                    currentCivicList.push_back(BehaviorTreePriority<CivicTypes>(
                        civic, building.NumTurns, building.Priority));
                    hasPrereq = true;
                }
            }
            if (hasPrereq && !mustPassAll) return ACTION_STATE::BT_SUCCESS;
        }
    }

    if (neededImprovements) {
        for (const auto improvement : *neededImprovements) {
            const Definition::Improvement* const improvementRef =
                Definitions::GetImprovementDefinitions().At(static_cast<unsigned int>(improvement.Item));
            bool hasPrereq = false;
            const Definition::Technology* const prereqTechRef = improvementRef->GetPrereqTechReference();
            if (prereqTechRef) {
                const TechTypes prereqTech = static_cast<TechTypes>(prereqTechRef->GetCollectionIndex());
                if (prereqTech != TechTypes(-1) && !playerTechs.HasTech(prereqTech)) {
                    currentTechList.push_back(BehaviorTreePriority<TechTypes>(
                        prereqTech, improvement.NumTurns, improvement.Priority));
                    hasPrereq = true;
                }
            }

            const Definition::Civic* const prereqCivicRef = improvementRef->GetPrereqCivicReference();
            if (prereqCivicRef) {
                const CivicTypes civic = static_cast<CivicTypes>(prereqCivicRef->GetCollectionIndex());
                if (civic != CivicTypes(-1) && !playerCivics.HasCivic(civic)) {
                    currentCivicList.push_back(BehaviorTreePriority<CivicTypes>(
                        civic, improvement.NumTurns, improvement.Priority));
                    hasPrereq = true;
                }
            }

            const GameCore::Map::Plot::Instance* plot = nullptr;
            bool ignoreFeature = false;
            if (neededPlot && neededPlot->IsValid()) {
                plot = Context::Globals::GetMap()->GetPlot(*neededPlot);
                const ResourceTypes resource = owner.GetResources().GetVisibleResource(plot->GetResourceType());
                if (resource != ResourceTypes(-1)) {
                    const Definition::Resource* const& resourceDef =
                        Definitions::GetResourceDefinitions().At(static_cast<unsigned int>(resource));
                    bool canBuildOnResource = false;
                    for (const Definition::Improvement_ValidResource* const& improvementResource :
                         improvementRef->GetValidResources()) {
                        if (!improvementResource || improvementResource->GetResourceReference() != resourceDef) continue;
                        canBuildOnResource = true;
                        ignoreFeature = !improvementResource->IsMustRemoveFeature();
                        break;
                    }
                    if (!canBuildOnResource) {
                        bool canHarvest = false;
                        for (const Definition::Resource_Harvest* const& harvest : resourceDef->GetHarvests()) {
                            canHarvest = true;
                            if (harvest && harvest->GetPrereqTechReference()) {
                                const TechTypes prereqTech = static_cast<TechTypes>(
                                    harvest->GetPrereqTechReference()->GetCollectionIndex());
                                if (!playerTechs.HasTech(prereqTech)) {
                                    const TechTypes missingTech = static_cast<TechTypes>(
                                        harvest->GetPrereqTechReference()->GetCollectionIndex());
                                    currentTechList.push_back(BehaviorTreePriority<TechTypes>(
                                        missingTech, improvement.NumTurns, improvement.Priority));
                                    hasPrereq = true;
                                }
                            }
                        }
                        if (!canHarvest) return ACTION_STATE::BT_FAILURE;
                    }
                }

                const GameCore::FeatureTypes feature = plot->GetFeatureType();
                if (feature != GameCore::FeatureTypes(-1) && !ignoreFeature) {
                    const Definition::Feature* const& featureDef =
                        Definitions::GetFeatureDefinitions().At(
                            static_cast<unsigned int>(feature));
                    if (!improvementRef->GetValidFeatures().Contains(featureDef)) {
                        if (!featureDef->IsRemovable()) return ACTION_STATE::BT_FAILURE;
                        if (featureDef->GetRemoveTechReference()) {
                            const TechTypes removeTech = static_cast<TechTypes>(
                                featureDef->GetRemoveTechReference()->GetCollectionIndex());
                            if (!playerTechs.HasTech(removeTech)) {
                                const TechTypes missingTech = static_cast<TechTypes>(
                                    featureDef->GetRemoveTechReference()->GetCollectionIndex());
                                currentTechList.push_back(BehaviorTreePriority<TechTypes>(
                                    missingTech, improvement.NumTurns, improvement.Priority));
                                hasPrereq = true;
                            }
                        }
                    }
                }
            }
            if (hasPrereq && !mustPassAll) return ACTION_STATE::BT_SUCCESS;
        }
    }

    if (neededPlot && neededPlot->IsValid()) {
        const GameCore::Map::Plot::Instance* plot = Context::Globals::GetMap()->GetPlot(*neededPlot);
        const ResourceTypes visibleResource = playerResources.GetVisibleResource(plot->GetResourceType());
        bool removeFeature = true;
        if (visibleResource != ResourceTypes(-1)) {
            const Definition::Resource* const& resource =
                Definitions::GetResourceDefinitions().At(static_cast<unsigned int>(visibleResource));
            for (const Definition::Improvement_ValidResource* const& improvement : resource->GetImprovementCollection()) {
                if (improvement->GetImprovementReference()->GetPrereqTech()) {
                    const TechTypes prereqTech = static_cast<TechTypes>(
                        improvement->GetImprovementReference()->GetPrereqTechReference()->GetCollectionIndex());
                    if (!playerTechs.HasTech(prereqTech)) {
                        currentTechList.push_back(BehaviorTreePriority<TechTypes>(
                            prereqTech, -1, BEHAVIOR_TREE_PRIORITY::BTP_NO_PRIORITY));
                    }
                }
                removeFeature = improvement->IsMustRemoveFeature();
            }
        }

        if (removeFeature && plot->GetFeatureType() != GameCore::FeatureTypes(-1)) {
            const Definition::Feature* const featureDef =
                Definitions::GetFeatureDefinitions().At(static_cast<unsigned int>(plot->GetFeatureType()));
            if (featureDef->IsRemovable() && featureDef->GetRemoveTechReference()) {
                const TechTypes removeTech = static_cast<TechTypes>(
                    featureDef->GetRemoveTechReference()->GetCollectionIndex());
                if (removeTech != TechTypes(-1) && !playerTechs.HasTech(removeTech)) {
                    currentTechList.push_back(BehaviorTreePriority<TechTypes>(
                        removeTech, -1, BEHAVIOR_TREE_PRIORITY::BTP_NO_PRIORITY));
                }
            }
        }
    }

    if (currentTechList.size() != 0) {
        ASL::StdLib::Sort::sort(currentTechList.begin(), currentTechList.end());
        myData.TechToResearch = currentTechList.at(0).Item;
    } else {
        myData.TechToResearch = TechTypes(-1);
    }

    if (currentCivicList.size() != 0) {
        ASL::StdLib::Sort::sort(currentCivicList.begin(), currentCivicList.end());
        myData.CivicToResearch = currentCivicList.at(0).Item;
    } else {
        myData.CivicToResearch = CivicTypes(-1);
    }

    if (myData.TechToResearch == TechTypes(-1) && myData.CivicToResearch == CivicTypes(-1))
        return ACTION_STATE::BT_SUCCESS;
    return ACTION_STATE::BT_RUNNING;
}

// Linux XP2 RVA 0x26d0ee0
void AddGoalTechNode::Execute(NodeData& data, BehaviorTree& tree, Manager&, Player::Instance& player) {
    AddGoalTechData& myData = data.AddGoalTech;
    Control::TechResearchContract* contract =
        tree.GetContract(myData.TechContract).As<Control::TechResearchContract>();
    int presentValue;
    if (!myData.PresentValue.Get() && !myData.PresentValueAlreadyIncluded)
        presentValue = 0;
    else
        presentValue = *myData.PresentValue.Get();

    const TechTypes techToResearch = myData.TechToResearch;
    if (techToResearch != TechTypes(-1) &&
        (!contract || techToResearch != contract->GetTech())) {
        Control::Factory& factory = Context::Globals::GetGame()->GetGlobalAi().GetControlFactory();
        Control::Handle contractHandle = factory.CreateContract(Control::ContractType::ResearchTech);
        contract = contractHandle.As<Control::TechResearchContract>();
        if (contract) {
            contractHandle = contract->Initialize(myData.TechToResearch,
                                                  static_cast<int>(tree.GetRequestPriority()), presentValue,
                                                  player.GetID());
            contract->Claim(tree.GetControlId());
            tree.ManageContract(contractHandle);
            player.GetAiControlManager().SubmitContract(contractHandle);
            myData.TechContract = contractHandle->GetId();
            if (myData.ContractIds.Get()) {
                myData.ContractIds.Get()->push_back(BehaviorTreePriority<unsigned int>(
                    contractHandle->GetId(), -1, BEHAVIOR_TREE_PRIORITY::BTP_NO_PRIORITY));
            }
        }
    }

    Control::CivicResearchContract* civicContract =
        tree.GetContract(myData.CivicContract).As<Control::CivicResearchContract>();
    if (myData.CivicToResearch != CivicTypes(-1) &&
        (!civicContract || myData.CivicToResearch != civicContract->GetCivic())) {
        Control::Factory& factory = Context::Globals::GetGame()->GetGlobalAi().GetControlFactory();
        Control::Handle contractHandle = factory.CreateContract(Control::ContractType::ResearchCivic);
        civicContract = contractHandle.As<Control::CivicResearchContract>();
        if (civicContract) {
            contractHandle = civicContract->Initialize(myData.CivicToResearch,
                                                       static_cast<int>(tree.GetRequestPriority()), presentValue,
                                                       player.GetID());
            tree.ManageContract(contractHandle);
            player.GetAiControlManager().SubmitContract(contractHandle);
            myData.CivicContract = civicContract->GetId();
            if (myData.ContractIds.Get()) {
                myData.ContractIds.Get()->push_back(BehaviorTreePriority<unsigned int>(
                    civicContract->GetId(), -1, BEHAVIOR_TREE_PRIORITY::BTP_NO_PRIORITY));
            }
        }
    }
}

} // namespace GameCore::AI::BehaviorTree

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NodeDefinition.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAiInfo.h"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26d0cb0
const char* AddGoalTechNode::Log(const NodeData& data, ACTION_STATE, const BehaviorTree& currentTree, ::String::Basic& output) {
    const auto& myData = data.AddGoalTech;
    const Control::TechResearchContract* tech =
        currentTree.GetContract(myData.TechContract).As<Control::TechResearchContract>();
    output = "";
    if (tech) {
        if (tech->GetTech() != static_cast<TechTypes>(-1) && Definitions::GetTechnologyDefinitions().At(uint(tech->GetTech())))
            output = Definitions::GetTechnologyDefinitions().At(uint(tech->GetTech()))->GetTechnologyType();
        else
            output = "ERROR IN CONTRACT";
        switch (tech->GetProgress()) {
            case Control::Contract::ContractProgress::CP_SUBMITTED: output += ": Submitted"; break;
            case Control::Contract::ContractProgress::CP_ACCEPTED: output += ": Accepted"; break;
            case Control::Contract::ContractProgress::CP_IN_PROGRESS: output += ": Building"; break;
            case Control::Contract::ContractProgress::CP_COMPLETED: output += ": Done"; break;
            default: output += ": Unknown Status"; break;
        }
    } else {
        output = "No tech submitted";
    }
    const Control::CivicResearchContract* civic =
        currentTree.GetContract(myData.CivicContract).As<Control::CivicResearchContract>();
    output += "/";
    if (civic) {
        if (civic->GetCivic() != static_cast<CivicTypes>(-1))
            output = Definitions::GetCivicDefinitions().At(uint(civic->GetCivic()))->GetCivicType();
        else
            output = "ERROR IN CONTRACT";
        switch (civic->GetProgress()) {
            case Control::Contract::ContractProgress::CP_SUBMITTED: output += ": Submitted"; break;
            case Control::Contract::ContractProgress::CP_ACCEPTED: output += ": Accepted"; break;
            case Control::Contract::ContractProgress::CP_IN_PROGRESS: output += ": Building"; break;
            case Control::Contract::ContractProgress::CP_COMPLETED: output += ": Done"; break;
            default: output += ": Unknown Status"; break;
        }
    } else {
        output += "No civic submitted";
    }
    return output.c_str();
}

} // namespace GameCore::AI::BehaviorTree
