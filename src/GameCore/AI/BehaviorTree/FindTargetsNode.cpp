#include "GameCore/PlotCoordOperations.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/AI/BehaviorTree/SharedData.inl"
#include "FixedPointT.inl"
#include "RecycledIDContainer.inl"
#include "GameCore/AI/BehaviorTree/FindTargetsNode.hpp"
#include "GameCore/AI/BehaviorTree/FindTargetsData.hpp"
#include "GameCore/AI/BehaviorTree/NodeData.hpp"
#include "GameCore/AI/BehaviorTree/BehaviorTree.hpp"
#include "GameCore/AI/BehaviorTree/NearestCityJob.inl"
#include "GameCore/AI/BehaviorTree/BehaviorTreePriority.inl"
#include "GameCore/AI/Control/Manager.hpp"
#include "GameCore/IdList.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.inl"
#include "GameCore/Player/Instance.inl"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/GreatPerson.hpp"
#include "GameCore/Definition/GreatPersonIndividual.inl"
#include "GameCore/Definition/GreatWork.inl"
#include "GameCore/Definition/Building.inl"
#include "GameCore/City/Instance.inl"
#include "GameCore/Map/Plot/Instance.hpp"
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
