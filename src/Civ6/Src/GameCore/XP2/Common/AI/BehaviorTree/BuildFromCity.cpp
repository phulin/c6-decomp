#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/SharedData.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BuildFromCity.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/NodeDataStructs.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Factory.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Handle.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Contracts.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAi.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.parts/BehaviorTree.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BoostSupport.parts/BoostSupport.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.parts/CollectionIndexData.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Contract.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAiCongressSupport.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAiUnitEfficiency.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAiProjectModifiers.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Utilities_ListManagement.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/AiTypes.parts/TriggeredTreeInfo.inl"
#include "Civ6/Src/GameCore/Shared/Utilities.parts/CachedValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueueCity.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.parts/Buildings.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.parts/CultureTourism.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.parts/DistrictsIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.parts/DistrictsList.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.parts/Growth.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.parts/GrowthCity.inl"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.parts/IInstanceID.inl"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.parts/IInstance.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceYieldAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/UrbanDefenses.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Population.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceLiberator.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceFounded.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceCulturalIdentity.inl"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/ReligionCombatBonus.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.parts/Resources.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Configuration.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EditGame.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Reconstruction/src/GameCore/Definition/DefinitionCollectionWithTypeIndexIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/UrbanDefenses.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/CitiesOwner.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/Culture.inl"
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
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/Shared/Random.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Modifiers.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.inl"
#include "Reconstruction/src/MSVC2012.inl"
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate2.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/OStream.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_BitField.parts/DynamicBitField.inl"
#include "CivTech/Libs/Types/Types_Array.parts/StaticArray.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.parts/CitySiteEvaluation.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Contract.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Handle.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Contracts.parts/UnitRequestContract.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/EspionageManager.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAi.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/MayhemTracker.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/ReligiousManager.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitProduction.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueueNode.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueueType.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.parts/Buildings.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/City_CInstance.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Combat.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.parts/CulturalIdentity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.parts/Districts.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.parts/Growth.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.inl"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.parts/Placement.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/ReligionInCity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.parts/Resources.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/BuildingFavor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/CultureBombTrigger.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/FeatureUnlock.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/GreatWorkObjectTourismModifier.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/PolicyFavor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/TourismIntoFavor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.parts/Units.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.inl"
#include "Reconstruction/auto/Platform/Job.inl"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CivKnowledge.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CivArmyKnowledge.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/OperationTargetPoint.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/Operation.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/OperationEnemyPlayer.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/TradeKnowledge.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/CollectorDefault.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/ArmyKnowledge.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CityTradeInfo.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CivKnowledge.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/Operation.auto.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.h"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26dccd0
ACTION_STATE BuildFromCityNode::Update(NodeData& data, const Player::Instance& owner,
                                      BehaviorTree& currentTree) {
    auto& myData = data.BuildFromCity;
    const UnitPriorityList* neededUnits = myData.DesiredUnits.Get();
    const BuildingPriorityList* neededBuildings = myData.DesiredBuildings.Get();
    const DistrictPriorityList* neededDistricts = myData.DesiredDistricts.Get();
    myData.MakeContract = false;

    if (!neededBuildings && !neededUnits && !neededDistricts)
        return ACTION_STATE::BT_ERROR;

    if (myData.ContractId.Get()) {
        if (currentTree.GetContract(*myData.ContractId.Get()) != nullptr)
            return ACTION_STATE::BT_RUNNING;
        if (myData.UnitContract)
            return ACTION_STATE::BT_FAILURE;
    }

    IDType buildCity = UINT32_MAX;
    IdList cityList;
    owner.GetAiControlManager().GetMyCities(currentTree.GetControlId(), cityList);
    if (!cityList.size()) {
        buildCity = myData.RequiredCity.Get() ? *myData.RequiredCity.Get() : UINT32_MAX;
    } else if (cityList.size() > 1) {
        buildCity = cityList.at(0);
    }
    myData.ChosenCity = buildCity;

    const UnitTypes invalidUnit = static_cast<UnitTypes>(-1);
    const BuildingTypes invalidBuilding = static_cast<BuildingTypes>(-1);
    const DistrictTypes invalidDistrict = static_cast<DistrictTypes>(-1);
    UnitTypes bestUnit = invalidUnit;
    int buildTurns = 0;

    if (neededUnits && neededUnits->size()) {
        bestUnit = neededUnits->at(0).Item;
        buildTurns = neededUnits->at(0).NumTurns;
    }
    BuildingTypes bestBuilding = invalidBuilding;
    if (neededBuildings && neededBuildings->size()) {
        bestBuilding = neededBuildings->at(0).Item;
        if (buildTurns <= neededBuildings->at(0).NumTurns)
            buildTurns = neededBuildings->at(0).NumTurns;
    }
    DistrictTypes bestDistrict = invalidDistrict;
    if (neededDistricts && neededDistricts->size()) {
        bestDistrict = neededDistricts->at(0).Item;
        if (buildTurns <= neededDistricts->at(0).NumTurns)
            buildTurns = neededDistricts->at(0).NumTurns;
    }

    if (bestUnit == invalidUnit && bestBuilding == invalidBuilding &&
        bestDistrict == invalidDistrict)
        return ACTION_STATE::BT_SUCCESS;

    auto* const city = owner.GetCities().Find(buildCity);
    if (city) {
        if (bestBuilding != invalidBuilding && city->GetBuildings().HasBuilding(bestBuilding) &&
            !city->GetBuildings().IsPillaged(bestBuilding))
            return ACTION_STATE::BT_SUCCESS;
        if (bestDistrict != invalidDistrict &&
            city->GetDistricts().HasDistrict(bestDistrict, true, false) &&
            !city->GetDistricts().AreAllPillaged(bestDistrict))
            return ACTION_STATE::BT_SUCCESS;
    }

    if ((bestUnit != invalidUnit && owner.GetTechs().HasTechFor(bestUnit) &&
         owner.GetCulture().HasCivicsFor(bestUnit)) ||
        (bestBuilding != invalidBuilding && owner.GetTechs().HasTechFor(bestBuilding) &&
         owner.GetCulture().HasCivicsFor(bestBuilding)) ||
        (bestDistrict != invalidDistrict && owner.GetTechs().HasTechFor(bestDistrict) &&
         owner.GetCulture().HasCivicsFor(bestDistrict))) {
        myData.MakeContract = true;
        return ACTION_STATE::BT_RUNNING;
    }
    return ACTION_STATE::BT_FAILURE;
}

// Linux XP2 RVA 0x26dd2c0
void BuildFromCityNode::Execute(NodeData & data, BehaviorTree & currentTree, Manager &, GameCore::Player::Instance & player) {
    if (player.IsHuman()) return;

    BuildFromCityData & myData = data.BuildFromCity;
    if (!myData.MakeContract || currentTree.GetContract(myData.UnitContract).As<GameCore::AI::Control::UnitRequestContract>()) return;

    GameCore::AI::Control::Handle contract = Context::Globals::GetGame()->GetGlobalAi().GetControlFactory().CreateContract(GameCore::AI::Control::ContractType::CreateUnit);
    GameCore::AI::Control::UnitRequestContract * unitContract = contract.As<GameCore::AI::Control::UnitRequestContract>();
    if (!unitContract) return;

    const int presentValue = myData.PresentValue.Get() ? *myData.PresentValue.Get() : 0;

    const GameCore::AI::Control::ControlPriority priority = myData.ContractPriority.Get()
        ? static_cast<GameCore::AI::Control::ControlPriority>(*myData.ContractPriority.Get())
        : currentTree.GetRequestPriority();

    if (myData.DesiredDistricts.Get() && myData.DesiredDistricts.Get()->size() != 0) {
        const GameCore::DistrictTypes district = myData.DesiredDistricts.Get()->at(0).Item;
        const GameCore::PlotCoord location = myData.DesiredLocation.Get() && myData.DesiredLocation.Get()->IsValid()
            ? *myData.DesiredLocation.Get() : GameCore::PlotCoord();
        contract = unitContract->Initialize(district, location, player.GetID(), currentTree.GetControlId(), priority, presentValue, myData.ChosenCity);
    } else if (myData.DesiredUnits.Get() && myData.DesiredUnits.Get()->size() != 0) {
        GameCore::UnitTypes unit = myData.DesiredUnits.Get()->at(0).Item;
        unit = player.GetUnits().GetBuildUnit(unit);
        if (static_cast<int>(unit) == -1) return;

        const bool holdControl = myData.ReleaseUnitWhenBuilt.Get() ? !*myData.ReleaseUnitWhenBuilt.Get() : false;
        contract = unitContract->Initialize(unit, player.GetID(), currentTree.GetControlId(), priority, presentValue, myData.ChosenCity, holdControl);
    } else if (myData.DesiredBuildings.Get() && myData.DesiredBuildings.Get()->size() != 0) {
        GameCore::BuildingTypes building = myData.DesiredBuildings.Get()->at(0).Item;
        building = player.GetCities().GetBuildBuilding(building);
        if (static_cast<int>(building) == -1) return;
        const GameCore::PlotCoord location = myData.DesiredLocation.Get() && myData.DesiredLocation.Get()->IsValid()
            ? *myData.DesiredLocation.Get() : GameCore::PlotCoord();
        contract = unitContract->Initialize(building, location, player.GetID(), currentTree.GetControlId(), priority, presentValue, myData.ChosenCity);
    }

    myData.ContractOwner = player.GetID();
    player.GetAiControlManager().SubmitContract(contract);
    myData.UnitContract = contract->GetId();
    if (contract->GetProgress() != Control::Contract::ContractProgress::CP_ACCEPTED) return;
    currentTree.ManageContract(contract);
    if (myData.ContractId.Get()) *myData.ContractId.Get() = contract->GetId();
}

// Linux XP2 RVA 0x26dd7b0
ACTION_STATE CancelContractNode::Update(NodeData & data, ACTION_STATE, bool, const Player::Instance &, BehaviorTree &) {
    CancelContractData & myData = data.CancelContract;
    if (myData.ContractId.Get()) return ACTION_STATE::BT_SUCCESS;
    return ACTION_STATE::BT_ERROR;
}

// Linux XP2 RVA 0x26dd890
void CancelContractNode::Execute(NodeData & data, BehaviorTree & currentTree, Manager &, Player::Instance &) {
    CancelContractData & myData = data.CancelContract;
    int & contractId = *myData.ContractId.Get();
    auto contract = currentTree.GetContract(contractId);
    if (contract != nullptr) contract->CancelContract();
}

// Linux XP2 RVA 0x26dd900
ACTION_STATE LockUnitsNode::Update(NodeData& data, ACTION_STATE, bool,
                                  const Player::Instance& owner, BehaviorTree& currentTree) {
    auto& myData = data.LockUnits;
    if (myData.Lock.Get()) {
        if (*myData.Lock.Get())
            currentTree.SetAllowRecruiting(false);
        else
            currentTree.SetAllowRecruiting(true);
    } else {
        currentTree.SetAllowRecruiting(false);
    }

    if (myData.SendReadySignal.Get() && *myData.SendReadySignal.Get()) {
        const auto* operation = currentTree.GetOperation();
        if (!operation)
            return ACTION_STATE::BT_ERROR;
        Context::Globals::GetGame()->GetSignals().OnAiBeginMilitaryOperation.Dispatch(
            owner, operation->GetEnemyPlayer(), operation->GetOpDef().OpName.c_str());
    }
    return ACTION_STATE::BT_SUCCESS;
}

} // namespace GameCore::AI::BehaviorTree

#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NodeDefinition.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAiInfo.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26dd0b0
const char* BuildFromCityNode::Log(const NodeData& data, ACTION_STATE result, const BehaviorTree& currentTree, ::String::Basic& output) {
    const auto& myData = data.BuildFromCity;
    if (result == ACTION_STATE::BT_ERROR || result == ACTION_STATE::BT_DEFERRED) return "";
    const Control::UnitRequestContract* contract =
        currentTree.GetContract(myData.UnitContract).As<Control::UnitRequestContract>();
    if (!contract) return "Not Building";
    Context::Globals::GetPlayer(myData.ContractOwner);
    if (contract->GetUnit() != UnitTypes::NO_UNIT)
        output = Definitions::GetUnitDefinitions().At(uint(contract->GetUnit()))->GetUnitType();
    else if (contract->GetBuilding() != BuildingTypes::NO_BUILDING)
        output = Definitions::GetBuildingDefinitions().At(uint(contract->GetBuilding()))->GetBuildingType();
    else if (contract->GetDistrict() != DistrictTypes::NO_DISTRICT)
        output = Definitions::GetDistrictDefinitions().At(uint(contract->GetDistrict()))->GetDistrictType();
    else
        output = "ERROR IN CONTRACT";
    output += ": ";
    switch (contract->GetProgress()) {
        case Control::Contract::ContractProgress::CP_SUBMITTED: output += "Submitted"; break;
        case Control::Contract::ContractProgress::CP_ACCEPTED: output += "Accepted"; break;
        case Control::Contract::ContractProgress::CP_IN_PROGRESS: output += "Building"; break;
        case Control::Contract::ContractProgress::CP_COMPLETED: output += "Done"; break;
        default: output += "Unknown Status"; break;
    }
    ::String::Basic text;
    text.Format(" at %3.1f", contract->GetPresentValue().AsFloat());
    output += text;
    return output.c_str();
}

// Linux XP2 RVA 0x26dd7d0
const char* CancelContractNode::Log(const NodeData& data, ACTION_STATE result, const BehaviorTree& currentTree, ::String::Basic& output) {
    const auto& myData = data.CancelContract;
    if (result == ACTION_STATE::BT_ERROR || result == ACTION_STATE::BT_DEFERRED || !myData.ContractId.Get()) return "";
    const int id = *myData.ContractId.Get();
    const Control::Handle contract = currentTree.GetContract(id);
    if (contract != nullptr)
        output.Format("Canceling contract %d", id);
    else
        output = "No contract";
    return output.c_str();
}

// Linux XP2 RVA 0x26dd9c0
const char* LockUnitsNode::Log(const NodeData& data, ACTION_STATE result, const BehaviorTree&, ::String::Basic& output) {
    const auto& myData = data.LockUnits;
    if (result == ACTION_STATE::BT_ERROR || result == ACTION_STATE::BT_DEFERRED) return "";
    if (!myData.Lock.Get() || *myData.Lock.Get())
        output.Format("Units Locked");
    else
        output = "Units Unlocked";
    return output.c_str();
}

} // namespace GameCore::AI::BehaviorTree
