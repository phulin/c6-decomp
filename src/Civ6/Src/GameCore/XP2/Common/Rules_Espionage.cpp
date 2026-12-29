#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Signals.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditDiplomacy.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_NameManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.inl"
#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_SpyCounterspy.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/MakeDelegate.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Reconstruction/inc/GameCore/Rules/Espionage/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Rules_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/Instance.inl"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation.parts/UnitOperation.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/InstanceLocation.inl"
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
#include "Civ6/Src/GameCore/Shared/Signals.parts/CollectorDefault.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/Culture.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/DiplomacyPlayerAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/Diplomacy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/GrievanceDecay.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/Districts.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/TreasuryAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceID.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/OffMapSpy.inl"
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
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.parts/BaseHandler.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/ReligionInitiation.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/PlunderFaith.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/ReligionHealCharges.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/SightModifiers.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate4.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/OStream.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/District.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation.parts/UnitOperation.auto.inl"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParameters.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributes.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/BuildingFavor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/CapturedSpy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/CasusBelliData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/CityWithSources.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/CultureBombTrigger.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/Diplomacy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.parts/DiplomacyBlackboard.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictAndBuildingsCreateUnitWithAbilityByClass.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictCreateUnit.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictCreateYield.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictUnlockCivic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictUnlockTech.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/Districts.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/Espionage.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/FeatureUnlock.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/GreatWorkObjectTourismModifier.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/MissionHistoryRecord.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/PolicyFavor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/TourismIntoFavor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.parts/Treasury.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/UnitID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.parts/Units.auto.inl"
#include "Reconstruction/auto/GameCore/Reporting/Notification/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Espionage.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/SightModifiers.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.inl"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Espionage_Shared.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Player_Shared.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"

namespace GameCore::Rules::Espionage {

// Linux XP2 RVA 0x2be6280
bool Instance::IsKindOf(uint type) const {
    if (type == 0 || type == 0x34668093) return true;
    return false;
}

// Linux XP2 RVA 0x2be62a0
bool Instance::IsFinalKindOf(uint type) const {
    return type == 0x34668093;
}

static Instance* ms_pkInstance = nullptr;

static void AddCityName(Localization::String& summary, const City::Instance* city);

// Linux XP2 RVA 0x2be61f0
IInstance* Create() {
    if (!ms_pkInstance) {
        ms_pkInstance = new (Platform::GetMemBlockType(),
            C6_SRC_XP2_COMMON("Rules_Espionage.cpp"),
            51, 51, 0) Instance;
    }
    return ms_pkInstance;
}

// Linux XP2 RVA 0x2be6270
Instance& Get() { return *ms_pkInstance; }

// Linux XP2 RVA 0x2be62e0
void Instance::Read(::Serialization::IStream& stream) { stream >> m_uiLastReadVersion; }

// Linux XP2 RVA 0x2be6300
void Instance::Initialize() { m_uiLastReadVersion = 0; }

// Linux XP2 RVA 0x2be6320
void Instance::Uninitialize() {
    delete ms_pkInstance;
    ms_pkInstance = nullptr;
}

static constexpr int iThreeDieSixProb[] = {
    0, 0, 0, 1, 3, 6, 10, 15, 21, 25, 27, 27, 25, 21, 15, 10, 6, 3, 1
};

// Linux XP2 RVA 0x2be6350
GameCore::Rules::EspionageResultTypes Instance::GetEspionageResult(
    UnitOperationTypes operation, Unit::Instance* spy, Unit::Instance* counter) {
    Random::RandomNumberDelegate rndFcn = fastdelegate::MakeDelegate(
        Context::Globals::GetGame(), &Game::Instance::GetRandNum);
    Utilities::WeightedVector<int, 1> weightedResults;
    ResultsArray results = GetResultsArray(operation, spy, counter, PlotCoord(spy->GetLocation()));
    for (int i = 0; i < 6; ++i) weightedResults.push_back(i, results[static_cast<uint>(i)]);
    return static_cast<Rules::EspionageResultTypes>(
        weightedResults.ChooseByWeight(&rndFcn, "Rolling Espionage Result"));
}

// Linux XP2 RVA 0x2be6470
Instance::ResultsArray Instance::GetResultsArray(UnitOperationTypes operation, const Unit::Instance* spy,
                                                const Unit::Instance* counter, const PlotCoord& location) {
    ResultsArray weights;
    weights.resize(6, 0);
    const int roll = ComputeNeededDieRoll(operation, spy, counter, location);
    int first = roll;
    if (first > 18) first = 18;
    if (first < 8) first = 8;
    weights[5] = GetNumRollsForResult(first, 18);
    int next = roll - 2;
    if (next > 17) next = 17;
    if (next < 7) next = 7;
    weights[4] = GetNumRollsForResult(next, first - 1);
    first = next;
    next = roll - 3;
    if (next > 16) next = 16;
    if (next < 6) next = 6;
    weights[3] = GetNumRollsForResult(next, first - 1);
    first = next;
    next = roll - 5;
    if (next > 15) next = 15;
    if (next < 5) next = 5;
    weights[2] = GetNumRollsForResult(next, first - 1);
    first = next;
    next = roll - 7;
    if (next > 14) next = 14;
    if (next < 4) next = 4;
    weights[1] = GetNumRollsForResult(next, first - 1);
    weights[0] = GetNumRollsForResult(3, next - 1);
    return weights;
}

// Linux XP2 RVA 0x2be6620
FixedPoint Instance::GetResultProbability(EspionageResultTypes result, UnitOperationTypes operation,
                                          const Unit::Instance* spy, const Unit::Instance* counter,
                                          const PlotCoord& location) {
    using namespace Unit::Operations::Types;
    switch (Unit::Operations::Manager::Get().GetHandlerHash(operation)) {
    case SPY_GAIN_SOURCES:
    case SPY_LISTENING_POST:
        if (result == EspionageResultTypes::ESPIONAGE_SUCCESS_UNDETECTED) return FixedPoint(1);
        return FixedPoint(0);
    case SPY_ZOMBIFY:
    case SPY_FABRICATE_SCANDAL:
    case SPY_FOMENT_UNREST:
    case SPY_NEUTRALIZE_GOVERNOR:
    case SPY_DISRUPT_ROCKETRY:
    case SPY_RECRUIT_PARTISANS:
    case SPY_STEAL_TECH_BOOST:
    case SPY_BREACH_DAM:
    case SPY_SABOTAGE_PRODUCTION:
    case SPY_GREAT_WORK_HEIST:
    case SPY_SIPHON_FUNDS: {
        auto weights = GetResultsArray(operation, spy, counter, location);
        return FixedPoint(weights[static_cast<uint>(result)] / 216.0f);
    }
    default:
        return FixedPoint(1);
    }
}

// Linux XP2 RVA 0x2be6760
int Instance::GetTimeToComplete(UnitOperationTypes operation, const Unit::Instance* spy) {
    const Definition::UnitOperation* definition =
        Definitions::GetUnitOperationDefinitions().Find(static_cast<uint>(operation));
    if (definition) {
        int turns = definition->GetTurns();
        int timeReduction = spy->GetEspionage().GetEspionageTimeReduction(operation);
        const Player::Instance& player = Context::Globals::GetPlayer(spy->GetOwner());
        const PlayerTypes targetPlayer = spy->GetPlot()->GetCityAttributes().GetPlayer();
        if (player.GetCulture().IsDominantOver(targetPlayer))
            timeReduction += Context::Globals::GetParameters()->ESPIONAGE_MISSION_LENGTH_REDUCTION_CULTURAL_DOMINANCE();
        if (timeReduction > 0) turns = ((100 - timeReduction) * turns) / 100;
        return Rules::Economic::Get().AdjustForGameSpeed(turns);
    }
    return 0;
}

// Linux XP2 RVA 0x2be6850
Unit::Instance* Instance::GetCounterSpy(PlotCoord location) {
    const Map::Plot::Instance* targetPlot = Context::Globals::GetMap()->GetPlot(location);
    if (!targetPlot) return nullptr;
    const PlayerTypes plotOwner = targetPlot->GetOwner();
    if (plotOwner != PlayerTypes::NO_PLAYER) {
        const auto& unitDefinitions = Definitions::GetUnitDefinitions();
        Player::Instance& player = Context::Globals::EditPlayer(plotOwner);
        Player::Units& units = player.EditUnits();
        for (auto iterator = units.Begin(); iterator != units.End(); ++iterator) {
            if (iterator->IsDelayedDeath()) continue;
            if (!unitDefinitions.At(static_cast<uint>(iterator->GetType()))->IsSpy()) continue;
            if (!iterator->GetPlot()) continue;
            if (!iterator->HasPendingOperations()) continue;
            if (iterator->GetOperationQueue().Front()->eOperation != Unit::Operations::SpyCounterspy::GetOperationType())
                continue;
            if (Context::Globals::GetMap()->GetPlotDistance(location, iterator->GetLocation()) <= 1)
                return &*iterator;
            if (!iterator->GetEspionage().IsCounterspyEntireCity()) continue;
            if (iterator->GetPlot()->GetCityAttributes().GetOwningCity() == targetPlot->GetCityAttributes().GetOwningCity())
                return &*iterator;
        }
        return nullptr;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2be6a80
Localization::String Instance::BuildOperationConfirmationText(UnitOperationTypes eOperation,
    Unit::Instance* pkSpy, Localization::String szRewardText) {
    const auto& kOperations = Definitions::GetUnitOperationDefinitions();
    Localization::String szReturnValue;
    const auto* rOperationDef = kOperations.Find(static_cast<uint>(eOperation));
    if (rOperationDef) {
        Localization::String szMissionHeader;
        Localization::String szYield;
        Localization::String szChancesHeader;
        Localization::String szSuccess;
        Localization::String szSuccessEscape;
        Localization::String szFailure;
        Localization::String szFailureEscape;
        Localization::String szCaptured;
        Localization::String szKilled;
        int iPercent;

        const int iTurns = GetTimeToComplete(eOperation, pkSpy);
        ResultsArray aResults = GetResultsArray(eOperation, pkSpy, nullptr, PlotCoord(pkSpy->GetLocation()));

        szMissionHeader = Localization::Lookup("LOC_ESPIONAGE_MISSION_HEADER");
        szMissionHeader << Localization::Lookup(rOperationDef->GetDescription());
        szMissionHeader << iTurns;
        szYield = Localization::Lookup("LOC_ESPIONAGE_OPERATION_YIELD");
        szYield << szRewardText;
        szChancesHeader = Localization::Lookup("LOC_ESPIONAGE_OPERATION_CHANCES");

        // Round each result's share of the 216 possible rolls to a whole percent.
        iPercent = (aResults[static_cast<uint>(EspionageResultTypes::ESPIONAGE_SUCCESS_UNDETECTED)] * 100 + 108) / 216;
        szSuccess = Localization::Lookup("LOC_ESPIONAGE_SUCCESS");
        szSuccess << iPercent;

        iPercent = (aResults[static_cast<uint>(EspionageResultTypes::ESPIONAGE_SUCCESS_MUST_ESCAPE)] * 100 + 108) / 216;
        szSuccessEscape = Localization::Lookup("LOC_ESPIONAGE_SUCCESS_ESCAPE");
        szSuccessEscape << iPercent;

        iPercent = (aResults[static_cast<uint>(EspionageResultTypes::ESPIONAGE_FAIL_UNDETECTED)] * 100 + 108) / 216;
        szFailure = Localization::Lookup("LOC_ESPIONAGE_FAILURE");
        szFailure << iPercent;

        iPercent = (aResults[static_cast<uint>(EspionageResultTypes::ESPIONAGE_FAIL_MUST_ESCAPE)] * 100 + 108) / 216;
        szFailureEscape = Localization::Lookup("LOC_ESPIONAGE_FAILURE_ESCAPE");
        szFailureEscape << iPercent;

        iPercent = (aResults[static_cast<uint>(EspionageResultTypes::ESPIONAGE_CAPTURED)] * 100 + 108) / 216;
        szCaptured = Localization::Lookup("LOC_ESPIONAGE_CAPTURED");
        szCaptured << iPercent;

        iPercent = (aResults[static_cast<uint>(EspionageResultTypes::ESPIONAGE_KILLED)] * 100 + 108) / 216;
        szKilled = Localization::Lookup("LOC_ESPIONAGE_KILLED");
        szKilled << iPercent;

        szReturnValue = Localization::Lookup("LOC_ESPIONAGE_CONFIRMATION");
        szReturnValue << szMissionHeader << szYield << szChancesHeader
                      << szSuccess << szSuccessEscape << szFailure << szFailureEscape
                      << szCaptured << szKilled;
    }
    return szReturnValue;
}

// Linux XP2 RVA 0x2be73c0
Rules::EspionageResultTypes Instance::GetEscapeResult(
    Unit::Instance* spy, Unit::Instance* counter, bool police) {
    Utilities::WeightedVector<int, 1> weightedResults;
    ResultsArray results = GetEscapeResultsArray(spy, counter, police);
    for (int i = 0; i < 6; ++i) weightedResults.push_back(i, results[static_cast<uint>(i)]);
    auto random = fastdelegate::MakeDelegate(
        Context::Globals::GetGame(), &Game::Instance::GetRandNum);
    return static_cast<Rules::EspionageResultTypes>(
        weightedResults.ChooseByWeight(&random, "Rolling Espionage Result"));
}

// Linux XP2 RVA 0x2be74c0
Instance::ResultsArray Instance::GetEscapeResultsArray(Unit::Instance* spy, Unit::Instance* counter, bool police) {
    ResultsArray weights;
    weights.resize(6, 0);
    const int roll = ComputeEscapeNeededDieRoll(spy, counter, police);
    weights[5] = 0;
    weights[4] = 0;
    weights[3] = 0;
    weights[2] = GetNumRollsForResult(roll, 18);
    weights[1] = GetNumRollsForResult(roll - 2, roll - 1);
    weights[0] = GetNumRollsForResult(3, roll - 3);
    return weights;
}

// Linux XP2 RVA 0x2be75c0
void Instance::JumpToCityCenter(Unit::Instance* spy, UnitOperationTypes operation) {
    if (!spy->GetPlot()) return;
    if (const City::Instance* city = City::CManager::GetCity(
            spy->GetPlot()->GetCityAttributes().GetOwningCity())) {
        const PlotCoord targetLocation = city->GetLocation();
        Unit::Placement::Set(spy, targetLocation, 0, 0);
    } else {
        KillSpy(operation, spy, nullptr);
    }
}

// Linux XP2 RVA 0x2be7650
void Instance::KillSpy(UnitOperationTypes operation, Unit::Instance* spy, Unit::Instance* counter) {
    const auto& operationDefinitions = Definitions::GetUnitOperationDefinitions();
    if (!spy->GetPlot()) return;
    City::Instance* city = City::CManager::EditCity(spy->GetPlot()->GetCityAttributes().GetOwningCity());
    PlayerTypes cityOwner = city ? city->GetOwner() : spy->GetOwner();

    Reporting::Event::Send(0xc1300ee7u, spy->GetComponentID(), 0);
    const PlotCoord spyLocation = spy->GetLocation();
    const PlayerTypes owner = spy->GetOwner();
    Context::Globals::EditPlayer(owner).EditUnits().DelayedDestroy(spy);
    Reporting::Event::Send(Reporting::Event::Type(0x8282be20u, 0x2abc3323u), static_cast<int>(owner),
                            static_cast<int>(counter ? counter->GetOwner() : PlayerTypes::NO_PLAYER));

    Localization::String summary;
    summary = Localization::Lookup("LOC_NOTIFICATION_SPY_KILLED_SUMMARY");
    summary << spy->GetName();
    const Definition::UnitOperation* operationDefinition =
        operationDefinitions.Find(static_cast<uint>(operation));
    if (!operationDefinition) summary << "";
    else summary << operationDefinition->GetDescription();
    Rules::Espionage::AddCityName(summary, city);

    Localization::String message;
    message = Localization::Lookup("LOC_NOTIFICATION_SPY_KILLED_MESSAGE");
    Reporting::Notification::Send(spy->GetOwner(), 0x97fde83au,
                                  spyLocation, message, summary);

    summary = Localization::Lookup("LOC_NOTIFICATION_SPY_ENEMY_KILLED_SUMMARY");
    summary << Context::Globals::GetPlayer(spy->GetOwner()).GetCivilizationDescription();
    if (!operationDefinition) summary << "";
    else summary << operationDefinition->GetDescription();
    Rules::Espionage::AddCityName(summary, city);
    Localization::String counterSpyAddendum("");
    if (counter) {
        Localization::String counterSpyAddendum = Localization::Lookup("LOC_NOTIFICATION_SPY_COUNTERSPY_ASSIST");
        counterSpyAddendum << counter->GetName();
    }
    summary << counterSpyAddendum;
    message = Localization::Lookup("LOC_NOTIFICATION_SPY_ENEMY_KILLED_MESSAGE");
    Reporting::Notification::Send(cityOwner, 0x303db0e1u,
                                  spyLocation, message, summary);

    if (city && Player::Manager::Get().IsValid(city->GetOwner()))
        Context::Globals::EditPlayer(city->GetOwner()).EditDiplomacy().AddEspionageIncursion(spy->GetOwner());
}

// Linux XP2 RVA 0x2be7b20
void Instance::JumpToDistrict(Unit::Instance* spy, DistrictTypes districtType) {
    if (!spy->GetPlot()) return;
    const City::Instance* city = City::CManager::GetCity(
        spy->GetPlot()->GetCityAttributes().GetOwningCity());
    const District::Instance* district = city ? city->GetDistricts().GetDistrict(districtType, true) : nullptr;
    if (district) {
        const PlotCoord targetLocation = district->GetLocation();
        Unit::Placement::Set(spy, targetLocation, 0, 0);
    } else {
        KillSpy(static_cast<UnitOperationTypes>(-1), spy, nullptr);
    }
}

// Linux XP2 RVA 0x2be7bd0
bool Instance::IsCityCenterContaminated(const City::Instance* city) {
    if (city) {
        const auto* center = Definitions::GetDistrictDefinitions().Find(static_cast<uint>(DistrictTypes::DISTRICT_CITY_CENTER));
        if (center && city->GetDistricts().IsContaminated(static_cast<DistrictTypes>(center->GetCollectionIndex())))
            return true;
    }
    return false;
}

// Linux XP2 RVA 0x2be7c30
bool Instance::IsRequiredDistrictContaminated(const City::Instance* city, DistrictTypes district) {
    if (city) {
        const auto& owner = Context::Globals::GetPlayer(city->GetOwner());
        const auto type = owner.GetDistricts().GetBuildDistrict(district);
        if (city->GetDistricts().IsContaminated(type)) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2be7c90
void Instance::AbortMission(UnitOperationTypes operation, Unit::Instance* spy) {
    if (!spy->GetPlot()) return;
    const auto& operationDefinitions = Definitions::GetUnitOperationDefinitions();
    City::Instance* city = City::CManager::EditCity(spy->GetPlot()->GetCityAttributes().GetOwningCity());
    JumpToCityCenter(spy, static_cast<UnitOperationTypes>(-1));
    Unit::Operations::Manager::Edit().SetActivityType(spy, UnitActivityTypes::ACTIVITY_AWAKE);
    ResetSpyData(spy);
    Reporting::Event::Send(Reporting::Event::Type(0xfa75d2aau, 0u), spy->GetComponentID());
    Reporting::Event::Send(Reporting::Event::Type(0x3b38bbc1u, 0xeed2453fu), spy->GetComponentID());

    Localization::String summary;
    summary = Localization::Lookup("LOC_NOTIFICATION_SPY_MISSION_ABORTED_SUMMARY");
    summary << spy->GetName();
    const Definition::UnitOperation* definition =
        operationDefinitions.Find(static_cast<uint>(operation));
    if (definition) summary << definition->GetDescription();
    else summary << "";
    Rules::Espionage::AddCityName(summary, city);
    Localization::String message;
    message = Localization::Lookup("LOC_NOTIFICATION_SPY_MISSION_ABORTED_MESSAGE");
    Reporting::Notification::Send(spy->GetOwner(), 0xc50ce99bu,
                                  spy->GetComponentID(), message, summary);
}

// Linux XP2 RVA 0x2be7f20
void Instance::ResetSpyData(Unit::Instance* spy) {
    auto& espionage = spy->EditEspionage();
    espionage.ChangeSiphonedGold(-espionage.GetSiphonedGold());
    espionage.SetStolenBoost(static_cast<TechTypes>(-1));
    espionage.SetStolenGreatWork(static_cast<GreatWorkListIndex>(-1));
    espionage.SetOperation(static_cast<UnitOperationTypes>(-1));
    espionage.SetOperationEndTurn(0);
    espionage.SetOperationEndDestination(PlotCoord(-9999, -9999));
    espionage.SetIsEscaping(false);
    espionage.SetEscapeRoute(static_cast<DistrictTypes>(-1));
}

// Linux XP2 RVA 0x2be7fc0
static void AddCityName(Localization::String& summary, const City::Instance* city) {
    if (city) {
        summary << city->GetName();
    } else {
        Localization::String unknownCity;
        unknownCity = static_cast<const Localization::String&>(Localization::Lookup("LOC_UI_RELIGION_UNKNOWN_CITY"));
        summary << unknownCity.toUTF8();
    }
}

// Linux XP2 RVA 0x2be8070
void Instance::ResetFailedSpy(UnitOperationTypes operation, Unit::Instance* spy) {
    if (!spy->GetPlot()) return;
    const auto& operationDefinitions = Definitions::GetUnitOperationDefinitions();
    City::Instance* city = City::CManager::EditCity(spy->GetPlot()->GetCityAttributes().GetOwningCity());
    JumpToCityCenter(spy, static_cast<UnitOperationTypes>(-1));
    Unit::Operations::Manager::Edit().SetActivityType(spy, UnitActivityTypes::ACTIVITY_AWAKE);
    ResetSpyData(spy);
    Reporting::Event::Send(Reporting::Event::Type(0xfa75d2aau, 0u), spy->GetComponentID());

    Localization::String summary;
    summary = Localization::Lookup("LOC_NOTIFICATION_SPY_MISSION_FAILED_SUMMARY");
    summary << spy->GetName();
    const Definition::UnitOperation* definition =
        operationDefinitions.Find(static_cast<uint>(operation));
    if (definition) summary << definition->GetDescription();
    else summary << "";
    Rules::Espionage::AddCityName(summary, city);
    Localization::String message;
    message = Localization::Lookup("LOC_NOTIFICATION_SPY_MISSION_FAILED_MESSAGE");
    Reporting::Notification::Send(spy->GetOwner(), 0xfb7aadb4u,
                                  spy->GetComponentID(), message, summary);
}

// Linux XP2 RVA 0x2be82d0
void Instance::CaptureSpy(UnitOperationTypes operation, Unit::Instance* spy, Unit::Instance* counter) {
    const auto& operationDefinitions = Definitions::GetUnitOperationDefinitions();
    if (!spy->GetPlot()) return;
    City::Instance* city = City::CManager::EditCity(spy->GetPlot()->GetCityAttributes().GetOwningCity());
    if (!city) return;
    Player::Instance& capturingPlayer = Context::Globals::GetPlayer(city->GetOwner());
    Player::Instance& spyingPlayer = Context::Globals::GetPlayer(spy->GetOwner());
    const PlotCoord spyLocation = spy->GetLocation();
    capturingPlayer.EditEspionage().AddCapturedSpy(spy);
    spyingPlayer.EditEspionage().MoveSpyOffMap(spy, -1, PlotCoord(-9999, -9999));
    Reporting::Event::Send(Reporting::Event::Type(0x8282be20u, 0x71fac12eu), static_cast<int>(spyingPlayer.GetID()),
                           static_cast<int>(capturingPlayer.GetID()),
                           spyingPlayer.GetEspionage().GetNumSpiesOffMap() - 1);

    Localization::String summary;
    summary = Localization::Lookup("LOC_NOTIFICATION_SPY_CAPTURED_SUMMARY");
    summary << spy->GetName();
    const Definition::UnitOperation* definition = operationDefinitions.Find(static_cast<uint>(operation));
    if (!definition) summary << "";
    else summary << definition->GetDescription();
    summary << city->GetName();
    Localization::String message;
    message = Localization::Lookup("LOC_NOTIFICATION_SPY_CAPTURED_MESSAGE");
    Reporting::Notification::Send(spy->GetOwner(), 0xfbfbde2bu,
                                  spyLocation, message, summary);

    summary = Localization::Lookup("LOC_NOTIFICATION_SPY_ENEMY_CAPTURED_SUMMARY");
    summary << Context::Globals::GetPlayer(spy->GetOwner()).GetCivilizationDescription();
    if (!definition) summary << "";
    else summary << definition->GetDescription();
    summary << city->GetName();
    Localization::String counterSpyAddendum("");
    if (counter) {
        Localization::String counterSpyAddendum = Localization::Lookup("LOC_NOTIFICATION_SPY_COUNTERSPY_ASSIST");
        counterSpyAddendum << counter->GetName();
    }
    summary << counterSpyAddendum;
    message = Localization::Lookup("LOC_NOTIFICATION_SPY_ENEMY_CAPTURED_MESSAGE");
    Reporting::Notification::Send(city->GetOwner(), 0xfc87bcf9u,
                                  spyLocation, message, summary);
    Context::Globals::GetGame()->GetSignals().OnSpyCaptured.Dispatch(spy->GetOwner(), city, true);
    Context::Globals::EditPlayer(city->GetOwner()).EditDiplomacy().AddEspionageIncursion(spy->GetOwner());
}

// Linux XP2 RVA 0x2be8800
void Instance::RewardCounterSpy(UnitOperationTypes operation, Rules::EspionageResultTypes,
                                Unit::Instance* counter) {
    if (!counter->GetPlot()) return;
    const int plotIndex = counter->GetPlot()->GetIndex();
    const auto& operationDefinitions = Definitions::GetUnitOperationDefinitions();
    City::Instance* city = City::CManager::EditCity(counter->GetPlot()->GetCityAttributes().GetOwningCity());
    JumpToCityCenter(counter, static_cast<UnitOperationTypes>(-1));
    LevelUpSpy(counter);
    Unit::Operations::Manager::Edit().GetQueue(counter).PopFront();
    ResetSpyData(counter);
    Unit::Operations::Manager::Edit().SetActivityType(counter, UnitActivityTypes::ACTIVITY_AWAKE);

    Player::Instance& player = Context::Globals::GetPlayer(counter->GetOwner());
    const int nameIndex = player.GetNameManager().GetIndexFromCitizenName(counter->GetName());
    const int level = counter->GetExperience().GetLevel();
    Context::Globals::EditPlayer(counter->GetOwner()).EditEspionage().AddSpyMission(nameIndex, Unit::Operations::SpyCounterspy::GetOperationType(),
        city->GetOwner(), plotIndex, city->GetID(), static_cast<Rules::EspionageResultTypes>(5), level, -1);
    Reporting::Event::Send(Reporting::Event::Type(0xfa75d2aau, 0u), counter->GetComponentID());

    Localization::String message;
    Localization::String summary;
    summary = Localization::Lookup("LOC_NOTIFICATION_SPY_COUNTERSPY_PROMOTED_SUMMARY");
    const Definition::UnitOperation* definition = operationDefinitions.Find(static_cast<uint>(operation));
    if (!definition) summary << "";
    else summary << definition->GetDescription();
    Rules::Espionage::AddCityName(summary, city);
    summary << counter->GetName();
    message = Localization::Lookup("LOC_NOTIFICATION_SPY_COUNTERSPY_PROMOTED_MESSAGE");
    Reporting::Notification::Send(counter->GetOwner(), 0xdd8850e6u,
                                  counter->GetLocation(), message, summary);
}

// Linux XP2 RVA 0x2be8b40
void Instance::LevelUpSpy(Unit::Instance* spy) {
    if (spy->GetExperience().GetLevel() < Context::Globals::GetParameters()->ESPIONAGE_MAX_LEVEL()) {
        const int experience = spy->GetExperience().GetExperienceForNextLevel();
        spy->EditExperience().ChangeExperience(experience);
    }
}

// Linux XP2 RVA 0x2be8ba0
void Instance::ResolveEscape(Unit::Instance* spy) {
    if (!spy->GetPlot()) return;
    const auto& districtDefinitions = Definitions::GetDistrictDefinitions();
    Player::Instance& spyPlayer = Context::Globals::GetPlayer(spy->GetOwner());
    City::Instance* city = City::CManager::EditCity(spy->GetPlot()->GetCityAttributes().GetOwningCity());
    spy->EditEspionage().SetIsEscaping(false);
    const bool police = ArePoliceInPosition(spy);
    Unit::Instance* counterSpy = nullptr;
    Rules::EspionageResultTypes result = GetEscapeResult(spy, counterSpy, police);
    if (spy->GetPlot()->IsCity() && Context::Globals::GetPlayer(spy->GetPlot()->GetOwner()).IsMinor() &&
        result == Rules::EspionageResultTypes::ESPIONAGE_CAPTURED)
        result = static_cast<Rules::EspionageResultTypes>(0);

    if (result == Rules::EspionageResultTypes::ESPIONAGE_FAIL_MUST_ESCAPE) {
        AwardLoot(spy);
        const int travelTime = districtDefinitions.At(static_cast<uint>(spy->GetEspionage().GetEscapeRoute()))->GetTravelTime();
        Localization::String message;
        Localization::String summary;
        summary = static_cast<const Localization::String&>(Localization::Lookup("LOC_NOTIFICATION_SPY_ESCAPED_CAPTURE_SUMMARY"));
        summary << spy->GetName();
        summary << travelTime;
        message = static_cast<const Localization::String&>(Localization::Lookup("LOC_NOTIFICATION_SPY_ESCAPED_CAPTURE_MESSAGE"));
        Reporting::Notification::Send(spy->GetOwner(), 0x18051474u,
                                      spy->GetLocation(), message, summary);
        summary = static_cast<const Localization::String&>(Localization::Lookup("LOC_NOTIFICATION_SPY_ENEMY_ESCAPED_CAPTURE_SUMMARY"));
        summary << city->GetName();
        message = static_cast<const Localization::String&>(Localization::Lookup("LOC_NOTIFICATION_SPY_ENEMY_ESCAPED_CAPTURE_MESSAGE"));
        Reporting::Notification::Send(city->GetOwner(), 0x18051474u,
                                      city->GetLocation(), message, summary);
        const int returnTurn = Context::Globals::GetGame()->GetCurrentGameTurn() + travelTime;
        if (City::Instance * const capitalCity = spyPlayer.GetCities().GetCapitalCity()) {
            spyPlayer.EditEspionage().MoveSpyOffMap(spy, returnTurn, capitalCity->GetLocation());
        } else {
            Unit::Manager::Edit().Kill(spy, true, PlayerTypes::NO_PLAYER);
        }
    } else if (result == Rules::EspionageResultTypes::ESPIONAGE_KILLED) {
        Shared::Instance::AwardCounterYield(spy, city->GetOwner());
        KillSpy(spy->GetEspionage().GetOperation(), spy, counterSpy);
    } else if (result == Rules::EspionageResultTypes::ESPIONAGE_CAPTURED) {
        Shared::Instance::AwardCounterYield(spy, city->GetOwner());
        CaptureSpy(spy->GetEspionage().GetOperation(), spy, counterSpy);
    } else {
        JumpToCityCenter(spy, static_cast<UnitOperationTypes>(-1));
    }
    Unit::Operations::Manager::Edit().SetActivityType(spy, UnitActivityTypes::ACTIVITY_AWAKE);
    if (city) {
        const int nameIndex = Context::Globals::GetPlayer(spy->GetOwner()).GetNameManager().GetIndexFromCitizenName(spy->GetName());
        const int newLevel = spy->GetExperience().GetLevel() + spy->GetExperience().CanPromote();
        Context::Globals::EditPlayer(spy->GetOwner()).EditEspionage().UpdateWithEscapeResult(
            nameIndex, spy->GetEspionage().GetOperation(), city->GetOwner(), city->GetID(), result, newLevel);
    }
    spy->EditEspionage().SetOperation(static_cast<UnitOperationTypes>(-1));
}

// Linux XP2 RVA 0x2be90e0
bool Instance::ArePoliceInPosition(Unit::Instance* spy) {
    if (!spy->GetPlot()) return false;
    City::Instance* city = City::CManager::EditCity(spy->GetPlot()->GetCityAttributes().GetOwningCity());
    if (!city) return false;
    const DistrictTypes spyChoice = spy->GetEspionage().GetEscapeRoute();
    const auto& districtDefinitions = Definitions::GetDistrictDefinitions();
    int maxTravelTime = 0;
    for (auto* district : districtDefinitions) {
        if (district->GetTravelTime() > maxTravelTime) maxTravelTime = district->GetTravelTime();
    }
    if (maxTravelTime == 0) return false;
    ++maxTravelTime;
    Utilities::WeightedVector<DistrictTypes, 1> escapeRouteCovered;
    for (auto* district : districtDefinitions) {
        if (city->GetDistricts().HasDistrict(static_cast<DistrictTypes>(district->GetCollectionIndex()), true, true) &&
            district->GetTravelTime() > 0) {
            const DistrictTypes type = static_cast<DistrictTypes>(district->GetCollectionIndex());
            escapeRouteCovered.push_back(type, maxTravelTime - district->GetTravelTime());
        }
    }
    Random::RandomNumberDelegate rndFcn = fastdelegate::MakeDelegate(
        Context::Globals::GetGame(), &Game::Instance::GetRandNum);
    DistrictTypes ePoliceChoice = escapeRouteCovered.ChooseByWeight(&rndFcn, "Police Exit Covered");
    return spyChoice == ePoliceChoice;
}

// Linux XP2 RVA 0x2be92d0
void Instance::AwardLoot(Unit::Instance* spy) {
    if (!spy->GetPlot()) return;
    const Unit::Espionage& espionage = spy->GetEspionage();
    if (espionage.GetSiphonedGold() > 0) {
        City::Instance* city = City::CManager::EditCity(spy->GetPlot()->GetCityAttributes().GetOwningCity());
        if (!city) return;
        Context::Globals::EditPlayer(spy->GetOwner()).EditTreasury().ChangeGoldBalance(
            FixedPoint(espionage.GetSiphonedGold()));
        city->EditGold().ChangeSiphonedGold(espionage.GetSiphonedGold());
        Context::Globals::GetGame()->GetSignals().OnSpySiphonFunds.Dispatch(spy->GetOwner(), city, true);
        LevelUpSpy(spy);
        return;
    }
    if (espionage.GetStolenBoost() != -1) {
        City::Instance* city = City::CManager::EditCity(spy->GetPlot()->GetCityAttributes().GetOwningCity());
        if (!city) return;
        Context::Globals::EditPlayer(spy->GetOwner()).EditTechs().TriggerBoost(static_cast<TechTypes>(espionage.GetStolenBoost()),
                                                                                static_cast<BoostSource>(4));
        Context::Globals::GetGame()->GetSignals().OnSpyStealTechBoost.Dispatch(spy->GetOwner(), city, true);
        LevelUpSpy(spy);
        return;
    }
    if (espionage.GetStolenGreatWork() != static_cast<GreatWorkListIndex>(-1)) {
        City::Instance* city = City::CManager::EditCity(spy->GetPlot()->GetCityAttributes().GetOwningCity());
        if (!city) return;
        city->EditBuildings().RemoveGreatWork(espionage.GetStolenGreatWork());
        Context::Globals::EditPlayer(spy->GetOwner()).EditCities().AddGreatWork(espionage.GetStolenGreatWork());
        Context::Globals::GetGame()->GetSignals().OnSpyGreatWorkHeist.Dispatch(spy->GetOwner(), city, true);
        LevelUpSpy(spy);
    }
}

// Linux XP2 RVA 0x2be9530
int Instance::ComputeNeededDieRoll(UnitOperationTypes operation, const Unit::Instance* spy,
                                   const Unit::Instance* counter, const PlotCoord& location) {
    int result = 0;
    if (spy->GetPlot()) {
        const auto* definition = Definitions::GetUnitOperationDefinitions().Find(static_cast<uint>(operation));
        if (definition) {
            const int base = definition->GetBaseProbability();
            int operationBonus = spy->GetExperience().GetLevel() - 1;
            operationBonus *= definition->GetLevelProbChange();
            operationBonus += spy->GetEspionage().GetEspionageBonus(operation, true);
            if (const auto* plot = Context::Globals::GetMap()->GetPlot(location)) {
                if (Context::Globals::GetPlayer(spy->GetOwner()).GetEspionage().IsCityWithSources(plot->GetCityAttributes().GetOwningCity()))
                    operationBonus += Context::Globals::GetParameters()->ESPIONAGE_BONUS_GAIN_SOURCES();
            }
            int bonus = Context::Globals::GetPlayer(spy->GetOwner()).GetEspionage().GetGlobalOffenseBonus();
            bonus += operationBonus;
            bonus += Context::Globals::GetPlayer(spy->GetOwner()).GetEspionage().GetPromotionGlobalOffenseBonus();
            if (counter) {
                int counterLevel = counter->GetExperience().GetLevel();
                const int adjacentBoost = counter->GetEspionage().GetCounterSpyAdjacentLevelBoost();
                if (adjacentBoost > 0 &&
                    Context::Globals::GetMap()->GetPlotDistance(location, counter->GetLocation()) <= 1)
                    counterLevel += adjacentBoost;
                bonus -= definition->GetEnemyProbChange();
                bonus -= counter->GetEspionage().GetEspionageBonus(operation, false);
                --counterLevel;
                bonus -= counterLevel * definition->GetEnemyLevelProbChange();
            }
            const auto* defender = Player::Manager::Get().GetValidPlayer(spy->GetPlot()->GetOwner());
            if (defender) {
                bonus -= defender->GetEspionage().GetPromotionGlobalDefenseBonus();
                if (const auto* targetPlot = Context::Globals::GetMap()->GetPlot(location)) {
                    const auto targetOwner = targetPlot->GetOwner();
                    if (targetOwner != PlayerTypes::NO_PLAYER) {
                        bonus -= Context::Globals::GetPlayer(targetOwner).GetEspionage().GetGlobalDefenseBonus();
                        for (auto district = defender->GetDistricts().Begin();
                             district != defender->GetDistricts().End(); ++district) {
                            if (district.operator->()->IsComplete() && !district.operator->()->IsPillaged() &&
                                district.operator->()->GetWithinOneHexEspionageDefenseBonus() > 0) {
                                const auto& candidate = district.operator*();
                                if (Context::Globals::GetMap()->GetPlotDistance(location, candidate.GetLocation()) <= 1)
                                    bonus -= candidate.GetWithinOneHexEspionageDefenseBonus();
                            }
                        }
                    }
                    const auto* city = City::CManager::GetCity(targetPlot->GetCityAttributes().GetOwningCity());
                    if (city) bonus -= city->GetEspionageDefenseBonus();
                }
                result = base - bonus;
            }
        }
    }
    return result;
}

// Linux XP2 RVA 0x2be98f0
int Instance::GetNumRollsForResult(int low, int high) {
    int sum = 0;
    for (int roll = low; roll <= high; ++roll) sum += iThreeDieSixProb[roll];
    return sum;
}

// Linux XP2 RVA 0x2be9920
int Instance::ComputeEscapeNeededDieRoll(Unit::Instance* spy, Unit::Instance* counter, bool police) {
    Context::Globals::GetPlayer(spy->GetOwner());
    const int base = Context::Globals::GetParameters()->ESPIONAGE_ESCAPE_BASE_CHANCE();
    const int level = spy->GetExperience().GetLevel() - 1;
    int boost = level * Context::Globals::GetParameters()->ESPIONAGE_ESCAPE_LEVEL_BOOST();
    boost += spy->GetEspionage().GetEscapeBoost();
    if (counter) {
        const int counterLevel = counter->GetExperience().GetLevel() - 1;
        boost += counterLevel * Context::Globals::GetParameters()->ESPIONAGE_ESCAPE_COUNTERSPY_LEVEL_MODIFIER();
    }
    if (police) boost += Context::Globals::GetParameters()->ESPIONAGE_ESCAPE_POLICE_CORRECT_MODIFIER();
    return base - boost;
}

// Linux XP2 RVA 0x2be99f0
int Instance::GetTravelTime(const Unit::Instance*, const City::Instance* city) {
    int returnValue = 100;
    const auto& districtDefinitions = Definitions::GetDistrictDefinitions();
    if (city) {
        for (auto* district : districtDefinitions) {
            if (city->GetDistricts().HasDistrict(static_cast<DistrictTypes>(district->GetCollectionIndex()), true, true)) {
                const int travelTime = district->GetTravelTime();
                if (travelTime >= 0 && travelTime < returnValue)
                    returnValue = travelTime;
            }
        }
    }
    return Rules::Economic::Get().AdjustForGameSpeed(returnValue);
}

// Linux XP2 RVA 0x2be9ab0
int Instance::GetEstablishInCityTime(const Unit::Instance* spy, const City::Instance* city) {
    int returnValue = 0;
    if (spy && city && spy->GetOwner() != city->GetOwner()) {
        const UnitOperationTypes operation = static_cast<UnitOperationTypes>(0xb2cca377u);
        const Definition::UnitOperation* definition =
            Definitions::GetUnitOperationDefinitions().Find(static_cast<uint>(operation));
        if (definition) {
            int turns = definition->GetTurns();
            int reduction = spy->GetEspionage().GetEstablishInCityTimeReduction();
            const int maximumReduction = 100;
            reduction = eastl::min(maximumReduction, reduction);
            if (reduction > 0) turns = ((100 - reduction) * turns) / 100;
            returnValue = Rules::Economic::Get().AdjustForGameSpeed(turns);
        }
    }
    return returnValue;
}

// Linux XP2 RVA 0x2be9bb0
void Instance::DisplacePlayerSpiesFromCity(const City::Instance* city, PlayerTypes player,
                                           EspionageCityDisplacementReasonTypes reason) {
    if (!city || player == PlayerTypes::NO_PLAYER) return;
    auto& owner = Context::Globals::EditPlayer(player);
    auto& units = owner.EditUnits();
    for (auto unitIterator = units.Begin(); unitIterator != units.End(); ++unitIterator) {
        if (unitIterator->IsDelayedDeath()) continue;
        const auto definition = unitIterator->GetDefinition();
        if (!definition) continue;
        if (!unitIterator->GetDefinition()->IsSpy()) continue;
        if (!unitIterator->GetPlot()) continue;
        const auto owningCity = unitIterator->GetPlot()->GetCityAttributes().GetOwningCity();
        if (!(owningCity == city->GetComponentID())) continue;

        auto* spy = Unit::CManager::EditUnit(unitIterator->GetComponentID());
        Unit::Operations::Manager::Edit().Clear(spy);
        Unit::Operations::Manager::Edit().SetActivityType(spy, UnitActivityTypes::ACTIVITY_AWAKE);
        ResetSpyData(spy);

        if (auto* capital = owner.GetCities().GetCapitalCity()) {
            const PlotCoord location = capital->GetLocation();
            Unit::Placement::Set(spy, location, 0, 0);
            Localization::String summary;
            Localization::String message;
            if (reason == EspionageCityDisplacementReasonTypes::DISPLACEMENT_REASON_ALLIANCE) {
                summary = static_cast<const Localization::String&>(
                    Localization::Lookup("LOC_NOTIFICATION_SPY_FLED_CITY_ALLIANCE_SUMMARY"));
                message = static_cast<const Localization::String&>(
                    Localization::Lookup("LOC_NOTIFICATION_SPY_FLED_CITY_ALLIANCE_MESSAGE"));
            } else {
                summary = static_cast<const Localization::String&>(
                    Localization::Lookup("LOC_NOTIFICATION_SPY_FLED_CITY_SUMMARY"));
                message = static_cast<const Localization::String&>(
                    Localization::Lookup("LOC_NOTIFICATION_SPY_FLED_CITY_MESSAGE"));
            }
            summary << spy->GetName();
            summary << city->GetName();
            Reporting::Notification::Send(spy->GetOwner(), 0xb89fc9ccu,
                                          spy->GetLocation(), message, summary);
        } else {
            Unit::Manager::Edit().Kill(spy, true, PlayerTypes::NO_PLAYER);
        }
    }
}

// Linux XP2 RVA 0x2be9f80
void Instance::DisplaceSpiesOnCityCapture(const City::Instance* city) {
    for (auto player : Player::Manager::GetInstance().GetAliveMajorIDs())
        DisplacePlayerSpiesFromCity(city, player, EspionageCityDisplacementReasonTypes::DISPLACEMENT_REASON_CITY_CAPTURED);
}

// Linux XP2 RVA 0x2be9fe0
void Instance::DisplaceSpiesOnCityDestroy(const City::Instance* city) {
    DisplaceSpiesOnCityCapture(city);
}

// Linux XP2 RVA 0x2be9ff0
bool Instance::DoesPlayerHaveMissionUnderwayAt(PlayerTypes playerType, UnitOperationTypes operation,
                                               PlotCoord location) {
    Player::Instance& player = Context::Globals::GetPlayer(playerType);
    const auto& unitDefinitions = Definitions::GetUnitDefinitions();
    Player::Units& units = player.EditUnits();
    for (auto iterator = units.Begin(); iterator != units.End(); ++iterator) {
        if (iterator->IsDelayedDeath()) continue;
        if (!unitDefinitions.At(static_cast<uint>(iterator->GetType()))->IsSpy()) continue;
        if (!iterator->GetPlot()) continue;
        if (iterator->GetPlot()->GetLocation() == location) {
            if (iterator->GetEspionage().GetOperation() == operation) return true;
        }
    }
    return false;
}

void Instance::DisplaceSpiesOnAlliance(const City::Instance* city, PlayerTypes ally) {
    if (city && ally != PlayerTypes::NO_PLAYER)
        DisplacePlayerSpiesFromCity(city, ally, EspionageCityDisplacementReasonTypes::DISPLACEMENT_REASON_ALLIANCE);
}

// Linux XP2 RVA 0x2be62b0
Instance::Instance() : m_uiLastReadVersion(0) {}

// Linux XP2 RVA 0x2be62f0
void Instance::Write(::Serialization::OStream &) {}

} // namespace GameCore::Rules::Espionage

// Linux XP2 RVA 0x2be6310
void GameCore::Rules::Espionage::Instance::InitializePostLoad() {
}
