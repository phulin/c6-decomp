#include "GameCore/Definition/HarvestPrerequisite.inl"
#include "GameCore/Definition/FeatureRemovalTech.inl"
#include "GameCore/Definition/Feature.inl"
#include "GameCore/Definition/BuildingPrerequisites.inl"
#include "GameCore/Definition/ImprovementBuild.inl"
#include "GameCore/Player/InstanceResources.inl"
#include "GameCore/Definition/Unit.inl"
#include "GameCore/Definition/Technology.inl"
#include "GameCore/Definition/Civic.inl"
#include "GameCore/Definition/Improvement.inl"
#include "GameCore/Definition/Improvement_ValidResource.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/PlotCoord.inl"
#include "GameCore/Map/Plot/Instance.inl"
#include "GameCore/Player/Instance.inl"
#include "GameCore/AI/BehaviorTree/SharedData.inl"
#include "Types/Vector.inl"
#include "ASL/StdLib/Sort.inl"
#include "GameCore/AI/BehaviorTree/BehaviorTreePriority.inl"
#include "GameCore/AI/Control/Handle.inl"

#include "GameCore/AI/BehaviorTree/AddGoalTechNode.hpp"
#include "GameCore/AI/BehaviorTree/AddGoalTechData.hpp"
#include "GameCore/AI/BehaviorTree/BehaviorTree.hpp"
#include "GameCore/AI/BehaviorTree/BuildingPriorityList.hpp"
#include "GameCore/AI/BehaviorTree/CivicPriorityList.hpp"
#include "GameCore/AI/BehaviorTree/ImprovementPriorityList.hpp"
#include "GameCore/AI/BehaviorTree/NodeData.hpp"
#include "GameCore/AI/BehaviorTree/TechPriorityList.hpp"
#include "GameCore/AI/BehaviorTree/UnitPriorityList.hpp"
#include "GameCore/AI/Control/CivicResearchContract.hpp"
#include "GameCore/AI/Control/Contract.hpp"
#include "GameCore/AI/Control/Factory.hpp"
#include "GameCore/AI/Control/Manager.hpp"
#include "GameCore/AI/Control/TechResearchContract.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Improvement_ValidResource.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definition/Resource_Harvest.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Resources.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/PlotCoord.hpp"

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
    const bool mustPassAll = !myData.PassAll.Get() || *myData.PassAll.Get();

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
        auto unitIt = neededUnits->begin();
        if (unitIt != neededUnits->end()) {
            do {
                const auto& unit = *unitIt;
                bool hasPrereq = false;
                const Definition::Unit* const unitRef =
                    Definitions::GetUnitDefinitions().At(static_cast<unsigned int>(unit.Item));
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
            } while (++unitIt != neededUnits->end());
        }
    }

    if (neededBuildings) {
        auto buildingIt = neededBuildings->begin();
        if (buildingIt != neededBuildings->end()) {
            do {
                const auto& building = *buildingIt;
                if (building.Item == BuildingTypes(-1)) continue;
                bool hasPrereq = false;
                const Definition::Building* const buildingRef =
                    Definitions::GetBuildingDefinitions().At(static_cast<unsigned int>(building.Item));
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
            } while (++buildingIt != neededBuildings->end());
        }
    }

    if (neededImprovements) {
        for (const auto improvement : *neededImprovements) {
            bool hasPrereq = false;
            const Definition::Improvement* const improvementRef =
                Definitions::GetImprovementDefinitions().At(static_cast<unsigned int>(improvement.Item));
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
