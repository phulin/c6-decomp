#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/SharedData.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BtFindAvailableUnit.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/NodeDataStructs.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BtFindAvailableUnit.parts/NearestCityJob.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/BehaviorTreePriority.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Manager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IDList.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonIndividual.parts/GreatPersonIndividual.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.parts/GreatWork.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/Building.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "au/GameCore/AI/BehaviorTree/FindTargetsNode.cpp.h"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26d5c80
ACTION_STATE FindTargetsNode::Update(NodeData& data, ACTION_STATE, bool,
                                     const GameCore::Player::Instance& owner,
                                     BehaviorTree& currentTree) {
    FindTargetsData& myData = data.FindTargets;
    auto* neededDistricts = myData.District.Get();
    if (neededDistricts) neededDistricts->clear();
    auto* neededBuildings = myData.Buildings.Get();
    if (neededBuildings) neededBuildings->clear();
    if (myData.ContractValue.Get()) *myData.ContractValue.Get() = 100;

    bool needsGreatWorkBuilding = false;
    if (myData.NearestOwnedCity.Get() && *myData.NearestOwnedCity.Get()) {
        using JobList = ::Types::Vector<NearestCityJob, ::Types::LinearAlloc::Default<1, 0>>;
        GameCore::IdList ownedUnits;
        owner.GetAiControlManager().GetMyUnits(currentTree.GetControlId(), ownedUnits);
        GameCore::AI::GlobalAi& globalAi = GameCore::Context::Globals::GetGame()->GetGlobalAi();
        JobList nearestCities;
        nearestCities.reserve(ownedUnits.size());
        for (unsigned int unitId : ownedUnits) {
            NearestCityJob& job = nearestCities.emplace_back();
            job.Initialize(owner, unitId, static_cast<GameCore::DistrictTypes>(-1));
            globalAi.SubmitJob(job, "Nearest City Search");
        }
        globalAi.RunJobs();
        globalAi.WaitForJobs();

        bool setGoal = false;
        GameCore::BuildingTypes neededBuilding = static_cast<GameCore::BuildingTypes>(-1);
        FixedPointT<8> bestBuildingValue(0);
        for (NearestCityJob job : nearestCities) {
            GameCore::Unit::Instance* unit = owner.GetUnits().Find(job.GetUnit());
            if (unit) {
                if (job.GetPlot().IsValid()) {
                    unit->SetAiGoal(job.GetPlot());
                    setGoal = true;
                    continue;
                }

                if (job.GetNeededDistrict() != static_cast<GameCore::DistrictTypes>(-1)) {
                    unit->SetProcessedTurn(true);
                    if (neededDistricts) {
                        neededDistricts->push_back(BehaviorTreePriority<GameCore::DistrictTypes>(
                            job.GetNeededDistrict(), -1, BEHAVIOR_TREE_PRIORITY::BTP_NO_PRIORITY));
                    }
                    continue;
                }

                if (!job.GetNeedsGreatWorkBuilding()) continue;
                unit->SetProcessedTurn(true);
                needsGreatWorkBuilding = true;
                if (!neededBuildings) continue;

                const GameCore::Definition::GreatPersonIndividual* const& gpIndividual =
                    unit->GetGreatPerson().GetIndividualDefinition();
                for (const GameCore::Definition::GreatWork* const& greatWork :
                     gpIndividual->GetGreatWorkCollection()) {
                    if (!greatWork) continue;
                    for (const GameCore::Definition::Building* const& candidate :
                         greatWork->GetBuildingCollection()) {
                        if (!candidate) continue;
                        const GameCore::BuildingTypes buildingType =
                            static_cast<GameCore::BuildingTypes>(candidate->GetCollectionIndex());
                        for (const GameCore::City::Instance& cityInstance : owner.GetCities()) {
                            const GameCore::AI::CityBuild& cityAi = cityInstance.GetCityBuildAI();
                            FixedPointT<8> buildingValue = cityAi.PresentValueOf(
                                buildingType, cityAi.GetBestLocationFor(buildingType, nullptr, nullptr));
                            if (buildingValue > bestBuildingValue) {
                                bestBuildingValue = buildingValue;
                                neededBuilding = buildingType;
                            }
                        }
                    }
                }
            }
        }

        if (needsGreatWorkBuilding && neededBuildings &&
            neededBuilding != static_cast<GameCore::BuildingTypes>(-1)) {
            neededBuildings->push_back(BehaviorTreePriority<GameCore::BuildingTypes>(
                neededBuilding, -1, BEHAVIOR_TREE_PRIORITY::BTP_NO_PRIORITY));
        }

        return setGoal ? ACTION_STATE::BT_SUCCESS : ACTION_STATE::BT_FAILURE;
    }
    return ACTION_STATE::BT_FAILURE;
}

} // namespace GameCore::AI::BehaviorTree
