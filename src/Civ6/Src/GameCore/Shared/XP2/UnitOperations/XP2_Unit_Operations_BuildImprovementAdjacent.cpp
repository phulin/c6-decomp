#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementBuild.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidBuildUnit.parts/Improvement_ValidBuildUnit.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_XP2.parts/Improvement_XP2.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementDefense.inl"
#include "Civ6/Src/GameCore/Shared/XP2/UnitOperations/XP2_Unit_Operations_BuildImprovementAdjacent.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_YieldChange.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidBuildUnit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Route_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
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
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Reconstruction/inc/Serialization/Functions.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/OStream.inl"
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
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/BehaviorTreePriority.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/Civic.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/CivicReferences.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/Improvement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementTerritory.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementHash.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitAiInfoCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.parts/Yield.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.parts/Functions.inl"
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
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.parts/UnitContainer.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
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
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidBuildUnit.parts/Improvement_ValidBuildUnit.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_XP2.parts/Improvement_XP2.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_YieldChange.parts/Improvement_YieldChange.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/Technology.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.parts/Yield.auto.inl"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.parts/NuclearReactors.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/HashID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.inl"
#include "Reconstruction/auto/GameCore/Map/Functions.inl"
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
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include "Reconstruction/auto/Serialization/Functions.inl"
#include "Civ6/Src/GameCore/Shared/XP2/UnitOperations/XP2_Unit_Operations_BuildImprovementAdjacent.parts/BuildImprovementAdjacent.auto.inl"

namespace GameCore {
inline bool operator==(int iValue, ImprovementTypes eValue) {
    return iValue == static_cast<int>(eValue);
}
} // namespace GameCore

namespace GameCore::Unit::Operations::XP2 {

static const int CurrentVersion = 1;

// Linux XP2 RVA 0x2dc4690
static const GameCore::Definition::Improvement * GetImprovementReference(
    GameCore::ImprovementTypes improvement) {
    const GameCore::HashID key{static_cast<uint>(improvement)};
    if (key.IsIndex())
        return GameCore::Definitions::GetImprovementDefinitions().At(key.ID);
    if (!key.IsValid()) return nullptr;
    return GameCore::Definitions::GetImprovementDefinitions().Find(key.ID);
}

// Linux XP2 RVA 0x2dc3ab0
void BuildImprovementAdjacent::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2dc3b50
bool BuildImprovementAdjacent::ClassParameters::Write(Serialization::OStream & saveTo) const {
    saveTo << CurrentVersion;
    saveTo << uiModifiers;
    saveTo << eImprovementType;
    saveTo << kLocation0;
    return true;
}

// Linux XP2 RVA 0x2dc3ba0
bool BuildImprovementAdjacent::ClassParameters::Read(Serialization::IStream & loadFrom) {
    int iVersion;
    loadFrom >> iVersion;
    loadFrom >> uiModifiers;
    loadFrom >> eImprovementType;
    loadFrom >> kLocation0;
    return true;
}

// Linux XP2 RVA 0x2dc3bf0
bool BuildImprovementAdjacent::ClassParameters::Read(const Data::TypedVariantMap & kParameters) {
    const Data::TypedVariant * pkVariant = kParameters.FindVariant(0xcbcb6fb5u);
    if (pkVariant) {
        eImprovementType = GameCore::Types::GetIndex(
            static_cast<GameCore::ImprovementTypes>(pkVariant->GetValue().m_iValue));
    } else {
        eImprovementType = static_cast<GameCore::ImprovementTypes>(-1);
    }
    SharedParameters::SingleLocation::Read(kParameters, 0x53777b05u, 0x4a6c4a44u, &kLocation0);
    return true;
}

// Linux XP2 RVA 0x2dc3cf0
bool BuildImprovementAdjacent::CanStart(const GameCore::Unit::Instance * pkUnit,
    const GameCore::Unit::Operations::Operation & kRequest,
    const GameCore::Map::Plot::Instance * pkPlot, bool bIsExclusionTest,
    GameCore::Unit::Operations::ResultsType * pkResults) const {
    if (pkUnit->GetBuildCharges() <= 0) return false;
    if (!pkUnit->CanMove()) return false;

    if (GameCore::Game::Fallout::Manager::GetInstance().HasFallout(pkPlot->GetIndex()) &&
        !GameCore::Rules::Players::Get().IsAllowedToWorkFallout(pkPlot->GetOwner(), pkPlot->GetIndex()))
        return false;

    const GameCore::Map::Instance * const pkMap = GameCore::Context::Globals::GetMap();
    if (!pkMap) return false;

    const auto * const parameters =
        static_cast<const ClassParameters *>(kRequest.pkParameters.get());
    GameCore::ImprovementTypes eImprovement =
        parameters ? parameters->eImprovementType : static_cast<GameCore::ImprovementTypes>(-1);
    const GameCore::Definition::ImprovementReference pkSpecifiedImprovement =
        eImprovement == static_cast<GameCore::ImprovementTypes>(-1)
            ? nullptr : GetImprovementReference(eImprovement);
    GameCore::PlotCoord kSpecifiedLocation =
        kRequest.pkParameters ? static_cast<const ClassParameters *>(kRequest.pkParameters.get())->AsLocation()
                              : GameCore::PlotCoord();

    if (pkSpecifiedImprovement && bIsExclusionTest) {
        const auto * const pkSpecifiedImprovementXP2 =
            GameCore::Definitions::GetImprovement_XP2Definitions().Find(
                pkSpecifiedImprovement->GetImprovementTypeHash());
        if (!pkSpecifiedImprovementXP2) return false;
        return pkSpecifiedImprovementXP2->IsBuildOnAdjacentPlot();
    }

    if (pkSpecifiedImprovement && kSpecifiedLocation.IsValid()) {
        const GameCore::Map::Plot::Instance * const pkImprovementPlot =
            pkMap->GetPlot(kSpecifiedLocation);
        if (!pkImprovementPlot) return false;

        if (pkResults) {
            const GameCore::Definition::Improvement_YieldChangeReferenceCollection &
                kImprovementYieldChanges = pkSpecifiedImprovement->GetYieldChanges();
            for (const auto * const & improvementYield : kImprovementYieldChanges) {
                GameCore::YieldTypes eLoopYield =
                    static_cast<GameCore::YieldTypes>(improvementYield->GetYieldReference()->GetCollectionIndex());
                int iYieldAmount = GameCore::Context::Globals::GetMap()
                    ->GetImprovementYields().GetYieldFrom(eImprovement, eLoopYield, pkImprovementPlot,
                        nullptr);
                if (iYieldAmount > 0) {
                    Localization::String szString =
                        Localization::Lookup("LOC_OPERATION_BUILD_IMPROVEMENT_YIELDS");
                    szString << iYieldAmount;
                    szString << GameCore::Definitions::GetYieldDefinitions().At(
                        static_cast<unsigned>(eLoopYield))->GetIconString();
                    szString << GameCore::Definitions::GetYieldDefinitions().At(
                        static_cast<unsigned>(eLoopYield))->GetName();
                    GameCore::Reporting::AddString(*pkResults, 0xa3540d8du, szString);
                }
            }

            if (pkSpecifiedImprovement->GetYieldFromAppealReference()) {
                const GameCore::Definition::Yield * const appealYield =
                    pkSpecifiedImprovement->GetYieldFromAppealReference();
                GameCore::YieldTypes eYieldFromAppeal =
                    static_cast<GameCore::YieldTypes>(appealYield->GetCollectionIndex());
                if (eYieldFromAppeal != static_cast<GameCore::YieldTypes>(-1)) {
                    const int iAppeal = pkImprovementPlot->GetAppeal();
                    int iYieldFromAppeal = (GameCore::FixedPoint(iAppeal) *
                        GameCore::FixedPoint(pkSpecifiedImprovement->GetYieldFromAppealPercent()) /
                        GameCore::FixedPoint(100)).AsInt();
                    if (iYieldFromAppeal > 0) {
                        const GameCore::Definition::Yield * const pkYieldDefinition =
                            GameCore::Definitions::GetYieldDefinitions().At(
                                static_cast<unsigned>(eYieldFromAppeal));
                        if (pkYieldDefinition) {
                            Localization::String szString = Localization::Lookup(
                                "LOC_OPERATION_BUILD_IMPROVEMENT_YIELD_FROM_APPEAL");
                            szString << iYieldFromAppeal;
                            szString << pkYieldDefinition->GetIconString();
                            szString << pkYieldDefinition->GetName();
                            GameCore::Reporting::AddString(*pkResults, 0xa3540d8du, szString);
                        }
                    }
                }
            }

            int iHousing = pkSpecifiedImprovement->GetHousing();
            if (iHousing > 0) {
                Localization::String szString =
                    Localization::Lookup("LOC_OPERATION_BUILD_IMPROVEMENT_HOUSING");
                if (pkSpecifiedImprovement->GetTilesRequired() > 0) {
                    szString << (static_cast<float>(iHousing) /
                        static_cast<float>(pkSpecifiedImprovement->GetTilesRequired()));
                } else {
                    szString << iHousing;
                }
                GameCore::Reporting::AddString(*pkResults, 0xa3540d8du, szString);
            }

            int iDefenseModifier = pkSpecifiedImprovement->GetDefenseModifier();
            if (iDefenseModifier > 0) {
                Localization::String szString =
                    Localization::Lookup("LOC_OPERATION_BUILD_IMPROVEMENT_GRANT_DEFENSE");
                szString << iDefenseModifier;
                GameCore::Reporting::AddString(*pkResults, 0xa3540d8du, szString);
            }
            if (pkSpecifiedImprovement->GetGrantFortification() != 0) {
                Localization::String szString = Localization::Lookup(
                    "LOC_OPERATION_BUILD_IMPROVEMENT_GRANT_FORTIFICATION");
                szString << iDefenseModifier;
                GameCore::Reporting::AddString(*pkResults, 0xa3540d8du, szString);
            }
            if (pkSpecifiedImprovement->GetAirSlots() > 0) {
                Localization::String szString =
                    Localization::Lookup("LOC_OPERATION_BUILD_IMPROVEMENT_AIR_BASE");
                szString << pkSpecifiedImprovement->GetAirSlots();
                GameCore::Reporting::AddString(*pkResults, 0xa3540d8du, szString);
            }
        }

        const auto * const preReqTech = pkSpecifiedImprovement->GetPrereqTechReference();
        if (preReqTech) {
            auto & kPlayer = GameCore::Context::Globals::GetPlayer(pkUnit->GetOwner());
            const GameCore::TechTypes eTech =
                static_cast<GameCore::TechTypes>(preReqTech->GetCollectionIndex());
            if (!kPlayer.GetTechs().HasTech(eTech)) {
                if (pkResults) {
                    Localization::String szString = Localization::Lookup("LOC_HUD_UNIT_ACTION_REQUIRES_TECH");
                    szString << GameCore::Definitions::GetTechnologyDefinitions().At(
                        static_cast<unsigned>(eTech))->GetName();
                    GameCore::Reporting::AddString(*pkResults, 0x87150719u, szString);
                }
                return false;
            }
        }
        const auto * const preReqCivic = pkSpecifiedImprovement->GetPrereqCivicReference();
        if (preReqCivic) {
            auto & kPlayer = GameCore::Context::Globals::GetPlayer(pkUnit->GetOwner());
            const GameCore::CivicTypes eCivic =
                static_cast<GameCore::CivicTypes>(preReqCivic->GetCollectionIndex());
            if (!kPlayer.GetCulture().HasCivic(eCivic)) {
                if (pkResults) {
                    Localization::String szString = Localization::Lookup("LOC_HUD_UNIT_ACTION_REQUIRES_CIVIC");
                    szString << GameCore::Definitions::GetCivicDefinitions().At(
                        static_cast<unsigned>(eCivic))->GetName();
                    GameCore::Reporting::AddString(*pkResults, 0x87150719u, szString);
                }
                return false;
            }
        }

        if (!GameCore::Map::IsAdjacentPlotCoord(kSpecifiedLocation, pkUnit->GetLocation(),
                pkMap->GetGridWidth(), pkMap->GetGridHeight(), pkMap->IsWrapX(), pkMap->IsWrapY()))
            return false;

        const GameCore::Map::Plot::Instance * const pkUnitPlot = pkUnit->GetPlot();
        if (pkUnitPlot && pkUnitPlot->IsWater() != pkImprovementPlot->IsWater()) return false;

        const auto & kBuilder = GameCore::Context::Globals::GetMap()->GetImprovementBuilder();
        bool bUnitCanBuild = false;
        const GameCore::Definition::Improvement_ValidBuildUnitReferenceCollection & kValidBuildUnits =
            pkSpecifiedImprovement->GetValidBuildUnits();
        for (const auto * const & pValidUnit : kValidBuildUnits) {
            if (pValidUnit->GetUnitReference()->GetUnitTypeHash() ==
                pkUnit->GetDefinition()->GetTypeHash())
                bUnitCanBuild = true;
        }
        GameCore::ImprovementTypes eImprovementType =
            static_cast<GameCore::ImprovementTypes>(pkSpecifiedImprovement->GetCollectionIndex());
        if (bUnitCanBuild) return kBuilder.CanHaveImprovement(
            pkImprovementPlot, eImprovementType,
            pkUnit->GetOwner(), false);
        return false;
    }

    if (pkResults) {
        GameCore::PlayerTypes ePlayer = pkUnit->GetOwner();
        const GameCore::Map::Plot::Instance * pkFromWhere = pkPlot;
        if (!pkFromWhere) pkFromWhere = pkUnit->GetPlot();
        eastl::fixed_vector<int, 64, true, eastl::allocator> aCanBuildList;
        eastl::fixed_vector<int, 7, true, eastl::allocator> aLocationList;
        if (pkFromWhere) {
            const GameCore::Player::Instance & kPlayer =
                GameCore::Context::Globals::GetPlayer(ePlayer);
            pkMap->IterateRing(pkFromWhere, 1,
                std::function<void(const GameCore::Map::Plot::Instance *)>(
                    [pkSpecifiedImprovement, kSpecifiedLocation, &aCanBuildList,
                            &aLocationList, pkUnit, ePlayer, pkFromWhere, &kPlayer](
                               const GameCore::Map::Plot::Instance * pkImprovementPlot) {
                if (kSpecifiedLocation.IsValid() &&
                    !(kSpecifiedLocation == pkImprovementPlot->GetLocation())) return;

                const auto & kImprovementDefinitions =
                    GameCore::Definitions::GetImprovementDefinitions();
                for (auto itr = kImprovementDefinitions.begin();
                     itr != kImprovementDefinitions.end(); ++itr) {
                    const GameCore::ImprovementTypes eImprovement =
                        static_cast<GameCore::ImprovementTypes>((*itr)->GetCollectionIndex());
                    if (pkSpecifiedImprovement &&
                        static_cast<GameCore::ImprovementTypes>(
                            pkSpecifiedImprovement->GetCollectionIndex()) != eImprovement)
                        continue;
                    if (pkFromWhere->IsWater() != pkImprovementPlot->IsWater()) continue;

                    if (const auto * const preReqTech = (*itr)->GetPrereqTechReference()) {
                        const GameCore::TechTypes eTech =
                            static_cast<GameCore::TechTypes>(preReqTech->GetCollectionIndex());
                        if (!kPlayer.GetTechs().HasTech(eTech)) continue;
                    }
                    if (const auto * const preReqCivic = (*itr)->GetPrereqCivicReference()) {
                        const GameCore::CivicTypes eCivic =
                            static_cast<GameCore::CivicTypes>(preReqCivic->GetCollectionIndex());
                        if (!kPlayer.GetCulture().HasCivic(eCivic)) continue;
                    }

                    bool bUnitCanBuild = false;
                    const GameCore::Definition::Improvement_ValidBuildUnitReferenceCollection &
                        kValidBuildUnits = (*itr)->GetValidBuildUnits();
                    for (const auto * const & pValidUnit : kValidBuildUnits) {
                        if (pValidUnit->GetUnitReference()->GetUnitTypeHash() ==
                            pkUnit->GetDefinition()->GetTypeHash())
                            bUnitCanBuild = true;
                    }

                    const auto * const pkImprovementXP2Info =
                        GameCore::Definitions::GetImprovement_XP2Definitions().Find(
                            (*itr)->GetImprovementTypeHash());
                    if (!pkImprovementXP2Info ||
                        !pkImprovementXP2Info->IsBuildOnAdjacentPlot())
                        continue;
                    if (!bUnitCanBuild) continue;

                    if (!GameCore::Map::Improvement::Builder::CanBuildImprovement(
                            eImprovement, ePlayer, pkUnit->GetType(), false))
                        continue;
                    const auto & kBuilder =
                        GameCore::Context::Globals::GetMap()->GetImprovementBuilder();
                    if (!kBuilder.CanHaveImprovement(pkImprovementPlot, eImprovement, ePlayer, false))
                        continue;

                    if (eastl::find(aCanBuildList.begin(), aCanBuildList.end(), eImprovement) ==
                        aCanBuildList.end())
                        static_cast<eastl::fixed_vector<int, 64, true, eastl::allocator>::base_type &>(
                            aCanBuildList).push_back(static_cast<int>(eImprovement));
                    if (eastl::find(aLocationList.begin(), aLocationList.end(),
                                    pkImprovementPlot->GetIndex()) == aLocationList.end())
                        static_cast<eastl::fixed_vector<int, 7, true, eastl::allocator>::base_type &>(
                            aLocationList).push_back(pkImprovementPlot->GetIndex());
                }
                    }));
        }

        pkResults->SetVariant(0x85339de1u, &aCanBuildList.front(), aCanBuildList.size());
        pkResults->SetVariant(0x7341ab55u, &aLocationList.front(), aLocationList.size());
        return aCanBuildList.size() != 0 && aLocationList.size() != 0;
    }
    return false;
}

// Linux XP2 RVA 0x2dc4730
void BuildImprovementAdjacent::Start(GameCore::Unit::Instance * pkUnit,
    const GameCore::Unit::Operations::Node & kNode,
    GameCore::Unit::Operations::StartData & kCallerData) {
    if (GameCore::Context::Globals::ObserverCanSeePlayer(pkUnit->GetOwner())) {
        GameCore::Reporting::Event::Send(0xb6b48d9cu,
            pkUnit->GetX(), pkUnit->GetY());
    }

    GameCore::Player::Instance & kPlayer =
        GameCore::Context::Globals::GetPlayer(pkUnit->GetOwner());
    const GameCore::Definition::ImprovementReference pkImprovement =
        GetImprovementReference(static_cast<const ClassParameters *>(kNode.pkParameters.get())->eImprovementType);
    if (pkImprovement) {
        GameCore::ImprovementTypes eImprovement =
            static_cast<GameCore::ImprovementTypes>(pkImprovement->GetCollectionIndex());
        const GameCore::PlotCoord & kLocation =
            static_cast<const ClassParameters *>(kNode.pkParameters.get())->AsLocation();
        GameCore::Map::Instance & kMap = GameCore::Map::EditInstance();
        GameCore::Map::Improvement::Builder & kImprovementBuilder =
            kMap.GetImprovementBuilder();
        GameCore::DirectionTypes eDirection =
            kMap.GetDirectionToPlot(kLocation, pkUnit->GetLocation());
        kImprovementBuilder.SetImprovementType(kMap.EditPlot(kLocation), eImprovement,
            pkUnit->GetOwner(), eDirection, false);

        const auto * const pkImprovementXP2 =
            GameCore::Definitions::GetImprovement_XP2Definitions().Find(
                pkImprovement->GetImprovementTypeHash());
        if (pkImprovementXP2 && pkImprovementXP2->IsAllowImpassableMovement()) {
            GameCore::Map::Route::Builder & kRouteBuilder = kMap.GetRouteBuilder();
            GameCore::PlayerTypes ePlayer = kPlayer.GetID();
            GameCore::UnitTypes eUnit = pkUnit->GetType();
            GameCore::RouteTypes eRouteToPlace =
                kRouteBuilder.GetBestRouteToBuild(kLocation, ePlayer, eUnit);
            kRouteBuilder.SetRouteType(kLocation, eRouteToPlace, static_cast<GameCore::PlayerTypes>(-1));
        }

        bool bOwnedTiles;
        if (kPlayer.GetCulture().IsCultureBombTrigger(eImprovement, &bOwnedTiles)) {
            GameCore::Rules::Economic::Get().DoCultureBombAt(pkUnit->GetLocation(), bOwnedTiles);
        }

        GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type(0x3d4006f2u, GetHash()),
            pkUnit->GetComponentID(),
            static_cast<int>(eImprovement));
        const bool bVisible =
            GameCore::Context::Globals::GetLocalPlayerVisibility().IsVisible(pkUnit);
        if (bVisible) {
            GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type(0x981a9186u, 0xe74dc69du),
                pkUnit->GetComponentID());
        }

        const GameCore::Player::Resources & kPlayerResources = kPlayer.GetResources();
        GameCore::ResourceTypes eResource = pkUnit->GetPlot()->GetResourceType();
        kPlayerResources.GetVisibleResource(eResource);

        if (pkImprovement->GetGrantFortification() > 0) {
            const GameCore::Map::Instance * pkMap = GameCore::Context::Globals::GetMap();
            const GameCore::Map::ComponentIDFixedVector & kPlotUnits =
                pkMap->GetUnits().GetUnits(kLocation, static_cast<uint>(0));
            for (GameCore::Map::ComponentIDFixedVector::const_iterator itr = kPlotUnits.begin();
                 itr != kPlotUnits.end(); ++itr) {
                GameCore::Unit::Instance * pkFortifiedUnit =
                    GameCore::Unit::CManager::EditUnit(*itr);
                pkFortifiedUnit->SetFortifyTurns(pkImprovement->GetGrantFortification());
                GameCore::Reporting::Event::Send(0xf90fc0ebu,
                    pkFortifiedUnit->GetComponentID());
            }
        }

        const GameCore::Map::Instance * pkMap = GameCore::Context::Globals::GetMap();
        const GameCore::Map::Plot::Instance * pkPlot = pkMap->GetPlot(kLocation);
        if (pkPlot) {
            if (GameCore::City::Instance * pCity =
                    GameCore::City::CManager::EditCity(pkPlot->GetCityAttributes().GetOwningCity())) {
                pCity->EditCitizens().ReallocateCitizens();
                GameCore::Reporting::Event::Send(0xe808a01eu,
                    pCity->GetComponentID());
            }
        }

        pkUnit->ChangeBuildCharges(-1);
        if (pkUnit->GetBuildCharges() > 0) {
            pkUnit->FinishMoves();
        } else if (pkUnit->IsEmbarked() || !pkUnit->IsCombat()) {
            GameCore::Reporting::Event::Send(0xc1300ee7u,
                pkUnit->GetComponentID(), 0);
            kPlayer.EditUnits().DelayedDestroy(pkUnit);
        }
        kCallerData.bAction = true;
    }
    kCallerData.bDelete = true;
}

// Linux XP2 RVA 0x2dc4b70
bool BuildImprovementAdjacent::MakeRequest(ImprovementTypes eImprovement,
    const PlotCoord & kTargetLocation, Request * pkRequest) {
    const auto *handler = static_cast<const BuildImprovementAdjacent *>(
        Manager::Get().GetHandlerFromHash(GetOperationHash()));
    if (handler) {
        pkRequest->eOperation = handler->GetType();
        pkRequest->pkParameters = handler->MakeParameters();
        handler->EditParameters(pkRequest->pkParameters.get())->SetAsLocation0(kTargetLocation);
        handler->EditParameters(pkRequest->pkParameters.get())->eImprovementType = eImprovement;
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2dc4c60
SharedParameters::InstanceRef BuildImprovementAdjacent::MakeParameters() const {
    return SharedParameters::InstanceRef(new (Platform::GetMemBlockType(),
        C6_SRC_SHARED_XP2_UNIT_OPERATIONS("XP2_Unit_Operations_BuildImprovementAdjacent.cpp"),
        556, 51, 0) ClassParameters());
}

// Linux XP2 RVA 0x2dc3c50
AutoVariableString BuildImprovementAdjacent::ClassParameters::toString() const {
    AutoVariableString result;
    result.reserve(128);
    result.sprintf("improvement type: %d (%s), location: %d, %d, uiModifiers: %u", static_cast<int>(eImprovementType),
                   GameCore::Types::GetName(eImprovementType), kLocation0.x, kLocation0.y, uiModifiers);
    return result;
}

// Linux XP2 RVA 0x2dc3ae0
BuildImprovementAdjacent * BuildImprovementAdjacent::Create() {
    return new (Platform::GetMemBlockType(),
        C6_SRC_SHARED_XP2_UNIT_OPERATIONS("XP2_Unit_Operations_BuildImprovementAdjacent.cpp"),
        49, 51, 0) BuildImprovementAdjacent();
}

// Linux XP2 RVA 0x2dc3b20
UnitOperationTypes BuildImprovementAdjacent::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2dc3cc0
BuildImprovementAdjacent::BuildImprovementAdjacent() {
    m_uiOperationTypeHash = GetOperationHash();
}

} // namespace GameCore::Unit::Operations::XP2
