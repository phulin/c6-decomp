#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementBuild.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidBuildUnit.parts/Improvement_ValidBuildUnit.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/ClearPlots.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/BehaviorTreePriority.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidBuildUnit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BoostSupport.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Homeland.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/OperationEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.parts/BehaviorTree.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/BlackboardData.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/BlackboardVector.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/SharedData.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.parts/CollectionIndexData.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Reconstruction/src/GameCore/Definition/DefinitionCollectionWithTypeIndexIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementDefense.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementTypeHash.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.parts/Functions.inl"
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
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/FeatureAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/LandmassAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/RiverAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/ImprovementOwner.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/TerrainAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/UnitCount.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/RouteType.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.parts/UnitContainer.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.parts/ResourcesAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.parts/Units.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Modifiers.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_BlockAllocator.parts/BlockAllocator.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.parts/BehaviorTree.auto.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/Building.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/District.auto.inl"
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
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.inl"
#include "Reconstruction/auto/GameCore/Map/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributes.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.parts/Resources.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.parts/Units.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.inl"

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

#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitPlanning_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_HarvestResource.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_RemoveFeature.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_RemoveImprovement.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitPlanning_Manager.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.inl"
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
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstanceType.inl"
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
#include "CivTech/Libs/Serialization/Common/StreamOperators/Stream_TypesContainers.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitPlanning_Manager.parts/Instance.auto.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/SightModifiers.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.inl"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26df560
ACTION_STATE ClearPlotNode::Update(NodeData& data, const Player::Instance& owner, BehaviorTree& tree) {
    auto& myData = data.ClearPlot;
    const auto* goal = myData.PlotToClear.Get();
    myData.ChosenBuilder = static_cast<GameCore::IDType>(-1);

    GameCore::IdList myUnits;
    if (!myData.BuilderUnit.Get()) {
        owner.GetAiControlManager().GetMyUnits(tree.GetControlId(), myUnits);
    } else {
        const auto* idList = myData.BuilderUnit.Get();
        for (auto it = idList->begin(); it != idList->end(); ++it)
            myUnits.push_back(it->Item);
    }

    bool hasBuilderOnWay = false;
    for (GameCore::IdList::const_iterator it = myUnits.begin(); it != myUnits.end(); ++it) {
        auto* unit = owner.GetUnits().Find(*it);
        if (unit && !unit->IsDelayedDeath() && unit->GetBuildCharges() > 0) {
            if (!goal || unit->GetLocation() == *goal ||
                (unit->GetAiPlanner() && unit->GetAiPlanner()->CanReach(*goal, 1, true, 0, nullptr))) {
                myData.ChosenBuilder = unit->GetID();
                return ACTION_STATE::BT_SUCCESS;
            } else if (unit->GetAiPlanner() && unit->GetAiPlanner()->CanReach(*goal, 1, false, 0, nullptr)) {
                hasBuilderOnWay = true;
            }
        }
    }

    if (hasBuilderOnWay) return ACTION_STATE::BT_RUNNING;
    return ACTION_STATE::BT_FAILURE;
}

// Linux XP2 RVA 0x26df7d0
void ClearPlotNode::Execute(NodeData& data, BehaviorTree&, Manager&, Player::Instance& player) {
    auto& myData = data.ClearPlot;
    auto* unit = player.GetUnits().Find(myData.ChosenBuilder);
    const bool isHuman = player.IsHuman();
    if (isHuman || !unit) return;
    if (unit->IsDelayedDeath()) return;

    if (static_cast<int>(unit->GetPlot()->GetImprovementType()) != -1) {
        auto& operations = Unit::Operations::Manager::Edit();
        operations.Add(unit, Unit::Operations::RemoveImprovement::MakeRequest(), Unit::Operations::USE_REQUEST);
    } else if (myData.ResourceHarvesting.Get() && *myData.ResourceHarvesting.Get()) {
        auto& operations = Unit::Operations::Manager::Edit();
        operations.Add(unit, Unit::Operations::HarvestResource::MakeRequest(), Unit::Operations::USE_REQUEST);
    } else {
        auto& operations = Unit::Operations::Manager::Edit();
        operations.Add(unit, Unit::Operations::RemoveFeature::MakeRequest(), Unit::Operations::USE_REQUEST);
    }

    if (myData.ReleaseWhenDone.Get() && *myData.ReleaseWhenDone.Get())
        unit->SetAiController(static_cast<GameCore::IDType>(-1));
}

} // namespace GameCore::AI::BehaviorTree

#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Handle.inl"

#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Factory.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Contracts.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BoostSupport.parts/BoostSupport.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Contract.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAiCongressSupport.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAiUnitEfficiency.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAiProjectModifiers.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAi.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Utilities_ListManagement.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/AiTypes.parts/TriggeredTreeInfo.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/Shared/Random.inl"
#include "Reconstruction/src/MSVC2012.inl"
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.inl"
#include "CivTech/Libs/Types/Types_BitField.parts/DynamicBitField.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.parts/CitySiteEvaluation.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Contract.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Handle.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/EspionageManager.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAi.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/MayhemTracker.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/ReligiousManager.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitProduction.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.auto.inl"
#include "Reconstruction/auto/Platform/Job.inl"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.inl"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26df930
ACTION_STATE PurchasePlotNode::Update(
    NodeData & data,
    const GameCore::Player::Instance & owner,
    BehaviorTree & currentTree) {
    PurchasePlotData & myData = data.PurchasePlot;
    myData.MakeContract = false;

    if (!myData.Position.Get()) return ACTION_STATE::BT_ERROR;
    const bool hasValidPosition = myData.Position.Get()->IsValid();
    ACTION_STATE result = ACTION_STATE::BT_SUCCESS;
    if (!hasValidPosition) return result;

    if (myData.PlotContract && currentTree.GetContract(myData.PlotContract) != nullptr) return ACTION_STATE::BT_RUNNING;

    const GameCore::Map::Instance * const map = GameCore::Context::Globals::GetMap();
    const GameCore::Map::Plot::Instance * const plot = map->GetPlot(*myData.Position.Get());
    const GameCore::PlayerTypes plotOwner = plot->GetOwner();
    const GameCore::PlayerTypes ownerId = owner.GetID();
    result = ACTION_STATE::BT_SUCCESS;
    if (plotOwner == ownerId) return result;
    result = ACTION_STATE::BT_FAILURE;
    if (plotOwner == static_cast<GameCore::PlayerTypes>(-1)) {
        myData.MakeContract = true;
        result = ACTION_STATE::BT_RUNNING;
        return result;
    }
    return result;
}

// Linux XP2 RVA 0x26dfb70
void PurchasePlotNode::Execute(
    NodeData & data,
    BehaviorTree & currentTree,
    Manager &,
    GameCore::Player::Instance & player) {
    if (player.IsHuman()) return;

    PurchasePlotData & myData = data.PurchasePlot;
    if (!myData.MakeContract) return;
    if (currentTree.GetContract(myData.PlotContract).As<GameCore::AI::Control::PurchasePlotContract>()) return;

    GameCore::AI::Control::Handle contract =
        GameCore::Context::Globals::GetGame()->GetGlobalAi().GetControlFactory().CreateContract(
            GameCore::AI::Control::ContractType::PurchasePlot);
    GameCore::AI::Control::PurchasePlotContract * plotContract =
        contract.As<GameCore::AI::Control::PurchasePlotContract>();
    if (!plotContract) return;

    const GameCore::AI::Control::ControlPriority priority = currentTree.GetRequestPriority();
    contract = plotContract->Initialize(
        *myData.Position.Get(),
        player.GetID(),
        currentTree.GetControlId(),
        static_cast<int>(priority));
    myData.ContractOwner = player.GetID();
    player.GetAiControlManager().SubmitContract(contract);
    currentTree.ManageContract(contract);
    myData.PlotContract = contract->GetId();
    if (myData.Contract.Get()) *myData.Contract.Get() = static_cast<int>(contract->GetId());
}

} // namespace GameCore::AI::BehaviorTree

#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/NodeDataStructs.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Trade.parts/City.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.parts/CityBuild.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.parts/CityEvaluationJob.auto.inl"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26dfd20
ACTION_STATE ReservePlotNode::Update(NodeData& data, ACTION_STATE, bool,
                                    const Player::Instance& owner, BehaviorTree& currentTree) {
    auto& myData = data.ReservePlot;
    if (owner.IsHuman())
        return ACTION_STATE::BT_SUCCESS;

    uint tag = myData.ReservationTag.Get()
        ? Utilities::MakeHash(myData.ReservationTag.Get()->c_str()) : 0;
    int value = myData.ReservationValue.Get() ? *myData.ReservationValue.Get() : 0;

    if (myData.CityId != 0 && myData.CityId != UINT32_MAX && myData.ReservedLoc >= 0) {
        auto* pCity = owner.GetCities().Find(myData.CityId);
        if (!pCity)
            return ACTION_STATE::BT_FAILURE;
        auto& ai = pCity->EditCityBuildAI();
        ai.ReleaseReservation(myData.ReservedLoc, currentTree.GetControlId());
    }

    if (!myData.PlotToCheck.Get() || !myData.PlotToCheck.Get()->IsValid())
        return ACTION_STATE::BT_SUCCESS;

    const auto* plot = Context::Globals::GetMap()->GetPlot(*myData.PlotToCheck.Get());
    if (!plot)
        return ACTION_STATE::BT_FAILURE;

    if (myData.ActualCity.Get() && owner.GetCities().Find(*myData.ActualCity.Get())) {
        myData.CityId = *myData.ActualCity.Get();
    } else {
        IdList cityList;
        owner.GetAiControlManager().GetMyCities(currentTree.GetControlId(), cityList);
        if (cityList.size() == 0) {
            uint plotCity = plot->GetCityAttributes().GetOwningCity().GetID();
            if (plotCity == UINT32_MAX)
                return ACTION_STATE::BT_FAILURE;
            myData.CityId = plotCity;
        } else {
            myData.CityId = cityList.at(0);
        }
    }

    if (plot->GetCityAttributes().GetOwningCity().GetOwner() != owner.GetID())
        return ACTION_STATE::BT_ERROR;

    if (!owner.IsHuman()) {
        auto* pCity = owner.GetCities().Find(myData.CityId);
        if (pCity) {
            auto& ai = pCity->EditCityBuildAI();
            myData.ReservedLoc = ai.TryReservePlot(
                plot->GetLocation(), currentTree.GetControlId(), FixedPoint(value), tag);
            if (myData.ReservedLoc >= 0)
                return ACTION_STATE::BT_SUCCESS;
        }
    }
    return ACTION_STATE::BT_FAILURE;
}

} // namespace GameCore::AI::BehaviorTree

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NodeDefinition.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAiInfo.h"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26df4b0
const char* CheckPlotNode::Log(const NodeData& data, ACTION_STATE, const BehaviorTree&, ::String::Basic& output) {
    const auto& myData = data.CheckPlot;
    output = "";
    if (myData.PlotToCheck.Get()) {
        output.Format("Plot %d %d: %s", myData.PlotToCheck.Get()->x, myData.PlotToCheck.Get()->y,
                      myData.BlockingFeature != FeatureTypes::NO_FEATURE
                          ? Definitions::GetFeatureDefinitions().At(uint(myData.BlockingFeature))->GetFeatureType()
                          : "Clear");
    } else {
        output = "Error: No plot to check";
    }
    return output.c_str();
}

// Linux XP2 RVA 0x26df790
const char* ClearPlotNode::Log(const NodeData& data, ACTION_STATE, const BehaviorTree&, ::String::Basic& output) {
    output = "";
    output.Format("Clearing with %d", data.ClearPlot.ChosenBuilder);
    return output.c_str();
}

// Linux XP2 RVA 0x26dfa20
const char* PurchasePlotNode::Log(const NodeData& data, ACTION_STATE result, const BehaviorTree& currentTree, ::String::Basic& output) {
    const auto& myData = data.PurchasePlot;
    if (result == ACTION_STATE::BT_ERROR || result == ACTION_STATE::BT_DEFERRED) return "";
    const Control::PurchasePlotContract* contract =
        currentTree.GetContract(myData.PlotContract).As<Control::PurchasePlotContract>();
    if (!contract) return "Not Buying anything";
    Context::Globals::GetPlayer(myData.ContractOwner);
    const auto* position = myData.Position.Get();
    output.Format("Purchase %d %d: ", position->x, position->y);
    switch (contract->GetProgress()) {
        case Control::Contract::ContractProgress::CP_SUBMITTED: output += "Submitted"; break;
        case Control::Contract::ContractProgress::CP_ACCEPTED: output += "Accepted"; break;
        case Control::Contract::ContractProgress::CP_IN_PROGRESS: output += "Building"; break;
        case Control::Contract::ContractProgress::CP_COMPLETED: output += "Done"; break;
        default: output += "Unknown Status"; break;
    }
    ::String::Basic text;
    text.Format(" on #%d", contract->GetId());
    output += text;
    return output.c_str();
}

// Linux XP2 RVA 0x26e0020
const char* ReservePlotNode::Log(const NodeData& data, ACTION_STATE result, const BehaviorTree&, ::String::Basic& output) {
    const auto& myData = data.ReservePlot;
    output = "";
    if (myData.PlotToCheck.Get()) {
        const int x = myData.PlotToCheck.Get()->x;
        const int y = myData.PlotToCheck.Get()->y;
        if (result == ACTION_STATE::BT_FAILURE)
            output.Format("Failed to reserve %d %d", x, y);
        else
            output.Format("Reserving plot %d %d", x, y);
    } else {
        output = "Error: No plot to reserve";
    }
    return output.c_str();
}

// Linux XP2 RVA 0x26e00b0
void ReservePlotNode::Execute(GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::BehaviorTree &, GameCore::AI::BehaviorTree::Manager &, GameCore::Player::Instance &) {
}

} // namespace GameCore::AI::BehaviorTree
