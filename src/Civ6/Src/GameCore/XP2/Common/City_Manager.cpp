#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/ReligionAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Configuration.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.parts/Buildings.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Reconstruction/inc/GameCore/Configuration/Game/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceCulturalIdentity.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Population.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceFounded.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_InitializationParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.parts/DistrictsIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.parts/DistrictsList.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/Building.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingPlacement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/District.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictOnePerCity.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictCapture.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictHolyCity.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_XP2.parts/District_XP2Value.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DistrictReplace.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DistrictReplace.parts/DistrictReplaceBase.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_HeroesManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Stats.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GarrisonParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersCapture.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Signals.inl"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_CityPlots.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/ImprovementInitializationParameters.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/ImprovementOwner.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Route_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Shared/Base/ObjectPairingManager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.inl"
#include "Civ6/Src/GameCore/Shared/Reporting_Value.h"
#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.h"
#include "Reconstruction/inc/GameCore/Rules/Placement/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Placement.h"
#include "Reconstruction/inc/GameCore/Rules/Espionage/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Espionage.h"
#include "Reconstruction/inc/GameCore/Rules/Cities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Cities.h"
#include "Reconstruction/inc/GameCore/Rules/Buildings/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Buildings.h"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Buildings_Shared.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/InitializationParameters.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Handle.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Trade.parts/City.inl"
#include "Civ6/Src/GameCore/Shared/Utilities.parts/CachedValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueueCity.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.parts/CultureTourism.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.parts/Growth.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.parts/GrowthCity.inl"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.parts/IInstanceID.inl"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.parts/IInstance.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceYieldAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/UrbanDefenses.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceLiberator.inl"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.inl"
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
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EditGame.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingTraits.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingProduction.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingDefense.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingMaintenance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingExclusions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingGrantFortification.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingRegionalRange.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictPlacement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictTravel.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictTypeHash.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/InstanceLocation.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/TradeParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/WaterDamageParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersDistrictValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GrievanceParameters.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersTourism.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/CombatParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersUnitProduction.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/CostEscalation.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/OuterDefenseCooldown.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_HeroesManager.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.parts/InstanceEstablished.inl"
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
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/FeatureAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/LandmassAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/RiverAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/TerrainAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/UnitCount.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/RouteType.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Sparse_Plot_Vector.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.parts/UnitContainer.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/CollectorDefault.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/UrbanDefenses.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/CitiesOwner.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/AliveIDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerTeams.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerLocalPlayer.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerMinorIDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.parts/Units.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Shared/Random.inl"
#include "Civ6/Src/GameCore/Shared/Reporting_Value.parts/Value.inl"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Placement.parts/ExpelOptions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Placement.parts/Functions.inl"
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
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValueLoad.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValueShrinkToFit.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_BlockAllocator.parts/BlockAllocator.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/ConstHashTableForwardIterator.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashTable.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashTableForwardIterator.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.parts/GreatWorkBuilding.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.parts/Growth.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/City_IInitializationParameters.inl"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_InitializationParameters.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/District.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DistrictReplace.parts/DistrictReplace.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_XP2.parts/District_XP2.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.parts/PlayerIndustry.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParameters.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Stats.inl"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/ImprovementInitializationParameters.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.inl"
#include "Reconstruction/auto/GameCore/Map/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributes.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.parts/IRiverDataModel.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedRiver.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/BeliefYield.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/BuildingFavor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/CasusBelliData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/CultureBombTrigger.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/Diplomacy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.parts/DiplomacyBlackboard.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictAndBuildingsCreateUnitWithAbilityByClass.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictCreateUnit.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictCreateYield.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/DistrictID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictUnlockCivic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictUnlockTech.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/Districts.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/FeatureUnlock.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/GreatWorkObjectTourismModifier.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/PolicyFavor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/ReligionBuildingYieldModifier.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/TourismIntoFavor.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/UnitID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.parts/Units.auto.inl"
#include "Reconstruction/auto/GameCore/Reporting/Notification/Functions.inl"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Cities_Shared.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/City_Utility.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkObjectType.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Definition_Properties.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/Core/Common/Rules_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Espionage.inl"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Placement.parts/ExpelOptions.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/AttackRangeModifiers.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/CombatModifiers.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.parts/Espionage.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/HealthModifiers.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/HealthReligionModifiers.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/InitializationParameters.auto.inl"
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
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.parts/Coordinates.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.parts/Hexspace_Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.parts/Direction.auto.inl"

namespace GameCore::City {

// Linux XP2 RVA 0x28b93e0
void Manager::ChangeDamage(GameCore::District::Instance * pkDistrict, int iDamageDelta,
                           GameCore::DefenseTypes eDefenseType, GameCore::PlayerTypes eDamagedByWho) {
    if (pkDistrict) pkDistrict->ChangeDamage(eDefenseType, iDamageDelta, eDamagedByWho);
}

// Linux XP2 RVA 0x28b9400
void Manager::SetComplete(GameCore::District::Instance * pkDistrict, bool bState, bool bOriginalConstruction) {
    if (!pkDistrict) return;
    pkDistrict->SetComplete(bState, bOriginalConstruction);
    const auto * pkPlot = pkDistrict->GetPlot();
    const auto ePlayer = pkDistrict->GetOwner();
    auto * pkMap = Context::Globals::GetMap();
    const auto eRoute = pkMap->GetRouteBuilder().GetBestRouteToBuild(pkPlot, ePlayer, static_cast<UnitTypes>(-1));
    if (eRoute == static_cast<RouteTypes>(-1)) return;
    if (!Context::Globals::GetMap()->GetRouteBuilder().CanHaveRoute(pkPlot, eRoute)) return;
    Context::Globals::GetPlayer(pkDistrict->GetOwner());
    auto & kEditMap = *Context::Globals::EditMap();
    auto * pkEditPlot = kEditMap.EditPlot(pkPlot->GetIndex());
    Context::Globals::EditMap()->GetRouteBuilder().SetRouteType(pkEditPlot, eRoute, ePlayer);
}

// Linux XP2 RVA 0x28b94f0
void Manager::Heal(GameCore::City::Instance * pkCity) {
    const GameCore::City::Districts & kDistricts = pkCity->GetDistricts();
    GameCore::Player::Instance & kPlayer = Context::Globals::GetPlayer(pkCity->GetOwner());
    ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0>>::const_iterator itr = kDistricts.Begin();
    while (itr != kDistricts.End()) {
        GameCore::District::Instance * pkDistrict = kPlayer.GetDistricts().Find(*itr);
        if (pkDistrict) {
            if (pkDistrict->IsBesieged()) {
                if (pkDistrict->IsCityCenter()) {
                    Context::Globals::GetGame()->GetSignals().OnCityBesieged.Dispatch(pkCity);
                    Localization::String szMessage;
                    Localization::String szSummary;
                    {
                        const Localization::String & szText = Localization::Lookup(
                            "LOC_NOTIFICATION_CITY_BESIEGED_BY_OTHER_PLAYER_MESSAGE");
                        szMessage = szText;
                    }
                    {
                        const Localization::String & szText = Localization::Lookup(
                            "LOC_NOTIFICATION_CITY_BESIEGED_BY_OTHER_PLAYER_SUMMARY");
                        szSummary = szText;
                    }
                    szSummary << pkCity->GetName();
                    GameCore::Reporting::Notification::Send(kPlayer.GetID(),
                        0x17ca2d2f,
                        pkCity->GetLocation(), szMessage, szSummary);
                }
            } else if (!kDistricts.IsContaminated(pkDistrict->GetType()) && !pkDistrict->IsPillaged()) {
                const int iHeal = Context::Globals::GetParameters()->COMBAT_HEAL_CITY_GARRISON();
                pkDistrict->ChangeDamage(static_cast<GameCore::DefenseTypes>(0x5e97d629), -iHeal,
                                         static_cast<GameCore::PlayerTypes>(-1));
            }
        }
        ++itr;
    }
}

// Linux XP2 RVA 0x28b9740
GameCore::Unit::Instance * Manager::CreateUnit(GameCore::City::Instance * pkCity,
                                               GameCore::UnitTypes eUnitType,
                                               const GameCore::PlotCoord & kLocation,
                                               GameCore::MilitaryFormationTypes eMilitaryFormation,
                                               bool bAllowUniqueOverride) {
    if (!pkCity) return nullptr;
    GameCore::Player::Instance & kPlayer = Context::Globals::GetPlayer(pkCity->GetOwner());
    if (bAllowUniqueOverride) eUnitType = kPlayer.GetUnits().GetBuildUnit(eUnitType);
    const GameCore::Definition::UnitReference pUnitInfo =
        GameCore::Definitions::GetUnitDefinitions().At(static_cast<uint>(eUnitType));
    GameCore::Unit::Instance * pFirstUnit = nullptr;
    if (!pUnitInfo) return pFirstUnit;
    GameCore::PlotCoord spawnLocation(kLocation);
    uint uiTargetUnitMapLayer = GameCore::Rules::Placement::GetInstance().GetDefaultMapLayer(eUnitType);
    GameCore::DomainTypes eUnitDomain = GameCore::Definition::Utility::NameToDomainType(pUnitInfo->GetDomainHash());
    const GameCore::Unit::Manager & kUnitManager = GameCore::Unit::Manager::Get();

    if (pUnitInfo->GetCombat() > 0) {
        const GameCore::City::Districts & kDistricts = pkCity->GetDistricts();
        ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0>>::const_iterator it = kDistricts.Begin();
        while (it != kDistricts.End()) {
            GameCore::District::Instance * pDistrict = kDistricts.Find(*it);
            if (pDistrict && pDistrict->IsComplete()) {
                GameCore::DistrictTypes eDistrict = pDistrict->GetType();
                if (!kDistricts.IsOccupiedByEnemy(eDistrict) && pDistrict->GetMilitaryDomain() == eUnitDomain &&
                    !kDistricts.IsOccupiedByEnemy(pDistrict->GetType()) &&
                    !kDistricts.IsContaminated(pDistrict->GetType()) &&
                    !kDistricts.AreAllPillaged(pDistrict->GetType())) {
                    spawnLocation = pDistrict->GetPlot()->GetLocation();
                    if (!pUnitInfo->IsStackable()) {
                        const auto * pkMap = Context::Globals::GetMap();
                        const GameCore::Map::ComponentIDFixedVector & kUnits =
                            pkMap->GetUnits().GetUnits(spawnLocation, uiTargetUnitMapLayer);
                        bool bExistingDistrictUnit = false;
                        for (GameCore::Map::ComponentIDFixedVector::const_iterator itr = kUnits.begin();
                             itr != kUnits.end(); ++itr) {
                            const GameCore::Unit::Instance * pUnit = GameCore::Unit::CManager::GetUnit(*itr);
                            GameCore::UnitTypes eDistrictUnit = pUnit->GetType();
                            if (kUnitManager.AreSameFormationClass(eUnitType, eDistrictUnit)) bExistingDistrictUnit = true;
                        }
                        if (bExistingDistrictUnit && (pkCity->GetPlot()->IsCoastalLand(-1) ||
                                                      eUnitDomain != DomainTypes::DOMAIN_SEA)) {
                            const GameCore::Map::ComponentIDFixedVector & kCityUnits =
                                pkMap->GetUnits().GetUnits(kLocation, uiTargetUnitMapLayer);
                            bool bExistingCityUnit = false;
                            for (GameCore::Map::ComponentIDFixedVector::const_iterator itr = kCityUnits.begin();
                                 itr != kCityUnits.end(); ++itr) {
                                const GameCore::Unit::Instance * pUnit = GameCore::Unit::CManager::GetUnit(*itr);
                                GameCore::UnitTypes eCityUnit = pUnit->GetType();
                                if (kUnitManager.AreSameFormationClass(eUnitType, eCityUnit)) bExistingCityUnit = true;
                            }
                            if (!bExistingCityUnit) spawnLocation = kLocation;
                        }
                    }
                }
            }
            ++it;
        }
    }

    bool bTrySpawnAtHolySite = false;
    GameCore::ReligionTypes eUnitReligion = ReligionTypes::NO_RELIGION;
    if (pUnitInfo->IsTrackReligion()) {
        bTrySpawnAtHolySite = true;
        eUnitReligion = pkCity->GetReligion().GetMajorityReligion();
        if (eUnitReligion == ReligionTypes::NO_RELIGION)
            eUnitReligion = kPlayer.GetReligion().GetReligionTypeCreated();
        if (eUnitReligion == ReligionTypes::NO_RELIGION)
            eUnitReligion = kPlayer.GetReligion().GetReligionInMajorityOfCities();
        if (eUnitReligion == ReligionTypes::NO_RELIGION) return nullptr;
    }
    if (GameCore::Game::HeroesManager::Get().IsHeroUnitSpawnAtHolySite(eUnitType))
        bTrySpawnAtHolySite = true;
    if (bTrySpawnAtHolySite) {
        const GameCore::Definition::DistrictCollection & kDistrictDefs =
            GameCore::Definitions::GetDistrictDefinitions();
        const auto & kDistricts = pkCity->GetDistricts();
        ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0>>::const_iterator it = kDistricts.Begin();
        while (it != kDistricts.End()) {
            GameCore::District::Instance * pDistrict = kDistricts.Find(*it);
            if (pDistrict && pDistrict->IsComplete()) {
                GameCore::DistrictTypes eDistrict = pDistrict->GetType();
                if (!kDistricts.IsOccupiedByEnemy(eDistrict) &&
                    !kDistricts.IsContaminated(pDistrict->GetType()) &&
                    !kDistricts.AreAllPillaged(pDistrict->GetType()) &&
                    kDistrictDefs.At(static_cast<uint>(pDistrict->GetType()))->IsAllowsHolyCity()) {
                    spawnLocation = pDistrict->GetPlot()->GetLocation();
                    if (!pUnitInfo->IsStackable()) {
                        const auto * pkMap = Context::Globals::GetMap();
                        const GameCore::Map::ComponentIDFixedVector & kUnits =
                            pkMap->GetUnits().GetUnits(spawnLocation, uiTargetUnitMapLayer);
                        for (GameCore::Map::ComponentIDFixedVector::const_iterator itr = kUnits.begin();
                             itr != kUnits.end(); ++itr) {
                            const GameCore::Unit::Instance * pUnit = GameCore::Unit::CManager::GetUnit(*itr);
                            GameCore::UnitTypes eDistrictUnit = pUnit->GetType();
                            if (kUnitManager.AreSameFormationClass(eUnitType, eDistrictUnit)) {
                                spawnLocation = kLocation;
                                break;
                            }
                        }
                    }
                }
            }
            ++it;
        }
    }
    if (spawnLocation.IsValid()) {
        GameCore::Unit::InitializationParameters kUnitParams;
        kUnitParams.m_CityID = pkCity->GetComponentID();
        kUnitParams.m_eUnitTypeHash = pUnitInfo->GetTypeHash();
        pFirstUnit = GameCore::Unit::Manager::Edit().InitUnit(
            GameCore::Player::Manager::Edit().EditValidPlayer(pkCity->GetOwner()), PlotCoord(), kUnitParams);
        if (pFirstUnit) {
            pFirstUnit->SetMilitaryFormation(eMilitaryFormation);

            if (auto * pkDistrict = CManager::GetDistrictAt(spawnLocation)) {
                if (pkDistrict->IsComplete() && pFirstUnit->GetDomain() == DomainTypes::DOMAIN_AIR &&
                    pkDistrict->GetAirSlots() > 0) {
                    GameCore::ObjectPairing::Manager::GetInstance().AddChild(
                        pkDistrict->GetComponentID(), pFirstUnit->GetComponentID());
                }
            }
            if (pUnitInfo->IsTrackReligion()) {
                if (eUnitReligion == ReligionTypes::NO_RELIGION) return nullptr;
                pFirstUnit->EditReligion().SetReligionType(eUnitReligion);
                const int iExtraPromotions = pkCity->GetReligion().GetNumExtraPromotions();
                if (iExtraPromotions > 0)
                    pFirstUnit->EditExperience().ChangeStoredPromotions(
                        pkCity->GetReligion().GetNumExtraPromotions());
            }
            if (pUnitInfo->IsExtractsArtifacts()) {
                pFirstUnit->EditArchaeology().SetHomeCityID(pkCity->GetID());
                const auto & kPrereqBuildings = pUnitInfo->GetPrereqBuildingCollection();
                for (const GameCore::Definition::Building * const & prereqBuilding : kPrereqBuildings) {
                    if (prereqBuilding) {
                        pFirstUnit->EditArchaeology().SetHomeBuilding(
                            static_cast<GameCore::BuildingTypes>(prereqBuilding->GetCollectionIndex()));
                        break;
                    }
                }
            }
            GameCore::Unit::Placement::Set(pFirstUnit, spawnLocation, 1, 0);
            const GameCore::PlayerTypes owner = pkCity->GetOwner();
            if (owner != static_cast<GameCore::PlayerTypes>(-1) &&
                pkCity->GetOwner() <= static_cast<GameCore::PlayerTypes>(63))
                Context::Globals::GetGame()->GetSignals().OnUnitInitialized.Dispatch(pFirstUnit, pkCity);
            kPlayer.EditStats().UnitConstructed(pFirstUnit);
            kPlayer.EditUnits().RecomputeCost(eUnitType);
        }
    }
    return pFirstUnit;
}

// Linux XP2 RVA 0x28ba120
int Manager::GetGameAverageCitySize() {
    int iTotalSize = 0;
    int iNumCities = 0;
    for (const auto * pkPlayer : Context::Globals::GetPlayerManager().GetAliveMajors()) {
        const auto & kCities = pkPlayer->GetCities();
        auto itrCity = kCities.Begin();
        while (itrCity != kCities.End()) {
            ++iNumCities;
            iTotalSize += itrCity->GetPopulation();
            ++itrCity;
        }
    }
    if (iNumCities >= 1) return iTotalSize / iNumCities;
    return 0;
}

// Linux XP2 RVA 0x28ba200
int Manager::GetNumBuildings(GameCore::BuildingTypes eBuilding) {
    return GameCore::Game::Stats::Get().GetNumBuildingsBuilt(eBuilding);
}

// Linux XP2 RVA 0x28ba390
GameCore::City::Instance * Manager::Transfer(GameCore::City::Instance * pkCity,
                                             GameCore::PlayerTypes eNewOwner,
                                             GameCore::CityTransferTypes eTransferType) {
    // Linux XP2 RVA 0x28bc8a0
    // Linux XP2 RVA 0x28bc8e0
    struct DistrictEntry {
        GameCore::PlotCoord location;
        GameCore::DistrictTypes type;
        bool complete;
        bool pillaged;
        int garrisonDamage;
        int outerDamage;
        int cost;
        GameCore::Player::ComponentID id;
    };
    // Linux XP2 RVA 0x28bca70
    // Linux XP2 RVA 0x28bcac0
    struct ImprovementEntry {
        // Linux XP2 RVA 0x28bc950
        // XP2 fills the improvement type and pillage state after insertion.
        ImprovementEntry() {}

        GameCore::PlotCoord location;
        GameCore::ImprovementTypes type;
        GameCore::Player::ComponentID id;
        bool pillaged;
    };

    GameCore::Context::Globals::GetGame()->GetSignals().OnCityTransferred.Dispatch(
        pkCity, eNewOwner, eTransferType);
    GameCore::ObjectPairing::Manager & kObjPairingManager =
        GameCore::ObjectPairing::Manager::GetInstance();
    GameCore::Player::Instance & kNewOwner = GameCore::Context::Globals::GetPlayer(eNewOwner);
    GameCore::Map::Instance & kMap = GameCore::Map::EditInstance();
    const GameCore::PlotCoord kLocation = pkCity->GetLocation();
    const GameCore::PlayerTypes ePrevOwner = pkCity->GetOwner();
    [[maybe_unused]] auto & kPreviousOwner = GameCore::Context::Globals::GetPlayer(ePrevOwner);
    const bool bWasCapital = pkCity->IsCapital();
    const bool bWasOriginalCapital = pkCity->IsOriginalCapital();
    const GameCore::PlayerTypes eOriginalOwner = pkCity->GetOriginalOwner();
    GameCore::City::GreatWorkBuildingArray kGreatWorks(pkCity->GetBuildings().GetGreatWorkBuildings());
    eastl::vector<GameCore::GreatWorkListIndex, eastl::allocator> aMovedGreatWorks;
    GameCore::Map::CityPlots & kMapCityPlots = Context::Globals::EditMap()->GetCityPlots();
    GameCore::Map::CityPlotArray kPlots;
    kMapCityPlots.GetPurchasedPlots(pkCity->GetComponentID(), kPlots);

    ::Types::Vector<DistrictEntry, ::Types::LinearAlloc::Default<1, 0> > kDistrictList;
    const GameCore::City::Districts & cityDistricts = pkCity->GetDistricts();
    kDistrictList.reserve(cityDistricts.GetList().size());
    for (const unsigned int & districtId : cityDistricts) {
        const GameCore::District::Instance * const & pkDistrict = cityDistricts.GetDistrictByID(districtId);
        if (pkDistrict->IsCityCenter() || !pkDistrict->IsComplete()) continue;
        if (pkDistrict->GetTypeHash() == 0x62f1b509 &&
            pkCity->GetBuildings().GetWonderAtLocation(
                kMap.GetPlotIndex(pkDistrict->GetLocation())) == static_cast<GameCore::BuildingTypes>(-1))
            continue;
        kDistrictList.push_back();
        kDistrictList.back().type = pkDistrict->GetType();
        kDistrictList.back().location = pkDistrict->GetLocation();
        kDistrictList.back().complete = pkDistrict->IsComplete();
        kDistrictList.back().pillaged = pkDistrict->IsPillaged();
        kDistrictList.back().garrisonDamage = pkDistrict->GetDamage(static_cast<GameCore::DefenseTypes>(0x5e97d629));
        kDistrictList.back().outerDamage = pkDistrict->GetDamage(static_cast<GameCore::DefenseTypes>(0x6da56a3d));
        kDistrictList.back().cost = pkDistrict->GetCost();
        kDistrictList.back().id = pkDistrict->GetComponentID();
    }

    eastl::vector<ImprovementEntry, eastl::allocator> kImprovementList;
    for (int kCityPlot : kPlots) {
        GameCore::Map::Plot::Instance * pkPlot = kMap.EditPlot(kCityPlot);
        if (pkPlot->GetImprovementType() == static_cast<GameCore::ImprovementTypes>(-1) ||
            pkPlot->GetImprovementOwner() != ePrevOwner) continue;
        kImprovementList.push_back();
        kImprovementList.back().location = pkPlot->GetLocation();
        kImprovementList.back().type = pkPlot->GetImprovementType();
        kImprovementList.back().pillaged = pkPlot->IsImprovementPillaged();
        kImprovementList.back().id = pkPlot->GetImprovementID();
        kMap.GetImprovementBuilder().SetImprovementType(
            pkPlot, static_cast<GameCore::ImprovementTypes>(-1),
            static_cast<GameCore::PlayerTypes>(-1), static_cast<GameCore::DirectionTypes>(-1), false);
    }

    const Data::TypedVariantMap kOldCityProps(pkCity->GetDynamicProperties());
    const int oldPopulation = pkCity->GetPopulation();
    const GameCore::FixedPoint oldLoyalty(pkCity->GetCulturalIdentity().GetLoyalty());
    const int iCityCenterGarrisonDamage =
        pkCity->GetDistrict().GetDamage(static_cast<GameCore::DefenseTypes>(0x5e97d629));
    const int iCityCenterOuterDefenseDamage =
        pkCity->GetDistrict().GetDamage(static_cast<GameCore::DefenseTypes>(0x6da56a3d));
    GameCore::City::Buildings kTempBuildings(pkCity->GetBuildings());
    GameCore::City::Religion kTempReligion(pkCity->GetReligion());
    const GameCore::City::PlayerIdentityPresenceList kIdentitiesBeforeTransfer(
        pkCity->GetCulturalIdentity().m_aIdentitiesPresent.get());

    const GameCore::Map::Plot::Instance * pkPlot = pkCity->GetPlot();
    const GameCore::Map::Instance * pkMap = GameCore::Context::Globals::GetMap();
    bool bConverted = false;
    for (int iI = 0; iI < 6 && !bConverted; ++iI) {
        const GameCore::Map::Plot::Instance * pAdjacentPlot = pkMap->GetAdjacentPlot(
            pkPlot->GetX(), pkPlot->GetY(), static_cast<GameCore::DirectionTypes>(iI));
        if (!pAdjacentPlot) continue;
        const GameCore::Map::UnitContainer & kUnits = Context::Globals::GetMap()->GetUnits();
        for (int iLayerIndex = 0; iLayerIndex < kUnits.GetLayerCount(); ++iLayerIndex) {
            const GameCore::Map::ComponentIDFixedVector & kUnitList =
                kUnits.GetUnitsByIndex(pAdjacentPlot->GetLocation(), iLayerIndex);
            for (auto itr = kUnitList.begin(); itr != kUnitList.end(); ++itr) {
                if (!itr->IsValid()) continue;
                const GameCore::Unit::Instance * pUnit = GameCore::Unit::CManager::GetUnit(*itr);
                if (!pUnit->IsDominantOnConquer()) continue;
                const GameCore::ReligionTypes eReligion = kNewOwner.GetReligion().GetReligionInMajorityOfCities();
                const GameCore::FixedPoint xReligiousPressure =
                    kTempReligion.PressureNeededForMajority(eReligion) * GameCore::FixedPoint(2);
                kTempReligion.AddReligiousPressure(
                    static_cast<GameCore::City::ReligiousFollowerChangeReason>(3), eReligion,
                    xReligiousPressure, static_cast<GameCore::PlayerTypes>(-1));
                bConverted = true;
                break;
            }
            if (bConverted) break;
        }
    }

    GameCore::Player::Manager & kPlayerManager = GameCore::Player::Manager::GetInstance();
    const auto playerList = kPlayerManager.GetAliveMajorIDs();
    for (GameCore::PlayerTypes ePlayer : playerList) {
        GameCore::Player::Governors & kPlayerGovernors = GameCore::Player::Governors::Edit(ePlayer);
        kPlayerGovernors.RemoveGovernorFromCity(pkCity);
    }

    GameCore::City::InitializationParameters kParams;
    kParams.m_szName = pkCity->GetName();
    kParams.m_eOriginalOwner = eOriginalOwner;
    kParams.m_bOriginalCapital = bWasOriginalCapital;
    kParams.m_bCapital = kNewOwner.GetCities().GetCount() == 0;
    pkCity->SetAsCapital(false);
    kParams.m_iTurnCityFounded = pkCity->GetTurnCityFounded();
    kParams.m_eTransferType = eTransferType;

    GameCore::Player::Instance & kPrevOwner = Context::Globals::GetPlayer(pkCity->GetOwner());
    kPrevOwner.EditCities().Destroy(pkCity, true);

    for (ImprovementEntry & kImprovement : kImprovementList) {
        GameCore::Rules::Placement::Get().ExecuteForcedUnitRebase(
            kImprovement.id, kImprovement.location);
    }
    for (DistrictEntry & kDistrict : kDistrictList) {
        GameCore::Rules::Placement::Get().ExecuteForcedUnitRebase(
            kDistrict.id, kDistrict.location);
    }
    if (bWasCapital) {
        if (bWasOriginalCapital && eOriginalOwner == ePrevOwner) {
            Localization::String szMessage;
            Localization::String szSummary;
            {
                Localization::String szText = Localization::Lookup("LOC_NOTIFICATION_CAPITAL_LOST_MESSAGE");
                szMessage = szText;
            }
            {
                Localization::String szText = Localization::Lookup("LOC_NOTIFICATION_CAPITAL_LOST_SUMMARY");
                szSummary = szText;
            }
            szSummary << GameCore::Context::Globals::GetConfiguration()->
                GetPlayerConfiguration(static_cast<uint>(ePrevOwner)).GetCivilizationShortDescription();
            szSummary << GameCore::Context::Globals::GetConfiguration()->
                GetPlayerConfiguration(static_cast<uint>(eNewOwner)).GetCivilizationShortDescription();
            GameCore::Reporting::Notification::Send(eNewOwner,
                0xfb03a583, kLocation, szMessage, szSummary);
            GameCore::Reporting::Notification::Send(eOriginalOwner,
                0xf62e7eab, kLocation, szMessage, szSummary);
        }
        FindandMovetoNewCapital(ePrevOwner, kGreatWorks, aMovedGreatWorks);
    }
    kPrevOwner.EditDiplomacy().CheckIfOccupyingCities(eNewOwner);
    GameCore::City::Instance * pkNewCity =
        kNewOwner.EditCities().Create(kParams, GameCore::City::Placement::Parameters(kLocation), true);
    if (!pkNewCity) return pkNewCity;
    pkNewCity->SetLastTransferType(eTransferType);
    if (eTransferType != GameCore::CityTransferTypes::BY_CULTURAL_IDENTITY &&
        eTransferType != GameCore::CityTransferTypes::BY_GIFT) {
        const int iDamagePercent = GameCore::Context::Globals::GetParameters()->
            CITY_CAPTURED_DAMAGE_PERCENTAGE();
        const int iCapturedCityDamage =
            pkNewCity->GetDistrict().GetMaxDamage(static_cast<GameCore::DefenseTypes>(0x5e97d629)) *
            iDamagePercent / 100;
        pkNewCity->EditDistrict().SetDamage(static_cast<GameCore::DefenseTypes>(0x5e97d629),
                                             iCapturedCityDamage);
        if (kNewOwner.GetCities().GetCityUrbanDefenses() > 0)
            pkNewCity->EditDistrict().SetDamage(static_cast<GameCore::DefenseTypes>(0x6da56a3d),
                                                 iCityCenterOuterDefenseDamage);
    } else {
        pkNewCity->EditDistrict().SetDamage(static_cast<GameCore::DefenseTypes>(0x5e97d629),
                                             iCityCenterGarrisonDamage);
        pkNewCity->EditDistrict().SetDamage(static_cast<GameCore::DefenseTypes>(0x6da56a3d),
                                             iCityCenterOuterDefenseDamage);
    }
    kMapCityPlots.SetPurchasedPlots(pkNewCity->GetComponentID(), kPlots);

    for (DistrictEntry & kDistrict : kDistrictList) {
        bool bTransferToNewCity = false;
        const auto * const pkDistrictInfo =
            GameCore::Definitions::GetDistrictDefinitions().At(static_cast<uint>(kDistrict.type));
        if (pkDistrictInfo && !pkDistrictInfo->IsCaptureRemovesDistrict()) {
            if (pkDistrictInfo->IsInternalOnly() || !pkDistrictInfo->IsOnePerCity())
                bTransferToNewCity = true;
            else
                bTransferToNewCity = !pkNewCity->GetDistricts().HasDistrict(kDistrict.type, false, false);
        }
        if (!bTransferToNewCity) continue;
        GameCore::DistrictTypes eDistrictToBuild =
            kNewOwner.GetDistricts().GetBuildDistrict(kDistrict.type);
        if (eDistrictToBuild == static_cast<GameCore::DistrictTypes>(-1)) {
            const auto * const & originalDistrictDef =
                GameCore::Definitions::GetDistrictDefinitions().At(static_cast<uint>(kDistrict.type));
            for (const auto * const & pkReplace : originalDistrictDef->GetReplacesCollection()) {
                if (!pkReplace) continue;
                eDistrictToBuild = static_cast<GameCore::DistrictTypes>(
                    pkReplace->GetBaseDistrictReference()->GetCollectionIndex());
                break;
            }
        }
        if (eDistrictToBuild == static_cast<GameCore::DistrictTypes>(-1) ||
            !kNewOwner.GetDistricts().CanEverZone(eDistrictToBuild)) continue;
        GameCore::District::Instance * pkNewDistrict = pkNewCity->EditDistricts().Create(
            kDistrict.location, eDistrictToBuild, kDistrict.complete, false);
        if (!pkNewDistrict) continue;
        pkNewDistrict->SetCost(kDistrict.cost);
        pkNewCity->EditDistricts().SetPillaged(pkNewDistrict, kDistrict.pillaged,
                                               static_cast<GameCore::PlayerTypes>(-1), eTransferType);
        GameCore::City::Placement::Set(pkNewDistrict, kDistrict.location);
        pkNewDistrict->SetDamage(static_cast<GameCore::DefenseTypes>(0x5e97d629),
                                 kDistrict.garrisonDamage);
        pkNewDistrict->SetDamage(static_cast<GameCore::DefenseTypes>(0x6da56a3d),
                                 kDistrict.outerDamage);
        const auto & districtsXP2 = GameCore::Definitions::GetDistrict_XP2Definitions();
        const auto * pkDistrictXP2 = districtsXP2.Find(pkNewDistrict->GetTypeHash());
        if (pkDistrictXP2 && pkDistrictXP2->IsCanal() && !kDistrict.pillaged) {
            GameCore::Map::Plot::Instance * pkCanalPlot =
                Context::Globals::EditMap()->EditPlot(pkNewDistrict->GetLocation());
            if (pkCanalPlot->HasCityAttributes()) {
                pkCanalPlot->EditCityAttributes().SetDomainValid(
                    GameCore::DomainMask::DOMAIN_MASK_SEA, true);
            }
            GameCore::Rules::Cities::Get().MarkAdjacentCitiesNavigable(pkCanalPlot);
        }
    }

    GameCore::Reporting::Event::BeginBlock(0xe05ec908);
    GameCore::City::Buildings & kNewCityBuildings = pkNewCity->EditBuildings();
    kNewCityBuildings.CopyBuildings(std::move(kTempBuildings));
    for (GameCore::GreatWorkListIndex iGreatWorkIndex : aMovedGreatWorks)
        kNewCityBuildings.RemoveGreatWork(iGreatWorkIndex);

    for (auto * const & pkBuilding : GameCore::Definitions::GetBuildingDefinitions()) {
        const GameCore::BuildingTypes eBuilding =
            static_cast<GameCore::BuildingTypes>(pkBuilding->GetCollectionIndex());
        if ((pkBuilding->GetPrereqDistrictReference() &&
             pkBuilding->GetPrereqDistrictReference()->IsCaptureRemovesDistrict()) ||
            pkBuilding->IsCapital()) {
            kNewCityBuildings.SetBuildingLocation(eBuilding, -1);
            continue;
        }
        if (!kNewCityBuildings.HasBuilding(eBuilding) || pkBuilding->IsIsWonder()) continue;
        const GameCore::BuildingTypes eGenericBuilding =
            GameCore::Rules::Buildings::Get().GetGenericEquivalent(eBuilding);
        const GameCore::BuildingTypes eThisCivsBuilding =
            kNewOwner.GetCities().GetBuildBuilding(eGenericBuilding);
        if (pkBuilding->GetPrereqDistrictReference() &&
            !pkNewCity->GetDistricts().HasDistrict(static_cast<GameCore::DistrictTypes>(
                pkBuilding->GetPrereqDistrictReference()->GetCollectionIndex()), true, true)) {
            kNewCityBuildings.SetBuildingLocation(eThisCivsBuilding, -1);
            kNewCityBuildings.SetBuildingLocation(eBuilding, -1);
        } else if (eThisCivsBuilding != eBuilding) {
            const bool bNewBuildingValid =
                GameCore::Definitions::GetBuildingDefinitions().Find(static_cast<uint>(eThisCivsBuilding)) != nullptr;
            const int iPlotIndex = kNewCityBuildings.GetBuildingLocation(eBuilding);
            if (bNewBuildingValid) kNewCityBuildings.SetBuildingLocation(eThisCivsBuilding, iPlotIndex);
            kNewCityBuildings.SetBuildingLocation(eBuilding, -1);
            if (bNewBuildingValid)
                kNewCityBuildings.SetEraCreated(eThisCivsBuilding, kNewCityBuildings.GetEraCreated(eBuilding));
            kNewCityBuildings.SetEraCreated(eBuilding, static_cast<GameCore::EraTypes>(-1));
            for (auto & kBuildingWorks : kGreatWorks) {
                if (kBuildingWorks.m_eBuilding != eBuilding) continue;
                for (auto & kWork : kBuildingWorks.m_kSlots) {
                    if (kWork.m_eGreatWorkIndex == static_cast<GameCore::GreatWorkListIndex>(-1)) continue;
                    kNewCityBuildings.RemoveGreatWork(kWork.m_eGreatWorkIndex);
                    kNewOwner.EditCulture().ReceiveGreatWork(kWork.m_eGreatWorkIndex);
                }
            }
        }
    }

    {
        auto & buildingConstructedEvent = Context::Globals::GetGame()->GetSignals().OnBuildingConstructed;
        for (auto * const & pkBuilding : GameCore::Definitions::GetBuildingDefinitions()) {
            const GameCore::BuildingTypes eBuilding =
                static_cast<GameCore::BuildingTypes>(pkBuilding->GetCollectionIndex());
            if (!kNewCityBuildings.HasBuilding(eBuilding)) continue;
            GameCore::Rules::Cities::Get().OnConstructionComplete(eBuilding, kLocation, pkNewCity, true);
            buildingConstructedEvent.Dispatch(
                pkNewCity, eBuilding, kNewCityBuildings.GetBuildingLocation(eBuilding), false);
            const GameCore::PlotCoord & kBuildingLocation =
                kMap.GetPlotXY(kNewCityBuildings.GetBuildingLocation(eBuilding));
            if (kBuildingLocation.IsValid()) {
                GameCore::Reporting::Event::Send(0x07c83dae,
                    kBuildingLocation, static_cast<int>(eBuilding), 0);
                GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type(0xe66012a7, 0x79f8c073),
                    pkNewCity->GetComponentID(), kBuildingLocation, static_cast<int>(eBuilding), 100);
                const auto eVisibility = GameCore::Context::Globals::GetLocalPlayerVisibility().
                    GetRevealedState(kBuildingLocation);
                if (eVisibility != static_cast<GameCore::RevealedState>(0)) {
                    GameCore::Reporting::Event::Send(
                        GameCore::Reporting::Event::Type(0x037a1bee, static_cast<uint>(eBuilding)),
                        kBuildingLocation, static_cast<int>(eVisibility));
                }
            }
            if (kNewCityBuildings.IsPillaged(eBuilding))
                kNewCityBuildings.SetPillaged(eBuilding, true, true,
                                              static_cast<GameCore::PlayerTypes>(-1));
            if (pkBuilding->IsIsWonder()) {
                const GameCore::Map::Plot::Instance * pkWonderPlot = kMap.GetPlot(kBuildingLocation);
                auto & kBuilder = kMap.GetImprovementBuilder();
                kBuilder.SetWonderType(const_cast<GameCore::Map::Plot::Instance *>(pkWonderPlot),
                                       eBuilding, eNewOwner);
            }
        }
    }

    {
        const int desiredNewPopulation = eTransferType == GameCore::CityTransferTypes::BY_COMBAT
            ? kNewOwner.GetCities().CityPopulationAfterConquest(oldPopulation) : oldPopulation;
        const int initialPopulation = pkNewCity->GetPopulation();
        pkNewCity->ChangePopulation(desiredNewPopulation - initialPopulation);
        pkNewCity->EditCulturalIdentity().DoCityTransferred(
            kIdentitiesBeforeTransfer, ePrevOwner, eTransferType, oldLoyalty);
    }

    for (ImprovementEntry & kImprovement : kImprovementList) {
        GameCore::Map::Plot::Instance * pkImprovementPlot = kMap.EditPlot(kImprovement.location);
        if (!kMap.GetImprovementBuilder().CanBuildImprovement(
                kImprovement.type, eNewOwner, static_cast<GameCore::UnitTypes>(-1), false)) continue;
        GameCore::ImprovementInitializationParameters kImprovementParams;
        kImprovementParams.m_eType = kImprovement.type;
        kImprovementParams.m_eBuilder = eNewOwner;
        kImprovementParams.m_bFromCityTransfer = true;
        kMap.GetImprovementBuilder().SetImprovementType(pkImprovementPlot, kImprovementParams);
        if (kImprovement.pillaged)
            kMap.GetImprovementBuilder().SetImprovementPillaged(
                pkImprovementPlot, true, static_cast<GameCore::PlayerTypes>(-1));
    }

    {
        GameCore::City::Religion & kNewCityReligion = pkNewCity->EditReligion();
        kNewCityReligion = kTempReligion;
        kNewCityReligion.DoConquest(kTempReligion.GetMajorityReligion(), eNewOwner, pkNewCity);
    }

    GameCore::Rules::Espionage::Get().DisplaceSpiesOnCityCapture(pkNewCity);
    if (pkNewCity->HasCityBuildAI()) pkNewCity->EditCityBuildAI().DoFoundCity();
    GameCore::Game::Economic::Manager::Edit().CalculateResourceMonopolies();
    if (eTransferType == GameCore::CityTransferTypes::BY_CULTURAL_IDENTITY) {
        GameCore::Reporting::Event::Send(0xcf61eb26,
            pkNewCity->GetComponentID(), static_cast<int>(kPrevOwner.GetID()));
    }
    GameCore::Rules::Cities::Get().TransferCityProperties(kOldCityProps, pkNewCity);
    GameCore::Reporting::Event::EndBlock(0xe05ec908);
    GameCore::Reporting::Event::Send(0xe05ec908,
        GameCore::Reporting::Value(0x23739f42, pkNewCity->GetComponentID()),
        GameCore::Reporting::Value(0x5150e7c3, static_cast<int>(kPrevOwner.GetID())),
        GameCore::Reporting::Value(0x2be74a24, static_cast<int>(eTransferType)));
    return pkNewCity;
}

// Linux XP2 RVA 0x28bbdf0
void Manager::FindandMovetoNewCapital(
    GameCore::PlayerTypes ePlayer, GameCore::City::GreatWorkBuildingArray & kGreatWorks,
    eastl::vector<GameCore::GreatWorkListIndex, eastl::allocator> & aMovedGreatWorks) {
    GameCore::Player::Instance & kPrevOwner = Context::Globals::GetPlayer(ePlayer);
    GameCore::Player::Cities & kPrevOwnerCities = kPrevOwner.EditCities();
    GameCore::City::Instance * pkNewCapital = nullptr;
    int iHighestPop = 0;
    for (auto it = kPrevOwnerCities.Begin(); it != kPrevOwnerCities.End(); ++it) {
        if (it->GetPopulation() > iHighestPop && !it->IsOccupied(false)) {
            iHighestPop = it->GetPopulation();
            pkNewCapital = &*it;
        }
    }
    if (pkNewCapital) {
        pkNewCapital->SetAsCapital(true);
        if (pkNewCapital->IsCapital()) kPrevOwnerCities.AddPalace(pkNewCapital);
    }
    const GameCore::Definition::BuildingCollection & kBuildingDefinitions =
        GameCore::Definitions::GetBuildingDefinitions();
    for (auto & kBldgWorks : kGreatWorks) {
        const auto * pkBuilding = kBuildingDefinitions.At(static_cast<uint>(kBldgWorks.m_eBuilding));
        if (!pkBuilding->IsCapital()) continue;
        for (auto & kWork : kBldgWorks.m_kSlots) {
            if (kWork.m_eGreatWorkIndex == static_cast<GameCore::GreatWorkListIndex>(-1)) continue;
            if (pkNewCapital) pkNewCapital->EditBuildings().AddGreatWork(kWork.m_eGreatWorkIndex);
            aMovedGreatWorks.push_back(kWork.m_eGreatWorkIndex);
        }
    }
}

// Linux XP2 RVA 0x28bbff0
void Manager::MoveCapital(GameCore::PlayerTypes ePlayer, GameCore::City::Instance * pkNewCapital) {
    GameCore::Player::Instance & kPlayer = Context::Globals::GetPlayer(ePlayer);
    const GameCore::Definition::BuildingCollection & kBuildings =
        GameCore::Definitions::GetBuildingDefinitions();
    GameCore::BuildingTypes ePalaceBuilding = static_cast<GameCore::BuildingTypes>(-1);
    for (const auto & kBldg : kBuildings) {
        if (kBldg->IsCapital()) ePalaceBuilding = static_cast<GameCore::BuildingTypes>(kBldg->GetCollectionIndex());
    }
    GameCore::City::Instance * pkOldCapital = kPlayer.GetCities().GetCapitalCity();
    if (pkOldCapital && pkNewCapital && ePalaceBuilding != GameCore::BuildingTypes::NO_BUILDING) {

        GameCore::City::GreatWorkBuildingArray kGreatWorks(pkOldCapital->GetBuildings().GetGreatWorkBuildings());
        pkOldCapital->EditBuildings().RemoveBuilding(ePalaceBuilding);
        pkOldCapital->SetAsCapital(false);
        pkNewCapital->EditBuildings().SetBuildingLocation(ePalaceBuilding, pkNewCapital->GetLocation());

        GameCore::Reporting::Event::Send(0x07c83dae,
            pkNewCapital->GetLocation(), static_cast<int>(ePalaceBuilding));

        const GameCore::Definition::BuildingCollection & kBuildingDefinitions =
            GameCore::Definitions::GetBuildingDefinitions();
        for (auto & kBldgWorks : kGreatWorks) {
            if (!kBuildingDefinitions.At(static_cast<uint>(kBldgWorks.m_eBuilding))->IsCapital()) continue;
            for (auto& kWork : kBldgWorks.m_kSlots) {
                if (kWork.m_eGreatWorkIndex == GameCore::GreatWorkListIndex::NO_GREAT_WORK_LIST_ITEM) continue;
                pkOldCapital->EditBuildings().RemoveGreatWork(kWork.m_eGreatWorkIndex);
                pkNewCapital->EditBuildings().AddGreatWork(kWork.m_eGreatWorkIndex);
                GameCore::Reporting::Event::Send(0x9648f000,
                    pkOldCapital->GetComponentID(), pkNewCapital->GetComponentID(),
                    static_cast<int>(kWork.m_eGreatWorkIndex), static_cast<int>(ePalaceBuilding));
            }
        }

        for (const GameCore::PlayerTypes playerID : Context::Globals::GetPlayerManager().GetAliveMajorIDs()) {
            if (playerID == ePlayer) continue;
            GameCore::Player::Governors & kGovernors = GameCore::Player::Governors::Edit(playerID);
            const GameCore::Governor::Instance * pkCityGovernor = kGovernors.GetAssignedGovernor(pkOldCapital);
            if (!pkCityGovernor) continue;
            GameCore::GovernorTypes eGovernor = pkCityGovernor->GetType();
            if (eGovernor == static_cast<GameCore::GovernorTypes>(-1)) continue;
            GameCore::Governor::Instance * pkGovernor = kGovernors.EditGovernor(eGovernor);
            if (pkGovernor) kGovernors.UnassignGovernor(pkGovernor, false, true);
        }

        auto* pkOriginalCapital = kPlayer.EditCities().EditOriginalCapitalCity();
        if (pkOriginalCapital)
            pkOriginalCapital->SetAsOriginalCapital(false);
        kPlayer.EditCities().SetHomeContinent(pkNewCapital->GetPlot()->GetContinentType());
        pkNewCapital->SetAsOriginalCapital(true);
    }
}

// Linux XP2 RVA 0x28b9f30
void Manager::RemoveOnePerRiverDistrictFromCities(GameCore::DistrictTypes eDistrict,
                                                   GameCore::NamedRiverTypes eRiver,
                                                   const GameCore::Player::CityID & kDistrictCompleteCity) {
    GameCore::Map::River::Manager & kRiverManager = GameCore::Map::River::Manager::Edit();
    for (auto * pkPlayer : Context::Globals::GetPlayerManager().EditAlive()) {
        GameCore::Player::Cities & kCities = pkPlayer->EditCities();
        auto itrCity = kCities.Begin();
        while (itrCity != kCities.End()) {
            if (itrCity.operator->()->GetComponentID() != kDistrictCompleteCity) {
                GameCore::City::Districts & kCityDistricts = itrCity.operator->()->EditDistricts();
                auto itrDistrict = kCityDistricts.Begin();
                while (itrDistrict != kCityDistricts.End()) {
                    const GameCore::District::Instance * pkDistrict = kCityDistricts.GetDistrictByID(*itrDistrict);
                    if (pkDistrict->GetType() == eDistrict && !pkDistrict->IsComplete()) {
                        const int iDistrictPlotIndex = Context::Globals::GetMap()->GetPlotIndex(pkDistrict->GetLocation());
                        const GameCore::NamedRiverTypes eRiverInHex = kRiverManager.GetRiverForFloodplain(iDistrictPlotIndex);
                        if (eRiverInHex != static_cast<GameCore::NamedRiverTypes>(-1) && eRiverInHex == eRiver) {
                            itrCity.operator->()->EditDistricts().RemoveDistrict(eDistrict);
                            itrCity.operator->()->EditBuildQueue().RemoveDistrict(eDistrict);
                            break;
                        }
                    }
                    ++itrDistrict;
                }
            }
            ++itrCity;
        }
    }
}

// Linux XP2 RVA 0x28bc380
void Manager::Destroy(GameCore::City::Instance * pkCity, bool toStayCity) {
    if (!pkCity) return;
    auto & kPlayer = Context::Globals::EditPlayer(pkCity->GetOwner());
    kPlayer.EditCities().Destroy(pkCity, toStayCity);
}

// Linux XP2 RVA 0x28bc3c0
void Manager::Destroy(GameCore::District::Instance * pkDistrict, bool toStayCity) {
    if (!pkDistrict) return;
    auto & kPlayer = Context::Globals::GetPlayer(pkDistrict->GetOwner());
    GameCore::City::Instance * pkCity = pkDistrict->EditCity();
    if (pkDistrict->IsCityCenter()) {
        Manager::Destroy(pkCity, toStayCity);
        return;
    }
    if (pkCity) {
        pkDistrict->EditCity()->EditDistricts().RemoveDistrict(pkDistrict);
    } else {
        kPlayer.EditDistricts().Destroy(pkDistrict);
    }
}

// Linux XP2 RVA 0x28bc470
FAutoArchive * Manager::CreateCity(FAutoArchiveHeader & archiveHeader, ::Serialization::IStream & archiveData) {
    const GameCore::Player::ComponentID id(archiveHeader.GetID());
    auto & cities = Context::Globals::EditPlayer(id.GetPlayer()).EditCities();
    auto * city = cities.CreateAt(id.GetID());
    if (city) {
        city->GetAutoArchive().load(archiveData);
        city->PostAutoArchiveCreate();
        city->RestoreVisualState();
        return &city->GetAutoArchive();
    }
    return nullptr;
}

// Linux XP2 RVA 0x28bc500
bool Manager::DestroyCity(FAutoArchiveHeader & destroyArchive) {
    const GameCore::Player::ComponentID id(destroyArchive.GetID());
    auto * city = CManager::EditCity(id);
    if (city) {
        Manager::Destroy(city, true);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x28bc540
bool Manager::DestroyCityAndMoveCapital(GameCore::City::Instance * pkCity, bool toStayCity) {
    if (!pkCity) return false;
    const GameCore::PlayerTypes owner = pkCity->GetOwner();
    GameCore::City::GreatWorkBuildingArray greatWorks(pkCity->GetBuildings().GetGreatWorkBuildings());
    eastl::vector<GameCore::GreatWorkListIndex, eastl::allocator> movedGreatWorks;
    const bool isCapital = pkCity->IsCapital();
    Manager::Destroy(pkCity, toStayCity);
    if (isCapital) Manager::FindandMovetoNewCapital(owner, greatWorks, movedGreatWorks);
    return true;
}

// Linux XP2 RVA 0x28bc600
FAutoArchive * Manager::CreateDistrict(FAutoArchiveHeader & archiveHeader, ::Serialization::IStream & archiveData) {
    const Player::ComponentID id(archiveHeader.GetID());
    auto& districts = Context::Globals::EditPlayer(id.GetPlayer()).EditDistricts();
    auto* district = districts.CreateAt(id.GetID());
    if (district) {
        district->GetAutoArchive().load(archiveData);
        district->RestoreVisualState();
        return &district->GetAutoArchive();
    }
    return nullptr;
}

// Linux XP2 RVA 0x28bc690
bool Manager::DestroyDistrict(FAutoArchiveHeader & destroyArchive) {
    const Player::ComponentID id(destroyArchive.GetID());
    auto& districts = Context::Globals::EditPlayer(id.GetPlayer()).EditDistricts();
    auto* district = CManager::EditDistrict(id);
    if (district) {
        districts.Destroy(district);
        return true;
    }
    return false;
}

} // namespace GameCore::City

namespace GameCore::City {

// Linux XP2 RVA 0x28ba220
uint Manager::GetNumOriginalAICities(bool neverHuman) {
    uint count = 0;
    const auto& config = Configuration::Game::GetInstance();
    for (const auto* player : Player::Manager::GetInstance().GetAlive()) {
        const auto& cities = player->GetCities().GetList();
        for (auto city = cities.begin(); city != cities.end(); ++city) {
            if (city->IsDelayedDeath()) continue;
            const auto original = city->GetOriginalOwner();
            if (original == PlayerTypes::NO_PLAYER) continue;
            const auto& owner = Context::Globals::GetPlayer(original);
            if (!owner.IsAI() || !owner.IsMajor()) continue;
            if (neverHuman) {
                const auto* name = config.GetPlayerConfiguration(uint(original)).GetNickName();
                if (name && *name) continue;
            }
            ++count;
        }
    }
    return count;
}

} // namespace GameCore::City
