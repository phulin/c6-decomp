#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/Civic.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/Improvement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementBuild.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidBuildUnit.parts/Improvement_ValidBuildUnit.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/Technology.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementDefense.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_BuildImprovement.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Reconstruction/inc/Serialization/Functions.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_MODE.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidBuildUnit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ResourceCorporation.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ResourceIndustry.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Utilities_FixedPointBufferVector.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.inl"
#include "Reconstruction/inc/GameCore/Reporting/Functions.hpp"
#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Reconstruction/inc/GameCore/Rules/Players/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Player.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Unit_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.parts/UnitContainer.inl"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/BehaviorTreePriority.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/CivicCosts.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/CivicReferences.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementTerritory.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_MODE.parts/Improvement_MODE.inl"
#include "Reconstruction/src/GameCore/Definition/TechGoalPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/Resource.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/ResourceDistrictValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/TechnologyCosts.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/TechnologyReferences.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitCombatRange.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitSettlement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitEvangelize.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitMaintenance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitPseudoYield.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitProductionTraits.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitAiInfoCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.parts/Yield.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstanceIsPlot.inl"
#include "Reconstruction/src/GameCore/Map/PlotIndex.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstancePlotXY.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.parts/Instance.inl"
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
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.parts/ResourcesAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.parts/Units.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/Shared/Random.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Modifiers.inl"
#include "Reconstruction/src/GameCore/Types/Functions.inl"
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
#include "Reconstruction/src/GameCore/Unit/HeroAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstanceID.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstanceType.inl"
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
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/OStream.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_BlockAllocator.parts/BlockAllocator.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/BufferVector.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/ConstHashTableForwardIterator.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashTable.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashTableForwardIterator.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/FixedBuffer.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/ReligionInCity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.parts/Resources.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/Civic.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/Improvement.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_MODE.parts/Improvement_MODE.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidBuildUnit.parts/Improvement_ValidBuildUnit.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/Resource.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/Technology.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.parts/Yield.auto.inl"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.parts/PlayerIndustry.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.parts/NuclearReactors.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/HashID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/LayeredPlotCoord.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributes.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/BuildingFavor.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/CultureBombTrigger.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/FeatureUnlock.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/GreatWorkObjectTourismModifier.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/OldPromiseData_Do_Not_Use.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/PolicyFavor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/PromiseData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.parts/Resources.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/TourismIntoFavor.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/UnitID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.parts/Units.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Player.inl"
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
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include "Reconstruction/auto/Platform/Job.inl"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.inl"
#include "Reconstruction/auto/Serialization/Functions.inl"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_BuildImprovement.parts/BuildImprovement.auto.inl"

namespace GameCore::Unit::Operations {

static const int CurrentVersion = 1;

// Linux XP2 RVA 0x2d97f20
static const GameCore::Definition::Improvement * GetImprovementReference(GameCore::ImprovementTypes eImprovementType) {
    const GameCore::HashID improvementID(static_cast<unsigned int>(eImprovementType));
    if (improvementID.IsIndex()) {
        return GameCore::Definitions::GetImprovementDefinitions().At(improvementID.ID);
    }
    if (improvementID.IsValid()) {
        return GameCore::Definitions::GetImprovementDefinitions().Find(improvementID.ID);
    }
    return nullptr;
}

// Linux XP2 RVA 0x2d97180
bool BuildImprovement::ClassParameters::Write(Serialization::OStream & saveTo) const {
    saveTo << CurrentVersion;
    saveTo << uiModifiers;
    Serialization::operator<<(saveTo, eImprovementType);
    return true;
}

// Linux XP2 RVA 0x2d971c0
bool BuildImprovement::ClassParameters::Read(Serialization::IStream & loadFrom) {
    int version;
    loadFrom >> version;
    loadFrom >> uiModifiers;
    Serialization::operator>>(loadFrom, eImprovementType);
    return true;
}

// Linux XP2 RVA 0x2d97200
bool BuildImprovement::ClassParameters::Read(const Data::TypedVariantMap & kParameters) {
    if (const auto * improvement = kParameters.FindVariant(0xcbcb6fb5u)) {
        eImprovementType = GameCore::Types::GetIndex(
            static_cast<GameCore::ImprovementTypes>(improvement->GetValue().m_iValue));
    } else {
        eImprovementType = static_cast<GameCore::ImprovementTypes>(-1);
    }
    return true;
}

// Linux XP2 RVA 0x2d97240
bool BuildImprovement::ClassParameters::Write(Data::TypedVariantMap & kParameters) const {
    kParameters.SetVariant(0xcbcb6fb5u, static_cast<unsigned int>(eImprovementType));
    return true;
}

// Linux XP2 RVA 0x2d97260
AutoVariableString BuildImprovement::ClassParameters::toString() const {
    AutoVariableString result;
    result.reserve(0x80u);
    result.sprintf("improvement type: %d (%s), uiModifiers: %u", static_cast<int>(eImprovementType),
        GameCore::Types::GetName(eImprovementType), uiModifiers);
    return result;
}

// Linux XP2 RVA 0x2d985d0
bool BuildImprovement::MakeRequest(ImprovementTypes improvement, Request * pkRequest) {
    const auto *handler = static_cast<const BuildImprovement *>(Manager::Get().GetHandlerFromHash(GetOperationHash()));
    if (handler) {
        pkRequest->eOperation = handler->GetType();
        pkRequest->pkParameters = handler->MakeParameters();
        handler->SetAsRequestImprovementType(pkRequest, improvement);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2d972f0
bool BuildImprovement::CanStart(const Unit::Instance * pkUnit, const Operation & kRequest,
    const Map::Plot::Instance * pkPlot, bool bIsExclusionTest, ResultsType * pkResults) const {
    if (pkUnit->GetBuildCharges() <= 0) return false;
    if (!pkUnit->CanMove()) return false;

    bool bCanWorkFallout = true;
    if (GameCore::Game::Fallout::Manager::GetInstance().HasFallout(pkPlot->GetIndex())) {
        bCanWorkFallout = GameCore::Rules::Players::Get().IsAllowedToWorkFallout(
            pkPlot->GetOwner(), pkPlot->GetIndex());
    }
    if (!bCanWorkFallout) return false;
    if (bIsExclusionTest) return true;

    GameCore::ImprovementTypes eImprovement = kRequest.pkParameters
        ? static_cast<const ClassParameters *>(kRequest.pkParameters.get())->eImprovementType
        : static_cast<GameCore::ImprovementTypes>(-1);
    const GameCore::Definition::ImprovementReference pkImprovement =
        eImprovement != static_cast<GameCore::ImprovementTypes>(-1) ? GetImprovementReference(eImprovement) : nullptr;
    if (pkImprovement) {
        if (pkResults) {
            const GameCore::Map::Improvement::Yields & mapYields = GameCore::Context::Globals::GetMap()->GetImprovementYields();
            const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> & yieldDefinitions =
                GameCore::Definitions::GetYieldDefinitions();
            for (const auto & yieldDefinition : yieldDefinitions) {
                GameCore::YieldTypes eLoopYield = static_cast<GameCore::YieldTypes>(yieldDefinition->GetCollectionIndex());
                Map::Improvement::Yields::YieldContributionsList contributions;
                int iYieldAmount = mapYields.GetYieldFrom(eImprovement, eLoopYield, pkPlot, &contributions);
                if (iYieldAmount > 0) {
                    auto szString = Localization::Lookup("LOC_OPERATION_BUILD_IMPROVEMENT_YIELDS");
                    szString << iYieldAmount;
                    szString << yieldDefinition->GetIconString();
                    szString << yieldDefinition->GetName();
                    GameCore::Reporting::AddString(*pkResults, 0xa3540d8du, szString);
                }
            }

            const GameCore::YieldTypes eYieldFromAppeal = pkImprovement->GetYieldFromAppealReference()
                ? static_cast<GameCore::YieldTypes>(pkImprovement->GetYieldFromAppealReference()->GetCollectionIndex())
                : static_cast<GameCore::YieldTypes>(-1);
            if (eYieldFromAppeal != static_cast<GameCore::YieldTypes>(-1)) {
                const int iAppeal = pkPlot->GetAppeal();
                int iYieldFromAppeal = (GameCore::FixedPoint(iAppeal) *
                    GameCore::FixedPoint(pkImprovement->GetYieldFromAppealPercent()) /
                    GameCore::FixedPoint(100)).AsInt();
                if (iYieldFromAppeal > 0) {
                    const GameCore::Definition::Yield * const pkYieldDefinition =
                        GameCore::Definitions::GetYieldDefinitions().At(static_cast<unsigned int>(eYieldFromAppeal));
                    if (pkYieldDefinition) {
                        auto szString = Localization::Lookup("LOC_OPERATION_BUILD_IMPROVEMENT_YIELD_FROM_APPEAL");
                        szString << iYieldFromAppeal;
                        szString << pkYieldDefinition->GetIconString();
                        szString << pkYieldDefinition->GetName();
                        GameCore::Reporting::AddString(*pkResults, 0xa3540d8du, szString);
                    }
                }
            }

            int iHousing = pkImprovement->GetHousing();
            if (iHousing > 0) {
                auto szString = Localization::Lookup("LOC_OPERATION_BUILD_IMPROVEMENT_HOUSING");
                if (pkImprovement->GetTilesRequired() > 0) {
                    szString << (static_cast<float>(iHousing) / static_cast<float>(pkImprovement->GetTilesRequired()));
                } else {
                    szString << iHousing;
                }
                GameCore::Reporting::AddString(*pkResults, 0xa3540d8du, szString);
            }

            int iDefenseModifier = pkImprovement->GetDefenseModifier();
            if (iDefenseModifier > 0) {
                auto szString = Localization::Lookup("LOC_OPERATION_BUILD_IMPROVEMENT_GRANT_DEFENSE");
                szString << iDefenseModifier;
                GameCore::Reporting::AddString(*pkResults, 0xa3540d8du, szString);
            }

            if (pkImprovement->GetGrantFortification()) {
                auto szString = Localization::Lookup("LOC_OPERATION_BUILD_IMPROVEMENT_GRANT_FORTIFICATION");
                szString << iDefenseModifier;
                GameCore::Reporting::AddString(*pkResults, 0xa3540d8du, szString);
            }

            if (pkImprovement->GetAirSlots() > 0) {
                auto szString = Localization::Lookup("LOC_OPERATION_BUILD_IMPROVEMENT_AIR_BASE");
                szString << pkImprovement->GetAirSlots();
                GameCore::Reporting::AddString(*pkResults, 0xa3540d8du, szString);
            }

            const GameCore::Definition::Improvement_MODECollection & improvementModeCollection =
                GameCore::Definitions::GetImprovement_MODEDefinitions();
            const GameCore::Definition::Improvement_MODEReference & improvementModeDef =
                improvementModeCollection.Find(pkImprovement->GetTypeHash());
            if (improvementModeDef) {
                if (improvementModeDef->IsIndustry()) {
                    const GameCore::ResourceTypes plotResource = pkPlot->GetResourceType();
                    const GameCore::Definition::Resource * const plotResourceDef =
                        GameCore::Definitions::GetResourceDefinitions().At(static_cast<unsigned int>(plotResource));
                    if (plotResourceDef) {
                        const GameCore::Definition::ResourceIndustry * const kResourceIndustry =
                            GameCore::Definitions::GetResourceIndustryDefinitions().Find(plotResourceDef->GetTypeHash());
                        if (kResourceIndustry) {
                            auto szString = Localization::Lookup(kResourceIndustry->GetResourceEffectTExt());
                            GameCore::Reporting::AddString(*pkResults, 0xa3540d8du, szString);
                        }
                    }
                }
                if (improvementModeDef->IsCorporation()) {
                    const GameCore::ResourceTypes plotResource = pkPlot->GetResourceType();
                    const GameCore::Definition::Resource * const plotResourceDef =
                        GameCore::Definitions::GetResourceDefinitions().At(static_cast<unsigned int>(plotResource));
                    if (plotResourceDef) {
                        const GameCore::Definition::ResourceCorporation * const kResourceCorporation =
                            GameCore::Definitions::GetResourceCorporationDefinitions().Find(plotResourceDef->GetTypeHash());
                        if (kResourceCorporation) {
                            auto szString = Localization::Lookup(kResourceCorporation->GetResourceEffectTExt());
                            GameCore::Reporting::AddString(*pkResults, 0xa3540d8du, szString);
                        }
                    }
                }
            }
        }

        const GameCore::Definition::Technology * const preReqTech = pkImprovement->GetPrereqTechReference();
        if (preReqTech) {
            GameCore::Player::Instance & kPlayer = GameCore::Context::Globals::GetPlayer(pkUnit->GetOwner());
            const GameCore::TechTypes eTech = static_cast<GameCore::TechTypes>(preReqTech->GetCollectionIndex());
            if (!kPlayer.GetTechs().HasTech(eTech)) {
                if (pkResults) {
                    auto szString = Localization::Lookup("LOC_HUD_UNIT_ACTION_REQUIRES_TECH");
                    szString << GameCore::Definitions::GetTechnologyDefinitions().At(
                        static_cast<unsigned int>(eTech))->GetName();
                    GameCore::Reporting::AddString(*pkResults, 0x87150719u, szString);
                }
                return false;
            }
        }

        const GameCore::Definition::Civic * const preReqCivic = pkImprovement->GetPrereqCivicReference();
        if (preReqCivic) {
            GameCore::Player::Instance & kPlayer = GameCore::Context::Globals::GetPlayer(pkUnit->GetOwner());
            const GameCore::CivicTypes eCivic = static_cast<GameCore::CivicTypes>(preReqCivic->GetCollectionIndex());
            if (!kPlayer.GetCulture().HasCivic(eCivic)) {
                if (pkResults) {
                    auto szString = Localization::Lookup("LOC_HUD_UNIT_ACTION_REQUIRES_CIVIC");
                    szString << GameCore::Definitions::GetCivicDefinitions().At(
                        static_cast<unsigned int>(eCivic))->GetName();
                    GameCore::Reporting::AddString(*pkResults, 0x87150719u, szString);
                }
                return false;
            }
        }

        if (pkUnit->IsGreatPerson()) {
            if (pkUnit->GetGreatPerson().HasUsedActionCharges()) {
                if (pkResults) {
                    auto szString = Localization::Lookup("LOC_HUD_UNIT_ACTION_REQUIRES_NO_GREAT_PERSON_ACTIVATION");
                    GameCore::Reporting::AddString(*pkResults, 0x87150719u, szString);
                }
                return false;
            }
            if (pkResults) {
                auto szString = Localization::Lookup("LOC_HUD_UNIT_ACTION_GREAT_PERSON_WILL_RETIRE");
                GameCore::Reporting::AddString(*pkResults, 0xa3540d8du, szString);
            }
        }

        const GameCore::Definition::Improvement_MODE * const pkImprovementMode =
            GameCore::Definitions::GetImprovement_MODEDefinitions().Find(pkImprovement->GetTypeHash());
        if (pkImprovementMode) {
            const GameCore::PlayerTypes ePlayer = pkUnit->GetOwner();
            if (GameCore::Game::Economic::Manager::Edit().IsAllowedToUse(ePlayer)) {
                if (pkImprovementMode->IsIndustry()) {
                    if (!GameCore::Game::Economic::Manager::Edit().CanCreateIndustryAt(
                        ePlayer, eImprovement, pkPlot, pkResults)) return false;
                } else if (pkImprovementMode->IsCorporation() && !GameCore::Game::Economic::Manager::Edit().CanFoundCorporationAt(
                    ePlayer, eImprovement, pkPlot, pkResults)) {
                    GameCore::ImprovementTypes ePlotImprovement = pkPlot->GetImprovementType();
                    bool bPlotHasIndustry = false;
                    if (ePlotImprovement != static_cast<GameCore::ImprovementTypes>(-1)) {
                        const GameCore::Definition::Improvement * const plotImprovementInfo =
                            GameCore::Definitions::GetImprovementDefinitions().At(static_cast<unsigned int>(ePlotImprovement));
                        (void)plotImprovementInfo;
                        const GameCore::Definition::Improvement_MODE * const plotImprovementMODE =
                            GameCore::Definitions::GetImprovement_MODEDefinitions().Find(pkImprovement->GetTypeHash());
                        if (plotImprovementMODE && plotImprovementMODE->IsIndustry()) {
                            bPlotHasIndustry = true;
                        }
                    }
                    if (pkResults && !bPlotHasIndustry) {
                        auto szString = Localization::Lookup("LOC_HUD_UNIT_ACTION_CORPORATION_INVALID_NEED_INDUSTRY_TILE");
                        GameCore::Reporting::AddString(*pkResults, 0x87150719u, szString);
                    }
                    return false;
                }
            }
        }

        const GameCore::Map::Improvement::Builder & kBuilder =
            GameCore::Context::Globals::GetMap()->GetImprovementBuilder();
        const GameCore::Definition::Improvement_ValidBuildUnitReferenceCollection & kValidBuildUnits =
            pkImprovement->GetValidBuildUnits();
        bool bUnitCanBuild = false;
        for (const auto & pValidUnit : kValidBuildUnits) {
            if (pValidUnit->GetUnitReference()->GetUnitTypeHash() ==
                pkUnit->GetDefinition()->GetTypeHash()) {
                bUnitCanBuild = true;
            }
        }
        const GameCore::ImprovementTypes eImprovement = static_cast<GameCore::ImprovementTypes>(
            pkImprovement->GetCollectionIndex());
        if (!bUnitCanBuild || !kBuilder.CanHaveImprovement(pkPlot, eImprovement, pkUnit->GetOwner(), false)) {
            return false;
        }
        return true;
    } else if (pkResults) {
        const GameCore::PlayerTypes ePlayer = pkUnit->GetOwner();
        const Map::Plot::Instance * pkWhere = pkPlot;
        if (!pkWhere) pkWhere = pkUnit->GetPlot();
        eastl::fixed_vector<int, 64, true, eastl::allocator> aCanBuildList;
        if (pkWhere) {
            const GameCore::Definition::ImprovementCollection & kImprovementDefinitions =
                GameCore::Definitions::GetImprovementDefinitions();
            for (auto itr = kImprovementDefinitions.begin(); itr != kImprovementDefinitions.end(); ++itr) {
                const GameCore::Definition::Technology * const preReqTech = (*itr)->GetPrereqTechReference();
                if (preReqTech) {
                    GameCore::Player::Instance & kPlayer = GameCore::Context::Globals::GetPlayer(pkUnit->GetOwner());
                    const GameCore::TechTypes eTech = static_cast<GameCore::TechTypes>(preReqTech->GetCollectionIndex());
                    if (!kPlayer.GetTechs().HasTech(eTech)) continue;
                }
                const GameCore::Definition::Civic * const preReqCivic = (*itr)->GetPrereqCivicReference();
                if (preReqCivic) {
                    GameCore::Player::Instance & kPlayer = GameCore::Context::Globals::GetPlayer(pkUnit->GetOwner());
                    const GameCore::CivicTypes eCivic = static_cast<GameCore::CivicTypes>(preReqCivic->GetCollectionIndex());
                    if (!kPlayer.GetCulture().HasCivic(eCivic)) continue;
                }

                const GameCore::Definition::Improvement_ValidBuildUnitReferenceCollection & kValidBuildUnits =
                    (*itr)->GetValidBuildUnits();
                bool bUnitCanBuild = false;
                for (const auto & pValidUnit : kValidBuildUnits) {
                    if (pValidUnit->GetUnitReference()->GetUnitTypeHash() ==
                        pkUnit->GetDefinition()->GetTypeHash()) {
                        bUnitCanBuild = true;
                    }
                }
                const GameCore::ImprovementTypes eImprovement = static_cast<GameCore::ImprovementTypes>(
                    (*itr)->GetCollectionIndex());
                if (bUnitCanBuild && Map::Improvement::Builder::CanBuildImprovement(
                    eImprovement, ePlayer, pkUnit->GetType(), false)) {
                    aCanBuildList.base_type::push_back(static_cast<int>(eImprovement));
                }
            }
        }

        GameCore::ImprovementTypes eBestValidImprovement = GetBestValidImprovement(pkPlot, pkUnit, ePlayer);
        pkResults->SetVariant(0x85339de1u, &aCanBuildList.front(), static_cast<unsigned int>(aCanBuildList.size()));
        pkResults->SetVariant(0xab9bf27cu, static_cast<unsigned int>(eBestValidImprovement));
        return aCanBuildList.size() != 0;
    }
    return false;
}

// Linux XP2 RVA 0x2d97f80
GameCore::ImprovementTypes BuildImprovement::GetBestValidImprovement(const Map::Plot::Instance * pkPlot,
    const Unit::Instance * pkUnit, GameCore::PlayerTypes ePlayer) {
    if (pkPlot && pkPlot->GetImprovementType() == static_cast<GameCore::ImprovementTypes>(-1)) {
        if (pkPlot->GetCityAttributes().GetDistrictType() == static_cast<GameCore::DistrictTypes>(-1)) {
            const GameCore::City::Instance * const & city = GameCore::City::CManager::GetCity(
                pkPlot->GetCityAttributes().GetOwningCity());
            if (!city) return static_cast<GameCore::ImprovementTypes>(-1);
            if (city->HasCityBuildAI()) {
                const GameCore::AI::CityBuild & cityAi = city->GetCityBuildAI();
                const GameCore::ImprovementTypes bestImprovement =
                    cityAi.GetBestImprovementFor(pkPlot->GetLocation(), pkUnit, true);
                if (bestImprovement != static_cast<GameCore::ImprovementTypes>(-1)) return bestImprovement;
            }

            const GameCore::Map::Improvement::Builder & kBuilder =
                GameCore::Context::Globals::GetMap()->GetImprovementBuilder();
            const int iImprovementCount = static_cast<int>(
                GameCore::Definitions::GetImprovementDefinitions().GetCount());
            for (int iI = 0; iI < iImprovementCount; ++iI) {
                const GameCore::Definition::ImprovementReference pkImprovement =
                    GameCore::Definitions::GetImprovementDefinitions().At(static_cast<unsigned int>(iI));
                if (pkImprovement->IsBuildable() && kBuilder.CanHaveImprovement(pkPlot,
                    static_cast<GameCore::ImprovementTypes>(pkImprovement->GetCollectionIndex()), ePlayer, false)) {
                    return static_cast<GameCore::ImprovementTypes>(pkImprovement->GetCollectionIndex());
                }
            }
        }
    }
    return static_cast<GameCore::ImprovementTypes>(-1);
}

// Linux XP2 RVA 0x2d980d0
void BuildImprovement::Start(Unit::Instance * pkUnit, const Node & kNode, StartData & kCallerData) {
    if (GameCore::Context::Globals::ObserverCanSeePlayer(pkUnit->GetOwner())) {
        GameCore::Reporting::Event::Send(0xb6b48d9cu,
            pkUnit->GetX(), pkUnit->GetY());
    }

    GameCore::Player::Instance & kPlayer = GameCore::Context::Globals::GetPlayer(pkUnit->GetOwner());
    const auto * parameters = static_cast<const ClassParameters *>(kNode.pkParameters.get());
    const GameCore::Definition::ImprovementReference pkImprovement =
        GetImprovementReference(parameters->eImprovementType);
    if (pkImprovement) {
        GameCore::ImprovementTypes eImprovement =
            static_cast<GameCore::ImprovementTypes>(pkImprovement->GetCollectionIndex());
        GameCore::Map::Improvement::Builder & kBuilder = GameCore::Context::Globals::EditMap()->GetImprovementBuilder();
        kBuilder.SetImprovementType(GameCore::Context::Globals::EditMap()->EditPlot(pkUnit->GetLocation()), eImprovement,
            pkUnit->GetOwner(), static_cast<GameCore::DirectionTypes>(-1), false);

        bool bCaptureOwned;
        if (kPlayer.GetCulture().IsCultureBombTrigger(eImprovement, &bCaptureOwned)) {
            GameCore::Rules::Economic::Get().DoCultureBombAt(pkUnit->GetLocation(), bCaptureOwned);
        }

        GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type(0x3d4006f2u, GetHash()),
            pkUnit->GetComponentID(), static_cast<int>(eImprovement));

        const bool bVisible = GameCore::Context::Globals::GetLocalPlayerVisibility().IsVisible(pkUnit);
        if (bVisible) {
            GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type(0x981a9186u, 0xe74dc69du),
                pkUnit->GetComponentID());
        }

        const GameCore::Player::Resources & kPlayerResources = kPlayer.GetResources();
        GameCore::ResourceTypes eResource = pkUnit->GetPlot()->GetResourceType();
        kPlayerResources.GetVisibleResource(eResource);
        if (pkImprovement->GetGrantFortification() > 0) {
            const GameCore::Map::Instance * pkMap = GameCore::Context::Globals::GetMap();
            const GameCore::PlotCoord & kLocation = pkUnit->GetLocation();
            const GameCore::Map::ComponentIDFixedVector & kPlotUnits = pkMap->GetUnits().GetUnits(kLocation, 0u);
            for (GameCore::Map::ComponentIDFixedVector::const_iterator itr = kPlotUnits.begin();
                itr != kPlotUnits.end(); ++itr) {
                GameCore::Unit::Instance * pkOtherUnit = GameCore::Unit::CManager::EditUnit(*itr);
                pkOtherUnit->SetFortifyTurns(pkImprovement->GetGrantFortification());
                GameCore::Reporting::Event::Send(0xf90fc0ebu,
                    pkOtherUnit->GetComponentID());
            }
        }

        const GameCore::Map::Instance * pkMap = GameCore::Context::Globals::GetMap();
        const GameCore::PlotCoord & kLocation = pkUnit->GetLocation();
        const GameCore::Map::Plot::Instance * pkPlot = pkMap->GetPlot(kLocation);
        if (pkPlot) {
            GameCore::City::Instance * pCity = GameCore::City::CManager::EditCity(
                pkPlot->GetCityAttributes().GetOwningCity());
            if (pCity) {
                pCity->EditCitizens().ReallocateCitizens();
                GameCore::Reporting::Event::Send(0xe808a01eu,
                    pCity->GetComponentID());
            }
        }

        const GameCore::Definition::Improvement_ValidBuildUnitReferenceCollection & kValidBuildUnits =
            pkImprovement->GetValidBuildUnits();
        bool bUnitCanBuildFree = false;
        for (const auto & pValidUnit : kValidBuildUnits) {
            if (pValidUnit->GetUnitReference()->GetUnitTypeHash() == pkUnit->GetDefinition()->GetTypeHash()) {
                bUnitCanBuildFree = !pValidUnit->IsConsumesCharge();
                break;
            }
        }
        if (!bUnitCanBuildFree) pkUnit->ChangeBuildCharges(-1);

        if (pkUnit->GetBuildCharges() > 0) {
            pkUnit->FinishMoves();
        } else if (pkUnit->IsEmbarked() || !pkUnit->IsCombat()) {
            GameCore::Reporting::Event::Send(0xc1300ee7u,
                pkUnit->GetComponentID(), 0);
            kPlayer.EditUnits().DelayedDestroy(pkUnit);
        } else {
            pkUnit->FinishMoves();
        }
        kCallerData.bAction = true;
    }
    kCallerData.bDelete = true;
}

// Linux XP2 RVA 0x2d970e0
void BuildImprovement::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2d97110
BuildImprovement * BuildImprovement::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_BuildImprovement.cpp",
        53, 51, 0) BuildImprovement();
}

// Linux XP2 RVA 0x2d97150
UnitOperationTypes BuildImprovement::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2d972c0
BuildImprovement::BuildImprovement() {
    m_uiOperationTypeHash = GetOperationHash();
}

// Linux XP2 RVA 0x2d98540
void BuildImprovement::SetAsRequestImprovementType(Request * pkOperationRequest, ImprovementTypes improvement) const {
    if (!pkOperationRequest) return;
    if (!pkOperationRequest->pkParameters) pkOperationRequest->pkParameters = MakeParameters();
    EditParameters(pkOperationRequest->pkParameters.get())->eImprovementType = improvement;
}

// Linux XP2 RVA 0x2d98690
SharedParameters::InstanceRef BuildImprovement::MakeParameters() const {
    return SharedParameters::InstanceRef(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_BuildImprovement.cpp",
        686, 51, 0) ClassParameters());
}

} // namespace GameCore::Unit::Operations
