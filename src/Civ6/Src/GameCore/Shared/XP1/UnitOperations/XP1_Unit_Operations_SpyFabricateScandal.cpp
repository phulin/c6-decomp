#include "Civ6/Src/GameCore/Shared/XP1/UnitOperations/XP1_Unit_Operations_SpyFabricateScandal.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditEspionage.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParameters.inl"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Reconstruction/inc/GameCore/Definitions/GetUnitDefinitions.hpp"
#include "Reconstruction/inc/GameCore/Rules/Espionage/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.parts/EspionageEscaping.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Signals.inl"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_NameManager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.inl"
#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.h"
#include "Civ6/Src/GameCore/Shared/Random.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/MakeDelegate.inl"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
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
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Configuration.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EditGame.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/TradeParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/WaterDamageParameters.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.parts/InstanceEstablished.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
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
#include "Civ6/Src/GameCore/Shared/Signals.parts/CollectorDefault.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/TreasuryAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditDiplomacy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/CultureAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditReligion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditTreasury.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/AliveIDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerTeams.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerLocalPlayer.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerMinorIDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/OffMapSpy.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.parts/Espionage.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.parts/EspionageOperation.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/ReligionInitiation.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/PlunderFaith.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/ReligionHealCharges.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/SightModifiers.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate4.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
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
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParameters.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributes.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/CapturedSpy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/CasusBelliData.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/CityWithSources.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/Diplomacy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.parts/DiplomacyBlackboard.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/Espionage.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/MissionHistoryRecord.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/UnitID.auto.inl"
#include "Reconstruction/auto/GameCore/Reporting/Notification/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Espionage.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/SightModifiers.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.inl"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"

namespace GameCore::Unit::Operations::XP1 {

// Linux XP2 RVA 0x2dbae70
void SpyFabricateScandal::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2dbaf10
UnitOperationTypes SpyFabricateScandal::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2dbb0e0
void SpyFabricateScandal::Start(Unit::Instance *pkUnit, const Node &kNode, StartData &kCallerData) {
    const auto operation = static_cast<UnitOperationTypes>(GetHash());
    const int turns = Rules::Espionage::Get().GetTimeToComplete(operation, pkUnit);
    pkUnit->EditEspionage().SetOperation(operation);
    pkUnit->EditEspionage().SetOperationEndTurn(Context::Globals::GetGame()->GetCurrentGameTurn() + turns);
    Context::Globals::EditPlayer(pkUnit->GetOwner()).EditDiplomacy().RecheckVisibilityOn(pkUnit->GetPlot()->GetOwner());
    kCallerData.bAction = true;
    Reporting::Event::Send(Reporting::Event::Type(0x3d4006f2u, GetHash()), pkUnit->GetComponentID(), 0);
}

// Linux XP2 RVA 0x2dbb1d0
bool SpyFabricateScandal::Update(Unit::Instance * pkUnit, const Node & kNode, ProcessingData & kCallerData) {
    pkUnit->FinishMoves();
    kCallerData.bDone = false;
    return false;
}

// Linux XP2 RVA 0x2dbb1f0
bool SpyFabricateScandal::CheckComplete(Unit::Instance * pkUnit, const Node & kNode, ProcessingData & kCallerData) {
    kCallerData.bDone = false;
    return true;
}

// Linux XP2 RVA 0x2dbb2b0
int SpyFabricateScandal::GetTimeToComplete(Unit::Instance * pkUnit) const {
    const auto type = static_cast<UnitOperationTypes>(GetHash());
    return Rules::Espionage::Get().GetTimeToComplete(type, pkUnit);
}

// Linux XP2 RVA 0x2dbaf70
bool SpyFabricateScandal::CanStart(const Unit::Instance *pkUnit, const Operation &, const Map::Plot::Instance *pkPlot, bool, ResultsType *) const {
    if (pkUnit) {
        const auto *unitDefinition = Definitions::GetUnitDefinitions().At(static_cast<uint>(pkUnit->GetType()));
        if (unitDefinition && !unitDefinition->IsSpy()) return false;
        if (!pkUnit->GetLocation().IsValid()) return false;
        if (!pkPlot->GetLocation().IsValid()) return false;
        if (!pkPlot->IsCity()) return false;
        if (pkUnit->GetEspionage().GetOperation() != UnitOperationTypes::NO_OPERATION) return false;
        if (pkPlot->GetOwner() == pkUnit->GetOwner()) return false;
        if (Context::Globals::GetPlayer(pkPlot->GetOwner()).GetLevel() != CivilizationLevelTypes::CIVILIZATION_LEVEL_CITY_STATE) return false;

        const auto *city = City::CManager::GetCity(pkPlot->GetCityAttributes().GetOwningCity());
        if (!HasEnvoysToRemove(pkUnit, city)) return false;
        return !Rules::Espionage::Get().DoesPlayerHaveMissionUnderwayAt(pkUnit->GetOwner(), GetOperationType(), pkPlot->GetLocation());
    }
    return false;
}

// Linux XP2 RVA 0x2dbb200
bool SpyFabricateScandal::TurnStartCheck(Unit::Instance *pkUnit) {
    const auto *pkCity = City::CManager::GetCity(pkUnit->GetPlot()->GetCityAttributes().GetOwningCity());
    if (!HasEnvoysToRemove(pkUnit, pkCity)) {
        const auto operation = static_cast<UnitOperationTypes>(GetHash());
        Rules::Espionage::Get().AbortMission(operation, pkUnit);
        return true;
    }
    if (pkUnit->GetEspionage().GetOperationEndTurn() <= Context::Globals::GetGame()->GetCurrentGameTurn()) {
        ResolveOperation(pkUnit);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2dbbe70
bool SpyFabricateScandal::HasEnvoysToRemove(const Unit::Instance *pkUnit, const City::Instance *pkCity) const {
    if (pkCity) return Context::Globals::EditPlayer(pkCity->GetOwner()).GetInfluence().GetEnemyNonVirtualTokensReceived(pkUnit->GetOwner()) > 0;
    return false;
}

// Linux XP2 RVA 0x2dbbec0
SpyFabricateScandal::AffectedPlayerList SpyFabricateScandal::RemoveGovernors(Unit::Instance *pkUnit, City::Instance *pkCity) {
    AffectedPlayerList aList;
    for (const auto playerID : Context::Globals::GetPlayerManager().GetAliveMajorIDs()) {
        if (playerID == pkUnit->GetOwner()) continue;
        Player::Governors &kGovernors = Player::Governors::Edit(playerID);
        const Governor::Instance *pkCityGovernor = kGovernors.GetAssignedGovernor(pkCity);
        if (pkCityGovernor) {
            GovernorTypes eGovernor = pkCityGovernor->GetType();
            if (eGovernor != GovernorTypes::NO_GOVERNOR) {
                Governor::Instance *pkGovernor = kGovernors.EditGovernor(eGovernor);
                if (pkGovernor) {
                    kGovernors.UnassignGovernor(pkGovernor, false, true);
                    aList.push_back(playerID);
                }
            }
        }
    }
    return aList;
}

// Linux XP2 RVA 0x2dbbfc0
SpyFabricateScandal::AffectedPlayerList SpyFabricateScandal::RemoveEnvoys(Unit::Instance *pkUnit, City::Instance *pkCity) {
    AffectedPlayerList aList;
    int iNumToRemove = Context::Globals::GetParameters()->ESPIONAGE_FABRICATE_SCANDAL_BASE_ENVOYS_REMOVED() +
        pkUnit->GetExperience().GetLevel() * Context::Globals::GetParameters()->ESPIONAGE_FABRICATE_SCANDAL_LEVEL_ENVOYS_REMOVED();
    Player::Instance &kCSPlayer = Context::Globals::EditPlayer(pkCity->GetOwner());
    int iTotal = kCSPlayer.GetInfluence().GetTotalTokensReceived();
    int iTotalAvailableForRemoval = iTotal - kCSPlayer.GetInfluence().GetTokensReceived(pkUnit->GetOwner());
    if (iTotalAvailableForRemoval <= iNumToRemove) {
        for (const auto playerID : Context::Globals::GetPlayerManager().GetAliveMajorIDs()) {
            if (playerID != pkUnit->GetOwner()) {
                int iTokensPresent = kCSPlayer.GetInfluence().GetTokensReceived(playerID);
                if (iTokensPresent > 0) {
                    kCSPlayer.EditInfluence().ChangeTokensReceived(playerID, -iTokensPresent);
                    aList.push_back(playerID);
                }
            }
        }
    } else {
        aList = DistributeEnvoyRemoval(pkCity->GetOwner(), pkUnit->GetOwner(), iNumToRemove);
    }
    return aList;
}

// Linux XP2 RVA 0x2dbc1b0
SpyFabricateScandal::AffectedPlayerList SpyFabricateScandal::DistributeEnvoyRemoval(PlayerTypes eCSPlayer, PlayerTypes eSpyPlayer, int iNumToRemove) {
    struct PlayerEnvoyRecord {
        int iReceived;
        int iRemoved;
        PlayerTypes ePlayer;

        int GetEnvoys() {
            return iReceived - iRemoved;
        }
    };

    AffectedPlayerList aList;
    Player::Instance &kCSPlayer = Context::Globals::EditPlayer(eCSPlayer);
    eastl::vector<PlayerEnvoyRecord, eastl::allocator> aEnvoyInfo;
    for (const auto playerID : Context::Globals::GetPlayerManager().GetAliveMajorIDs()) {
        if (playerID == eSpyPlayer) continue;
        PlayerEnvoyRecord kRecord;
        kRecord.iReceived = kCSPlayer.GetInfluence().GetTokensReceived(playerID);
        kRecord.iRemoved = 0;
        kRecord.ePlayer = playerID;
        aEnvoyInfo.push_back(kRecord);
    }

    int iNumRemoved = 0;
    while (iNumRemoved < iNumToRemove) {
        int iMostEnvoysSeen = 0;
        PlayerTypes eMostEnvoyPlayer = static_cast<PlayerTypes>(-1);
        eastl::vector<PlayerTypes, eastl::allocator> aTiedPlayers;
        aTiedPlayers.clear();
        for (PlayerEnvoyRecord kRecord : aEnvoyInfo) {
            const int iEnvoys = kRecord.GetEnvoys();
            if (iEnvoys > iMostEnvoysSeen) {
                eMostEnvoyPlayer = kRecord.ePlayer;
                aTiedPlayers.clear();
                iMostEnvoysSeen = iEnvoys;
            } else if (iEnvoys == iMostEnvoysSeen) {
                aTiedPlayers.push_back(kRecord.ePlayer);
            }
        }

        if (aTiedPlayers.size() > 0) {
            aTiedPlayers.push_back(eMostEnvoyPlayer);
            const int iRemaining = iNumToRemove - iNumRemoved;
            if (iRemaining >= static_cast<int>(aTiedPlayers.size())) {
                for (auto eTiedPlayer : aTiedPlayers) {
                    auto it = eastl::find_if(aEnvoyInfo.begin(), aEnvoyInfo.end(),
                        // Linux XP2 RVA 0x2dbcc40
                        [&eTiedPlayer](const PlayerEnvoyRecord &kRecord) {
                            return kRecord.ePlayer == eTiedPlayer;
                        });
                    if (it != aEnvoyInfo.end()) {
                        ++it->iRemoved;
                        ++iNumRemoved;
                    }
                }
            } else {
                AffectedPlayerList aPlayersLosingOne;
                GameCore::Random::RandomNumberDelegate fcn = fastdelegate::MakeDelegate(
                    Context::Globals::GetGame(), &GameCore::Game::Instance::GetRandNum);
                for (int iI = 0; iI < iRemaining; ++iI) {
                    const int iChoice = fcn(static_cast<unsigned short>(aTiedPlayers.size()), "FabricateScandal Tied Envoy Choice");
                    aPlayersLosingOne.push_back(aTiedPlayers[iChoice]);
                    aTiedPlayers.erase(&aTiedPlayers[iChoice]);
                }
                for (auto eLosingPlayer : aPlayersLosingOne) {
                    auto it = eastl::find_if(aEnvoyInfo.begin(), aEnvoyInfo.end(),
                        // Linux XP2 RVA 0x2dbcc50
                        [&eLosingPlayer](const PlayerEnvoyRecord &kRecord) {
                            return kRecord.ePlayer == eLosingPlayer;
                        });
                    if (it != aEnvoyInfo.end()) {
                        ++it->iRemoved;
                        ++iNumRemoved;
                    }
                }
            }
        } else {
            int iSecondMost = 0;
            for (PlayerEnvoyRecord kRecord : aEnvoyInfo) {
                if (kRecord.ePlayer != eMostEnvoyPlayer) {
                    const int iEnvoys = kRecord.GetEnvoys();
                    if (iEnvoys >= iSecondMost) iSecondMost = iEnvoys;
                }
            }
            int iNumToRemoveFromMost = iMostEnvoysSeen - iSecondMost;
            if (iNumToRemoveFromMost > iNumToRemove) iNumToRemoveFromMost = iNumToRemove;
            auto it = eastl::find_if(aEnvoyInfo.begin(), aEnvoyInfo.end(),
                // Linux XP2 RVA 0x2dbcc60
                [&eMostEnvoyPlayer](const PlayerEnvoyRecord &kRecord) {
                    return kRecord.ePlayer == eMostEnvoyPlayer;
                });
            if (it != aEnvoyInfo.end() && iNumToRemoveFromMost > 0) {
                it->iRemoved += iNumToRemoveFromMost;
                iNumRemoved += iNumToRemoveFromMost;
            }
        }
    }

    for (const PlayerEnvoyRecord kRecord : aEnvoyInfo) {
        if (kRecord.iRemoved <= 0) continue;
        kCSPlayer.EditInfluence().ChangeTokensReceived(kRecord.ePlayer, -kRecord.iRemoved);
        aList.push_back(kRecord.ePlayer);
    }
    return aList;
}

// Linux XP2 RVA 0x2dbb420
void SpyFabricateScandal::ResolveOperation(Unit::Instance *pkUnit) {
    UnitOperationTypes eOperation = static_cast<UnitOperationTypes>(GetHash());
    Unit::Instance *pkCounterSpy = Rules::Espionage::Get().GetCounterSpy(pkUnit->GetLocation());
    City::Instance *pkCity = City::CManager::EditCity(pkUnit->GetPlot()->GetCityAttributes().GetOwningCity());
    int iPlotIndex = pkUnit->GetPlot()->GetIndex();

    if (!pkCity) {
        Manager::Edit().SetActivityType(pkUnit, UnitActivityTypes::ACTIVITY_AWAKE);
        pkUnit->EditEspionage().SetOperation(UnitOperationTypes::NO_OPERATION);
        pkUnit->EditEspionage().SetOperationEndTurn(0);
        return;
    }

    auto eResult = Rules::Espionage::Get().GetEspionageResult(eOperation, pkUnit, pkCounterSpy);
    if (pkUnit->GetPlot()->IsCity()) {
        if (Context::Globals::GetPlayer(pkUnit->GetPlot()->GetOwner()).IsMinor()) {
            if (eResult == Rules::EspionageResultTypes::ESPIONAGE_CAPTURED)
                eResult = Rules::EspionageResultTypes::ESPIONAGE_KILLED;
        }
    }

    switch (eResult) {
    case Rules::EspionageResultTypes::ESPIONAGE_SUCCESS_UNDETECTED: {
        AffectedPlayerList govList = RemoveGovernors(pkUnit, pkCity);
        AffectedPlayerList envoyList = RemoveEnvoys(pkUnit, pkCity);
        Context::Globals::GetGame()->GetSignals().OnSpyFabricateScandal.Dispatch(pkUnit->GetOwner(), pkCity, false);
        Rules::Espionage::Get().JumpToCityCenter(pkUnit, UnitOperationTypes::NO_OPERATION);
        Rules::Espionage::Get().LevelUpSpy(pkUnit);
        Rules::Espionage::Get().ResetSpyData(pkUnit);
        Manager::Edit().SetActivityType(pkUnit, UnitActivityTypes::ACTIVITY_AWAKE);

        Localization::String szSummary;
        szSummary = Localization::Lookup("LOC_NOTIFICATION_SPY_FABRICATE_SCANDAL_SUMMARY");
        szSummary << pkUnit->GetName();
        szSummary << pkCity->GetName();
        Localization::String szMessage;
        szMessage = Localization::Lookup("LOC_NOTIFICATION_SPY_FABRICATE_SCANDAL_MESSAGE");
        Reporting::Notification::Send(pkUnit->GetOwner(), 0xb8d11e4bu, pkUnit->GetComponentID(), szMessage, szSummary);

        for (auto ePlayer : envoyList) {
            szSummary = Localization::Lookup("LOC_NOTIFICATION_SPY_ENEMY_FABRICATE_SCANDAL_SUMMARY");
            szSummary << pkCity->GetName();
            szMessage = Localization::Lookup("LOC_NOTIFICATION_SPY_ENEMY_FABRICATE_SCANDAL_MESSAGE");
            Reporting::Notification::Send(ePlayer, 0x26235ad5u, pkUnit->GetLocation(), szMessage, szSummary);
        }
        break;
    }
    case Rules::EspionageResultTypes::ESPIONAGE_SUCCESS_MUST_ESCAPE: {
        AffectedPlayerList govList = RemoveGovernors(pkUnit, pkCity);
        AffectedPlayerList envoyList = RemoveEnvoys(pkUnit, pkCity);
        Context::Globals::GetGame()->GetSignals().OnSpyFabricateScandal.Dispatch(pkUnit->GetOwner(), pkCity, true);
        Rules::Espionage::Get().LevelUpSpy(pkUnit);

        Localization::String szSummary;
        szSummary = Localization::Lookup("LOC_NOTIFICATION_SPY_FABRICATE_SCANDAL_SUMMARY");
        szSummary << pkUnit->GetName();
        szSummary << pkCity->GetName();
        Localization::String szMessage;
        szMessage = Localization::Lookup("LOC_NOTIFICATION_SPY_FABRICATE_SCANDAL_MESSAGE");
        Reporting::Notification::Send(pkUnit->GetOwner(), 0xb8d11e4bu, pkUnit->GetComponentID(), szMessage, szSummary);

        for (auto ePlayer : envoyList) {
            szSummary = Localization::Lookup("LOC_NOTIFICATION_SPY_ENEMY_FABRICATE_SCANDAL_SUMMARY");
            szSummary << pkCity->GetName();
            szMessage = Localization::Lookup("LOC_NOTIFICATION_SPY_ENEMY_FABRICATE_SCANDAL_MESSAGE");
            Reporting::Notification::Send(ePlayer, 0x26235ad5u, pkUnit->GetLocation(), szMessage, szSummary);
        }

        pkUnit->EditEspionage().SetIsEscaping(true);
        Manager::Edit().SetActivityType(pkUnit, UnitActivityTypes::ACTIVITY_SLEEP);
        Context::Globals::EditPlayer(pkUnit->GetOwner()).EditEspionage().CheckNotifications();
        break;
    }
    case Rules::EspionageResultTypes::ESPIONAGE_FAIL_UNDETECTED:
        Rules::Espionage::Get().ResetFailedSpy(eOperation, pkUnit);
        break;
    case Rules::EspionageResultTypes::ESPIONAGE_FAIL_MUST_ESCAPE:
        pkUnit->EditEspionage().SetIsEscaping(true);
        Manager::Edit().SetActivityType(pkUnit, UnitActivityTypes::ACTIVITY_SLEEP);
        Context::Globals::EditPlayer(pkUnit->GetOwner()).EditEspionage().CheckNotifications();
        break;
    case Rules::EspionageResultTypes::ESPIONAGE_CAPTURED:
        Rules::Espionage::Get().AwardCounterYield(pkUnit, pkCity->GetOwner());
        Rules::Espionage::Get().CaptureSpy(eOperation, pkUnit, pkCounterSpy);
        if (pkCounterSpy) Rules::Espionage::Get().RewardCounterSpy(eOperation, eResult, pkCounterSpy);
        break;
    case Rules::EspionageResultTypes::ESPIONAGE_KILLED:
        Rules::Espionage::Get().AwardCounterYield(pkUnit, pkCity->GetOwner());
        Rules::Espionage::Get().KillSpy(eOperation, pkUnit, pkCounterSpy);
        if (pkCounterSpy) Rules::Espionage::Get().RewardCounterSpy(eOperation, eResult, pkCounterSpy);
        break;
    default:
        break;
    }

    if (!pkUnit->GetEspionage().IsEscapingSpy())
        pkUnit->EditEspionage().SetOperation(UnitOperationTypes::NO_OPERATION);
    pkUnit->EditEspionage().SetOperationEndTurn(0);

    int iNameIndex = Context::Globals::GetPlayer(pkUnit->GetOwner())
                         .GetNameManager().GetIndexFromCitizenName(pkUnit->GetName());
    Context::Globals::EditPlayer(pkUnit->GetOwner()).EditEspionage().AddSpyMission(
        iNameIndex, eOperation, pkCity->GetOwner(), iPlotIndex, pkCity->GetID(), eResult, (pkUnit->GetExperience().GetLevel() + pkUnit->GetExperience().CanPromote()), -1);
}

// Linux XP2 RVA 0x2dbc800
bool SpyFabricateScandal::Deactivate(Unit::Instance * pkUnit, const Node & kNode) {
    if (!pkUnit->GetEspionage().IsEscapingSpy()) {
        Rules::Espionage::Get().JumpToCityCenter(pkUnit, UnitOperationTypes::NO_OPERATION);
        Manager::Edit().SetActivityType(pkUnit, UnitActivityTypes::ACTIVITY_AWAKE);
        Rules::Espionage::Get().ResetSpyData(pkUnit);
    }
    return BaseHandler::Deactivate(pkUnit, kNode);
}

// Linux XP2 RVA 0x2dbb2e0
Localization::String SpyFabricateScandal::GetOperationConfirmationText(GameCore::Unit::Instance * pkUnit) const {
    const Localization::String text = Localization::Lookup("LOC_ESPIONAGE_FABRICATE_SCANDAL_REWARD");
    return Rules::Espionage::Get().BuildOperationConfirmationText(static_cast<GameCore::UnitOperationTypes>(GetHash()), pkUnit, text);
}

// Linux XP2 RVA 0x2dbb3a0
Localization::String SpyFabricateScandal::GetOperationDetailText(
    GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const {
    const int iBase = Context::Globals::GetParameters()->ESPIONAGE_FABRICATE_SCANDAL_BASE_ENVOYS_REMOVED();
    const int iEnvoys = iBase + pkUnit->GetExperience().GetLevel() *
        Context::Globals::GetParameters()->ESPIONAGE_FABRICATE_SCANDAL_LEVEL_ENVOYS_REMOVED();
    Localization::String text = Localization::Lookup("LOC_ESPIONAGE_FABRICATE_SCANDAL_ESTIMATE");
    text << iEnvoys;
    return text;
}

// Linux XP2 RVA 0x2dbaea0
SpyFabricateScandal * SpyFabricateScandal::Create() {
    return new (Platform::GetMemBlockType(),
        C6_SRC_SHARED_XP1_UNIT_OPERATIONS("XP1_Unit_Operations_SpyFabricateScandal.cpp"),
        40, 51, 0) SpyFabricateScandal();
}

// Linux XP2 RVA 0x2dbaf40
SpyFabricateScandal::SpyFabricateScandal() {
    m_uiOperationTypeHash = GetOperationHash();
}

} // namespace GameCore::Unit::Operations::XP1
