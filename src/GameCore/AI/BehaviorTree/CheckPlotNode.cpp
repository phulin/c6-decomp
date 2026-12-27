#include "GameCore/Definition/ImprovementBuild.inl"
#include "GameCore/Definition/Improvement_ValidBuildUnit.inl"
#include "GameCore/AI/BehaviorTree/CheckPlotNode.hpp"
#include "GameCore/AI/BehaviorTree/BehaviorTreePriority.inl"
#include "GameCore/AI/BehaviorTree/BehaviorTree.hpp"
#include "GameCore/AI/BehaviorTree/NodeData.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/BuildingReference.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Improvement_ValidBuildUnit.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Resources.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/PlotCoord.hpp"
#include "Types/Vector.hpp"
#include "au/GameCore/AI/BehaviorTree/CheckPlotNode.cpp.h"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26debc0
GameCore::AI::BehaviorTree::ACTION_STATE CheckPlotNode::Update(
    GameCore::AI::BehaviorTree::NodeData & data,
    GameCore::AI::BehaviorTree::ACTION_STATE,
    bool,
    const GameCore::Player::Instance & owner,
    GameCore::AI::BehaviorTree::BehaviorTree &) {
    GameCore::AI::BehaviorTree::CheckPlotData & myData = data.CheckPlot;
    myData.BlockingFeature = static_cast<GameCore::FeatureTypes>(-1);
    if (myData.HarvestResource.Get()) *myData.HarvestResource.Get() = false;
    if (!myData.PlotToCheck.Get() || !myData.PlotToCheck.Get()->IsValid())
        return ACTION_STATE::BT_SUCCESS;

    const GameCore::Map::Plot::Instance * plot =
        GameCore::Context::Globals::GetMap()->GetPlot(*myData.PlotToCheck.Get());
    if (!plot) return ACTION_STATE::BT_FAILURE;

    GameCore::PlotCoord * moveLocation = myData.PlotToMove.Get();
    if (moveLocation) *moveLocation = plot->GetLocation();

    if (myData.BuilderType == static_cast<GameCore::UnitTypes>(0)) {
        const GameCore::Definition::UnitCollection & units =
            GameCore::Definitions::GetUnitDefinitions();
        int cheapestAvailableCost = 0;
        GameCore::UnitTypes cheapestAvailableUnit = static_cast<GameCore::UnitTypes>(-1);
        GameCore::ImprovementTypes improvement = static_cast<GameCore::ImprovementTypes>(-1);
        if (myData.ImprovementsToCheck.Get() && myData.ImprovementsToCheck.Get()->size() != 0)
            improvement = myData.ImprovementsToCheck.Get()->at(0).Item;

        if (improvement != static_cast<GameCore::ImprovementTypes>(-1)) {
            const GameCore::Definition::Improvement *const & improvementDef =
                GameCore::Definitions::GetImprovementDefinitions().At(
                    static_cast<unsigned int>(improvement));
            const GameCore::Definition::Improvement_ValidBuildUnitReferenceCollection & validBuildUnits =
                improvementDef->GetValidBuildUnits();
            for (const GameCore::Definition::Improvement_ValidBuildUnit *const & validBuilder :
                 validBuildUnits) {
                if (!validBuilder) continue;
                const GameCore::Definition::Unit * unit = validBuilder->GetUnitReference();
                const GameCore::UnitTypes builder =
                    static_cast<GameCore::UnitTypes>(unit->GetCollectionIndex());
                const int unitCost = owner.GetUnits().GetCost(builder);
                if (cheapestAvailableUnit == static_cast<GameCore::UnitTypes>(-1) ||
                    unitCost < cheapestAvailableCost) {
                    bool isTrainable = false;
                    for (const GameCore::City::Instance & city : owner.GetCities()) {
                        if (city.GetBuildQueue().CanTrain(
                                builder, true, nullptr, static_cast<GameCore::MilitaryFormationTypes>(0), false, false)) {
                            isTrainable = true;
                            break;
                        }
                    }
                    if (!isTrainable) continue;
                    cheapestAvailableUnit = builder;
                    cheapestAvailableCost = unitCost;
                }
            }
            if (cheapestAvailableUnit == static_cast<GameCore::UnitTypes>(-1))
                return ACTION_STATE::BT_FAILURE;
        } else {
            for (GameCore::Definition::Unit *const & unit : units) {
                if (unit->GetBuildCharges() <= 0) continue;
                if (!owner.GetUnits().CanEverTrain(
                        static_cast<GameCore::UnitTypes>(unit->GetCollectionIndex()))) {
                    continue;
                }
                const int unitCost = owner.GetUnits().GetCost(
                    static_cast<GameCore::UnitTypes>(unit->GetCollectionIndex()));
                if (cheapestAvailableUnit == static_cast<GameCore::UnitTypes>(-1) ||
                    unitCost < cheapestAvailableCost) {
                    bool isTrainable = false;
                    for (const GameCore::City::Instance & city : owner.GetCities()) {
                        if (city.GetBuildQueue().CanTrain(
                                static_cast<GameCore::UnitTypes>(unit->GetCollectionIndex()), true, nullptr,
                                static_cast<GameCore::MilitaryFormationTypes>(0), false, false)) {
                            isTrainable = true;
                            break;
                        }
                    }
                    if (!isTrainable) continue;
                    cheapestAvailableUnit =
                        static_cast<GameCore::UnitTypes>(unit->GetCollectionIndex());
                    cheapestAvailableCost = unitCost;
                }
            }
        }

        myData.BuilderType = cheapestAvailableUnit;
        if (myData.BuilderType == static_cast<GameCore::UnitTypes>(-1))
            return ACTION_STATE::BT_ERROR;
    }

    if (myData.BuilderList.Get()) {
        myData.BuilderList.Get()->clear();
        myData.BuilderList.Get()->push_back(
            GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>(
                myData.BuilderType, -1, BEHAVIOR_TREE_PRIORITY::BTP_NO_PRIORITY));
    }

    const GameCore::DistrictTypes district =
        myData.DistrictToCheck.Get() && myData.DistrictToCheck.Get()->size() != 0
            ? myData.DistrictToCheck.Get()->at(0).Item : static_cast<GameCore::DistrictTypes>(-1);
    const GameCore::BuildingTypes building =
        myData.BuildingsToCheck.Get() && myData.BuildingsToCheck.Get()->size() != 0
            ? myData.BuildingsToCheck.Get()->at(0).Item : static_cast<GameCore::BuildingTypes>(-1);
    const GameCore::ImprovementTypes improvement =
        myData.ImprovementsToCheck.Get() && myData.ImprovementsToCheck.Get()->size() != 0
            ? myData.ImprovementsToCheck.Get()->at(0).Item : static_cast<GameCore::ImprovementTypes>(-1);

    if (district == static_cast<GameCore::DistrictTypes>(-1) &&
        building == static_cast<GameCore::BuildingTypes>(-1) &&
        improvement == static_cast<GameCore::ImprovementTypes>(-1)) {
        if (!myData.DistrictToCheck.Get() && !myData.BuildingsToCheck.Get() &&
            !myData.ImprovementsToCheck.Get())
            return ACTION_STATE::BT_ERROR;
        return ACTION_STATE::BT_SUCCESS;
    }

    GameCore::Map::Improvement::Builder & builder =
        GameCore::Context::Globals::EditMap()->GetImprovementBuilder();
    if (district != static_cast<GameCore::DistrictTypes>(-1) &&
        (builder.CanHaveDistrict(plot, district, owner.GetID(), false, false, false, false, nullptr) ||
         plot->GetCityAttributes().GetDistrictType() == district)) {
        return ACTION_STATE::BT_SUCCESS;
    }

    if (building != static_cast<GameCore::BuildingTypes>(-1)) {
        const GameCore::Definition::BuildingReference & bldgDef =
            GameCore::Definitions::GetBuildingDefinitions().At(
                static_cast<unsigned int>(building));
        if (bldgDef->IsRequiresPlacement()) {
            if (builder.CanHaveWonder(plot, building, owner.GetID(),
                                      false, false, false, true, false, nullptr)) {
                return ACTION_STATE::BT_SUCCESS;
            }
        } else if (bldgDef->GetPrereqDistrictReference()) {
            const GameCore::DistrictTypes prereqDistrict =
                static_cast<GameCore::DistrictTypes>(
                    bldgDef->GetPrereqDistrictReference()->GetCollectionIndex());
            if (plot->GetCityAttributes().GetDistrictType() == prereqDistrict ||
                builder.CanHaveDistrict(plot, prereqDistrict, owner.GetID(),
                                        false, false, false, false, nullptr)) {
                return ACTION_STATE::BT_SUCCESS;
            }
        }
    }

    if ((improvement != static_cast<GameCore::ImprovementTypes>(-1) &&
         builder.CanHaveImprovement(plot, improvement, owner.GetID(), false)) ||
        (plot->IsImprovementPillaged() && improvement == plot->GetImprovementType())) {
        if (plot->IsImpassable() && moveLocation) {
            bool ownedAdjacentSpot = false;
            const GameCore::PlayerTypes ownerId = owner.GetID();
            const auto checkForAdjacent = [moveLocation, ownerId, &ownedAdjacentSpot](
                const GameCore::Map::Plot::Instance * adjacent) {
                if (ownedAdjacentSpot) return;
                if (adjacent->IsImpassable()) return;
                if (adjacent->GetUnitCount() != 0) return;
                *moveLocation = adjacent->GetLocation();
                ownedAdjacentSpot = adjacent->GetOwner() == ownerId;
            };
            const GameCore::Map::Instance & map = GameCore::Map::GetInstance();
            map.IterateRing(plot, 1, checkForAdjacent);
        }
        return ACTION_STATE::BT_SUCCESS;
    }

    if (plot->GetImprovementType() != static_cast<GameCore::ImprovementTypes>(-1))
        return ACTION_STATE::BT_FAILURE;
    if (plot->GetFeatureType() != static_cast<GameCore::FeatureTypes>(-1))
        myData.BlockingFeature = plot->GetFeatureType();
    else if (plot->GetResourceType() != static_cast<GameCore::ResourceTypes>(-1) &&
             myData.HarvestResource.Get()) {
        *myData.HarvestResource.Get() = true;
    }

    if (!owner.IsHuman() && plot->GetFeatureType() == static_cast<GameCore::FeatureTypes>(-1) &&
        owner.GetResources().GetVisibleResource(plot->GetResourceType()) == static_cast<GameCore::ResourceTypes>(-1) &&
        plot->GetImprovementType() != static_cast<GameCore::ImprovementTypes>(-1))
        return ACTION_STATE::BT_ERROR;
    return ACTION_STATE::BT_FAILURE;
}

} // namespace GameCore::AI::BehaviorTree
