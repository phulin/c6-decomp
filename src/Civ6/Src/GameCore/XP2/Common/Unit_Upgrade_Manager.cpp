#include "Civ6/Src/GameCore/XP2/Common/Unit_Upgrade_Manager.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CivilizationLevel.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_XP2.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Reconstruction/inc/GameCore/Definitions/GetUnitDefinitions.hpp"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Reconstruction/inc/GameCore/Rules/Units/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Units.h"
#include "Reconstruction/inc/GameCore/Rules/Movement/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Movement.h"
#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Reconstruction/inc/GameCore/Reporting/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Game_IInstance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_Base.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Reconstruction/src/GameCore/Definition/DefinitionCollectionWithTypeIndexIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Reconstruction/src/GameCore/Definition/TechGoalPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/Resource.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/ResourceDistrictValue.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_XP2.parts/Unit_XP2Resources.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_XP2.parts/Unit_XP2Disasters.inl"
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
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/InstancePlayers.inl"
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
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/AliveIDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerTeams.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerLocalPlayer.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerMinorIDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.parts/ResourcesAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.parts/Treasury.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.parts/TreasuryUnitMaintenance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.parts/Units.inl"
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
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate2.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CivilizationLevel.parts/CivilizationLevel.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/Resource.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_XP2.parts/Unit_XP2.auto.inl"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParameters.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.inl"
#include "Reconstruction/auto/GameCore/Map/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributes.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.parts/Resources.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.parts/Treasury.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.parts/Units.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Units_Shared.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitReplace.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/SightModifiers.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.inl"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"

#include <vector>

namespace GameCore::Unit::Upgrade {

// Linux XP2 RVA 0x2c48b80
void Manager::Initialize(Game::IInstance* pkParent) {
    if (pkParent) m_pkParent = pkParent;
}

// Linux XP2 RVA 0x2c48bd0
UnitTypes Manager::GetUpgradeUnitType(const Instance* pkUnit) const {
    if (pkUnit != nullptr) {
        auto kDefinition = pkUnit->GetDefinition();
        if (kDefinition) {
            const auto* pkPlayer = GameCore::Player::Manager::Get().GetValidPlayer(pkUnit->GetOwner());
            if (pkPlayer)
                return GameCore::Rules::Units::Get().GetAvailableUpgrade(kDefinition, pkPlayer);
        }
    }
    return UnitTypes::NO_UNIT;
}

// Linux XP2 RVA 0x2c48c40
int Manager::GetUpgradeCost(const Instance* pkUnit) const {
    if (!pkUnit) return 0;
    const auto upgrade = GetUpgradeUnitType(pkUnit);
    const auto* player = Player::Manager::Get().GetValidPlayer(pkUnit->GetOwner());
    if (!player) return 0;
    auto& rules = Rules::Units::Get();
    const auto type = pkUnit->GetType();
    const auto discount = pkUnit->GetUpgradeDiscount();
    return rules.GetUpgradeCost(type, upgrade, player, discount, pkUnit->GetMilitaryFormation(), pkUnit);
}

// Linux XP2 RVA 0x2c48ce0
bool Manager::CanUpgrade(const Instance* pkUnit, bool exclusionTest, Commands::ResultsType* pkResults) const {
    if (!pkUnit) return false;
    if (pkUnit->IsBarbarian()) return false;

    const UnitTypes eUpgradeType = GetUpgradeUnitType(pkUnit);
    if (eUpgradeType == UnitTypes::NO_UNIT) return false;

    if (pkResults)
        pkResults->SetVariant(0x3c0dec5bu, static_cast<unsigned int>(eUpgradeType));

    bool bCanUpgrade = true;
    if (exclusionTest) return bCanUpgrade;

    const GameCore::PlayerTypes eOwner = pkUnit->GetOwner();
    const GameCore::Player::Instance* pkPlayer = GameCore::Player::Manager::Get().GetValidPlayer(eOwner);
    if (!pkPlayer) return false;

    if (GameCore::FixedPoint(GetUpgradeCost(pkUnit)) > pkPlayer->GetTreasury().GetGoldBalance()) {
        bCanUpgrade = false;
        if (pkResults) {
            Localization::String kMessage("LOC_UNITOPERATION_UPGRADE_INSUFFICIENT_FUNDS");
            GameCore::Reporting::AddString(*pkResults, 0x87150719u, kMessage);
        }
    }

    if (!pkUnit->GetPlot()) return false;
    if (GameCore::Rules::Movement::Get().GetDiplomaticTerritory(eOwner, pkUnit->GetPlot()) !=
        static_cast<GameCore::TerritoryTypes>(1)) {
        bCanUpgrade = false;
        if (pkResults) {
            Localization::String kMessage("LOC_UNITOPERATION_UPGRADE_MUST_BE_IN_TERRITORY");
            GameCore::Reporting::AddString(*pkResults, 0x87150719u, kMessage);
        }
    }

    const auto& pkUpgradeDefinition =
        GameCore::Definitions::GetUnitDefinitions().At(static_cast<uint>(eUpgradeType));
    const GameCore::Definition::Resource* pkResource = pkUpgradeDefinition->GetStrategicResourceReference();
    if (pkResource) {
        if (const auto* pkPlot = pkUnit->GetPlot()) {
            const GameCore::CivilizationLevelTypes ePlayerLevel = pkPlayer->GetLevel();
            const GameCore::Definition::CivilizationLevel* pkCivilizationLevel =
                GameCore::Definitions::GetCivilizationLevelDefinitions().Find(static_cast<uint>(ePlayerLevel));
            if (!pkCivilizationLevel || !pkCivilizationLevel->IsIgnoresUnitStrategicResourceRequirements()) {
                const GameCore::Player::CityID kCityID = pkPlot->GetCityAttributes().GetOwningCity();
                if (kCityID.IsValid()) {
                    if (const auto* pkCity = GameCore::City::CManager::GetCity(kCityID)) {
                        const GameCore::Definition::Unit_XP2* pkUpgradeXP2Definition =
                            GameCore::Definitions::GetUnit_XP2Definitions().Find(pkUpgradeDefinition->GetTypeHash());
                        if (pkUpgradeXP2Definition) {
                            if (!pkCity->GetBuildQueue().CanIgnoreStrategicResourceRequirements() &&
                                !(pkPlayer->GetIgnoreStrategicResourceLevied() && pkUnit->IsLevied())) {
                                const GameCore::Player::Resources& kResources = pkPlayer->GetResources();
                                const int iAvailableResource = kResources.GetResourceAmount(
                                    static_cast<GameCore::ResourceTypes>(pkResource->GetCollectionIndex()),
                                    static_cast<GameCore::ResourceOwnershipTypes>(0), true);
                                const int iResourceCost = GetUpgradeResourceCost(pkUnit);
                                if (iAvailableResource < iResourceCost) {
                                    if (pkResults) {
                                        Localization::String kMessage;
                                        if (iAvailableResource > 0) {
                                            kMessage = Localization::Lookup(
                                                "LOC_UNIT_UPGRADE_REQUIRES_RESOURCE_AMOUNT_PARTIAL");
                                            kMessage << iResourceCost - iAvailableResource;
                                        } else {
                                            kMessage = Localization::Lookup(
                                                "LOC_UNIT_UPGRADE_REQUIRES_RESOURCE_AMOUNT");
                                            kMessage << iResourceCost;
                                        }

                                        String::Basic sResourceIcon("[ICON_");
                                        sResourceIcon.Append(pkResource->GetTypeName());
                                        sResourceIcon.Append("]");
                                        kMessage << sResourceIcon.c_str();
                                        kMessage << pkResource->GetName();
                                        GameCore::Reporting::AddString(*pkResults, 0x87150719u, kMessage);
                                    }
                                    return false;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return bCanUpgrade;
}

// Linux XP2 RVA 0x2c49160
int Manager::GetUpgradeResourceCost(const Instance* pkUnit) const {
    int iCost = 0;
    if (pkUnit->GetDefinition()) {
        const UnitTypes eUpgradeType = GetUpgradeUnitType(pkUnit);
        const GameCore::Definition::Unit* pkUpgradeDefinition =
            GameCore::Definitions::GetUnitDefinitions().At(static_cast<uint>(eUpgradeType));
        if (!pkUpgradeDefinition) return iCost;

        const GameCore::Definition::Resource* pkUpgradeResource =
            pkUpgradeDefinition->GetStrategicResourceReference();
        if (!pkUpgradeResource) return iCost;

        const uint iUpgradeResourceIndex = pkUpgradeResource->GetCollectionIndex();
        GameCore::Player::Instance& kPlayer = GameCore::Context::Globals::GetPlayer(pkUnit->GetOwner());

        if (pkUnit->GetDefinition()->GetStrategicResourceReference() &&
            iUpgradeResourceIndex != pkUnit->GetDefinition()->GetStrategicResourceReference()->GetCollectionIndex()) {
            iCost = kPlayer.GetUnits().GetResourceCost(eUpgradeType, pkUnit->GetMilitaryFormation());
        } else {
            iCost = 0;
        }

        if (pkUnit->IsLevied()) {
            GameCore::FixedPoint xCost(iCost);
            const int iDiscount = kPlayer.GetTreasury().GetLeviedUnitUpgradeDiscountPercent();
            xCost -= xCost * GameCore::FixedPoint(static_cast<float>(iDiscount) / 100.0f);

            const int iMinimumCost = GameCore::Context::Globals::GetParameters()->UPGRADE_MINIMUM_COST_LEVY();
            if (xCost < GameCore::FixedPoint(iMinimumCost)) {
                const int iAdjustedMinimum = GameCore::Rules::Economic::Get().AdjustForGameSpeed(iMinimumCost);
                xCost = iAdjustedMinimum;
            }
            iCost = xCost.AsInt();
        }

        if (iCost <= 0) return 0;

        const GameCore::FixedPoint xCostDiscount = kPlayer.GetUnits().GetUpgradeCostModifier() *
                                                    GameCore::FixedPoint(iCost);
        const int iFinalCost = iCost - xCostDiscount.AsInt();
        if (iFinalCost <= 1) return 1;
        return iFinalCost;
    }
    return iCost;
}

// Linux XP2 RVA 0x2c49380
Instance* Manager::GoodyHutUpgradeUnit(Instance* pkUnit) {
    if (!GameCore::Rules::Units::Get().CanUpgradeUnitWithGoodyHut(pkUnit)) return pkUnit;

    GameCore::Player::Instance& kPlayer = GameCore::Context::Globals::GetPlayer(pkUnit->GetOwner());
    const UnitTypes eUpgradeType = GameCore::Rules::Units::Get().GetUpgradeUnitTypeForGoodyHut(pkUnit);
    const int iDamage = pkUnit->GetDamage();
    const int iExperience = pkUnit->GetExperience().GetExperiencePoints();
    const int iLevel = pkUnit->GetExperience().GetLevel();
    const bool bCanPromote = pkUnit->GetExperience().CanPromote();
    const int iBuildCharges = pkUnit->GetBuildCharges();

    GameCore::Map::Plot::Instance* pkPlot = GameCore::Map::Edit().EditPlot(pkUnit->GetLocation());
    if (pkPlot) {
        GameCore::Map::Edit().GetImprovementBuilder().SetImprovementType(
            pkPlot,
            static_cast<GameCore::ImprovementTypes>(-1), static_cast<GameCore::PlayerTypes>(-1),
            static_cast<GameCore::DirectionTypes>(-1), false);
    }

    GameCore::Unit::Manager& kUnitManager = GameCore::Unit::Manager::Edit();
    Instance* pkUpgradedUnit = kUnitManager.InitUnit(&kPlayer, eUpgradeType, pkUnit->GetLocation());
    if (!pkUpgradedUnit) return pkUnit;

    GameCore::Unit::Manager::Edit().Kill(pkUnit, true, static_cast<GameCore::PlayerTypes>(-1));
    pkUpgradedUnit->SetEmbarked(pkUnit->IsEmbarked());
    if (iDamage > 0) pkUpgradedUnit->SetDamage(iDamage);
    if (iLevel > 0) pkUpgradedUnit->EditExperience().SetLevel(iLevel);
    if (iExperience > 0) pkUpgradedUnit->EditExperience().ChangeExperience(iExperience);
    if (iBuildCharges > 0) pkUpgradedUnit->ChangeBuildCharges(iBuildCharges);
    pkUpgradedUnit->EditExperience().ResetCanPromote(bCanPromote);

    const int iPromotionCount = static_cast<int>(GameCore::Definitions::GetUnitPromotionDefinitions().GetCount());
    std::vector<GameCore::UnitPromotionTypes> promotions;
    for (int i = 0; i < iPromotionCount; ++i) {
        if (pkUnit->GetExperience().HasPromotion(static_cast<GameCore::UnitPromotionTypes>(i)))
            promotions.push_back(static_cast<GameCore::UnitPromotionTypes>(i));
    }
    for (GameCore::UnitPromotionTypes ePromotion : promotions)
        pkUpgradedUnit->EditExperience().SetPromotion(ePromotion);

    pkUpgradedUnit->SetProcessedTurn(true);
    return pkUpgradedUnit;
}

// Linux XP2 RVA 0x2c49340
ResourceTypes Manager::ResourceForUpgrade(const Instance* pkUnit) const {
    if (pkUnit) {
        const auto upgrade = GetUpgradeUnitType(pkUnit);
        if (upgrade == UnitTypes::NO_UNIT) return ResourceTypes::NO_RESOURCE;
        const auto* resource = Definitions::GetUnitDefinitions().At(static_cast<uint>(upgrade))->GetStrategicResourceReference();
        if (resource) return static_cast<ResourceTypes>(resource->GetCollectionIndex());
        return ResourceTypes::NO_RESOURCE;
    }
    return ResourceTypes::NO_RESOURCE;
}

// Linux XP2 RVA 0x2c48a20
const Upgrade::Manager& Manager::Get() {
    return *static_cast<const Manager*>(Game::GetInstance().GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2c48a40
Upgrade::Manager& Manager::Edit() {
    return *static_cast<Manager*>(Game::GetInstance().EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2c48a60
void Manager::RegisterComponent(const char* pszComponentID, Game::CreateComponentFunc kFunc) {
    ms_uiComponentIndex = Game::GetInstance().RegisterComponent(pszComponentID, kFunc);
    ms_uiComponentID = Utilities::MakeHash(pszComponentID);
}

// Linux XP2 RVA 0x2c48ae0
Upgrade::Manager* Manager::CreateComponent() {
    return new (Platform::GetMemBlockType(),
        C6_SRC_XP2_COMMON("Unit_Upgrade_Manager.cpp"),
        42, 51, 0) Manager();
}

// Linux XP2 RVA 0x2c48ba0
void Manager::Reset() {
    auto* parent = m_pkParent;
    Uninitialize();
    Initialize(parent);
}

uint Manager::ms_uiComponentIndex = ~0u;

// Linux XP2 RVA 0x3c068a8
uint Manager::ms_uiComponentID;

// Linux XP2 RVA 0x2c48b70
Game::Instance& Manager::EditParent() {
    return *static_cast<Game::Instance*>(m_pkParent);
}

} // namespace GameCore::Unit::Upgrade

// Linux XP2 RVA 0x2c48b90
void GameCore::Unit::Upgrade::Manager::Uninitialize() {
}
