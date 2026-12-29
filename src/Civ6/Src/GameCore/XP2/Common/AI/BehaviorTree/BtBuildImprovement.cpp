#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/SharedData.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BtBuildImprovement.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitPlanning_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_BuildImprovement.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Repair.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/Shared/XP2/UnitOperations/XP2_Unit_Operations_BuildImprovementAdjacent.h"
#include "Civ6/Src/GameCore/Shared/XP2/UnitOperations/XP2_Unit_Operations_BuildRoute.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.parts/BehaviorTree.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.parts/CollectionIndexData.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitPlanning_Manager.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Configuration.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EditGame.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Reconstruction/src/GameCore/Definition/DefinitionCollectionWithTypeIndexIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstanceIsPlot.inl"
#include "Reconstruction/src/GameCore/Map/PlotIndex.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstancePlotXY.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributesWonder.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributesAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributesWorking.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributes.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/ContinentAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/GeographyAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/FeatureAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/LandmassAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/RiverAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/ImprovementOwner.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/TerrainAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/UnitCount.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/RouteType.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.parts/UnitContainer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/TreasuryAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditDiplomacy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/CultureAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditReligion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditTreasury.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditEspionage.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Alive.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/FormationsAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/BoostSupportAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/ErasAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/EspionageAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/ReligionAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceResources.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/ScoringAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceCultureAI.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceScratch.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/HeroesAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.parts/Units.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Modifiers.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/EnvironmentalResistance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/ConductRaid.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/WallAttack.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/WMDBlastResistance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/DamageReduction.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/ForceRetreat.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.parts/EspionageOperationEnd.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.parts/EspionageEscape.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.parts/EspionageEscaping.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.parts/Espionage.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.parts/EspionageOperation.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.inl"
#include "Reconstruction/src/GameCore/Unit/HeroAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstanceID.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstanceType.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstanceComponentID.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstanceCoordinates.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/SightAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/FormationAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/GreatPersonAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/BarbarianTribeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/BuildCharges.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/IgnoreRivers.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.parts/BaseHandler.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/Request.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/ReligionInitiation.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/PlunderFaith.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/ReligionHealCharges.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/SightModifiers.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/OStream.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_BlockAllocator.parts/BlockAllocator.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/ConstHashTableForwardIterator.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashTable.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashTableForwardIterator.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.parts/BehaviorTree.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.h"
#include "CivTech/Libs/Serialization/Common/StreamOperators/Stream_TypesContainers.h"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitPlanning_Manager.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributes.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.parts/Units.auto.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Location0.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/AttackRangeModifiers.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/CombatModifiers.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.parts/Espionage.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/HealthModifiers.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/HealthReligionModifiers.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/MovementModifiers.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.parts/BaseHandler.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/Node.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/Operation.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/PreOperationState.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/Request.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/SightModifiers.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.inl"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26d3340
ACTION_STATE BuildImprovementNode::Update(NodeData & data, const Player::Instance & owner, BehaviorTree & currentTree) {
    BuildImprovementData & myData = data.BuildImprovement;
    const IdPriorityList * workers = myData.WorkerList.Get();
    const ImprovementPriorityList * improvements = myData.ImprovementList.Get();
    myData.Repairing = false;

    GameCore::IdList myUnits;
    if (workers == nullptr) {
        owner.GetAiControlManager().GetMyUnits(currentTree.GetControlId(), myUnits);
    } else {
        for (auto it = workers->begin(); it != workers->end(); ++it)
            myUnits.push_back(it->Item);
    }

    const GameModifierAnalysis & trigger = currentTree.GetTrigger();
    bool isRailroad = trigger.City && trigger.CityId.IsValid();
    if (myUnits.size() == 0 ||
        ((improvements == nullptr || improvements->size() == 0) && !isRailroad))
        return ACTION_STATE::BT_FAILURE;
    if (!myData.ImprovementLocation.Get()) return ACTION_STATE::BT_FAILURE;
    const PlotCoord & location = *myData.ImprovementLocation.Get();
    if (!location.IsValid()) return ACTION_STATE::BT_FAILURE;

    PlotCoord builderLocation = myData.BuilderLocation.Get()
        ? *myData.BuilderLocation.Get()
        : location;
    myData.ChosenBuilder = UINT32_MAX;

    Unit::Instance * chosenBuilder = nullptr;
    bool hasUnitOnWay = false;
    for (auto it = myUnits.begin(); it != myUnits.end(); ++it) {
        Unit::Instance * builder = owner.GetUnits().Find(*it);
        if (builder != nullptr && builder->GetBuildCharges() > 0) {
            if (builder->GetLocation() == location ||
                (builder->GetAiPlanner() != nullptr &&
                 builder->GetAiPlanner()->CanReach(builderLocation, 1, true, 0, nullptr))) {
                myData.ChosenBuilder = builder->GetID();
                chosenBuilder = builder;
                break;
            } else if (builder->GetAiPlanner() != nullptr &&
                       builder->GetAiPlanner()->CanReach(builderLocation, 1, false, 0, nullptr)) {
                hasUnitOnWay = true;
            }
        }
    }

    if (myData.ChosenBuilder == UINT32_MAX) {
        if (hasUnitOnWay) return ACTION_STATE::BT_RUNNING;
        return ACTION_STATE::BT_FAILURE;
    }

    const Map::Improvement::Builder & improvementBuilder = Context::Globals::GetMap()->GetImprovementBuilder();
    const Map::Plot::Instance * chosenPlot = Context::Globals::GetMap()->GetPlot(location);
    myData.ChosenImprovement = ImprovementTypes(-1);
    if (improvements != nullptr) {
        for (auto improvement = improvements->begin(); improvement != improvements->end(); ++improvement) {
            if (chosenPlot->GetImprovementType() == improvement->Item && chosenPlot->IsImprovementPillaged()) {
                myData.Repairing = true;
                myData.ChosenImprovement = improvement->Item;
                break;
            }
            if (chosenPlot->GetCityAttributes().GetDistrictType() == DistrictTypes(-1) &&
                improvementBuilder.CanHaveImprovement(chosenPlot, improvement->Item, owner.GetID(), true)) {
                myData.ChosenImprovement = improvement->Item;
                break;
            }
        }
    }

    if (myData.ChosenImprovement == ImprovementTypes(-1) && !isRailroad) {
        chosenBuilder->SetAiController(UINT32_MAX);
        return ACTION_STATE::BT_FAILURE;
    }
    if (!myData.Release.Get() || *myData.Release.Get()) chosenBuilder->SetAiController(UINT32_MAX);
    return ACTION_STATE::BT_SUCCESS;
}

// Linux XP2 RVA 0x26d37e0
void BuildImprovementNode::Execute(NodeData & data, BehaviorTree & currentTree, Manager &, Player::Instance & player) {
    const GameModifierAnalysis & trigger = currentTree.GetTrigger();
    const bool isRailroad = trigger.City && trigger.CityId.IsValid();
    if (player.IsHuman()) return;

    BuildImprovementData & myData = data.BuildImprovement;
    Unit::Instance * unit = player.GetUnits().Find(myData.ChosenBuilder);
    const PlotCoord & location = *myData.ImprovementLocation.Get();
    const PlotCoord builderLocation = myData.BuilderLocation.Get()
        ? *myData.BuilderLocation.Get()
        : location;
    if (!unit) return;
    if (unit->IsDelayedDeath()) return;
    if (!(unit->GetLocation() == builderLocation)) return;

    if (myData.ChosenImprovement == ImprovementTypes(-1)) {
        if (!isRailroad) return;
        Unit::Operations::Request request;
        Unit::Operations::XP2::BuildRoute::MakeRequest(&request);
        Unit::Operations::Manager::Edit().Add(unit, request, Unit::Operations::USE_REQUEST);
        return;
    }

    Unit::Operations::Request request;
    if (location == builderLocation) {
        if (myData.Repairing) {
            Unit::Operations::Repair::MakeRequest(myData.ChosenImprovement, &request);
        } else {
            Unit::Operations::BuildImprovement::MakeRequest(myData.ChosenImprovement, &request);
        }
    } else {
        Unit::Operations::XP2::BuildImprovementAdjacent::MakeRequest(myData.ChosenImprovement, location, &request);
    }
    Unit::Operations::Manager::Edit().Add(unit, request, Unit::Operations::USE_REQUEST);
}

} // namespace GameCore::AI::BehaviorTree

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementTerritory.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/Improvement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementBuild.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementDefense.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidBuildUnit.parts/Improvement_ValidBuildUnit.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/BehaviorTreePriority.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidBuildUnit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IDList.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitCombatRange.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitSettlement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitEvangelize.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitMaintenance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitPseudoYield.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitProductionTraits.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitAiInfoCollection.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/Improvement.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidBuildUnit.parts/Improvement_ValidBuildUnit.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.auto.inl"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"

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

#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/NodeDataStructs.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Request.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_DistrictProduction.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_WonderProduction.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_BaseHandler.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Request.parts/Command.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Request.parts/Request.auto.inl"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26d42a0
void BuildProductionNode::Execute(
    NodeData & data,
    BehaviorTree &,
    Manager &,
    GameCore::Player::Instance & player) {
    if (player.IsHuman()) return;

    BuildProductionData & myData = data.BuildProduction;
    GameCore::Unit::Instance * unit = player.GetUnits().Find(myData.ChosenBuilder);
    const GameCore::PlotCoord & location = *myData.Location.Get();
    if (!unit) return;
    if (unit->IsDelayedDeath()) return;
    if (!(unit->GetLocation() == location)) return;

    const GameCore::Map::Instance * const map = GameCore::Context::Globals::GetMap();
    const GameCore::Map::Plot::Instance * const plot = map->GetPlot(location);
    if (plot->GetCityAttributes().GetWonderType() != static_cast<GameCore::BuildingTypes>(-1)) {
        GameCore::Unit::Commands::Request req = GameCore::Unit::Commands::WonderProduction::MakeRequest();
        if (GameCore::Unit::Commands::Manager::Edit().CanStart(unit, req, false, nullptr)) {
            GameCore::Unit::Commands::Manager::Edit().Start(unit, req);
        }
    }
    if (plot->GetCityAttributes().GetDistrictType() != static_cast<GameCore::DistrictTypes>(-1)) {
        GameCore::Unit::Commands::Request req = GameCore::Unit::Commands::DistrictProduction::MakeRequest();
        if (GameCore::Unit::Commands::Manager::Edit().CanStart(unit, req, false, nullptr)) {
            GameCore::Unit::Commands::Manager::Edit().Start(unit, req);
        }
    }
}

// Linux XP2 RVA 0x26d3fc0
ACTION_STATE BuildProductionNode::Update(
    NodeData & data,
    const GameCore::Player::Instance & owner,
    BehaviorTree & currentTree) {
    BuildProductionData & myData = data.BuildProduction;
    if (!myData.Location.Get()) return ACTION_STATE::BT_ERROR;

    myData.ChosenBuilder = UINT32_MAX;
    const GameCore::PlotCoord & location = *myData.Location.Get();
    const GameCore::Map::Instance * const map = GameCore::Context::Globals::GetMap();
    const GameCore::Map::Plot::Instance * const plot = map->GetPlot(location);
    if (plot->GetCityAttributes().GetWonderType() != static_cast<GameCore::BuildingTypes>(-1)) {
        if (owner.GetUnitModifiedWonderPercent() <= 0) {
            return ACTION_STATE::BT_FAILURE;
        }
    } else if (plot->GetCityAttributes().GetDistrictType() != static_cast<GameCore::DistrictTypes>(-1)) {
        if (owner.GetUnitModifiedDistrictPercent() <= 0) {
            return ACTION_STATE::BT_FAILURE;
        }
    }

    GameCore::IdList myUnits;
    owner.GetAiControlManager().GetMyUnits(currentTree.GetControlId(), myUnits);
    if (myUnits.size() == 0) return ACTION_STATE::BT_SUCCESS;

    myData.ChosenBuilder = UINT32_MAX;
    GameCore::Unit::Instance * chosenBuilder = nullptr;
    bool hasUnitOnWay = false;
    for (auto it = myUnits.begin(); it != myUnits.end(); ++it) {
        GameCore::Unit::Instance * builder = owner.GetUnits().Find(*it);
        if (builder && builder->GetBuildCharges() > 0) {
            if (builder->GetLocation() == location ||
                (builder->GetAiPlanner() &&
                 builder->GetAiPlanner()->CanReach(location, 1, true, 0, nullptr))) {
                myData.ChosenBuilder = builder->GetID();
                chosenBuilder = builder;
                break;
            } else if (builder->GetAiPlanner() &&
                       builder->GetAiPlanner()->CanReach(location, 1, false, 0, nullptr)) {
                hasUnitOnWay = true;
            }
        }
    }

    if (myData.ChosenBuilder == UINT32_MAX) {
        if (hasUnitOnWay) return ACTION_STATE::BT_RUNNING;
        return ACTION_STATE::BT_FAILURE;
    }
    if (!myData.Release.Get() || *myData.Release.Get()) {
        chosenBuilder->SetAiController(UINT32_MAX);
    }
    return ACTION_STATE::BT_SUCCESS;
}

} // namespace GameCore::AI::BehaviorTree

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NodeDefinition.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAiInfo.h"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26d3750
const char* BuildImprovementNode::Log(const NodeData& data, ACTION_STATE result, const BehaviorTree&, ::String::Basic& output) {
    const auto& myData = data.BuildImprovement;
    output = "";
    if (result != ACTION_STATE::BT_FAILURE) {
        if (myData.ChosenImprovement != ImprovementTypes::NO_IMPROVEMENT) {
            if (myData.Repairing)
                output = "Repairing Improvement: ";
            else
                output = "Building Improvement: ";
            output += Definitions::GetImprovementDefinitions().At(uint(myData.ChosenImprovement))->GetImprovementType();
        } else {
            output = "Not building improvements, might be railroad";
        }
    }
    return output.c_str();
}

// Linux XP2 RVA 0x26d3ea0
const char* BuildMilitaryImprovementNode::Log(const NodeData& data, ACTION_STATE result, const BehaviorTree&, ::String::Basic& output) {
    const auto& myData = data.BuildMilitaryImprovement;
    output = "";
    if (result == ACTION_STATE::BT_SUCCESS && myData.SpecificImprovement != ImprovementTypes::NO_IMPROVEMENT) {
        output = "Building Military Improvement: ";
        output += Definitions::GetImprovementDefinitions().At(uint(myData.SpecificImprovement))->GetImprovementType();
    } else {
        output = "Not building military improvements";
    }
    return output.c_str();
}

// Linux XP2 RVA 0x26d4230
const char* BuildProductionNode::Log(const NodeData& data, ACTION_STATE result, const BehaviorTree&, ::String::Basic& output) {
    const auto& myData = data.BuildProduction;
    output = "";
    if (result != ACTION_STATE::BT_FAILURE && result != ACTION_STATE::BT_ERROR && myData.Location.Get())
        output.Format("Using builder charge at %d %d", myData.Location.Get()->x, myData.Location.Get()->y);
    return output.c_str();
}

} // namespace GameCore::AI::BehaviorTree
