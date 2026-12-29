#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_Harvest.parts/HarvestPrerequisite.inl"
#include "Civ6/Src/GameCore/XP2/Common/Resource_Manager.h"
#include "Reconstruction/src/ASL/StdLib/Sort.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_NationalParks.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Resource_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/City_Utility.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CivilizationLevel.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_Harvest.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Reconstruction/inc/GameCore/Reporting/Functions.hpp"
#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Reconstruction/inc/GameCore/Rules/Players/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Player.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Shared/Utilities.parts/CachedValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueueCity.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.parts/Buildings.inl"
#include "Civ6/Src/GameCore/Core/Common/City_Utility.inl"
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
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Configuration.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EditGame.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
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
#include "Reconstruction/src/GameCore/Definition/TechGoalPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/Resource.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/ResourceDistrictValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/TechnologyCosts.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/TechnologyReferences.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/Technology.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitAiInfoCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.parts/Yield.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/TradeParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/WaterDamageParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersDistrictValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GrievanceParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GarrisonParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/BuyPlotRange.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/EconomicParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/EraParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersTrade.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/BombardParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/BarbarianCampParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/DistrictPopulationParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/TreasuryParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersGoodyHut.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/RiverDefense.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersStrategy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersCapture.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersTourism.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/CombatParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersUnitProduction.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/CostEscalation.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/OuterDefenseCooldown.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/ReligionAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceResources.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/ScoringAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceCultureAI.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceScratch.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/HeroesAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.parts/ResourcesAccess.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/Shared/Random.inl"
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
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.parts/Placement.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/ReligionInCity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.parts/Resources.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CivilizationLevel.parts/CivilizationLevel.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/District.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/Resource.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_Harvest.parts/Resource_Harvest.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/Technology.auto.inl"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.parts/Yield.auto.inl"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.parts/NuclearReactors.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParameters.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_NationalParks.parts/ParkData.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributes.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Resource_Manager.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictAndBuildingsCreateUnitWithAbilityByClass.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictCreateUnit.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictCreateYield.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictUnlockCivic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictUnlockTech.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/Districts.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.parts/Resources.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.inl"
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
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/Node.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/Operation.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/PreOperationState.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/SightModifiers.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.inl"

#include <algorithm>
#include <vector>

// Linux XP2 RVA 0x2bcba20
GameCore::ResourceTypes GameCore::Map::Resource::Manager::GetVisibleResource(GameCore::PlayerTypes ePlayer,
    GameCore::ResourceTypes eResource) {
    if (ePlayer == GameCore::PlayerTypes::NO_PLAYER || ePlayer == GameCore::PlayerTypes::OBSERVER_ID)
        return eResource;
    return GetVisibleResource(GameCore::Context::Globals::GetPlayer(ePlayer), eResource);
}

// Linux XP2 RVA 0x2bcba70
bool GameCore::Map::Resource::Manager::CanCityAutoHarvestResource(
    const GameCore::Map::Plot::Instance* pkPlot, const GameCore::City::Instance& kCity,
    bool bIgnorePlotOwner) {
    if (!pkPlot) return false;
    if (!bIgnorePlotOwner && pkPlot->GetCityAttributes().GetOwningCity() != kCity.GetComponentID()) return false;
    const GameCore::Player::Instance& kPlayer = GameCore::Context::Globals::GetPlayer(kCity.GetOwner());
    return CanPlayerHarvestResource(pkPlot, kPlayer, false, true, nullptr);
}

// Linux XP2 RVA 0x2bcbb00
bool GameCore::Map::Resource::Manager::CanPlayerHarvestResource(
    const GameCore::Map::Plot::Instance* pkPlot, const GameCore::Player::Instance& kPlayer,
    bool bIsExclusionTest, bool bIgnoreImprovement, GameCore::Unit::Operations::ResultsType* pkResults) {
    if (!pkPlot) return false;
    GameCore::ResourceTypes eResource = pkPlot->GetResourceType();
    if (eResource == GameCore::ResourceTypes::NO_RESOURCE) return false;
    if (!bIgnoreImprovement && pkPlot->GetImprovementType() != GameCore::ImprovementTypes::NO_IMPROVEMENT)
        return false;

    const GameCore::Definition::Resource* const& pkResource =
        GameCore::Definitions::GetResourceDefinitions().At(static_cast<uint>(eResource));
    if (!pkResource) return false;
    if (pkResource->GetHarvests().GetCount() == 0) return false;

    if (GameCore::Context::Globals::GetGame()) {
        if (GameCore::Game::NationalParks::Get().IsNationalPark(pkPlot->GetLocation())) return false;
    }
    if (GameCore::Game::Fallout::Manager::GetInstance().HasFallout(pkPlot->GetIndex()) &&
        !GameCore::Rules::Players::Get().IsAllowedToWorkFallout(kPlayer.GetID(), pkPlot->GetIndex())) return false;
    bool bCanHarvest = !kPlayer.GetResources().IsPreventHarvestResource();
    if (!bCanHarvest || bIsExclusionTest) return bCanHarvest;

    if (pkResults) {
        const GameCore::Definition::Resource_HarvestReferenceCollection& harvests = pkResource->GetHarvests();
        for (const GameCore::Definition::Resource_Harvest* const& pkHarvest : harvests) {
            GameCore::YieldTypes eYield = GameCore::Definition::Utility::NameToYieldType(
                pkHarvest->GetYieldTypeHash());
            int iAmount = pkHarvest->GetAmount();
            if (iAmount <= 0) continue;
            iAmount = GameCore::Rules::Economic::Get().CalculateHarvestYield(
                iAmount, &kPlayer, pkPlot);
            Localization::String szString = Localization::Lookup("LOC_OPERATION_HARVEST_YIELDS_RESOURCE_AMOUNT");
            szString << iAmount;
            szString << GameCore::Definitions::GetYieldDefinitions().At(static_cast<uint>(eYield))->GetIconString();
            szString << GameCore::Definitions::GetYieldDefinitions().At(static_cast<uint>(eYield))->GetName();
            GameCore::Reporting::AddString(*pkResults, 0xa3540d8d, szString);
        }
        Localization::String szString = Localization::Lookup("LOC_OPERATION_HARVEST_REMOVES_RESOURCE");
        szString << GameCore::Definitions::GetResourceDefinitions().At(
            static_cast<uint>(eResource))->GetName();
        GameCore::Reporting::AddString(*pkResults, 0xa3540d8d, szString);
    }

    bool bTechOkay = true;
    const GameCore::Definition::Resource_Harvest* const pkHarvest = pkResource->GetHarvests().At(0);
    const GameCore::Definition::Technology* const preReqTech = pkHarvest->GetPrereqTechReference();
    if (preReqTech) {
        const GameCore::TechTypes eTech = static_cast<GameCore::TechTypes>(preReqTech->GetCollectionIndex());
        if (!kPlayer.GetTechs().HasTech(eTech)) {
            bTechOkay = false;
            if (pkResults) {
                Localization::String szString = Localization::Lookup("LOC_OPERATION_HARVEST_REQUIRES_TECH");
                szString << GameCore::Definitions::GetTechnologyDefinitions().At(
                    static_cast<uint>(eTech))->GetName();
                GameCore::Reporting::AddString(*pkResults, 0x87150719, szString);
            }
        }
    }
    return bTechOkay;
}

// Linux XP2 RVA 0x2bcbe60
bool GameCore::Map::Resource::Manager::CanUnitHarvestResource(
    const GameCore::Map::Plot::Instance* pkPlot, const GameCore::Unit::Instance* pkUnit,
    bool bIsExclusionTest, GameCore::Unit::Operations::ResultsType* pkResults) {
    if (!pkPlot) return false;
    if (!pkUnit) return false;
    if (pkPlot->GetOwner() != pkUnit->GetOwner()) return false;
    return CanPlayerHarvestResource(pkPlot, GameCore::Context::Globals::GetPlayer(pkUnit->GetOwner()),
        bIsExclusionTest, false, pkResults);
}

// Linux XP2 RVA 0x2bcbed0
bool GameCore::Map::Resource::Manager::MoveHiddenResource(GameCore::Map::Plot::Instance* pkPlot) {
    struct PotentialLocation {
        int iPlotIndex;
        int iScore;
    };

    GameCore::Map::Resource::Builder& kBuilder = GameCore::Context::Globals::EditMap()->GetResourceBuilder();
    std::vector<PotentialLocation> aLocations;
    for (uint iPlotLoop = 0; iPlotLoop < static_cast<uint>(GameCore::City::CityHexspace::GetNumPlots()); ++iPlotLoop) {
        if (iPlotLoop == 0) continue;
        const GameCore::Map::Plot::Instance* pkTargetPlot = GameCore::City::CityHexspace::GetPlotFromCenterLocation(
            pkPlot->GetLocation(), static_cast<int>(iPlotLoop));
        if (pkTargetPlot) {
            int iScore = ScorePlotForResourceMove(pkPlot, pkTargetPlot, iPlotLoop);
            if (iScore > 0) {
                PotentialLocation kLoc;
                kLoc.iPlotIndex = pkTargetPlot->GetIndex();
                kLoc.iScore = iScore;
                aLocations.push_back(kLoc);
            }
        }
    }

    if (aLocations.size() == 0u) {
        kBuilder.SetResourceType(pkPlot, GameCore::ResourceTypes::NO_RESOURCE, 0);
        return false;
    }
    ASL::StdLib::Sort::sort(aLocations.begin(), aLocations.end(), [](const PotentialLocation& lhs,
        const PotentialLocation& rhs) { return lhs.iScore > rhs.iScore; });
    GameCore::Map::Plot::Instance* pkTargetPlot = GameCore::Context::Globals::EditMap()->EditPlot(
        aLocations[0].iPlotIndex);
    kBuilder.SetResourceType(pkTargetPlot, pkPlot->GetResourceType(), pkPlot->GetResourceCount());
    kBuilder.SetResourceType(pkPlot, GameCore::ResourceTypes::NO_RESOURCE, 0);
    return true;
}

// Linux XP2 RVA 0x2bcc170
bool GameCore::Map::Resource::Manager::CanAccessResourceForProjectProduction(
    const GameCore::City::Instance& kProductionCity, GameCore::ResourceTypes eResource) {
    const GameCore::Player::Instance& kPlayer =
        GameCore::Context::Globals::GetPlayer(kProductionCity.GetOwner());
    if (kPlayer.GetResources().HasResource(eResource,
            GameCore::ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED)) return true;
    return kPlayer.GetResources().HasResource(eResource,
        GameCore::ResourceOwnershipTypes::RESOURCE_OWNERSHIP_IMPORTED);
}

// Linux XP2 RVA 0x2bcc450
bool GameCore::Map::Resource::Manager::CanAccessResourceForUnitPurchase(
    const GameCore::City::Instance& kProductionCity, GameCore::DomainTypes eProductionDomain,
    GameCore::ResourceTypes eResource, GameCore::City::Operations::ResultsType* pkResults) {
    const GameCore::Player::Instance& kPlayer = GameCore::Context::Globals::GetPlayer(kProductionCity.GetOwner());
    GameCore::CivilizationLevelTypes eCivLevel = kPlayer.GetLevel();
    const GameCore::Definition::CivilizationLevel* const pCivLevelInfo =
        GameCore::Definitions::GetCivilizationLevelDefinitions().Find(static_cast<uint>(eCivLevel));
    if (pCivLevelInfo && pCivLevelInfo->IsIgnoresUnitStrategicResourceRequirements()) return true;

    int iResourceAmount = kPlayer.GetResources().GetResourceAmount(
        eResource, GameCore::ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, true);
    iResourceAmount += kPlayer.GetResources().GetResourceAmount(
        eResource, GameCore::ResourceOwnershipTypes::RESOURCE_OWNERSHIP_IMPORTED, true);
    if (iResourceAmount >= GameCore::Context::Globals::GetParameters()
        ->STRATEGIC_RESOURCE_MINIMUM_FOR_PURCHASE_ANYWHERE()) return true;
    if (iResourceAmount > 0 && kPlayer.GetResources().IsFullAccessOneStrategic()) return true;
    if (iResourceAmount >= GameCore::Context::Globals::GetParameters()
        ->STRATEGIC_RESOURCE_MINIMUM_FOR_PURCHASE_WITH_DISTRICT() &&
        kProductionCity.GetDistricts().HasDistrictOfMilitaryDomain(eProductionDomain)) return true;
    if (!pkResults) return false;

    const GameCore::Definition::Resource* const pResourceInfo =
        GameCore::Definitions::GetResourceDefinitions().At(static_cast<uint>(eResource));
    GameCore::DistrictTypes eRelevantDistrict = kPlayer.GetDistricts().GetMilitaryDomainDistrict(eProductionDomain);
    const GameCore::Definition::District* const pRelevantDistrictInfo =
        GameCore::Definitions::GetDistrictDefinitions().At(static_cast<uint>(eRelevantDistrict));
    if (!pResourceInfo || !pRelevantDistrictInfo) return false;

    Localization::String szString = Localization::Lookup("LOC_UNIT_TRAIN_REQUIRES_RESOURCE_ACCESS");
    szString << pResourceInfo->GetName();
    szString << GameCore::Context::Globals::GetParameters()
        ->STRATEGIC_RESOURCE_MINIMUM_FOR_PURCHASE_ANYWHERE();
    szString << GameCore::Context::Globals::GetParameters()
        ->STRATEGIC_RESOURCE_MINIMUM_FOR_PURCHASE_WITH_DISTRICT();
    szString << pRelevantDistrictInfo->GetName();
    String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::Encoding::ASCII> resourceIcon("[ICON_");
    resourceIcon.Append(pResourceInfo->GetTypeName());
    resourceIcon.AppendLiteral("]");
    szString << resourceIcon.c_str();
    GameCore::Reporting::AddString(*pkResults, 0x87150719, szString);
    return false;
}

// Linux XP2 RVA 0x2bcc6d0
bool GameCore::Map::Resource::Manager::CanAccessResourceForUnitUpgrade(
    GameCore::PlayerTypes eUnitOwner, GameCore::DomainTypes eUpgradeDomain, GameCore::ResourceTypes eResource) {
    const GameCore::Player::Instance& kPlayer = GameCore::Context::Globals::GetPlayer(eUnitOwner);
    const GameCore::CivilizationLevelTypes eCivLevel = kPlayer.GetLevel();
    const GameCore::Definition::CivilizationLevel* const pCivLevelInfo =
        GameCore::Definitions::GetCivilizationLevelDefinitions().Find(static_cast<uint>(eCivLevel));
    if (pCivLevelInfo && pCivLevelInfo->IsIgnoresUnitStrategicResourceRequirements()) return true;
    int iResourceAmount = kPlayer.GetResources().GetResourceAmount(
        eResource, GameCore::ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, true);
    iResourceAmount += kPlayer.GetResources().GetResourceAmount(
        eResource, GameCore::ResourceOwnershipTypes::RESOURCE_OWNERSHIP_IMPORTED, true);
    return iResourceAmount >= GameCore::Context::Globals::GetParameters()
        ->STRATEGIC_RESOURCE_MINIMUM_FOR_UNIT_UPGRADING();
}

// Linux XP2 RVA 0x2bcc770
bool GameCore::Map::Resource::Manager::CanAccessResourceForUnitHealing(
    const GameCore::Player::Instance& kUnitOwner, GameCore::ResourceTypes eResource) {
    const GameCore::CivilizationLevelTypes eCivLevel = kUnitOwner.GetLevel();
    const GameCore::Definition::CivilizationLevel* const pCivLevelInfo =
        GameCore::Definitions::GetCivilizationLevelDefinitions().Find(static_cast<uint>(eCivLevel));
    if (pCivLevelInfo && pCivLevelInfo->IsIgnoresUnitStrategicResourceRequirements()) return true;
    int iResourceAmount = kUnitOwner.GetResources().GetResourceAmount(
        eResource, GameCore::ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, true);
    iResourceAmount += kUnitOwner.GetResources().GetResourceAmount(
        eResource, GameCore::ResourceOwnershipTypes::RESOURCE_OWNERSHIP_IMPORTED, true);
    return iResourceAmount >= GameCore::Context::Globals::GetParameters()
        ->STRATEGIC_RESOURCE_MINIMUM_FOR_UNIT_HEALING();
}

// Linux XP2 RVA 0x2bcc800
bool GameCore::Map::Resource::Manager::CanAccessResourceForAmenities(
    const GameCore::Player::Instance& kPlayer, GameCore::ResourceTypes eResource) {
    if (kPlayer.GetResources().HasResource(eResource,
            GameCore::ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED) ||
        kPlayer.GetResources().HasResource(eResource,
            GameCore::ResourceOwnershipTypes::RESOURCE_OWNERSHIP_IMPORTED)) {
        if (kPlayer.GetResources().IsBannedResource(eResource) == 0) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2bcc040
int GameCore::Map::Resource::Manager::ScorePlotForResourceMove(
    GameCore::Map::Plot::Instance* pkOriginPlot, const GameCore::Map::Plot::Instance* pkTargetPlot, uint uiIndex) {
    GameCore::Map::Resource::Builder& kBuilder = GameCore::Context::Globals::EditMap()->GetResourceBuilder();
    const GameCore::ResourceTypes eResourceToMove = pkOriginPlot->GetResourceType();
    int iScore = 0;
    if (!kBuilder.CanHaveResource(pkTargetPlot, eResourceToMove, false)) return iScore;

    const int iDistance = GameCore::Context::Globals::GetMap()->GetPlotDistance(
        pkOriginPlot->GetLocation(), pkTargetPlot->GetLocation());
    iScore = (3 - iDistance) * 400;
    if (pkOriginPlot->GetTerrainType() == pkTargetPlot->GetTerrainType()) iScore += 200;
    if (pkOriginPlot->GetFeatureType() == pkTargetPlot->GetFeatureType()) iScore += 100;
    if (pkOriginPlot->GetOwner() == pkTargetPlot->GetOwner()) iScore += 50;
    return iScore + uiIndex;
}

// Linux XP2 RVA 0x2bcc1d0
bool GameCore::Map::Resource::Manager::CanAccessResourceForUnitProduction(
    const GameCore::City::Instance& kProductionCity, GameCore::DomainTypes eProductionDomain,
    GameCore::ResourceTypes eResource, GameCore::City::Operations::ResultsType* pkResults) {
    const GameCore::Player::Instance& kPlayer = GameCore::Context::Globals::GetPlayer(kProductionCity.GetOwner());
    GameCore::CivilizationLevelTypes eCivLevel = kPlayer.GetLevel();
    const GameCore::Definition::CivilizationLevel* const pCivLevelInfo =
        GameCore::Definitions::GetCivilizationLevelDefinitions().Find(static_cast<uint>(eCivLevel));
    if (pCivLevelInfo && pCivLevelInfo->IsIgnoresUnitStrategicResourceRequirements()) return true;

    int iResourceAmount = kPlayer.GetResources().GetResourceAmount(
        eResource, GameCore::ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, true);
    iResourceAmount += kPlayer.GetResources().GetResourceAmount(
        eResource, GameCore::ResourceOwnershipTypes::RESOURCE_OWNERSHIP_IMPORTED, true);
    if (iResourceAmount >= GameCore::Context::Globals::GetParameters()
        ->STRATEGIC_RESOURCE_MINIMUM_FOR_PRODUCTION_ANYWHERE()) return true;
    if (iResourceAmount > 0 && kPlayer.GetResources().IsFullAccessOneStrategic()) return true;
    if (iResourceAmount >= GameCore::Context::Globals::GetParameters()
        ->STRATEGIC_RESOURCE_MINIMUM_FOR_PRODUCTION_WITH_DISTRICT() &&
        kProductionCity.GetDistricts().HasDistrictOfMilitaryDomain(eProductionDomain)) return true;
    if (!pkResults) return false;

    const GameCore::Definition::Resource* const pResourceInfo =
        GameCore::Definitions::GetResourceDefinitions().At(static_cast<uint>(eResource));
    GameCore::DistrictTypes eRelevantDistrict = kPlayer.GetDistricts().GetMilitaryDomainDistrict(eProductionDomain);
    const GameCore::Definition::District* const pRelevantDistrictInfo =
        GameCore::Definitions::GetDistrictDefinitions().At(static_cast<uint>(eRelevantDistrict));
    if (!pResourceInfo || !pRelevantDistrictInfo) return false;

    Localization::String szString = Localization::Lookup("LOC_UNIT_TRAIN_REQUIRES_RESOURCE_ACCESS");
    szString << pResourceInfo->GetName();
    szString << GameCore::Context::Globals::GetParameters()
        ->STRATEGIC_RESOURCE_MINIMUM_FOR_PRODUCTION_ANYWHERE();
    szString << GameCore::Context::Globals::GetParameters()
        ->STRATEGIC_RESOURCE_MINIMUM_FOR_PRODUCTION_WITH_DISTRICT();
    szString << pRelevantDistrictInfo->GetName();
    String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::Encoding::ASCII> resourceIcon("[ICON_");
    resourceIcon.Append(pResourceInfo->GetTypeName());
    resourceIcon.AppendLiteral("]");
    szString << resourceIcon.c_str();
    GameCore::Reporting::AddString(*pkResults, 0x87150719, szString);
    return false;
}

// Linux XP2 RVA 0x2bcc860
bool GameCore::Map::Resource::Manager::HasResourceInTerritory(
    const GameCore::Player::Instance& kPlayer, GameCore::ResourceTypes eResource) {
    if (eResource == GameCore::ResourceTypes::NO_RESOURCE) return false;
    const GameCore::Player::Cities& kCityList = kPlayer.GetCities();
    for (const GameCore::City::Instance& city : kCityList) {
        if (city.GetResources().CountLocalResourceTypes(eResource, false) > 0) return true;
    }
    return false;
}
