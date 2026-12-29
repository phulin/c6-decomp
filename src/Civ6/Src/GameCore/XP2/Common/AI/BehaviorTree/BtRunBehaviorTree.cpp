#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/SharedData.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BtRunBehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "Reconstruction/inc/String/Base.hpp"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_Buffer.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.h"
#include "CivTech/Libs/Serialization/Common/StreamOperators/Stream_TypesContainers.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Reconstruction/auto/Serialization/IStream.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Formation.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Request.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Trade.h"
#include "Civ6/Src/GameCore/Shared/Utilities.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"
#include "Reconstruction/src/GameCore/Unit/HeroAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_HashTable.h"
#include "CivTech/Libs/Types/Types_Array.h"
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
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_BaseHandler.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.h"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.h"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26db330
ACTION_STATE RunBehaviorTreeNode::Update(NodeData & data, ACTION_STATE, bool runFromDeferred, const Player::Instance &,
                                         BehaviorTree & currentTree) {
    RunBehaviorTreeData & myData = data.RunBehaviorTree;
    if (runFromDeferred) return ACTION_STATE::BT_DEFERRED;
    if (!myData.BehaviorTreeName.Get()) return ACTION_STATE::BT_ERROR;

    const auto & treeName = *myData.BehaviorTreeName.Get();
    if (!myData.ChildTree && !myData.Initialized) {
        myData.ChildTree = currentTree.CreateChildTree(
            treeName, myData.BehaviorTreeDataTag.Get() ? myData.BehaviorTreeDataTag.Get()->c_str() : nullptr);
        myData.Initialized = true;
    }
    BehaviorTree * childTree = currentTree.GetChildTree(myData.ChildTree);
    if (!childTree) return ACTION_STATE::BT_ERROR;
    const ACTION_STATE state = childTree->GetActionState();
    if (state != ACTION_STATE::BT_READY || runFromDeferred) return state;
    childTree->Activate();
    return ACTION_STATE::BT_DEFERRED;
}

// Linux XP2 RVA 0x26db490
ACTION_STATE DecodeTriggerNode::Update(
    NodeData & data, ACTION_STATE, bool, const GameCore::Player::Instance & owner,
    BehaviorTree & currentTree) {
    DecodeTriggerData & myData = data.DecodeTrigger;
    UnitPriorityList * units = myData.OutputUnits.Get();
    BuildingPriorityList * buildings = myData.OutputBuildings.Get();
    ImprovementPriorityList * improvements = myData.OutputImprovements.Get();
    DistrictPriorityList * districts = myData.OutputDistricts.Get();
    GameCore::IDType * cityId = myData.OutputCity.Get();
    GameCore::PlotCoord * location = myData.OutputLocation.Get();
    TechPriorityList * techs = myData.OutputTech.Get();
    CivicPriorityList * civics = myData.OutputCivic.Get();
    int dummyValue = 0;
    int & presentValue = myData.OutputPresentValue.Get()
        ? *myData.OutputPresentValue.Get() : dummyValue;
    presentValue = 0;
    const GameCore::AI::GameModifierAnalysis & trigger = currentTree.GetTrigger();
    bool addedAnything = false;
    presentValue += trigger.ExpectedBonusValue;

    if (units) {
        units->clear();
        if (trigger.Unit1 != GameCore::UnitTypes(-1)) {
            int numOwned = owner.GetUnits().GetNumUnitsOfType(trigger.Unit1);
            units->push_back(UnitPriority(trigger.Unit1, -1,
                numOwned > 0 ? BEHAVIOR_TREE_PRIORITY::BTP_LOW_PRIORITY
                             : BEHAVIOR_TREE_PRIORITY::BTP_HIGH_PRIORITY));
            if (trigger.City) {
                presentValue += trigger.City->GetCityBuildAI().PresentValueOf(trigger.Unit1).AsInt();
            } else {
                FixedPoint bestValue(0);
                for (const GameCore::City::Instance & city : owner.GetCities().GetList()) {
                    bestValue = bestValue > city.GetCityBuildAI().PresentValueOf(trigger.Unit1)
                        ? bestValue : city.GetCityBuildAI().PresentValueOf(trigger.Unit1);
                }
                presentValue += bestValue.AsInt();
            }
            addedAnything = true;
        }
        if (trigger.Unit2 != GameCore::UnitTypes(-1)) {
            int numOwned = owner.GetUnits().GetNumUnitsOfType(trigger.Unit2);
            units->push_back(UnitPriority(trigger.Unit2, -1,
                numOwned > 0 ? BEHAVIOR_TREE_PRIORITY::BTP_LOW_PRIORITY
                             : BEHAVIOR_TREE_PRIORITY::BTP_HIGH_PRIORITY));
            if (trigger.City) {
                presentValue += trigger.City->GetCityBuildAI().PresentValueOf(trigger.Unit2).AsInt();
            } else {
                FixedPoint bestValue(0);
                for (const GameCore::City::Instance & city : owner.GetCities().GetList()) {
                    bestValue = bestValue > city.GetCityBuildAI().PresentValueOf(trigger.Unit2)
                        ? bestValue : city.GetCityBuildAI().PresentValueOf(trigger.Unit2);
                }
                presentValue += bestValue.AsInt();
            }
            addedAnything = true;
        }
    }

    bool locationSet = false;
    bool citySet = false;
    if (buildings) {
        buildings->clear();
        if (trigger.Building != GameCore::BuildingTypes(-1)) {
            if (districts && trigger.City) {
                const GameCore::Definition::Building * const & wonderDefinition =
                    GameCore::Definitions::GetBuildingDefinitions().At(static_cast<uint32_t>(trigger.Building));
                if (const GameCore::Definition::District * const & districtPrereq =
                        wonderDefinition->GetAdjacentDistrictReference()) {
                    GameCore::DistrictTypes prereqDistrict =
                        static_cast<GameCore::DistrictTypes>(districtPrereq->GetCollectionIndex());
                    if (trigger.City->GetDistricts().GetNumDistrictsOfType(prereqDistrict, false, true)) {
                        districts->push_back(DistrictPriority(
                            prereqDistrict, -1, BEHAVIOR_TREE_PRIORITY::BTP_NO_PRIORITY));
                        const GameCore::AI::CityBuild & cityAi = trigger.City->GetCityBuildAI();
                        FixedPoint districtValue(0);
                        if (location && cityAi.GetBestLocationFor(prereqDistrict, false)) {
                            *location = cityAi.GetBestLocationFor(prereqDistrict, false)->GetLocation();
                            presentValue += districtValue.AsInt();
                            locationSet = true;
                        }
                    }
                }
                if (!trigger.Plot) locationSet = true;
                for (const GameCore::Definition::Building * const & prereqBuilding :
                     wonderDefinition->GetPrereqBuildingCollection()) {
                    if (prereqBuilding) {
                        buildings->push_back(BuildingPriority(
                            GameCore::BuildingTypes(prereqBuilding->GetCollectionIndex()), -1,
                            BEHAVIOR_TREE_PRIORITY::BTP_NO_PRIORITY));
                    }
                }
            } else {
                buildings->push_back(BuildingPriority(
                    trigger.Building, -1, BEHAVIOR_TREE_PRIORITY::BTP_NO_PRIORITY));
                if (trigger.Plot && location) {
                    *location = trigger.Plot->GetLocation();
                    locationSet = true;
                }
                addedAnything = true;

                if (!trigger.Count) {
                    if (trigger.City) {
                        presentValue += trigger.City->GetCityBuildAI().BestExpectedYieldFor(trigger.Building).AsInt();
                    } else {
                        FixedPoint bestValue(0);
                        for (const GameCore::City::Instance & city : owner.GetCities().GetList()) {
                            bestValue = bestValue > city.GetCityBuildAI().BestExpectedYieldFor(trigger.Building)
                                ? bestValue : city.GetCityBuildAI().BestExpectedYieldFor(trigger.Building);
                        }
                        presentValue += bestValue.AsInt();
                    }
                }
            }
        }
    }

    if (improvements) {
        improvements->clear();
        if (trigger.Improvement != GameCore::ImprovementTypes(-1)) {
            if (trigger.City) {
                presentValue += trigger.City->GetCityBuildAI().PresentValueOf(trigger.Improvement, trigger.Plot).AsInt();
            } else {
                FixedPoint bestValue(0);
                for (const GameCore::City::Instance & city : owner.GetCities().GetList()) {
                    FixedPoint cityValue = city.GetCityBuildAI().PresentValueOf(trigger.Improvement, trigger.Plot);
                    const GameCore::Map::Plot::Instance * improvementPlot =
                        city.GetCityBuildAI().GetBestLocationFor(
                            trigger.Improvement, GameCore::ResourceTypes(-1), false);
                    if (improvementPlot) {
                        bestValue = bestValue > cityValue ? bestValue : cityValue;
                        if (bestValue == cityValue &&
                            bestValue > GameCore::AI::ValueManager::INVALID_PV && cityId) {
                            *cityId = city.GetID();
                            citySet = true;
                            if (location) {
                                *location = improvementPlot->GetLocation();
                                locationSet = true;
                            }
                        }
                    }
                }
                presentValue += bestValue.AsInt();
            }
            improvements->push_back(ImprovementPriority(
                trigger.Improvement, -1, BEHAVIOR_TREE_PRIORITY::BTP_NO_PRIORITY));
            addedAnything = true;
        } else if (trigger.BestImprovement) {
            if (trigger.City) {
                const GameCore::AI::CityBuild & cityAi = trigger.City->GetCityBuildAI();
                GameCore::ImprovementTypes bestImprovement = cityAi.GetBestImprovementToMake();
                const GameCore::Map::Plot::Instance * bestPlot = cityAi.GetBestLocationFor(
                    bestImprovement, GameCore::ResourceTypes(-1), false);
                if (bestImprovement != GameCore::ImprovementTypes(-1)) {
                    improvements->push_back(ImprovementPriority(
                        bestImprovement, -1, BEHAVIOR_TREE_PRIORITY::BTP_NO_PRIORITY));
                    if (location) {
                        *location = bestPlot->GetLocation();
                        locationSet = true;
                    }
                    presentValue += cityAi.PresentValueOf(bestImprovement, bestPlot).AsInt();
                    addedAnything = true;
                }
            } else {
                GameCore::ImprovementTypes bestImprovement = GameCore::ImprovementTypes(-1);
                FixedPoint bestValue(0);
                for (const GameCore::City::Instance & city : owner.GetCities()) {
                    const GameCore::AI::CityBuild & cityAi = city.GetCityBuildAI();
                    GameCore::ImprovementTypes cityImprovement = cityAi.GetBestImprovementToMake();
                    const GameCore::Map::Plot::Instance * bestPlot = cityAi.GetBestLocationFor(
                        cityImprovement, GameCore::ResourceTypes(-1), false);
                    FixedPoint cityValue = cityAi.PresentValueOf(cityImprovement, bestPlot);
                    if (cityImprovement != GameCore::ImprovementTypes(-1) && bestPlot && cityValue > bestValue) {
                        if (location) {
                            *location = bestPlot->GetLocation();
                            locationSet = true;
                        }
                        bestValue = cityValue;
                        bestImprovement = cityImprovement;
                    }
                }
                if (bestValue > FixedPoint(0)) {
                    improvements->push_back(ImprovementPriority(
                        bestImprovement, -1, BEHAVIOR_TREE_PRIORITY::BTP_NO_PRIORITY));
                    presentValue += bestValue.AsInt();
                    addedAnything = true;
                }
            }
        }
    }

    if (!buildings && districts) {
        districts->clear();
        if (trigger.District != GameCore::DistrictTypes(-1)) {
            if (trigger.City) {
                presentValue += trigger.City->GetCityBuildAI().PresentValueOf(
                    trigger.District, trigger.Plot).AsInt();
            } else {
                FixedPoint bestValue(0);
                for (const GameCore::City::Instance & city : owner.GetCities().GetList()) {
                    bestValue = bestValue > city.GetCityBuildAI().PresentValueOf(
                        trigger.District, trigger.Plot)
                        ? bestValue : city.GetCityBuildAI().PresentValueOf(trigger.District, trigger.Plot);
                }
                presentValue += bestValue.AsInt();
            }
            districts->push_back(DistrictPriority(
                trigger.District, -1, BEHAVIOR_TREE_PRIORITY::BTP_NO_PRIORITY));
            addedAnything = true;
        }
    }

    if (cityId && !citySet) {
        *cityId = GameCore::IDType(-1);
        if (trigger.City) {
            *cityId = trigger.City->GetID();
            addedAnything = true;
        }
    }
    if (location && !locationSet) {
        *location = GameCore::PlotCoord();
        if (trigger.Plot) {
            *location = trigger.Plot->GetLocation();
            addedAnything = true;
        }
    }

    if (techs) {
        techs->clear();
        if (trigger.Technology != GameCore::TechTypes(-1)) {
            techs->push_back(TechPriority(
                trigger.Technology, -1, BEHAVIOR_TREE_PRIORITY::BTP_NO_PRIORITY));
            addedAnything = true;
        }
        if (districts) {
            for (const DistrictPriority & district : *districts) {
                const GameCore::Definition::District * const & districtDef =
                    GameCore::Definitions::GetDistrictDefinitions().At(static_cast<uint32_t>(district.Item));
                if (districtDef->GetPrereqTechReference()) {
                    techs->push_back(TechPriority(
                        static_cast<GameCore::TechTypes>(districtDef->GetPrereqTechReference()->GetCollectionIndex()),
                        -1, BEHAVIOR_TREE_PRIORITY::BTP_NO_PRIORITY));
                    addedAnything = true;
                }
            }
        }
    }
    if (civics) {
        civics->clear();
        if (trigger.Civic != GameCore::CivicTypes(-1)) {
            civics->push_back(CivicPriority(
                trigger.Civic, -1, BEHAVIOR_TREE_PRIORITY::BTP_NO_PRIORITY));
            addedAnything = true;
        }
        if (districts) {
            for (const DistrictPriority & district : *districts) {
                const GameCore::Definition::District * const & districtDef =
                    GameCore::Definitions::GetDistrictDefinitions().At(static_cast<uint32_t>(district.Item));
                if (districtDef->GetPrereqCivicReference()) {
                    civics->push_back(CivicPriority(
                        static_cast<GameCore::CivicTypes>(districtDef->GetPrereqCivicReference()->GetCollectionIndex()),
                        -1, BEHAVIOR_TREE_PRIORITY::BTP_NO_PRIORITY));
                    addedAnything = true;
                }
            }
        }
    }

    if (trigger.UnitList.size()) {
        GameCore::Unit::Commands::Request exitFormation;
        GameCore::Unit::Commands::ExitFormation::MakeRequests(&exitFormation);
        for (const GameCore::IDType & unitId : trigger.UnitList) {
            GameCore::Unit::Instance * unit = owner.GetUnits().Find(unitId);
            if (unit && !unit->IsDelayedDeath()) {
                if (unit->GetFormation()->GetUnitCount() >= 2 &&
                    GameCore::Unit::Commands::Manager::Edit().CanStart(unit, exitFormation, false, nullptr)) {
                    GameCore::Unit::Commands::Manager::Edit().Start(unit, exitFormation);
                }
                unit->SetAiController(currentTree.GetControlId());
                addedAnything = true;
            }
        }
    }

    if (trigger.Count) presentValue += trigger.Count;
    else if (!addedAnything && presentValue <= 0) return ACTION_STATE::BT_FAILURE;
    currentTree.SetPresentValue(FixedPoint(presentValue));
    return ACTION_STATE::BT_SUCCESS;
}

// Linux XP2 RVA 0x26dc6a0
const char* DecodeTriggerNode::Log(const NodeData& data, ACTION_STATE, const BehaviorTree&, ::String::Basic& output) {
    const auto& myData = data.DecodeTrigger;
    const auto* units = myData.OutputUnits.Get();
    const auto* buildings = myData.OutputBuildings.Get();
    const auto* improvements = myData.OutputImprovements.Get();
    const auto* districts = myData.OutputDistricts.Get();
    output = "";
    ::String::Basic text;
    if (units) {
        for (auto item = units->begin(); item != units->end(); ++item) {
            if (item->Item == static_cast<UnitTypes>(-1)) continue;
            text.Format("Unit: %s; ", Definitions::GetUnitDefinitions().At(uint(item->Item))->GetUnitType());
            output += text;
        }
    }
    if (buildings) {
        for (auto item = buildings->begin(); item != buildings->end(); ++item) {
            if (item->Item == static_cast<BuildingTypes>(-1)) continue;
            text.Format("Building: %s; ", Definitions::GetBuildingDefinitions().At(uint(item->Item))->GetBuildingType());
            output += text;
        }
    }
    if (improvements) {
        for (auto item = improvements->begin(); item != improvements->end(); ++item) {
            if (item->Item == static_cast<ImprovementTypes>(-1)) continue;
            text.Format("Improve: %s; ", Definitions::GetImprovementDefinitions().At(uint(item->Item))->GetImprovementType());
            output += text;
        }
    }
    if (districts) {
        for (auto item = districts->begin(); item != districts->end(); ++item) {
            if (item->Item == static_cast<DistrictTypes>(-1)) continue;
            text.Format("District: %s; ", Definitions::GetDistrictDefinitions().At(uint(item->Item))->GetDistrictType());
            output += text;
        }
    }
    if (myData.OutputPresentValue.Get()) {
        text.Format("Value: %d", *myData.OutputPresentValue.Get());
        output += text;
    } else {
        output += "NO VALUE";
    }
    return output.c_str();
}

} // namespace GameCore::AI::BehaviorTree

#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/NodeDataStructs.h"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26db400
const char* RunBehaviorTreeNode::Log(const NodeData& data, ACTION_STATE result, const BehaviorTree&, ::String::Basic& output) {
    const auto& myData = data.RunBehaviorTree;
    output.Format("%s:%s ", myData.BehaviorTreeName.Get()->c_str(), myData.BehaviorTreeDataTag.Get()->c_str());
    if (!myData.Initialized)
        output += "not instantiated";
    else if (result == ACTION_STATE::BT_DEFERRED || result == ACTION_STATE::BT_READY)
        output += "inactive";
    return output.c_str();
}

} // namespace GameCore::AI::BehaviorTree
