#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/SharedData.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BtRunBehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.parts/BehaviorTree.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.parts/CollectionIndexData.inl"
#include "Reconstruction/src/GameCore/Definition/DefinitionCollectionWithTypeIndexIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/OStream.inl"
#include "Reconstruction/src/String/Base.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/Buffer.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.parts/BehaviorTree.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.h"
#include "CivTech/Libs/Serialization/Common/StreamOperators/Stream_TypesContainers.h"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Reconstruction/auto/Serialization/IStream.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Formation.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Request.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Handle.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Trade.parts/City.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingTraits.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingPlacement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingProduction.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingDefense.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingMaintenance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingExclusions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingGrantFortification.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/Building.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingRegionalRange.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/CivicCosts.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/Civic.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/CivicReferences.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/District.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictPlacement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictOnePerCity.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictTravel.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictHolyCity.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictCapture.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/Improvement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementTerritory.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementBuild.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementDefense.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/TechnologyCosts.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/TechnologyReferences.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/Technology.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitCombatRange.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitSettlement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitMeleeStrength.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitEvangelize.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitMaintenance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitPseudoYield.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitProductionTraits.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitAiInfoCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.parts/Instance.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/UrbanDefenses.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/CitiesOwner.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.inl"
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
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/ConstHashTableForwardIterator.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashTable.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashTableForwardIterator.inl"
#include "CivTech/Libs/Types/Types_Array.parts/StaticArray.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.parts/CityBuild.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.parts/CityEvaluationJob.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Handle.auto.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/Building.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/Civic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/District.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/Improvement.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/Technology.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.auto.inl"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.parts/Units.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/AttackRangeModifiers.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/CombatModifiers.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_BaseHandler.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Request.parts/Command.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Request.parts/Request.auto.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/SightModifiers.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.inl"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include "Reconstruction/auto/Platform/Job.inl"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.inl"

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
