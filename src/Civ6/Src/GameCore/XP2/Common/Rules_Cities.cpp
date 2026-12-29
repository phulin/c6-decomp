#include "Reconstruction/inc/GameCore/Rules/Cities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Cities.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature_XP2.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.h"
#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/XP2/Common/Resource_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.inl"
#include "Civ6/Src/GameCore/Shared/Reporting_Value.h"
#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Civ6/Src/GameCore/Core/Common/Rules_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/GameValues.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/PlayerAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/MapAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.parts/PlayerID.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_XP2.parts/Building_XP2Maintenance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_XP2.parts/BuildingPower.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_XP2.parts/Building_XP2.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_XP2.parts/District_XP2Value.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/FeatureRemovalTech.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/FeatureHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/Feature.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature_XP2.parts/Feature_XP2.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitAiInfoCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/InstanceLocation.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.parts/DroughtID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/ClimateDataModel.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/Drought.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/ManagerResourceModel.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/OneOff.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/ResourceModel.inl"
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
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Signals.inl"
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
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.parts/CoastalLowlandDataHandler.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.parts/UnitContainer.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/CollectorDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.parts/OneOffID.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.inl"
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
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Shared/Random.inl"
#include "Civ6/Src/GameCore/Shared/Reporting_Value.parts/Value.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Modifiers.inl"
#include "Reconstruction/src/GameCore/Types/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.parts/BaseHandler.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValueLoad.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValueShrinkToFit.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_BlockAllocator.parts/BlockAllocator.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/BufferVector.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Map.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/Building.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_XP2.parts/Building_XP2.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/District.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_XP2.parts/District_XP2.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/Feature.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature_XP2.parts/Feature_XP2.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.parts/DroughtID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/AtmosphereModel.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/ClimateData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/ClimateDataHandler.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/ClimateDataModel.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/Drought.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/DroughtModel.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/OneOff.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/OneOffModel.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/ResourceModel.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/SeaLevelModel.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/Storm.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/StormModel.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.parts/NuclearReactors.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParameters.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/HashID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.inl"
#include "Reconstruction/auto/GameCore/Map/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.parts/Direction.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributes.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Resource_Manager.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.parts/CoastalLowlandDataHandler.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.parts/CoastalLowlandDataModel.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/BuildingFavor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/CasusBelliData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/CultureBombTrigger.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/Diplomacy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.parts/DiplomacyBlackboard.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaForCivic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Visibility.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Initializer.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/FeatureUnlock.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/GreatWorkObjectTourismModifier.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/PolicyFavor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/TourismIntoFavor.auto.inl"
#include "Reconstruction/auto/GameCore/Reporting/Notification/Functions.inl"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Cities_Shared.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_HeroesManager.h"
#include "Civ6/Src/GameCore/Core/Common/City_Utility.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkObjectType.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Definition_Properties.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Location0.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.parts/StormID.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.parts/BaseHandler.auto.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Cities.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.parts/Coordinates.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.parts/Hexspace_Functions.inl"

namespace GameCore::Rules::Cities {

// Linux XP2 RVA 0x2bd40e0
bool Instance::IsKindOf(uint type) const {
    if (type == 0 || type == 0xd65a8912) return true;
    return false;
}

// Linux XP2 RVA 0x2bd4100
bool Instance::IsFinalKindOf(uint type) const { return type == 0xd65a8912; }

static Instance* ms_pkInstance = nullptr;

// Linux XP2 RVA 0x2bd4050
IInstance* Create() {
    if (!ms_pkInstance) {
        ms_pkInstance = new (Platform::GetMemBlockType(),
            C6_SRC_XP2_COMMON("Rules_Cities.cpp"),
            59, 51, 0) Instance;
    }
    return ms_pkInstance;
}

// Linux XP2 RVA 0x2bd40d0
Instance& Get() { return *ms_pkInstance; }

// Linux XP2 RVA 0x2bd4180
void Instance::Read(::Serialization::IStream& stream) { stream >> m_uiLastReadVersion; }

// Linux XP2 RVA 0x2bd41a0
void Instance::Initialize() {
    m_uiLastReadVersion = 0;
    SubscribeToSignals();
}

// Linux XP2 RVA 0x2bd4330
void Instance::Uninitialize() {
    UnsubscribeFromSignals();
    delete ms_pkInstance;
    ms_pkInstance = nullptr;
}

// Linux XP2 RVA 0x2bd41b0
void Instance::SubscribeToSignals() {
    m_plotCityOwnershipChanged = GameCore::Game::GetInstance().GetSignals().OnPlotCityOwnershipChanged.Subscribe(
        GameCore::Message::Slot(this, &Instance::OnPlotCityOwnershipChanged));
    m_plotSubmergedStateChanged = GameCore::Game::GetInstance().GetSignals().OnPlotSubmergedStateChanged.Subscribe(
        GameCore::Message::Slot(this, &Instance::OnPlotSubmergedStateChanged));
}

// Linux XP2 RVA 0x2bd4380
void Instance::OnConstructionChanged(GameCore::BuildingTypes eBuilding,
                                     GameCore::PlotCoord kBuildingLocation,
                                     GameCore::City::Instance* pkCity,
                                     int iProgress,
                                     bool bFirstAdd) {
    auto& kPlayerManager = GameCore::Player::Manager::GetInstance();
    (void)kPlayerManager.GetPlayer(pkCity->GetOwner());
    auto& kMap = GameCore::Map::EditInstance();
    (void)kMap.EditPlot(kBuildingLocation);
    const auto* buildingDefinition = GameCore::Definitions::GetBuildingDefinitions().At(
        static_cast<std::uint32_t>(eBuilding));
    if (!buildingDefinition) return;
    const auto* buildingDefXp2 = GameCore::Definitions::GetBuilding_XP2Definitions().Find(
        buildingDefinition->GetBuildingTypeHash());
    if (!buildingDefXp2 || !buildingDefXp2->IsBlocksCoastalFlooding()) return;

    GameCore::Player::CityID kCityID = pkCity->GetComponentID();
    auto& kCoastalLowlands = GameCore::Map::Terrain::Manager::Edit().EditCoastalLowlands();
    // Linux XP2 RVA 0x2bd7250
    const auto updateFloodMitigation = [&kCoastalLowlands, kCityID, eBuilding,
                                        kBuildingLocation, iProgress, bFirstAdd](GameCore::PlotCoord kLocation) {
        const auto& kMap = GameCore::Map::GetInstance();
        const int iPlotIndex = kMap.GetPlotIndex(kLocation);
        if (kCoastalLowlands.IsSubmerged(iPlotIndex)) return;
        const GameCore::Reporting::Event::Type kType(
            bFirstAdd ? 0x731d8604 : 0x61f2c9bf, 0x28a6f43a);
        const GameCore::Reporting::Value city(0x23739f42, kCityID);
        const GameCore::Reporting::Value building(0x1f17221, static_cast<int>(eBuilding));
        const GameCore::Reporting::Value construction(0x8c468e3c, kBuildingLocation);
        const GameCore::Reporting::Value location(0xfb41beaa, kLocation);
        const GameCore::Reporting::Value progress(0x55762793, iProgress);
        GameCore::Reporting::Event::Send(kType, city, building, construction, location, progress);
    };
    kCoastalLowlands.EnumerateCityCoastalLowlands(kCityID, updateFloodMitigation);
}

// Linux XP2 RVA 0x2bd4580
void Instance::OnConstructionComplete(GameCore::BuildingTypes eBuilding,
                                      GameCore::PlotCoord kBuildingLocation,
                                      GameCore::City::Instance* pkCity,
                                      bool bFromTransfer) {
    auto& kPlayerManager = GameCore::Player::Manager::GetInstance();
    const auto* buildingDefinition = GameCore::Definitions::GetBuildingDefinitions().At(
        static_cast<std::uint32_t>(eBuilding));
    if (!buildingDefinition) return;

    const int iBuildingPlotIndex = pkCity->GetBuildings().GetBuildingLocation(eBuilding);
    if (iBuildingPlotIndex >= 0) {
        const auto* buildingDefXp2 = GameCore::Definitions::GetBuilding_XP2Definitions().Find(
            buildingDefinition->GetTypeHash());
        if (buildingDefXp2 && buildingDefXp2->IsNuclearReactor()) {
            GameCore::Game::Fallout::Manager::GetInstance().AddNuclearReactor(
                iBuildingPlotIndex, pkCity->GetOwner());
        }
    }

    bool bOwnedTiles;
    if (kPlayerManager.GetPlayer(pkCity->GetOwner()).GetCulture().IsCultureBombTrigger(eBuilding, &bOwnedTiles))
        GameCore::Rules::Economic::Get().DoCultureBombAt(kBuildingLocation, bOwnedTiles);

    auto& kMap = GameCore::Map::EditInstance();
    auto* pkBuildingPlot = kMap.EditPlot(kBuildingLocation);
    const auto* buildingDefXp2 = GameCore::Definitions::GetBuilding_XP2Definitions().Find(
        buildingDefinition->GetBuildingTypeHash());
    if (buildingDefXp2 && buildingDefXp2->IsBlocksCoastalFlooding()) {
        GameCore::Map::Terrain::Manager::Edit().ClearCoastalFlooding(pkCity);
        GameCore::Player::CityID kCityID = pkCity->GetComponentID();
        auto& kCoastalLowlands = GameCore::Map::Terrain::Manager::Edit().EditCoastalLowlands();
        // Linux XP2 RVA 0x2bd7510
        const auto addFloodMitigation = [&kCoastalLowlands, kCityID, eBuilding,
                                         kBuildingLocation](GameCore::PlotCoord kLocation) {
            const auto& kMap = GameCore::Map::GetInstance();
            const int iPlotIndex = kMap.GetPlotIndex(kLocation);
            if (kCoastalLowlands.IsSubmerged(iPlotIndex)) return;
            kCoastalLowlands.SetProtected(iPlotIndex, true);
            const GameCore::Reporting::Event::Type kType(0x731d8604, 0x28a6f43a);
            const GameCore::Reporting::Value city(0x23739f42, kCityID);
            const GameCore::Reporting::Value building(0x1f17221, static_cast<int>(eBuilding));
            const GameCore::Reporting::Value construction(0x8c468e3c, kBuildingLocation);
            const GameCore::Reporting::Value location(0xfb41beaa, kLocation);
            const GameCore::Reporting::Value progress(0x55762793, 100);
            GameCore::Reporting::Event::Send(kType, city, building, construction, location, progress);
        };
        kCoastalLowlands.EnumerateCityCoastalLowlands(kCityID, addFloodMitigation);
    }
    if (buildingDefXp2 && buildingDefXp2->IsBridge())
        pkBuildingPlot->EditCityAttributes().SetDomainValid(static_cast<GameCore::DomainMask>(4), true);
    if (buildingDefXp2 && buildingDefXp2->IsCanalWonder()) {
        pkBuildingPlot->EditCityAttributes().SetDomainValid(static_cast<GameCore::DomainMask>(1), true);
        MarkAdjacentCitiesNavigable(pkBuildingPlot);
        const auto eCanalDistrict = GetCanalDistrict();
        const auto* pkCanalDef = GameCore::Definitions::GetDistrictDefinitions().Find(
            static_cast<std::uint32_t>(eCanalDistrict));
        if (pkCanalDef) {
            for (int iI = 0; iI < 6; ++iI) {
                auto* pkAdjacentPlot = kMap.EditAdjacentPlot(pkBuildingPlot->GetX(), pkBuildingPlot->GetY(),
                    static_cast<GameCore::DirectionTypes>(iI));
                if (!pkAdjacentPlot || pkAdjacentPlot->GetCityAttributes().GetDistrictType() != eCanalDistrict ||
                    pkAdjacentPlot->GetCityAttributes().IsDistrictComplete()) continue;
                pkCity->EditBuildQueue().PostCreateDistrict(*pkCanalDef, pkAdjacentPlot->GetLocation(), false);
            }
        }
    }
    if (buildingDefinition->IsIsWonder())
        WonderConstructionComplete(eBuilding, kBuildingLocation, pkCity, bFromTransfer);
}

// Linux XP2 RVA 0x2bd51a0
void Instance::OnBuildingRemoved(GameCore::BuildingTypes eBuilding,
                                 GameCore::PlotCoord kBuildingLocation,
                                 GameCore::City::Instance* pkCity,
                                 bool bWasCompleted) {
    const auto* buildingDefinition = GameCore::Definitions::GetBuildingDefinitions().At(
        static_cast<std::uint32_t>(eBuilding));
    if (!buildingDefinition || !pkCity) return;
    const auto* buildingDefXp2 = GameCore::Definitions::GetBuilding_XP2Definitions().Find(
        buildingDefinition->GetBuildingTypeHash());
    if (!buildingDefXp2 || !buildingDefXp2->IsBlocksCoastalFlooding()) return;

    GameCore::Player::CityID kCityID = pkCity->GetComponentID();
    auto& kCoastalLowlands = GameCore::Map::Terrain::Manager::Edit().EditCoastalLowlands();
    // Linux XP2 RVA 0x2bd77e0
    const auto removeFloodMitigation = [&kCoastalLowlands, kCityID, eBuilding,
                                        kBuildingLocation](GameCore::PlotCoord kLocation) {
        const auto& kMap = GameCore::Map::GetInstance();
        const int iPlotIndex = kMap.GetPlotIndex(kLocation);
        if (kCoastalLowlands.IsProtected(iPlotIndex)) kCoastalLowlands.SetProtected(iPlotIndex, false);
        if (GameCore::Context::Globals::IsShuttingDown()) return;
        const GameCore::Reporting::Event::Type kType(0x7c6d0e38, 0x28a6f43a);
        const GameCore::Reporting::Value city(0x23739f42, kCityID);
        const GameCore::Reporting::Value building(0x1f17221, static_cast<int>(eBuilding));
        const GameCore::Reporting::Value construction(0x8c468e3c, kBuildingLocation);
        const GameCore::Reporting::Value location(0xfb41beaa, kLocation);
        GameCore::Reporting::Event::Send(kType, city, building, construction, location);
    };
    kCoastalLowlands.EnumerateCityCoastalLowlands(kCityID, removeFloodMitigation);
    (void)bWasCompleted;
}

// Linux XP2 RVA 0x2bd5360
void Instance::OnPlotCityOwnershipChanged(const GameCore::PlotCoord& kLocation,
                                          const GameCore::Player::CityID kNewOwner,
                                          const GameCore::Player::CityID kPrevOwner) {
    if (!kNewOwner.IsValid()) return;
    const auto* pkCity = GameCore::City::CManager::GetCity(kNewOwner);
    if (!pkCity) return;
    auto& kCoastalLowlands = GameCore::Map::Terrain::Manager::Edit().EditCoastalLowlands();
    GameCore::BuildingTypes eProtectingBuilding;
    GameCore::PlotCoord kProtectingBuildingLocation;
    const int iPlotIndex = GameCore::Map::GetInstance().GetPlotIndex(kLocation);
    if (iPlotIndex < 0) return;
    if (kCoastalLowlands.IsProtected(iPlotIndex)) {
        GameCore::Reporting::Event::Send(
            GameCore::Reporting::Event::Type(0x7c6d0e38, 0x28a6f43a),
            GameCore::Reporting::Value(0x23739f42, kPrevOwner),
            GameCore::Reporting::Value(0x1f17221, -1),
            GameCore::Reporting::Value(0x8c468e3c, kLocation),
            GameCore::Reporting::Value(0xfb41beaa, kLocation));
    }
    if (!kCoastalLowlands.IsSubmerged(iPlotIndex) &&
        kCoastalLowlands.HasFloodProtectionAt(kNewOwner, kLocation, &eProtectingBuilding, nullptr)) {
        kCoastalLowlands.SetFlooded(iPlotIndex, false);
        kCoastalLowlands.SetProtected(iPlotIndex, true);
        GameCore::PlotCoord kProtectingBuildingLocation;
        kProtectingBuildingLocation = GameCore::Map::GetInstance().GetPlotXY(
            pkCity->GetBuildings().GetBuildingLocation(eProtectingBuilding));
        GameCore::Reporting::Event::Send(
            GameCore::Reporting::Event::Type(0x731d8604, 0x28a6f43a),
            GameCore::Reporting::Value(0x23739f42, kNewOwner),
            GameCore::Reporting::Value(0x1f17221, static_cast<int>(eProtectingBuilding)),
            GameCore::Reporting::Value(0x8c468e3c, kProtectingBuildingLocation),
            GameCore::Reporting::Value(0xfb41beaa, kLocation),
            GameCore::Reporting::Value(0x55762793, 100));
    } else {
        kCoastalLowlands.SetProtected(iPlotIndex, false);
    }
}

// Linux XP2 RVA 0x2bd68e0
void Instance::OnPlotSubmergedStateChanged(const GameCore::PlotCoord& kLocation, bool) {
    if (GameCore::Context::Globals::IsShuttingDown()) return;
    auto& kMap = GameCore::Map::EditInstance();
    auto* pkPlot = kMap.EditPlot(kLocation);
    if (!pkPlot) return;
    const GameCore::Player::CityID kCityID = pkPlot->GetCityAttributes().GetOwningCity();
    auto* pkCity = GameCore::City::CManager::EditCity(kCityID);
    if (!pkCity) return;
    const auto& kCityBuildQueue = pkCity->GetBuildQueue();
    const auto& kBuildingDefs = GameCore::Definitions::GetBuildingDefinitions();
    const int iBuildingDefCount = static_cast<int>(kBuildingDefs.size());
    for (int eBuilding = 0; eBuilding < iBuildingDefCount; ++eBuilding) {
        const GameCore::HashID hash(eBuilding);
        const int iBuildingPlotIndex = kCityBuildQueue.GetConstructionPlot(hash);
        if (iBuildingPlotIndex < 0) continue;
        const auto* buildingDefinition = kBuildingDefs.At(static_cast<std::uint32_t>(eBuilding));
        if (!buildingDefinition) continue;
        const auto* buildingDefXp2 = GameCore::Definitions::GetBuilding_XP2Definitions().Find(
            buildingDefinition->GetBuildingTypeHash());
        if (!buildingDefXp2 || !buildingDefXp2->IsBlocksCoastalFlooding()) continue;
        const GameCore::PlotCoord kBuildingLocation = kMap.GetPlotXY(iBuildingPlotIndex);
        const GameCore::Reporting::Event::Type kType(0x7c6d0e38, 0x28a6f43a);
        const GameCore::Reporting::Value city(0x23739f42, kCityID);
        const GameCore::Reporting::Value building(0x1f17221, eBuilding);
        const GameCore::Reporting::Value construction(0x8c468e3c, kBuildingLocation);
        const GameCore::Reporting::Value location(0xfb41beaa, kLocation);
        GameCore::Reporting::Event::Send(kType, city, building, construction, location);
    }
}

// Linux XP2 RVA 0x2bd5680
void Instance::EnumerateCityMinimumDistancePlots(
    const GameCore::City::Instance* pkCity,
    std::function<void(const GameCore::City::Instance*, const GameCore::Map::Plot::Instance*)> FUNC) {
    if (pkCity) {
        int iRange = GameCore::Context::Globals::GetParameters()->CITY_MIN_RANGE();
        GameCore::PlotCoord kCityLocation = pkCity->GetLocation();
        const GameCore::Map::Instance& kMap = GameCore::Map::GetInstance();
        const GameCore::Map::Plot::Instance* pkCityPlot = kMap.GetPlot(kCityLocation);
        // XP2 requires the city location to have a plot before it checks the pointer.
        const GameCore::Map::Landmass::Instance* pkCityLandmass = pkCityPlot->GetLandmass();
        if (!pkCityPlot) return;

        for (int iDX = -iRange; iDX <= iRange; ++iDX) {
            for (int iDY = -iRange; iDY <= iRange; ++iDY) {
                const auto* pkLoopPlot = kMap.GetPlotFromDeltaWithRangeCheck(kCityLocation, iDX, iDY, iRange);
                if (pkLoopPlot) {
                    if (pkLoopPlot->GetLandmass() == pkCityLandmass) {
                        FUNC(pkCity, pkLoopPlot);
                    } else if (kMap.GetPlotDistance(pkLoopPlot->GetLocation(), kCityLocation) < iRange) {
                        FUNC(pkCity, pkLoopPlot);
                    }
                }
            }
        }
    }
}

// Linux XP2 RVA 0x2bd57d0
GameCore::Player::CityID Instance::FindCityWithinMinimumDistanceToCity(
    const GameCore::Map::Plot::Instance* pkPlot) {
    int iRange = GameCore::Context::Globals::GetParameters()->CITY_MIN_RANGE();
    const GameCore::Map::Instance& kMap = GameCore::Map::GetInstance();
    GameCore::PlotCoord kLocation = pkPlot->GetLocation();
    const GameCore::Map::Landmass::Instance* pkLandmass = pkPlot->GetLandmass();

    for (int iDX = -iRange; iDX <= iRange; ++iDX) {
        for (int iDY = -iRange; iDY <= iRange; ++iDY) {
            const auto* pkLoopPlot = kMap.GetPlotFromDeltaWithRangeCheck(kLocation, iDX, iDY, iRange);
            if (pkLoopPlot) {
                if (pkLoopPlot->IsCity()) {
                    if (pkLoopPlot->GetLandmass() == pkLandmass) {
                        return pkLoopPlot->GetCityAttributes().GetOwningCity();
                    } else if (kMap.GetPlotDistance(pkLoopPlot->GetLocation(), kLocation) < iRange) {
                        return pkLoopPlot->GetCityAttributes().GetOwningCity();
                    }
                }
            }
        }
    }
    return GameCore::Player::CityID();
}

// Linux XP2 RVA 0x2bd64d0
GameCore::DistrictTypes Instance::GetCanalDistrict() {
    const auto& districtsXP2 = GameCore::Definitions::GetDistrict_XP2Definitions();
    for (const auto* kDistrictXP2 : districtsXP2) {
        if (!kDistrictXP2->IsCanal()) continue;
        const auto* pkDistrict = GameCore::Definitions::GetDistrictDefinitions().Find(
            kDistrictXP2->GetDistrictTypeHash());
        if (pkDistrict) return static_cast<GameCore::DistrictTypes>(pkDistrict->GetCollectionIndex());
    }
    return static_cast<GameCore::DistrictTypes>(-1);
}

// Linux XP2 RVA 0x2bd6560
void Instance::MarkAdjacentCitiesNavigable(GameCore::Map::Plot::Instance* pkPlot) {
    for (int dir = 0; dir < 6; ++dir) {
        const GameCore::PlotCoord kLocation = pkPlot->GetLocation();
        auto* neighbor = GameCore::Context::Globals::EditMap()->EditAdjacentPlot(kLocation, static_cast<GameCore::DirectionTypes>(dir));
        if (!neighbor || !neighbor->IsCity()) continue;
        if (!neighbor->GetCityAttributes().IsDomainValid(static_cast<GameCore::DomainMask>(1)))
            neighbor->EditCityAttributes().SetDomainValid(static_cast<GameCore::DomainMask>(1), true);
    }
}

// Linux XP2 RVA 0x2bd6610
bool Instance::IsAdjacentToCanalWonder(GameCore::PlotCoord kLocation, bool bWonderComplete) {
    const auto& buildings = GameCore::Definitions::GetBuildingDefinitions();
    const auto& buildingsXP2 = GameCore::Definitions::GetBuilding_XP2Definitions();
    GameCore::BuildingTypes eCanalWonder = static_cast<GameCore::BuildingTypes>(-1);
    for (const auto& kBuilding : buildings) {
        const auto* pkBuildingInfo = buildings.Find(kBuilding->GetBuildingTypeHash());
        const auto* pkXP2BuildingInfo = buildingsXP2.Find(pkBuildingInfo->GetBuildingTypeHash());
        if (pkXP2BuildingInfo && pkXP2BuildingInfo->IsCanalWonder())
            eCanalWonder = static_cast<GameCore::BuildingTypes>(kBuilding->GetCollectionIndex());
    }
    if (eCanalWonder == static_cast<GameCore::BuildingTypes>(-1)) return false;

    for (int iI = 0; iI < 6; ++iI) {
        const auto* pkAdjacentPlot = GameCore::Context::Globals::GetMap()->GetAdjacentPlot(
            kLocation, static_cast<GameCore::DirectionTypes>(iI));
        if (!pkAdjacentPlot || pkAdjacentPlot->GetOwner() == static_cast<GameCore::PlayerTypes>(-1))
            continue;
        if (pkAdjacentPlot->GetCityAttributes().GetWonderType() == eCanalWonder)
            return pkAdjacentPlot->GetCityAttributes().IsWonderComplete() == bWonderComplete;
    }
    return false;
}

// Linux XP2 RVA 0x2bd5920
bool Instance::CanHaveDistrict(const GameCore::Map::Plot::Instance* pkPlot,
                               GameCore::DistrictTypes eType,
                               GameCore::PlayerTypes ePlayer,
                               GameCore::IDType cityID) {
    if (!pkPlot) return false;
    const auto& kMap = GameCore::Map::GetInstance();
    if (!pkPlot->IsFinalKindOf(0)) pkPlot = kMap.GetPlot(pkPlot->GetLocation());
    auto& kPlayerManager = GameCore::Player::Manager::GetInstance();
    if (!kPlayerManager.IsValid(ePlayer)) return false;
    const auto& kPlayer = kPlayerManager.GetPlayer(ePlayer);
    const auto* pkCity = kPlayer.GetCities().Find(cityID);
    if (!pkCity) return false;
    const auto& kTerrainBuilder = kMap.GetTerrainBuilder();
    const bool modifiedValidFeature = pkCity->GetBuildQueue().GetValidFeatureForDistrict(
        eType, pkPlot->GetFeatureType());
    const bool canAutomaticallyRemoveFeature =
        kTerrainBuilder.CanCityRemoveFeature(pkPlot, *pkCity, true);
    const bool canAutomaticallyHarvestResource =
        GameCore::Map::Resource::Manager::CanCityAutoHarvestResource(pkPlot, *pkCity, true);
    return kMap.GetImprovementBuilder().CanHaveDistrict(
        pkPlot, eType, ePlayer, true, canAutomaticallyRemoveFeature,
        canAutomaticallyHarvestResource, modifiedValidFeature, pkCity);
}

// Linux XP2 RVA 0x2bd5a70
bool Instance::CanHaveWonder(const GameCore::Map::Plot::Instance* pkPlot,
                             GameCore::BuildingTypes eWonder,
                             GameCore::PlayerTypes ePlayer,
                             GameCore::IDType cityID) {
    if (!pkPlot) return false;
    const auto& kMap = GameCore::Map::GetInstance();
    if (!pkPlot->IsFinalKindOf(0)) pkPlot = kMap.GetPlot(pkPlot->GetLocation());
    auto& kPlayerManager = GameCore::Player::Manager::GetInstance();
    if (!kPlayerManager.IsValid(ePlayer)) return false;
    const auto& kPlayer = kPlayerManager.GetPlayer(ePlayer);
    const auto* pkCity = kPlayer.GetCities().Find(cityID);
    if (!pkCity) return false;
    const auto& kTerrainBuilder = kMap.GetTerrainBuilder();
    const bool modifiedValidFeature =
        pkCity->GetBuildQueue().GetValidFeatureForWonder(pkPlot->GetFeatureType());
    const bool canAutomaticallyRemoveFeature =
        kTerrainBuilder.CanCityRemoveFeature(pkPlot, *pkCity, true);
    const bool canAutomaticallyHarvestResource =
        GameCore::Map::Resource::Manager::CanCityAutoHarvestResource(pkPlot, *pkCity, true);
    return kMap.GetImprovementBuilder().CanHaveWonder(
        pkPlot, eWonder, ePlayer, true, canAutomaticallyRemoveFeature,
        canAutomaticallyHarvestResource, false, modifiedValidFeature, pkCity);
}

// Linux XP2 RVA 0x2bd5bc0
bool Instance::CanHaveCanal(const GameCore::Map::Plot::Instance* pkPlot,
                            const GameCore::Map::Plot::Instance* pkAssumedWater,
                            bool bIgnoreDistrictCheck) {
    const auto& kImprovementBuilder = GameCore::Map::GetInstance().GetImprovementBuilder();
    const auto& kTerrainBuilder = GameCore::Map::GetInstance().GetTerrainBuilder();
    GameCore::DistrictTypes eCanalDistrict = GetCanalDistrict();
    const GameCore::Definition::DistrictReference pkDistrictDefinition =
        GameCore::Definitions::GetDistrictDefinitions().At(
        static_cast<std::uint32_t>(eCanalDistrict));
    if (!pkDistrictDefinition) return false;
    if (!pkPlot || pkPlot->IsWater() || pkPlot->IsMountain() || pkPlot->IsHills())
        return false;

    const auto* pkCity = GameCore::City::CManager::GetCity(pkPlot->GetCityAttributes().GetOwningCity());
    if (!pkCity) return false;
    if (!bIgnoreDistrictCheck && pkPlot->GetDistrictType() != static_cast<GameCore::DistrictTypes>(-1))
        return false;

    for (int iI = 0; iI < 6; ++iI) {
        const auto* pkAdjacentPlot = GameCore::Map::GetInstance().GetAdjacentPlot(pkPlot->GetLocation(),
            static_cast<GameCore::DirectionTypes>(iI));
        if (pkAdjacentPlot && pkAdjacentPlot->GetDistrictType() != static_cast<GameCore::DistrictTypes>(-1) &&
            pkAdjacentPlot->GetDistrictType() == eCanalDistrict)
            return false;
    }

    bool canAutomaticallyRemoveFeature = pkPlot->GetFeatureType() == GameCore::FeatureTypes::NO_FEATURE ||
        kTerrainBuilder.CanCityRemoveFeature(pkPlot, *pkCity, false);
    if (!canAutomaticallyRemoveFeature) {
        const auto& pkFeatures = GameCore::Definitions::GetFeatureDefinitions();
        const auto& pkFeaturesXP2 = GameCore::Definitions::GetFeature_XP2Definitions();
        const auto* pFeature = pkFeatures.Find(static_cast<std::uint32_t>(pkPlot->GetFeatureType()));
        if (pFeature) {
            const auto* pXP2FeatureInfo = pkFeaturesXP2.Find(pFeature->GetFeatureTypeHash());
            if (pXP2FeatureInfo && pXP2FeatureInfo->IsValidDistrictPlacement())
                canAutomaticallyRemoveFeature = true;
        }
    }
    const bool canAutomaticallyHarvestResource = GameCore::Map::Resource::Manager::GetVisibleResource(
        pkPlot->GetOwner(), pkPlot->GetResourceType()) == GameCore::ResourceTypes::NO_RESOURCE ||
        GameCore::Map::Resource::Manager::CanCityAutoHarvestResource(pkPlot, *pkCity, false);
    if (!canAutomaticallyHarvestResource || !canAutomaticallyRemoveFeature) {
        return false;
    } else {
        bool bLastTileWater = false;
        int iLandSeaFlips = 0;
        for (int iI = 0; iI < 6; ++iI) {
            const auto* pkAdjacentPlot = GameCore::Map::GetInstance().GetAdjacentPlot(pkPlot->GetLocation(),
                static_cast<GameCore::DirectionTypes>(iI));
            if (pkAdjacentPlot) {
                GameCore::DistrictTypes eDistrictInPlot = pkAdjacentPlot->GetDistrictType();
                if (eDistrictInPlot != static_cast<GameCore::DistrictTypes>(-1) &&
                    pkAdjacentPlot->GetOwner() != static_cast<GameCore::PlayerTypes>(-1)) {
                    const auto* pkAdjacentCity = GameCore::City::CManager::GetCity(
                        pkAdjacentPlot->GetCityAttributes().GetOwningCity());
                    if (pkAdjacentCity) {
                        const auto* pkDistrict = pkAdjacentCity->GetDistricts().GetDistrictAt(
                            pkAdjacentPlot->GetLocation());
                        if (pkDistrict && pkDistrict->IsComplete() && eDistrictInPlot == eCanalDistrict)
                            return false;
                    }
                }
                const bool bCurrentTileWater = pkAdjacentPlot->IsCity() || pkAdjacentPlot->IsShallowWater() ||
                    (pkAssumedWater && pkAdjacentPlot->GetIndex() == pkAssumedWater->GetIndex());
                if (iI > 0 && bCurrentTileWater != bLastTileWater) ++iLandSeaFlips;
                bLastTileWater = bCurrentTileWater;
            }
        }
        if (iLandSeaFlips >= 3) return iLandSeaFlips <= 4;
        return false;
    }
}

// Linux XP2 RVA 0x2bd5f10
GameCore::DirectionTypes Instance::GetCanalWonderDirection(const GameCore::Map::Plot::Instance* pkPlot) {
    const auto eOwner = pkPlot->GetOwner();
    if (eOwner == static_cast<GameCore::PlayerTypes>(-1)) return static_cast<GameCore::DirectionTypes>(-1);
    const auto& kMap = GameCore::Map::GetInstance();
    GameCore::DistrictTypes eCanalDistrict = GetCanalDistrict();
    const GameCore::Definition::DistrictReference pkDistrictDefinition =
        GameCore::Definitions::GetDistrictDefinitions().At(
        static_cast<std::uint32_t>(eCanalDistrict));
    if (!pkDistrictDefinition || pkPlot->IsWater() || pkPlot->IsHills())
        return static_cast<GameCore::DirectionTypes>(-1);

    for (int iI = 0; iI < 6; ++iI) {
        const auto* pkAdjacentPlot = kMap.GetAdjacentPlot(pkPlot->GetLocation(),
            static_cast<GameCore::DirectionTypes>(iI));
        if (!pkAdjacentPlot) continue;
        const GameCore::DistrictTypes eAdjacentDistrict = pkAdjacentPlot->GetDistrictType();
        if (eAdjacentDistrict == static_cast<GameCore::DistrictTypes>(-1) ||
            pkAdjacentPlot->GetOwner() == static_cast<GameCore::PlayerTypes>(-1)) continue;
        const auto* pkAdjacentCity = GameCore::City::CManager::GetCity(
            pkAdjacentPlot->GetCityAttributes().GetOwningCity());
        if (pkAdjacentCity && pkAdjacentCity->GetDistricts().GetDistrictAt(pkAdjacentPlot->GetLocation()) &&
            eAdjacentDistrict == eCanalDistrict)
            return static_cast<GameCore::DirectionTypes>(-1);
    }

    for (uint d = 0; d < 3; ++d) {
        const auto* a = kMap.GetAdjacentPlot(pkPlot->GetLocation(), static_cast<GameCore::DirectionTypes>(d));
        if (!a) continue;
        const bool bCurrentTileWater = a->IsShallowWater() || (a->GetOwner() == eOwner &&
            (a->IsCity() || CanHaveCanal(a, pkPlot, false)));
        if (!bCurrentTileWater) continue;
        const auto* b = kMap.GetAdjacentPlot(pkPlot->GetLocation(), static_cast<GameCore::DirectionTypes>(d + 3));
        if (!b) continue;
        const bool bOppositeTileWater = b->IsShallowWater() || (b->GetOwner() == eOwner &&
            (b->IsCity() || CanHaveCanal(b, pkPlot, false)));
        if (!bOppositeTileWater) continue;
        if ((a->IsCity() || a->IsShallowWater()) &&
            (b->IsCity() || b->IsShallowWater())) continue;

        const auto* d1Plot = kMap.GetAdjacentPlot(pkPlot->GetLocation(),
            static_cast<GameCore::DirectionTypes>((d + 1) % 6));
        const auto* d2Plot = kMap.GetAdjacentPlot(pkPlot->GetLocation(),
            static_cast<GameCore::DirectionTypes>((d + 2) % 6));
        if (d1Plot && d2Plot &&
            (d1Plot->IsShallowWater() || d1Plot->IsCity()) &&
            (d2Plot->IsShallowWater() || d2Plot->IsCity())) continue;
        const auto* d4Plot = kMap.GetAdjacentPlot(pkPlot->GetLocation(),
            static_cast<GameCore::DirectionTypes>((d + 4) % 6));
        const auto* d5Plot = kMap.GetAdjacentPlot(pkPlot->GetLocation(),
            static_cast<GameCore::DirectionTypes>((d + 5) % 6));
        if (d4Plot && d5Plot &&
            (d4Plot->IsShallowWater() || d4Plot->IsCity()) &&
            (d5Plot->IsShallowWater() || d5Plot->IsCity())) continue;

        if (a->IsShallowWater() || b->IsShallowWater())
            return static_cast<GameCore::DirectionTypes>(d);
        if (a->IsCity() && a->GetCityAttributes().IsDomainValid(static_cast<GameCore::DomainMask>(1)))
            return static_cast<GameCore::DirectionTypes>(d);
        if (b->IsCity() && b->GetCityAttributes().IsDomainValid(static_cast<GameCore::DomainMask>(1)))
            return static_cast<GameCore::DirectionTypes>(d);

        for (int jJ = 5; jJ < 8; ++jJ) {
            const auto* p = kMap.GetAdjacentPlot(a->GetLocation(),
                static_cast<GameCore::DirectionTypes>((d + jJ) % 6));
            if (p && (p->IsShallowWater() || (p->IsCity() &&
                p->GetCityAttributes().IsDomainValid(static_cast<GameCore::DomainMask>(1)))))
                return static_cast<GameCore::DirectionTypes>(d);
        }
        for (int jJ = 2; jJ < 5; ++jJ) {
            const auto* p = kMap.GetAdjacentPlot(b->GetLocation(),
                static_cast<GameCore::DirectionTypes>((d + jJ) % 6));
            if (p && (p->IsShallowWater() || (p->IsCity() &&
                p->GetCityAttributes().IsDomainValid(static_cast<GameCore::DomainMask>(1)))))
                return static_cast<GameCore::DirectionTypes>(d);
        }
    }
    return static_cast<GameCore::DirectionTypes>(-1);
}

// Linux XP2 RVA 0x2bd49e0
void Instance::OnPostConstructionComplete(GameCore::BuildingTypes eBuilding,
                                          GameCore::PlotCoord kBuildingLocation,
                                          GameCore::City::Instance* pkCity,
                                          bool bFromTransfer) {
    auto& kPlayerManager = GameCore::Player::Manager::GetInstance();
    (void)kPlayerManager.GetPlayer(pkCity->GetOwner());
    const GameCore::Definition::BuildingReference buildingDefinition =
        GameCore::Definitions::GetBuildingDefinitions().At(
        static_cast<std::uint32_t>(eBuilding));
    if (!buildingDefinition || !buildingDefinition->IsIsWonder()) return;
    PostWonderConstructionComplete(eBuilding, kBuildingLocation, pkCity, bFromTransfer);
}

// Linux XP2 RVA 0x2bd5110
void Instance::PostWonderConstructionComplete(GameCore::BuildingTypes eBuilding,
                                              GameCore::PlotCoord,
                                              GameCore::City::Instance* pkCity,
                                              bool bFromTransfer) {
    const auto* buildingDefinition = GameCore::Definitions::GetBuildingDefinitions().At(
        static_cast<std::uint32_t>(eBuilding));
    if (!buildingDefinition || bFromTransfer || !buildingDefinition->IsIsWonder() || !pkCity) return;
    if (pkCity->GetWonderGrantEnvoys() <= 0) return;
    auto& player = GameCore::Player::Manager::GetInstance().GetPlayer(pkCity->GetOwner());
    player.EditInfluence().ChangeTokensToGive(pkCity->GetWonderGrantEnvoys());
}

// Linux XP2 RVA 0x2bd4de0
void Instance::WonderConstructionComplete(GameCore::BuildingTypes eBuilding,
                                          GameCore::PlotCoord kLocation,
                                          GameCore::City::Instance* pkCity,
                                          bool bFromTransfer) {
    const GameCore::Definition::BuildingReference buildingDefinition =
        GameCore::Definitions::GetBuildingDefinitions().At(
        static_cast<std::uint32_t>(eBuilding));
    if (!buildingDefinition || bFromTransfer || !buildingDefinition->IsIsWonder()) return;

    auto& kCityPlayer = GameCore::Player::Manager::GetInstance().GetPlayer(pkCity->GetOwner());
    const auto& kGameConfig = *GameCore::Context::Globals::GetConfiguration();
    for (auto* pkPlayer : GameCore::Player::Manager::GetInstance().GetAlive()) {
        if (!pkPlayer->IsHuman()) continue;
        if (kGameConfig.IsAnyMultiplayer()) {
            if (pkPlayer->GetID() == kCityPlayer.GetID()) {
                Localization::String szMessage;
                Localization::String szSummary;
                szMessage = Localization::Lookup("LOC_NOTIFICATION_WONDER_COMPLETED_MESSAGE");
                szSummary = Localization::Lookup(
                    "LOC_NOTIFICATION_WONDER_COMPLETED_HOTSEAT_CURRENT_PLAYER_SUMMARY");
                szSummary << buildingDefinition->GetName();
                GameCore::Reporting::Notification::Send(pkPlayer->GetID(),
                    0x7cacc6ff, kLocation, szMessage, szSummary);
            } else if (pkPlayer->GetDiplomacy().HasMet(kCityPlayer.GetID())) {
                SendWonderCompletedByMetPlayerNotification(
                    *pkPlayer, kCityPlayer, *buildingDefinition, kLocation);
            } else {
                SendWonderCompletedByUnmetPlayerNotification(*pkPlayer, *buildingDefinition);
            }
        } else if (pkPlayer->GetID() != pkCity->GetOwner()) {
            if (pkPlayer->GetDiplomacy().HasMet(pkCity->GetOwner()))
                SendWonderCompletedByMetPlayerNotification(
                    *pkPlayer, kCityPlayer, *buildingDefinition, kLocation);
            else
                SendWonderCompletedByUnmetPlayerNotification(*pkPlayer, *buildingDefinition);
        }
    }
    RemoveWonderFromCities(eBuilding, pkCity->GetComponentID());
}

// Linux XP2 RVA 0x2bd6b30
void Instance::RemoveWonderFromCities(
    GameCore::BuildingTypes eWonderBuilding,
    const GameCore::Player::CityID& kWonderCompleteCity) {
    auto* pkMap = GameCore::Context::Globals::EditMap();
    auto& kPlayerManager = GameCore::Context::Globals::GetPlayerManager();
    for (auto* pkPlayer : kPlayerManager.GetAlive()) {
        auto& kCities = pkPlayer->EditCities();
        for (auto itrCity = kCities.Begin(); itrCity != kCities.End(); ++itrCity) {
            int iPlotIndex = itrCity->GetBuildQueue().GetConstructionPlot(eWonderBuilding);
            bool bQueueChanged;
            if (iPlotIndex >= 0) {
                GameCore::FixedPoint xProductionSalvage(0);
                if (kWonderCompleteCity != itrCity->GetComponentID()) {
                    const GameCore::FixedPoint xHalfProduction(50);
                    const GameCore::FixedPoint xProgress(
                        itrCity->GetBuildQueue().GetProgress(eWonderBuilding));
                    xProductionSalvage = xProgress * xHalfProduction / GameCore::FixedPoint(100);
                    if (xProgress > GameCore::FixedPoint(0))
                        pkPlayer->EditStats().AddWonderLostPlot(iPlotIndex);
                }

                bQueueChanged = itrCity->EditBuildQueue().RemoveBuilding(eWonderBuilding);
                const auto* pkBuilding = GameCore::Definitions::GetBuildingDefinitions().Find(
                    static_cast<std::uint32_t>(eWonderBuilding));
                const auto* pkBuildingXP2 = GameCore::Definitions::GetBuilding_XP2Definitions().Find(
                    pkBuilding->GetBuildingTypeHash());
                if (pkBuildingXP2 && pkBuildingXP2->IsCanalWonder()) {
                    GameCore::DistrictTypes eCanalDistrict =
                        GameCore::Rules::Cities::Get().GetCanalDistrict();
                    const auto* pkCanalDistrict = GameCore::Definitions::GetDistrictDefinitions().Find(
                        static_cast<std::uint32_t>(eCanalDistrict));
                    if (pkCanalDistrict) {
                        for (int iDirection = 0; 6 > iDirection; ++iDirection) {
                            auto* pkAdjacentPlot = pkMap->EditAdjacentPlot(
                                pkMap->GetPlot(iPlotIndex)->GetLocation(), static_cast<GameCore::DirectionTypes>(iDirection));
                            if (!pkAdjacentPlot ||
                                pkAdjacentPlot->GetCityAttributes().GetDistrictType() != eCanalDistrict ||
                                pkAdjacentPlot->GetCityAttributes().IsDistrictComplete())
                                continue;
                            auto* pkDistrict = itrCity->EditDistricts().EditDistrictAt(pkAdjacentPlot->GetLocation());
                            if (pkDistrict && !pkDistrict->IsComplete())
                                itrCity->EditDistricts().RemoveDistrict(pkDistrict);
                        }
                    }
                }

                if (xProductionSalvage > GameCore::FixedPoint(0)) {
                    itrCity->EditBuildQueue().AddSalvageProgress(xProductionSalvage);
                    Localization::String szMessage;
                    Localization::String szSummary;
                    const auto& pkBuildingDefinition =
                        GameCore::Definitions::GetBuildingDefinitions().At(
                            static_cast<std::uint32_t>(eWonderBuilding));
                    szMessage = Localization::Lookup("LOC_NOTIFICATION_WONDER_FAILED_MESSAGE");
                    szSummary = Localization::Lookup("LOC_NOTIFICATION_WONDER_FAILED_SUMMARY");
                    szSummary << pkBuildingDefinition->GetName();
                    szSummary << xProductionSalvage.AsInt();
                    szSummary << itrCity->GetName();
                    GameCore::Reporting::Notification::Send(
                        pkPlayer->GetID(), 0x068a4372,
                        itrCity->GetLocation(), szMessage, szSummary);
                }
            } else {
                bQueueChanged = itrCity->EditBuildQueue().RemoveBuilding(eWonderBuilding);
            }
            if (bQueueChanged) itrCity->EditBuildQueue().CheckActiveProduction();
        }
    }
}

// Linux XP2 RVA 0x2bd6740
bool Instance::OnPreCreateWonder(GameCore::BuildingTypes eWonderType,
                                 const GameCore::Map::Plot::Instance* pkWonderPlot,
                                 GameCore::City::Instance& kCity) {
    const auto* pkXP2BuildingInfo = GameCore::Definitions::GetBuilding_XP2Definitions().Find(
        GameCore::Types::GetHash(eWonderType));
    if (!pkXP2BuildingInfo) return true;
    if (!pkXP2BuildingInfo->IsCanalWonder()) return true;
    const auto eCanalDistrict = GetCanalDistrict();
    const auto* pkCanalDef = GameCore::Definitions::GetDistrictDefinitions().At(
        static_cast<std::uint32_t>(eCanalDistrict));
    if (!pkCanalDef) return true;
    GameCore::DirectionTypes eCanalDirection = GetCanalWonderDirection(pkWonderPlot);
    const auto& kMap = GameCore::Map::GetInstance();
    const auto* pkAdjacentPlot = kMap.GetAdjacentPlot(pkWonderPlot->GetLocation(), eCanalDirection);
    if (pkAdjacentPlot && !pkAdjacentPlot->IsShallowWater() && !pkAdjacentPlot->IsCity()) {
        kCity.EditBuildQueue().PreCreateCanalConnection(
            *pkCanalDef, pkAdjacentPlot->GetLocation(), pkWonderPlot->GetLocation());
    }
    const auto* pkOppositePlot = kMap.GetAdjacentPlot(pkWonderPlot->GetLocation(),
        GameCore::Map::Hexspace::Direction::TurnAround(static_cast<int>(eCanalDirection)));
    if (pkOppositePlot && !pkOppositePlot->IsShallowWater() && !pkOppositePlot->IsCity()) {
        kCity.EditBuildQueue().PreCreateCanalConnection(
            *pkCanalDef, pkOppositePlot->GetLocation(), pkWonderPlot->GetLocation());
    }
    return true;
}

} // namespace GameCore::Rules::Cities

#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.parts/Instance.auto.inl"

namespace GameCore::Rules::Cities {

// Linux XP2 RVA 0x2bd4a70
void SendWonderCompletedByMetPlayerNotification(
    const GameCore::Player::Instance& kToPlayer,
    const GameCore::Player::Instance& kWonderPlayer,
    const GameCore::Definition::Building& kWonderDefinition,
    const GameCore::PlotCoord& kWonderLocation) {
    Localization::String szMessage;
    Localization::String szSummary;
    {
        const Localization::String& szLookup =
            Localization::Lookup("LOC_NOTIFICATION_WONDER_COMPLETED_MESSAGE");
        szMessage = szLookup;
    }
    {
        const Localization::String& szLookup =
            Localization::Lookup("LOC_NOTIFICATION_WONDER_COMPLETED_SUMMARY");
        szSummary = szLookup;
    }

    const auto& kConfiguration = GameCore::Context::Globals::GetConfiguration();
    const auto& kPlayerConfiguration =
        kConfiguration->GetPlayerConfiguration(
            static_cast<uint>(kWonderPlayer.GetID()));
    szSummary << kPlayerConfiguration.GetPlayerName();
    szSummary << kWonderDefinition.GetName();

    if (kToPlayer.GetVisibility().IsVisible(kWonderLocation)) {
        GameCore::Reporting::Notification::Send(
            kToPlayer.GetID(),
            0x7cacc6ff,
            kWonderLocation, szMessage, szSummary);
        return;
    }

    Data::TypedVariantVectorMap kDummyValues;
    GameCore::Reporting::Notification::Send(
        kToPlayer.GetID(),
        0x7cacc6ff,
        szMessage, szSummary, kDummyValues);
}

// Linux XP2 RVA 0x2bd4c70
void SendWonderCompletedByUnmetPlayerNotification(
    const GameCore::Player::Instance& kToPlayer,
    const GameCore::Definition::Building& kWonderDefinition) {
    Localization::String szMessage;
    Data::TypedVariantVectorMap kDummyValues;
    Localization::String szSummary;
    {
        const Localization::String& szLookup =
            Localization::Lookup("LOC_NOTIFICATION_WONDER_COMPLETED_MESSAGE");
        szMessage = szLookup;
    }
    {
        const Localization::String& szLookup =
            Localization::Lookup("LOC_NOTIFICATION_WONDER_COMPLETED_UNMET_PLAYER_SUMMARY");
        szSummary = szLookup;
    }
    szSummary << kWonderDefinition.GetName();

    GameCore::Reporting::Notification::Send(
        kToPlayer.GetID(),
        0x7cacc6ff,
        szMessage, szSummary, kDummyValues);
}

// Linux XP2 RVA 0x2bd4110
Instance::Instance() : m_uiLastReadVersion(0) {}

} // namespace GameCore::Rules::Cities

// Linux XP2 RVA 0x2bd4190
void GameCore::Rules::Cities::Instance::Write(::Serialization::OStream &) {}

// Linux XP2 RVA 0x2bd4320
void GameCore::Rules::Cities::Instance::InitializePostLoad() {
}

namespace GameCore::Rules::Cities {

// Linux XP2 RVA 0x2bd4360
void Instance::UnsubscribeFromSignals() {
    m_plotCityOwnershipChanged.Unsubscribe();
    m_plotSubmergedStateChanged.Unsubscribe();
}

} // namespace GameCore::Rules::Cities
