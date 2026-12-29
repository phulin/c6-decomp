#include "Civ6/Src/GameCore/XP2/Common/Rules_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Rules_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/City_Power.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/ReligionCombatBonus.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.parts/Resources.inl"
#include "Reconstruction/src/GameCore/Definition/DefinitionCollectionWithTypeIndexIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitCombatRange.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitSettlement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitMeleeStrength.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitEvangelize.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitMaintenance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitPseudoYield.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitProductionTraits.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/ContinentAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/GeographyAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/FeatureAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/LandmassAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/RiverAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/ImprovementOwner.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/TerrainAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/UnitCount.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/RouteType.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/DiplomacyPlayerAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/Diplomacy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/GrievanceDecay.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/Religion.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Placement.parts/ExpelOptions.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/ReligionInitiation.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/PlunderFaith.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/ReligionHealCharges.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/SightModifiers.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "Reconstruction/src/String/Base.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/Buffer.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/ConstHashTableForwardIterator.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashTable.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashTableForwardIterator.inl"
#include "CivTech/Libs/Types/Types_Array.parts/StaticArray.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/ReligionInCity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.parts/Resources.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/BeliefYield.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/CasusBelliData.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/Diplomacy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.parts/DiplomacyBlackboard.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/ReligionBuildingYieldModifier.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Placement.parts/ExpelOptions.auto.inl"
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
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/Node.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/Operation.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/PreOperationState.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/SightModifiers.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.inl"

namespace GameCore::Rules::Placement {

// Linux XP2 RVA 0x2bef010
void ExpelOptions::Clear() {
    eOnFailureAction = KEEP_ON_FAILURE;
    eMapLayer = Map::UnitLayers::INVALID_UNIT_LAYER;
    eReason = ExpelReason::NONE;
    ExpelFailedHandler = nullptr;
    ExpelTerrioryCheckHandler = nullptr;
    kExpeller.Reset();
    kExpellee.Reset();
}

} // namespace GameCore::Rules::Placement

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementBuild.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/TPlotCoord2.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Reconstruction/inc/GameCore/Rules/Placement/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_CityPlots.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Shared/Base/ObjectPairingManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Improvements.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.h"
#include "Reconstruction/inc/GameCore/Rules/Movement/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Movement.h"
#include "Civ6/Src/GameCore/Shared/Tag_Repository.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Unit_CManager.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/OStream.inl"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Configuration.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EditGame.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/Improvement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementTerritory.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementDefense.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitAiInfoCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/InstanceLocation.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.parts/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstanceIsPlot.inl"
#include "Reconstruction/src/GameCore/Map/PlotIndex.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstancePlotXY.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributesWonder.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributesAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributesWorking.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributes.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/UrbanDefenses.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/CitiesOwner.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/Districts.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceResources.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/ScoringAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceCultureAI.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceScratch.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/HeroesAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/AliveIDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerTeams.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerLocalPlayer.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerMinorIDs.inl"
#include "Civ6/Src/GameCore/Shared/Random.inl"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Placement.parts/Functions.inl"
#include "Reconstruction/src/GameCore/Types/Functions.inl"
#include "CivTech/Libs/Types/Types_BlockAllocator.parts/BlockAllocator.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.parts/Placement.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/Improvement.auto.inl"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.inl"
#include "Reconstruction/auto/GameCore/Map/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributes.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictAndBuildingsCreateUnitWithAbilityByClass.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictCreateUnit.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictCreateYield.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/DistrictID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictUnlockCivic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictUnlockTech.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/Districts.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Improvements.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/UnitID.auto.inl"
#include "Reconstruction/auto/GameCore/Reporting/Notification/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Placement.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Placement_Shared.h"

namespace GameCore::Rules::Placement {

static const uint CurrentVersion = 1;

// Linux XP2 RVA 0x2bef0f0
bool Instance::IsKindOf(uint type) const {
    if (type == 0 || type == 0xf3e6941e) return true;
    return false;
}

// Linux XP2 RVA 0x2bef110
bool Instance::IsFinalKindOf(uint type) const { return type == 0xf3e6941e; }

// Linux XP2 RVA 0x2bef1b0
void Instance::InitializePostLoad() {
    if (m_uiLastReadVersion) return;
    GameCore::Map::Instance& kMap = GameCore::Map::EditInstance();
    GameCore::Map::UnitContainer& kMapUnits = kMap.EditUnits();
    const int iFromLayerIndex = kMapUnits.GetLayerIDIndex(0);
    if (iFromLayerIndex < 0) return;
    for (uint uiPlotIndex = 0, n_end = kMap.GetPlotCount(); uiPlotIndex < n_end; ++uiPlotIndex) {
        const GameCore::PlotCoord kLocation = kMap.GetPlotXY(uiPlotIndex);
        const GameCore::Map::LayerUnitIDVector& kUnits =
            kMapUnits.GetUnitsByIndex(kLocation, iFromLayerIndex);
        if (kUnits.size() > 0) {
            GameCore::Map::LayerUnitIDVector kTempUnits(kUnits);
            for (GameCore::Player::ComponentID kUnitID : kTempUnits) {
                GameCore::Unit::Instance* pkUnit = GameCore::Unit::CManager::EditUnit(kUnitID);
                if (pkUnit) {
                    const uint uiWantLayerID = GetDefaultMapLayer(pkUnit->GetType());
                    if (uiWantLayerID == 3)
                        kMapUnits.ChangeUnitLayer(kUnitID, kLocation, 0, uiWantLayerID);
                }
            }
        }
    }
}

// Linux XP2 RVA 0x2bef360
uint Instance::GetDefaultMapLayer(const GameCore::Unit::Instance* pkUnit) {
    if (pkUnit) return GetDefaultMapLayer(pkUnit->GetType());
    return 0;
}

// Linux XP2 RVA 0x2bef3a0
uint Instance::GetDefaultMapLayer(GameCore::UnitTypes eType) {
    const uint hType = GameCore::Types::GetHash(eType);
    if (hType == 0xe2be9ece) return 1;
    if (hType == 0x2373daa6) return 2;
    if (GameCore::Types::GetIndex(eType) != static_cast<GameCore::UnitTypes>(-1) &&
        GameCore::Context::Globals::GetTags()->HasTag(hType, "CLASS_RELIGIOUS_ALL")) return 3;
    return 0;
}

// Linux XP2 RVA 0x2bef410
void Instance::AwardPostMoveBonuses(GameCore::Unit::Instance* pkInstance, const GameCore::PlotCoord& kWhere) {
    const GameCore::Map::Instance* pkMap = GameCore::Context::Globals::GetMap();
    int iNWDeferredCharges = pkInstance->GetReligion().GetNWDeferredCharges();
    if (iNWDeferredCharges <= 0) return;
    for (int i = 0; i < 6; ++i) {
        const GameCore::Map::Plot::Instance* pkAdjPlot =
            pkMap->GetAdjacentPlot(kWhere, static_cast<GameCore::DirectionTypes>(i));
        if (!pkAdjPlot || !pkAdjPlot->IsNaturalWonder()) continue;
        pkInstance->EditReligion().ChangeSpreadCharges(iNWDeferredCharges);
        pkInstance->EditReligion().ChangeNWDeferredCharges(-iNWDeferredCharges);
        iNWDeferredCharges = pkInstance->GetReligion().GetNWDeferredCharges();
    }
}

// Linux XP2 RVA 0x2bef4b0
void Instance::NotifyBarbarianApproach(GameCore::Unit::Instance* pkInstance, const GameCore::PlotCoord& kWhere) {
    if (!pkInstance->IsBarbarian()) return;
    int iTurn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
    const eastl::fixed_vector<GameCore::Player::Instance*, 64, true, eastl::allocator>& players =
        GameCore::Player::Manager::GetInstance().EditAlive();
    for (GameCore::Player::Instance* pkPlayer : players) {
        GameCore::Player::Cities& kPlayerCities = pkPlayer->EditCities();
        for (auto pCity = kPlayerCities.Begin(); pCity != kPlayerCities.End(); ++pCity) {
            if (GameCore::Map::Get().GetPlotDistance(kWhere, pCity->GetLocation()) <= 2) {
                if (pCity->GetLastBarbarianInvasionTurn() != -1 &&
                    iTurn < pCity->GetLastBarbarianInvasionTurn() + 10) continue;
                pCity->SetLastBarbarianInvasionTurn(iTurn);
                Localization::String szMessage = Localization::Lookup("LOC_NOTIFICATION_BARBARIANS_SIGHTED_MESSAGE");
                Localization::String szSummary = Localization::Lookup("LOC_NOTIFICATION_BARBARIANS_SIGHTED_SUMMARY");
                szSummary.PushArgument(pCity->GetName());
                GameCore::Reporting::Notification::Send(pCity->GetOwner(),
                    0x2a43004b, kWhere, szMessage, szSummary);
            }
        }
    }
}

// Linux XP2 RVA 0x2bef6d0
void Instance::EmbarkedStateChange(GameCore::Unit::Instance* pkInstance, bool, bool) {
    const FixedPointT<8> xExcessMovement = pkInstance->GetMovesRemaining() - FixedPointT<8>(pkInstance->GetMaxMoves());
    if (xExcessMovement > FixedPointT<8>(0)) pkInstance->ChangeMovesRemaining(-xExcessMovement);
}

// Linux XP2 RVA 0x2bef760
void Instance::ExecuteForcedUnitRebase(const GameCore::ObjectPairing::IDArray& kChildArray,
                                       const GameCore::PlotCoord kParentLocation) {
    const GameCore::Map::Instance* pkMap = GameCore::Context::Globals::GetMap();
    for (GameCore::ObjectPairing::IDArray::const_iterator it = kChildArray.begin(); it != kChildArray.end(); ++it) {
        if (it->GetType() == GameCore::Player::ComponentID::UNIT) {
            GameCore::Unit::Instance* pkUnit = GameCore::Unit::CManager::EditUnit(GameCore::Player::ComponentID(it));
            if (pkUnit && !GameCore::Unit::Manager::Edit().TryReBase(
                              pkUnit, pkMap->GetPlot(kParentLocation), true)) {
                Localization::String szMessage = Localization::Lookup("LOC_NOTIFICATION_AIRCRAFT_BASE_OVERRUN_MESSAGE");
                Localization::String szSummary = Localization::Lookup("LOC_NOTIFICATION_AIRCRAFT_BASE_OVERRUN_SUMMARY");
                szSummary << pkUnit->GetName();
                GameCore::Reporting::Notification::Send(pkUnit->GetOwner(),
                    0xf9daff70, kParentLocation, szMessage, szSummary);
                GameCore::Unit::Manager::Edit().Kill(pkUnit, true, static_cast<GameCore::PlayerTypes>(-1));
            }
        }
    }
}

// Linux XP2 RVA 0x2bef910
void Instance::ExecuteForcedUnitRebase(const GameCore::Player::ComponentID kID,
                                       const GameCore::PlotCoord kParentLocation) {
    GameCore::ObjectPairing::Manager& kPairingMgr = GameCore::ObjectPairing::Manager::GetInstance();
    const GameCore::ObjectPairing::IDArray kChildArray(kPairingMgr.GetChildren(kID));
    ExecuteForcedUnitRebase(kChildArray, kParentLocation);
}

// Linux XP2 RVA 0x2bef9a0
void Instance::ExecuteForcedUnitRebase(GameCore::Player::Instance* pkPlayer) {
    const GameCore::Map::Instance* pkMap = GameCore::Context::Globals::GetMap();
    GameCore::ObjectPairing::Manager& kPairingMgr = GameCore::ObjectPairing::Manager::GetInstance();
    GameCore::Player::Districts& kDistricts = pkPlayer->EditDistricts();
    const auto& kDistrictList = kDistricts.GetList();
    for (const GameCore::District::Instance& kPlayerDistrict : kDistrictList) {
        if (!kPlayerDistrict.IsComplete() || kPlayerDistrict.GetAirSlots() <= 0 || !kPlayerDistrict.GetCity()) continue;
        if (!kPlayerDistrict.IsPillaged()) {
            GameCore::Rules::Movement::Instance& movement = GameCore::Rules::Movement::Get();
            if (!movement.IsOccupiedByEnemy(kPlayerDistrict.GetOwner(), kPlayerDistrict.GetPlot()->GetIndex(), true))
                continue;
        }
        const GameCore::Player::DistrictID kDistrictID = kPlayerDistrict.GetComponentID();
        const GameCore::ObjectPairing::IDArray kChildArray(kPairingMgr.GetChildren(kDistrictID));
        ExecuteForcedUnitRebase(kChildArray, kPlayerDistrict.GetLocation());
    }
    const GameCore::Player::ImprovementPlotVec& ownedImprovements = pkPlayer->GetImprovements().GetImprovementPlots();
    for (const int& ownedImprovement : ownedImprovements) {
        const GameCore::Map::Plot::Instance* pkPlot = pkMap->GetPlot(ownedImprovement);
        if (!pkPlot) continue;
        const GameCore::Definition::Improvement* improvementDef =
            GameCore::Definitions::GetImprovementDefinitions().At(
                static_cast<uint>(pkPlot->GetImprovementType()));
        if (!improvementDef || improvementDef->GetAirSlots() <= 0) continue;
        if (!pkPlot->IsImprovementPillaged() && !pkPlayer->GetImprovements().IsOccupiedByEnemy(ownedImprovement)) continue;
        const GameCore::Player::ComponentID kImprovementID = pkPlot->GetImprovementID();
        if (kImprovementID != kPairingMgr.GetParent(kImprovementID)) {
            const GameCore::ObjectPairing::IDArray kChildArray(kPairingMgr.GetChildren(kImprovementID));
            ExecuteForcedUnitRebase(kChildArray, pkPlot->GetLocation());
        }
    }
}

static Instance* ms_pkInstance = nullptr;

// Linux XP2 RVA 0x2bef060
IInstance* Create() {
    if (!ms_pkInstance) {
        ms_pkInstance = new (Platform::GetMemBlockType(),
            C6_SRC_XP2_COMMON("Rules_Placement.cpp"),
            55, 51, 0) Instance;
    }
    return ms_pkInstance;
}

// Linux XP2 RVA 0x2bef0e0
Instance& Get() { return *ms_pkInstance; }

// Linux XP2 RVA 0x2bef150
void Instance::Read(::Serialization::IStream& stream) { stream >> m_uiLastReadVersion; }

// Linux XP2 RVA 0x2bef160
void Instance::Write(::Serialization::OStream& stream) {
    stream << GetID();
    stream << CurrentVersion;
}

// Linux XP2 RVA 0x2bef1a0
void Instance::Initialize() { m_uiLastReadVersion = 0; }

// Linux XP2 RVA 0x2bef330
void Instance::Uninitialize() {
    delete ms_pkInstance;
    ms_pkInstance = nullptr;
}

// Linux XP2 RVA 0x2befcf0
void Instance::GetExpelFailedFunction(ExpelOptions* options) {
    if (options) options->ExpelFailedHandler = GetExpelFailedFunction(options->eReason);
}

// Linux XP2 RVA 0x2befd40
void Instance::InitializeToDefault(ExpelOptions* options, Player::Diplomacy::ExpelReason reason) {
    if (!options) return;
    options->Clear();
    options->eReason = reason;
    GetExpelFailedFunction(options);
}

// Linux XP2 RVA 0x2befdc0
void Instance::GetExpelPlayerTerritoryCheckFunction(ExpelOptions* options) {
    if (options) options->ExpelTerrioryCheckHandler = GetExpelPlayerTerritoryCheckFunction(options->eReason);
}

// Linux XP2 RVA 0x2befe50
void Instance::GetExpelCityTerritoryCheckFunction(ExpelOptions* options) {
    if (options) options->ExpelTerrioryCheckHandler = GetExpelCityTerritoryCheckFunction(options->eReason);
}

// Linux XP2 RVA 0x2befcd0
ExpelOptions::ExpelFailedHandlerFunc Instance::GetExpelFailedFunction(Player::Diplomacy::ExpelReason) {
    return [](GameCore::Unit::Instance* pkUnit, GameCore::PlotCoord kLocation, ExpelOptions* pkOptions) {
        if (pkUnit && pkUnit->GetDomain() == GameCore::DomainTypes::DOMAIN_AIR) {
            Localization::String szMessage = Localization::Lookup("LOC_NOTIFICATION_AIRCRAFT_BASE_OVERRUN_MESSAGE");
            Localization::String szSummary = Localization::Lookup("LOC_NOTIFICATION_AIRCRAFT_BASE_OVERRUN_SUMMARY");
            szSummary << pkUnit->GetName();
            GameCore::Reporting::Notification::Send(pkUnit->GetOwner(),
                0xf9daff70, kLocation, szMessage, szSummary);
        }
        return pkOptions ? pkOptions->eOnFailureAction : ExpelOptions::KILL_ON_FAILURE;
    };
}

// Linux XP2 RVA 0x2befd80
ExpelOptions::ExpelTerrioryCheckFunction Instance::GetExpelPlayerTerritoryCheckFunction(
    Player::Diplomacy::ExpelReason eReason) {
    if (eReason == Player::Diplomacy::ExpelReason::NONE ||
        eReason == Player::Diplomacy::ExpelReason::CULTURE_FLIP) return {};
    return [](ExpelOptions* pkOptions, const GameCore::Map::Plot::Instance* pkPlot,
              const GameCore::Unit::Instance* pkUnit, const GameCore::Definition::Unit* pkType) {
        if (!pkType) return true;
        if (pkType->IsSpy() || pkType->IsMakeTradeRoute() || pkUnit->GetMovementModifiers().IsEnterForeignLands())
            return false;
        const GameCore::PlayerTypes ePlotOwner = pkPlot->GetCityAttributes().GetPlayer();
        const GameCore::PlayerTypes eTerritoryPlayer = pkOptions->kExpeller.GetPlayer();
        if (ePlotOwner == eTerritoryPlayer && ePlotOwner != static_cast<GameCore::PlayerTypes>(-1)) {
            const GameCore::PlayerTypes eUnitOwner = pkUnit->GetOwner();
            if (eTerritoryPlayer == eUnitOwner) return false;
            if (pkOptions->kExpellee.GetPlayer() == static_cast<GameCore::PlayerTypes>(-1) ||
                pkOptions->kExpellee.GetPlayer() == eUnitOwner) {
                const auto& kPlayer = GameCore::Context::Globals::GetPlayer(eUnitOwner);
                const auto& kPlayerDiplomacy = kPlayer.GetDiplomacy();
                if (kPlayerDiplomacy.AreTeamsFriendly(ePlotOwner)) return false;
            }
        } else {
            return false;
        }
        return true;
    };
}

// Linux XP2 RVA 0x2befe10
ExpelOptions::ExpelTerrioryCheckFunction Instance::GetExpelCityTerritoryCheckFunction(
    Player::Diplomacy::ExpelReason eReason) {
    if (eReason == Player::Diplomacy::ExpelReason::NONE ||
        eReason == Player::Diplomacy::ExpelReason::CULTURE_FLIP) return {};
    return [](ExpelOptions* pkOptions, const GameCore::Map::Plot::Instance* pkPlot,
              const GameCore::Unit::Instance* pkUnit, const GameCore::Definition::Unit* pkType) {
        if (!pkType) return true;
        if (pkType->IsSpy() || pkType->IsMakeTradeRoute() || pkUnit->GetMovementModifiers().IsEnterForeignLands())
            return false;
        const GameCore::Player::ComponentID kCheckCityID(pkOptions->kExpeller);
        if (kCheckCityID.GetPlayer() != static_cast<GameCore::PlayerTypes>(-1) &&
            pkPlot->GetCityAttributes().GetOwningCity() == kCheckCityID) {
            const GameCore::PlayerTypes eUnitOwner = pkUnit->GetOwner();
            if (kCheckCityID.GetPlayer() == eUnitOwner) return false;
            if (pkOptions->kExpellee.GetPlayer() == static_cast<GameCore::PlayerTypes>(-1) ||
                pkOptions->kExpellee.GetPlayer() == eUnitOwner) {
                const auto& kPlayer = GameCore::Context::Globals::GetPlayer(eUnitOwner);
                const auto& kPlayerDiplomacy = kPlayer.GetDiplomacy();
                if (!kPlayerDiplomacy.AreTeamsFriendly(kCheckCityID.GetPlayer())) return true;
            } else {
                return true;
            }
        }
        return false;
    };
}

// Linux XP2 RVA 0x2befea0
void Instance::ExpelFromPlot(const GameCore::PlotCoord kLocation, ExpelOptions* pkOptions) {
    if (!kLocation.IsValid()) return;
    GameCore::Map::Instance& kMap = GameCore::Map::EditInstance();
    if (!kMap.GetPlot(kLocation)) return;
    GameCore::Map::UnitLayers eWantLayer = GameCore::Map::UnitLayers::ANY_LAYER;
    if (pkOptions) eWantLayer = pkOptions->eMapLayer;
    std::function<bool(const GameCore::Map::Plot::Instance*, const GameCore::Unit::Instance*,
                       const GameCore::Definition::Unit*)> pCheckFunc;
    if (pkOptions && pkOptions->ExpelTerrioryCheckHandler) {
        pCheckFunc = [pkOptions](const GameCore::Map::Plot::Instance* pkPlot,
                                 const GameCore::Unit::Instance* pkUnit,
                                 const GameCore::Definition::Unit* pkType) {
            return pkOptions->ExpelTerrioryCheckHandler(pkOptions, pkPlot, pkUnit, pkType);
        };
    }
    const GameCore::Map::UnitContainer& kUnits = kMap.GetUnits();
    for (int iLayerIndex = 0; iLayerIndex < kUnits.GetLayerCount(); ++iLayerIndex) {
        if (eWantLayer != GameCore::Map::UnitLayers::ANY_LAYER &&
            kUnits.GetLayerIndexID(iLayerIndex) != static_cast<uint>(eWantLayer)) continue;
        GameCore::Map::ComponentIDFixedVector plotUnits = kMap.GetUnits().GetUnitsByIndex(kLocation, iLayerIndex);
        GameCore::Map::ComponentIDFixedVector pass2PlotUnits;
        GameCore::ObjectPairing::Manager& kPairingMgr = GameCore::ObjectPairing::Manager::GetInstance();
        for (GameCore::Player::ComponentID& unitId : plotUnits) {
            GameCore::Unit::Instance* pkUnit = GameCore::Unit::CManager::EditUnit(unitId);
            if (pkUnit && pkUnit->GetLocation() == kLocation) {
                if (!kPairingMgr.GetParent(pkUnit->GetComponentID()).IsValid()) {
                    if (pkUnit->GetDomain() != GameCore::DomainTypes::DOMAIN_AIR) {
                        GameCore::PlotCoord alternateLocation;
                        const auto kResult = GameCore::Unit::Placement::IsValidLocation(
                            pkUnit->GetFormation(), kLocation, 0x10, &alternateLocation,
                            0x7fffffff, pCheckFunc);
                        if (kResult == 2) {
                            GameCore::Unit::Placement::Set(pkUnit->EditFormation(), alternateLocation, 1, 0);
                            GameCore::Unit::Operations::Manager::Edit().Clear(pkUnit);
                            GameCore::Unit::Operations::Manager::Edit().SetActivityType(
                                pkUnit, GameCore::UnitActivityTypes::ACTIVITY_AWAKE);
                        } else if (kResult == 0 && pkOptions) {
                            ExpelOptions::FailureAction eAction;
                            if (pkOptions->ExpelFailedHandler) eAction = pkOptions->ExpelFailedHandler(pkUnit, kLocation, pkOptions);
                            else eAction = pkOptions->eOnFailureAction;
                            if (eAction == ExpelOptions::KILL_ON_FAILURE)
                                GameCore::Unit::Manager::Edit().Kill(pkUnit, true, static_cast<GameCore::PlayerTypes>(-1));
                        }
                    } else {
                        pass2PlotUnits.Add(unitId);
                    }
                } else {
                    pass2PlotUnits.Add(unitId);
                }
            }
        }
        for (GameCore::Player::ComponentID& unitId : pass2PlotUnits) {
            GameCore::Unit::Instance* pkUnit = GameCore::Unit::CManager::EditUnit(unitId);
            if (pkUnit && pkUnit->GetLocation() == kLocation) {
                if (pkUnit->GetDomain() == GameCore::DomainTypes::DOMAIN_AIR) {
                    if (GameCore::Unit::Placement::IsValidLocation(
                            pkUnit->GetFormation(), pkUnit->GetLocation(), 0, nullptr, 0x7fffffff, pCheckFunc) == 0) {
                        GameCore::Player::ComponentID kParentID = kPairingMgr.GetParent(pkUnit->GetComponentID());
                        const GameCore::Unit::Instance* pkParent = kParentID.GetType() == GameCore::Player::ComponentID::UNIT
                            ? GameCore::Unit::CManager::GetUnit(kParentID) : nullptr;
                        if (pkParent && pkParent->GetLocation().IsValid()) {
                            GameCore::Unit::Placement::Set(pkUnit->EditFormation(), pkParent->GetLocation(), 1, 0);
                            GameCore::Unit::Operations::Manager::Edit().Clear(pkUnit);
                            GameCore::Unit::Operations::Manager::Edit().SetActivityType(
                                pkUnit, GameCore::UnitActivityTypes::ACTIVITY_AWAKE);
                        } else if (!GameCore::Unit::Manager::Edit().TryReBase(pkUnit, pkUnit->GetPlot(), true) && pkOptions) {
                            ExpelOptions::FailureAction eAction;
                            if (pkOptions->ExpelFailedHandler) eAction = pkOptions->ExpelFailedHandler(pkUnit, kLocation, pkOptions);
                            else eAction = pkOptions->eOnFailureAction;
                            if (eAction == ExpelOptions::KILL_ON_FAILURE)
                                GameCore::Unit::Manager::Edit().Kill(pkUnit, true, static_cast<GameCore::PlayerTypes>(-1));
                        }
                    }
                } else {
                    GameCore::PlotCoord alternateLocation;
                    const auto kResult = GameCore::Unit::Placement::IsValidLocation(
                        pkUnit->GetFormation(), pkUnit->GetLocation(), 0x10, &alternateLocation,
                        0x7fffffff, pCheckFunc);
                    if (kResult == 2) {
                        GameCore::Unit::Placement::Set(pkUnit->EditFormation(), alternateLocation, 1, 0);
                        GameCore::Unit::Operations::Manager::Edit().Clear(pkUnit);
                        GameCore::Unit::Operations::Manager::Edit().SetActivityType(
                            pkUnit, GameCore::UnitActivityTypes::ACTIVITY_AWAKE);
                    } else if (kResult == 0 && pkOptions) {
                        ExpelOptions::FailureAction eAction;
                        if (!pkOptions->ExpelFailedHandler) eAction = pkOptions->eOnFailureAction;
                        else eAction = pkOptions->ExpelFailedHandler(pkUnit, kLocation, pkOptions);
                        if (eAction == ExpelOptions::KILL_ON_FAILURE)
                            GameCore::Unit::Manager::Edit().Kill(pkUnit, true, static_cast<GameCore::PlayerTypes>(-1));
                    }
                }
            }
        }
    }
}

// Linux XP2 RVA 0x2bf0620
void Instance::ExpelFromCity(ExpelOptions* pkOptions) {
    if (!pkOptions || !pkOptions->kExpeller.IsValid()) return;
    if (!pkOptions->ExpelTerrioryCheckHandler) GetExpelCityTerritoryCheckFunction(pkOptions);
    const GameCore::City::Instance* pkCity = GameCore::City::CManager::GetCity(pkOptions->kExpeller);
    if (pkCity) {
        const GameCore::Map::Instance& kMap = GameCore::Map::GetInstance();
        GameCore::Map::CityPlotArray kPlots;
        const GameCore::Player::CityID kCityID = pkCity->GetComponentID();
        kMap.GetCityPlots().GetPurchasedPlots(kCityID, kPlots);
        if (kPlots.size()) {
            for (int iPlotIndex : kPlots) {
                ExpelFromPlot(kMap.GetPlotXY(iPlotIndex), pkOptions);
            }
        }
    }
}

// Linux XP2 RVA 0x2bf0750
void Instance::ExpelFromCity(const GameCore::Player::CityID kCityID,
                             Player::Diplomacy::ExpelReason eReason) {
    ExpelOptions kExpelOptions;
    InitializeToDefault(&kExpelOptions, eReason);
    GetExpelCityTerritoryCheckFunction(&kExpelOptions);
    kExpelOptions.SetExpeller(GameCore::Player::ComponentID(kCityID));
    kExpelOptions.SetFailureAction(ExpelOptions::KILL_ON_FAILURE);
    ExpelFromCity(&kExpelOptions);
}

// Linux XP2 RVA 0x2bef120
Instance::Instance() : m_uiLastReadVersion(0) {}

} // namespace GameCore::Rules::Placement
