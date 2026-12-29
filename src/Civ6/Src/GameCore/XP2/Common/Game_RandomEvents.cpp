#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/BehaviorTreePriority.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "Reconstruction/src/String/Buffer.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_Array.parts/StaticArray.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/OldPromiseData_Do_Not_Use.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/PromiseData.auto.inl"
#include "Reconstruction/auto/Serialization/Functions.inl"
#include "Reconstruction/auto/Serialization/IStream.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.parts/PossibleEvent.inl"
#include "Civ6/Src/GameCore/Shared/Random.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.parts/RandomEvents.auto.inl"
#include "Reconstruction/src/Platform/SourcePaths.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/ManagerResourceModel.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.parts/RandomEventTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.parts/RandomEventIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/ResourceModel.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Manager.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.parts/RandomEvent.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent_Damage.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent_DamagedUnit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent_PillagedBuilding.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent_PillagedDistrict.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/Feature.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitRetreat_XP1.parts/UnitRetreat_XP1.inl"
#include "Civ6/Src/GameCore/Core/Common/Game_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CManager.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GameSpeed.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GameSpeed_Turn.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent_Frequency.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RealismSetting.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.parts/Volcano.inl"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Reconstruction/inc/Platform/Functions.hpp"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/MakeDelegate.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/GameValues.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/PlayerAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/MapAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.parts/PlayerID.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Configuration.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EditGame.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.parts/Instance.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/District.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictPlacement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictOnePerCity.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictTravel.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictHolyCity.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictCapture.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/FeatureRemovalTech.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/FeatureHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/Improvement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementTerritory.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementBuild.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementDefense.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_XP2.parts/Improvement_XP2.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitCombatRange.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitSettlement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitMeleeStrength.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitEvangelize.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitMaintenance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitPseudoYield.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitProductionTraits.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitAiInfoCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/InstanceLocation.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.parts/DroughtID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/ClimateDataModel.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/Drought.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/OneOff.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.parts/InstanceEstablished.inl"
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
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.parts/InstanceDistrictValue.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Sparse_Plot_Vector.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.parts/UnitContainer.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/CollectorDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.parts/OneOffID.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/DiplomacyPlayerAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/Diplomacy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/GrievanceDecay.inl"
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
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/ReligionInitiation.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/PlunderFaith.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/ReligionHealCharges.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/SightModifiers.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.inl"
#include "CivTech/Libs/FileSystem/Common/Path_Buffer.inl"
#include "CivTech/Libs/Platform/Common/Platform_Atomics.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate4.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "CivTech/Libs/String/Common/String_Palette.inl"
#include "CivTech/Libs/Types/Types_BlockAllocator.parts/BlockAllocator.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/BufferVector.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/ConstHashTableForwardIterator.inl"
#include "CivTech/Libs/Types/Types_List.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashTable.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashTableForwardIterator.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/FixedBuffer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Map.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/Building.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_XP2.parts/Building_XP2.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/District.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/Feature.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GameSpeed.parts/GameSpeed.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/Improvement.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_XP2.parts/Improvement_XP2.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.parts/RandomEvent.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent_Damage.parts/RandomEvent_Damage.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RealismSetting.parts/RealismSetting.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitRetreat_XP1.parts/UnitRetreat_XP1.auto.inl"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.parts/DroughtID.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.parts/Manager.auto.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.parts/Eruption.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.parts/Ice.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributes.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.parts/IRiverDataModel.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedRiver.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/CasusBelliData.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/Diplomacy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.parts/DiplomacyBlackboard.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/UnitID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.parts/StormID.auto.inl"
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
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include "Reconstruction/auto/Platform/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.parts/HistoricalEvent.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Repository.h"
#include "EASTL/fixed_vector.h"
#include "Reconstruction/src/AutoVariable/ToString.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BoostSupport.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Discussion.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GossipManager.parts/TurnVisibility.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Region_Builder.parts/AreaContinentPair.hpp"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/DefaultInline.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorEraseRange.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Contract.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Discussion.parts/Discussion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Discussion.parts/DiscussionEmergency.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.parts/DiplomaticRelationship.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Contract.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Discussion.parts/Discussion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GossipManager.parts/TurnVisibility.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.parts/Boundaries.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.parts/ResultNode.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.parts/PathfinderCachingJob.auto.inl"
#include "CivTech/Libs/Math/Common/Math_Hex.parts/HEXVec_i.auto.inl"
#include "Reconstruction/auto/Platform/Job.inl"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.inl"

namespace Serialization {

static const int HistoricalEvent_CurrentVersion = 4;

// Linux XP2 RVA 0x2a0db90
OStream& operator<<(OStream& stream, const GameCore::Game::HistoricalEvent& value) {
    stream << HistoricalEvent_CurrentVersion;
    stream << value.m_eRandomEvent;
    stream << value.m_eRiver;
    stream << value.m_eVolcano;
    stream << value.m_eNaturalWonderVolcano;
    stream << value.m_iStartPlot;
    stream << value.m_iCurrentPlot;
    stream << value.m_eCurrentDirection;
    stream << value.m_iStartTurn;
    stream << value.m_iEndTurn;
    stream << value.m_iTilesDamaged;
    stream << value.m_iPopLost;
    stream << value.m_iUnitsLost;
    stream << value.m_iFertilityAdded;
    stream << value.m_szName;
    stream << value.m_bSpread;
    return stream;
}

// Linux XP2 RVA 0x2a0dc70
IStream& operator>>(IStream& stream, GameCore::Game::HistoricalEvent& value) {
    int version;
    stream >> version;
    stream >> value.m_eRandomEvent;
    stream >> value.m_eRiver;
    stream >> value.m_eVolcano;
    stream >> value.m_eNaturalWonderVolcano;
    stream >> value.m_iStartPlot;
    stream >> value.m_iCurrentPlot;
    ReadVersioned(stream, value.m_eCurrentDirection, version, 3, GameCore::DirectionTypes::NO_DIRECTION);
    stream >> value.m_iStartTurn;
    stream >> value.m_iEndTurn;
    stream >> value.m_iTilesDamaged;
    stream >> value.m_iPopLost;
    stream >> value.m_iUnitsLost;
    stream >> value.m_iFertilityAdded;
    ReadVersioned(stream, value.m_szName, version, 2, "");
    ReadVersioned(stream, value.m_bSpread, version, 4, false);
    return stream;
}

static const int RandomEvents_CurrentVersion = 8;

// Linux XP2 RVA 0x2a0dda0
OStream& operator<<(OStream& stream, const GameCore::Game::RandomEvents& value) {
    stream << RandomEvents_CurrentVersion;
    stream << value.m_xStormPercentChance;
    stream << value.m_xDroughtPercentChance;
    stream << value.m_xFloodPercentChance;
    stream << value.m_xEruptionPercentChance;
    stream << value.m_xStormClimateIncreasedChance;
    stream << value.m_xDroughtClimateIncreasedChance;
    stream << value.m_xFloodClimateIncreasedChance;
    stream << value.m_xEruptionClimateIncreasedChance;
    stream << value.m_aHistoricalEvents;
    stream << value.m_xFirePercentChance;
    stream << value.m_xOneOffPercentChance;
    stream << value.m_xFireClimateIncreasedChance;
    stream << value.m_xOneOffClimateIncreasedChance;
    stream << static_cast<int>(value.m_eRealismOverride);
    return stream;
}

// Linux XP2 RVA 0x2a0dea0
IStream& operator>>(IStream& stream, GameCore::Game::RandomEvents& value) {
    int iVersion;
    stream >> iVersion;
    if (iVersion <= 2) {
        int temp;
        ReadVersioned(stream, temp, iVersion, 2, 0);
        value.m_xStormPercentChance = temp;
        ReadVersioned(stream, temp, iVersion, 2, 0);
        value.m_xFloodPercentChance = temp;
        ReadVersioned(stream, temp, iVersion, 2, 0);
        value.m_xEruptionPercentChance = temp;
    } else {
        stream >> value.m_xStormPercentChance;
        ReadVersioned(stream, value.m_xDroughtPercentChance, iVersion, 6, 0);
        stream >> value.m_xFloodPercentChance;
        stream >> value.m_xEruptionPercentChance;
        ReadVersioned(stream, value.m_xStormClimateIncreasedChance, iVersion, 4, 0);
        ReadVersioned(stream, value.m_xDroughtClimateIncreasedChance, iVersion, 6, 0);
        ReadVersioned(stream, value.m_xFloodClimateIncreasedChance, iVersion, 4, 0);
        ReadVersioned(stream, value.m_xEruptionClimateIncreasedChance, iVersion, 4, 0);
        ReadVersioned(stream, value.m_aHistoricalEvents, iVersion, 5,
                      value.m_aHistoricalEvents);
        ReadVersioned(stream, value.m_xFirePercentChance, iVersion, 7, 0);
        ReadVersioned(stream, value.m_xOneOffPercentChance, iVersion, 7, 0);
        ReadVersioned(stream, value.m_xFireClimateIncreasedChance, iVersion, 7, 0);
        ReadVersioned(stream, value.m_xOneOffClimateIncreasedChance, iVersion, 7, 0);
        int eRealismOverride;
        ReadVersioned(stream, eRealismOverride, iVersion, 8,
                      static_cast<GameCore::RealismSettingTypes>(-1));
        value.m_eRealismOverride =
            static_cast<GameCore::RealismSettingTypes>(eRealismOverride);
        value.CompilePossibleEvents(
            static_cast<GameCore::RealismSettingTypes>(eRealismOverride));
    }
    return stream;
}

} // namespace Serialization

// DamageUnit sees the unit lookup body before iterating the retreat definitions.
template const GameCore::Definition::Unit*
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(uint32_t) const;

namespace GameCore::Game {

uint RandomEvents::ms_uiComponentIndex = ~0u;
uint RandomEvents::ms_uiComponentID = 0;

// Linux XP2 RVA 0x2a0ef80
const GameCore::Game::RandomEvents & RandomEvents::Get() {
    return *static_cast<const RandomEvents*>(Game::GetInstance().GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2a0efa0
GameCore::Game::RandomEvents & RandomEvents::Edit() {
    return *static_cast<RandomEvents*>(Game::GetInstance().EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2a0efc0
void RandomEvents::RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc) {
    ms_uiComponentIndex = Game::GetInstance().RegisterComponent(pszComponentID, kFunc);
    ms_uiComponentID = Utilities::MakeHash(pszComponentID);
}

// Linux XP2 RVA 0x2a125e0
int RandomEvents::PillageDistrict(int plot) {
    PlayerTypes owner;
    return PillageDistrict(plot, owner);
}

// Linux XP2 RVA 0x2a0f300
void RandomEvents::Initialize(Game::IInstance* parent) {
    m_pkParent = parent;
    ::String::Basic header("Game Turn, Realism, Total CO2, CO2 Bldgs, CO2 Projects, CO2 Routes, CO2 Units, "
                           "Deforestation, ClimateChange, Volcanoes (Total), NW Volcanoes, Volcanoes (Active), "
                           "Eruptions, Floodable Rivers, Floods, NaturalWonderEruptions");
    Context::Globals::GetLogging()->SetLogFileName(0x139cb572u, L"Game_RandomEvents.csv", 0, header.c_str());
    Context::Globals::GetLogging()->SetTypeEnabled(0x139cb572u, true);
    m_xEruptionPercentChance = 0;
    m_xFloodPercentChance = 0;
    m_xStormPercentChance = 0;
    m_xDroughtPercentChance = 0;
    m_xFirePercentChance = 0;
    m_xOneOffPercentChance = 0;
    m_xEruptionClimateIncreasedChance = 0;
    m_xFloodClimateIncreasedChance = 0;
    m_xStormClimateIncreasedChance = 0;
    m_xDroughtClimateIncreasedChance = 0;
    m_xFireClimateIncreasedChance = 0;
    m_xOneOffClimateIncreasedChance = 0;
    m_eRealismOverride = RealismSettingTypes::NO_REALISM_SETTING;
    m_aHistoricalEvents.clear();
}

// Linux XP2 RVA 0x2a0f040
RandomEvents* RandomEvents::CreateComponent() {
    return new (Platform::GetMemBlockType(),
                C6_SRC_XP2_COMMON("Game_RandomEvents.cpp"),
                190, 0x33, 0) RandomEvents();
}

// Linux XP2 RVA 0x2a0f0b0
RandomEvents::RandomEvents()
    : m_syncArchive(*this, AutoVariableString("Game::RandomEvents"), AutoVariable::GetSyncManager()) {
    m_syncArchive.SetID(GameCore::Player::ComponentID(
        GameCore::PlayerTypes(-1), 0, GameCore::Player::ComponentID::GAME_RANDOM_EVENTS).GetBits());
}

// Linux XP2 RVA 0x2a0f460
void RandomEvents::Reset() {
    RandomEvents::Initialize(m_pkParent);
}

// Linux XP2 RVA 0x2a0f570
GameCore::RealismSettingTypes RandomEvents::GetRealism() const {
    if (m_eRealismOverride != GameCore::RealismSettingTypes::NO_REALISM_SETTING)
        return m_eRealismOverride;
    return Context::Globals::GetConfiguration()->GetRealism();
}

// Linux XP2 RVA 0x2a0f720
void RandomEvents::LogPossibleEvents(GameCore::RealismSettingTypes eRealism) {
    auto& kFeatureManager = Map::Feature::Manager::Edit();
    auto& kRiverManager = Map::River::Manager::Edit();
    auto* log = Context::Globals::GetLogging()->GetLogFile(0x139cb572u);
    if (log) {
        ::String::Basic logMessage;
        const int iTotalCO2 = Climate::Manager::Get().GetTotalCO2Footprint();
        const int iCO2Buildings = Climate::Manager::Get().GetResourceModel().GetCO2ByUsageTypeList()[0];
        const int iCO2Projects = Climate::Manager::Get().GetResourceModel().GetCO2ByUsageTypeList()[1];
        const int iCO2Routes = Climate::Manager::Get().GetResourceModel().GetCO2ByUsageTypeList()[2];
        const int iCO2Units = Climate::Manager::Get().GetResourceModel().GetCO2ByUsageTypeList()[3];
        const int iDeforestation = Climate::Manager::Get().GetCO2FootprintModifier();
        const int iClimateChange = Climate::Manager::Get().GetClimateChangeLevel();
        const int iTotalVolcanoes = kFeatureManager.GetNumNormalVolcanoes(false);
        const int iNWVolcanoes = kFeatureManager.GetNumNaturalWonderVolcanoes();
        const int iActiveVolcanoes = kFeatureManager.GetNumActiveVolcanoes();
        const int iEruptions = kFeatureManager.GetNumEruptions();
        const int iFloodableRivers = kRiverManager.GetNumFloodableRivers();
        const int iFloods = kRiverManager.GetNumFloods();
        const int iNaturalWonderEruptions = kFeatureManager.GetNumNaturalWondersEruptions();

        logMessage.Reserve(128);
        logMessage.Format("%d, %d, %d, %d, %d, %d, %d, %d, %d, %d, %d, %d, %d, %d, %d, %d",
                          Context::Globals::GetGame()->GetCurrentGameTurn(), static_cast<int>(eRealism),
                          iTotalCO2, iCO2Buildings, iCO2Projects, iCO2Routes, iCO2Units,
                          iDeforestation, iClimateChange, iTotalVolcanoes, iNWVolcanoes,
                          iActiveVolcanoes, iEruptions, iFloodableRivers, iFloods, iNaturalWonderEruptions);
        log->Message(logMessage.c_str());
    }
}

// Linux XP2 RVA 0x2a0f470
void RandomEvents::DoTurn() {
    if (!Context::Globals::GetContext()->GetCapabilities()->HasCapability(0x72ce2afbu))
        return;

    GameCore::RealismSettingTypes eRealism = GetRealism();
    int iFirstTurnRandomEvents = Context::Globals::GetParameters()->RANDOM_EVENT_START_TURN();
    int iGameTurn = Context::Globals::GetGame()->GetCurrentGameTurn();
    if (iGameTurn < Context::Globals::GetGame()->GetGameStartTurn() + iFirstTurnRandomEvents - 1)
        return;

    GameCore::Game::Climate::Manager::Edit().ContinueEvents();
    ChangeVolcanoStatus(eRealism);
    GameCore::Game::PossibleEvent kChosenEvent;
    CompilePossibleEvents(eRealism);
    LogPossibleEvents(eRealism);
    if (m_aPossibleEvents.size() > 0) {
        kChosenEvent = ChooseEvent();
        if (kChosenEvent.m_eRandomEvent != GameCore::RandomEventTypes::NO_RANDOM_EVENT)
            ApplyEvent(kChosenEvent);
    }
    GameCore::Game::Climate::Manager::Edit().SendNotifications();
}

// Linux XP2 RVA 0x2a0f590
bool RandomEvents::ChangeVolcanoStatus(GameCore::RealismSettingTypes eRealism) {
    GameCore::Random::RandomNumberDelegate fcn = fastdelegate::MakeDelegate(
        Context::Globals::GetGame(), &GameCore::Game::Instance::GetRandNum);
    auto& kFeatureManager = GameCore::Map::Feature::Manager::Edit();
    bool bReturnValue = false;
    const int iTotalNamedVolcanoes = kFeatureManager.GetNumNormalVolcanoes(true);
    int iGameTurns = GetExpectedGameTurns();
    const bool bEnoughActiveVolcanoes = iTotalNamedVolcanoes > 0 && iGameTurns > 0;
    if (bEnoughActiveVolcanoes) {
        const auto* pRealismSetting = Definitions::GetRealismSettingDefinitions().At(
            static_cast<unsigned int>(eRealism));
        if (pRealismSetting) {
            const int iDesiredPercent = pRealismSetting->GetPercentVolcanoesActive();
            int iTurnsBetweenChanges = iGameTurns / (kFeatureManager.GetNumNormalVolcanoes(false) * 2);
            const int iTotalGameChanges = kFeatureManager.GetNumActiveVolcanoes();

            if (kFeatureManager.GetPercentVolcanoesActive() < iDesiredPercent) {
                const bool bEnoughActiveVolcanoes = iTotalNamedVolcanoes <= iTotalGameChanges;
                if (!bEnoughActiveVolcanoes) {
                    int iActiveVolcanoShortfall = pRealismSetting->GetPercentVolcanoesActive();
                    iActiveVolcanoShortfall -= kFeatureManager.GetPercentVolcanoesActive();
                    iActiveVolcanoShortfall *= iTotalNamedVolcanoes;
                    if (iActiveVolcanoShortfall >= 200)
                        iTurnsBetweenChanges /= iActiveVolcanoShortfall / 100;
                    const int iDieRoll = Context::Globals::GetGame()->GetRandNum(
                        static_cast<unsigned short>(iTurnsBetweenChanges), "Active Volcano Roll");
                    if (iDieRoll == 0) {
                        kFeatureManager.SetVolcanoActive(true);
                        bReturnValue = true;
                    }
                }
            } else if (iTotalGameChanges > 0) {
                const int iDieRoll = Context::Globals::GetGame()->GetRandNum(
                    static_cast<unsigned short>(iTurnsBetweenChanges), "Active Volcano Roll");
                if (iDieRoll == 0) {
                    kFeatureManager.SetVolcanoInactive(true);
                    bReturnValue = true;
                }
            }
        }
    }
    return bReturnValue;
}

// Linux XP2 RVA 0x2a0f990
GameCore::Game::PossibleEvent RandomEvents::ChooseEvent() {
    GameCore::Random::RandomNumberDelegate fcn = fastdelegate::MakeDelegate(
        Context::Globals::GetGame(), &GameCore::Game::Instance::GetRandNum);
    const int chosenEventIndex = m_aWeightedEvents.ChooseByWeight(&fcn, "Random Event Roll");
    return m_aPossibleEvents[static_cast<unsigned int>(chosenEventIndex)];
}

// Linux XP2 RVA 0x2a0fa00
void RandomEvents::ApplyEvent(const GameCore::Game::PossibleEvent& kEventIn) {
    GameCore::Game::PossibleEvent kEvent = kEventIn;
    auto& kFeatureManager = GameCore::Map::Feature::Manager::Edit();
    auto& kRiverManager = GameCore::Map::River::Manager::Edit();
    const auto& pRandomEvents = Definitions::GetRandomEventDefinitions();
    kEvent.m_eRandomEvent = GameCore::Types::GetIndex(kEvent.m_eRandomEvent);
    kEvent.m_eRiver = GameCore::Types::GetIndex(kEvent.m_eRiver);
    kEvent.m_eVolcano = GameCore::Types::GetIndex(kEvent.m_eVolcano);
    kEvent.m_eNaturalWonderVolcano = GameCore::Types::GetIndex(kEvent.m_eNaturalWonderVolcano);
    const auto* pkEvent = pRandomEvents.Find(static_cast<unsigned int>(kEvent.m_eRandomEvent));
    if (!pkEvent || !IsEventAllowed(*pkEvent))
        return;

    const auto* const pNaturalWonderInfo = pkEvent->GetNaturalWonderReference();
    GameCore::Game::HistoricalEvent kThisTurnEvent;
    kThisTurnEvent.m_eRandomEvent = kEvent.m_eRandomEvent;
    kThisTurnEvent.m_eRiver = kEvent.m_eRiver;
    kThisTurnEvent.m_eVolcano = kEvent.m_eVolcano;
    kThisTurnEvent.m_eNaturalWonderVolcano = kEvent.m_eNaturalWonderVolcano;
    kThisTurnEvent.m_iStartTurn = Context::Globals::GetGame()->GetCurrentGameTurn();
    kThisTurnEvent.m_iEndTurn = kThisTurnEvent.m_iStartTurn;
    if (kEvent.m_eSeverity == GameCore::RandomEventSeverityTypes(-2))
        kThisTurnEvent.m_bSpread = true;
    if (kEvent.m_eSeverity == GameCore::RandomEventSeverityTypes(-1) ||
        kEvent.m_eSeverity == GameCore::RandomEventSeverityTypes(-2))
        kEvent.m_eSeverity = static_cast<GameCore::RandomEventSeverityTypes>(pkEvent->GetSeverity());

    using Operator = GameCore::RandomEventEffectOperatorTypes::TypeHash;
    Operator eEffectOperator = static_cast<Operator>(pkEvent->GetEffectOperatorTypeHash());
    if (eEffectOperator == Operator::VOLCANO) {
        kFeatureManager.TriggerEvent(kEvent, kThisTurnEvent);
    } else if (eEffectOperator == Operator::FLOODPLAIN) {
        kRiverManager.TriggerEvent(kEvent, kThisTurnEvent);
    } else if (eEffectOperator == Operator::STORM) {
        GameCore::Game::Climate::Manager::Edit().TriggerEvent(kEvent, kThisTurnEvent);
        kThisTurnEvent.m_iEndTurn = kThisTurnEvent.m_iStartTurn + pkEvent->GetDuration();
    } else if (eEffectOperator == Operator::DROUGHT) {
        GameCore::Game::Climate::Manager::Edit().TriggerEvent(kEvent, kThisTurnEvent);
        kThisTurnEvent.m_iEndTurn = kThisTurnEvent.m_iStartTurn +
            Rules::Economic::Get().AdjustForGameSpeed(pkEvent->GetDuration());
    } else if (eEffectOperator == Operator::FIRE || eEffectOperator == Operator::METEOR_SHOWER ||
               eEffectOperator == Operator::SOLAR_FLARE || eEffectOperator == Operator::COMET_STRIKE ||
               eEffectOperator == Operator::ONE_OFF) {
        GameCore::Game::Climate::Manager::Edit().TriggerEvent(kEvent, kThisTurnEvent);
        kThisTurnEvent.m_iEndTurn = kThisTurnEvent.m_iStartTurn + pkEvent->GetDuration();
    } else if (pNaturalWonderInfo && eEffectOperator == Operator::FEATURE) {
        kFeatureManager.TriggerNaturalWonderEvent(kEvent, kThisTurnEvent);
    } else if (eEffectOperator == Operator::NUCLEAR_ACCIDENT) {
        GameCore::Game::Fallout::Manager::GetInstance().TriggerNuclearAccident(kEvent, kThisTurnEvent);
    } else if (eEffectOperator == Operator::SEA_LEVEL) {
        GameCore::Game::Climate::Manager::Edit().TriggerEvent(kEvent, kThisTurnEvent);
    }

    m_aHistoricalEvents.push_back(kThisTurnEvent);
}

// Linux XP2 RVA 0x2a11f30
int RandomEvents::GetExpectedGameTurns() const {
    int iTotalGameTurns = Context::Globals::GetGame()->GetGameEndTurn()
        - Context::Globals::GetGame()->GetGameStartTurn();
    if (iTotalGameTurns <= 0) {
        const auto* kConfig = Context::Globals::GetConfiguration();
        if (kConfig) {
            const GameCore::GameSpeedTypes gameSpeed = kConfig->GetGameSpeedType();
            const auto& definitions = Definitions::GetGameSpeedDefinitions();
            const auto* definition = definitions.Find(static_cast<unsigned int>(gameSpeed));
            if (definition) {
                const auto& turns = definition->GetGameSpeedTurnCollection();
                iTotalGameTurns = 0;
                for (const auto* turn : turns) {
                    if (turn)
                        iTotalGameTurns += turn->GetTurnsPerIncrement();
                }
                if (iTotalGameTurns > 0)
                    return iTotalGameTurns;
            }
        }
        iTotalGameTurns = 500;
    }
    return iTotalGameTurns;
}

// Linux XP2 RVA 0x2a11fe0
float RandomEvents::GetFrequency(GameCore::RealismSettingTypes eRealism,
                                 GameCore::RandomEventTypes eEvent) const {
    float fRtnValue = 0.0f;
    const auto& pRandomEvents = Definitions::GetRandomEventDefinitions();
    const auto& pRealismSettings = Definitions::GetRealismSettingDefinitions();
    const auto* pkEvent = pRandomEvents.At(
        static_cast<unsigned int>(GameCore::Types::GetIndex(eEvent)));
    if (pkEvent) {
        const auto& kFrequencies = pkEvent->GetFrequencyCollection();
        for (const auto* const& frequency : kFrequencies) {
            const auto* pSetting = pRealismSettings.Find(frequency->GetRealismSettingTypeHash());
            if (pSetting && pSetting->GetCollectionIndex() == static_cast<unsigned int>(eRealism)) {
                fRtnValue = frequency->GetOccurrencesPerGame();
                break;
            }
        }
    }
    return fRtnValue;
}

// Linux XP2 RVA 0x2a12090
bool RandomEvents::IsEventAllowed(const GameCore::Definition::RandomEvent& kEvent) {
    const unsigned int eEffectOperator = kEvent.GetEffectOperatorTypeHash();
    bool bReturnValue = true;
    if (eEffectOperator != 0x91b41b84u && eEffectOperator != 0x91ddd92eu &&
        eEffectOperator != 0x312a5e66u && eEffectOperator != 0x7784fe95u)
        return bReturnValue;

    const auto& kCapabilities = GameCore::Game::Capabilities::Manager::Get();
    const GameCore::PlayerTypes eLocalPlayer = GameCore::Game::GetInstance().GetLocalPlayer();
    if (eLocalPlayer != GameCore::PlayerTypes(-1)) {
        const GameCore::AllowanceTypes eAllowance =
            GameCore::Game::Capabilities::Manager::Get().GetAllowance(eLocalPlayer, 0x5fbfd802u);
        const bool bAnyMultiplayer =
            Context::Globals::GetConfiguration()->IsAnyMultiplayer();
        bReturnValue = eAllowance > GameCore::AllowanceTypes::None &&
            eAllowance <= GameCore::AllowanceTypes::View;
        const bool bFullAllowance = eAllowance == GameCore::AllowanceTypes::Full;
        if (!bAnyMultiplayer)
            bReturnValue = bFullAllowance;
    }
    return bReturnValue;
}

// Linux XP2 RVA 0x2a121a0
eastl::vector<GameCore::Game::HistoricalEvent*, eastl::allocator>
RandomEvents::GetEventsForTurn(int iTurn) {
    eastl::vector<GameCore::Game::HistoricalEvent*, eastl::allocator> output;
    for (auto& kEvent : m_aHistoricalEvents) {
        if (kEvent.m_iStartTurn == iTurn)
            output.push_back(&kEvent);
    }
    return output;
}

// Linux XP2 RVA 0x2a12120
GameCore::Game::HistoricalEvent* RandomEvents::GetCurrentTurnEventAtPlot(int kPlotIndex) {
    auto pEvents = GetEventsForTurn(Context::Globals::GetGame()->GetCurrentGameTurn());
    for (auto* pEvent : pEvents) {
        if (kPlotIndex == pEvent->m_iStartPlot)
            return pEvent;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2a12240
GameCore::Game::HistoricalEvent* RandomEvents::GetCurrentTurnEvent() {
    auto pEvents = GetEventsForTurn(Context::Globals::GetGame()->GetCurrentGameTurn());
    for (auto* pEvent : pEvents) {
        const auto* pEventDef = Definitions::GetRandomEventDefinitions().Find(
            static_cast<unsigned int>(pEvent->m_eRandomEvent));
        if (pEventDef && !pEventDef->IsUnitTriggered() && !pEvent->m_bSpread)
            return pEvent;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2a12d20
void RandomEvents::SetRealism(GameCore::RealismSettingTypes newRealism) {
    const auto* pRealismDef = Definitions::GetRealismSettingDefinitions().Find(
        static_cast<unsigned int>(newRealism));
    if (pRealismDef) {
        m_eRealismOverride = static_cast<GameCore::RealismSettingTypes>(pRealismDef->GetCollectionIndex());
        CompilePossibleEvents(m_eRealismOverride);
    }
}

// Linux XP2 RVA 0x2a12a00
void RandomEvents::GetLocationsForPossibleTriggerableEvents(
    GameCore::PlayerTypes eTriggerPlayer,
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0>>& possibleLocations,
    GameCore::PlayerTypes eTargetPlayer) const {
    if (eTriggerPlayer == GameCore::PlayerTypes(-1))
        return;
    possibleLocations.clear();
    const auto* map = Context::Globals::GetMap();
    for (int i = 0; i < map->GetPlotCount(); ++i) {
        if (!IsPossibleToTriggerEventForTile(eTriggerPlayer, i))
            continue;
        if (eTargetPlayer != GameCore::PlayerTypes(-1)) {
            const auto* pkTile = map->GetPlot(i);
            if (!pkTile || pkTile->GetOwner() != eTargetPlayer)
                continue;
        }
        possibleLocations.push_back(i);
    }
}

// Linux XP2 RVA 0x2a12ac0
bool RandomEvents::IsPossibleToTriggerEventForTile(GameCore::PlayerTypes eTriggerPlayer,
                                                    int iTileLocation) const {
    if (eTriggerPlayer == GameCore::PlayerTypes(-1))
        return false;
    const auto& kPlayer = GameCore::Player::Manager::Get().GetPlayer(eTriggerPlayer);
    auto& kFeatureManager = GameCore::Map::Feature::Manager::Edit();
    auto& kRiverManager = GameCore::Map::River::Manager::Edit();
    const auto& pRandomEvents = Definitions::GetRandomEventDefinitions();
    (void)kFeatureManager;
    (void)kRiverManager;
    (void)pRandomEvents;
    const auto* pkMap = Context::Globals::GetMap();
    const auto* pkTile = pkMap->GetPlot(iTileLocation);
    if (!pkTile || pkTile->IsImpassable() || !kPlayer.IsValid() ||
        kPlayer.GetVisibility().GetRevealedState(static_cast<unsigned int>(iTileLocation)) ==
            GameCore::RevealedState(0))
        return false;
    if (!kPlayer.GetDiplomacy().IsAtWarWith(pkTile->GetOwner()) &&
        pkTile->GetOwner() != eTriggerPlayer &&
        pkTile->GetOwner() != GameCore::PlayerTypes(-1))
        return false;

    for (const auto& possibleEvent : m_aPossibleTriggerableEvents) {
        auto kPossibleEvent = possibleEvent;
        if (IsPossibleEventOkayForTile(kPossibleEvent, iTileLocation))
            return true;
    }
    return false;
}

// Linux XP2 RVA 0x2a12c00
GameCore::Game::PossibleEventList RandomEvents::GetPossibleTriggerableEventsForTile(
    GameCore::PlayerTypes eTriggerPlayer, int iTileLocation) const {
    GameCore::Game::PossibleEventList kOutputEvents;
    if (eTriggerPlayer == GameCore::PlayerTypes(-1))
        return kOutputEvents;

    auto& kFeatureManager = GameCore::Map::Feature::Manager::Edit();
    auto& kRiverManager = GameCore::Map::River::Manager::Edit();
    const auto& pRandomEvents = Definitions::GetRandomEventDefinitions();
    (void)kFeatureManager;
    (void)kRiverManager;
    (void)pRandomEvents;
    const auto* pkMap = Context::Globals::GetMap();
    if (!pkMap->GetPlot(iTileLocation))
        return kOutputEvents;

    if (pkMap->GetPlot(iTileLocation)->GetOwner() != eTriggerPlayer &&
        pkMap->GetPlot(iTileLocation)->GetOwner() != GameCore::PlayerTypes(-1)) {
        if (!GameCore::Player::Manager::Get().GetPlayer(eTriggerPlayer)
                 .GetDiplomacy().IsAtWarWith(pkMap->GetPlot(iTileLocation)->GetOwner()))
            return kOutputEvents;
    }
    for (auto kPossibleEvent : m_aPossibleTriggerableEvents) {
        if (IsPossibleEventOkayForTile(kPossibleEvent, iTileLocation))
            kOutputEvents.push_back(kPossibleEvent);
    }
    return kOutputEvents;
}

// Linux XP2 RVA 0x2a102b0
int RandomEvents::PillageImprovement(int iPlotIndex, GameCore::PlayerTypes& iAffectedPlayer) {
    auto* pkPlot = Context::Globals::EditMap()->EditPlot(iPlotIndex);
    if (pkPlot->IsOwned() &&
        pkPlot->GetImprovementType() != GameCore::ImprovementTypes(-1)) {
        auto* city = GameCore::City::CManager::EditCity(pkPlot->GetCityAttributes().GetOwningCity());
        if (city) {
            auto& kPlayer = Context::Globals::GetPlayer(city->GetOwner());
            const auto& kPlayerGovernors = GameCore::Player::Governors::Get(kPlayer);
            const auto* pkGovernor = kPlayerGovernors.GetAssignedGovernor(city);
            if (!pkGovernor || !pkGovernor->IsEstablished() ||
                !pkGovernor->GetPreventStructuralDamage()) {
                auto& kBuilder = Context::Globals::EditMap()->GetImprovementBuilder();
                kBuilder.SetImprovementPillaged(pkPlot, true, GameCore::PlayerTypes(-1));
                iAffectedPlayer = pkPlot->GetOwner();
                return 1;
            }
        }
    }
    return 0;
}

// Linux XP2 RVA 0x2a125c0
int RandomEvents::PillageImprovement(int plot) {
    PlayerTypes owner;
    return PillageImprovement(plot, owner);
}

// Linux XP2 RVA 0x2a0fcb0
void RandomEvents::DealEventDamage(uint eRandomEvent_Damage_Index, int iPlotIndex,
                                   GameCore::Game::PlayerRandomDamageArray& vPlayerDamages) {
    const auto* pDamageDefinition =
        Definitions::GetRandomEvent_DamageDefinitions().At(eRandomEvent_Damage_Index);
    if (!pDamageDefinition)
        return;

    GameCore::PlayerTypes eDamagePlayer = GameCore::PlayerTypes(-1);
    if (pDamageDefinition->GetDamageTypeHash() == 0x8400a083u) {
        const int iDamaged = PillageImprovement(iPlotIndex, eDamagePlayer);
        if (static_cast<std::uint64_t>(eDamagePlayer) <= 63ul)
            vPlayerDamages.vValues[static_cast<std::uint64_t>(eDamagePlayer)][0] += iDamaged;
        return;
    }
    if (pDamageDefinition->GetDamageTypeHash() == 0x33c793b8u) {
        const int iDamaged = DestroyImprovement(iPlotIndex, eDamagePlayer);
        if (static_cast<std::uint64_t>(eDamagePlayer) <= 63ul)
            vPlayerDamages.vValues[static_cast<std::uint64_t>(eDamagePlayer)][1] += iDamaged;
        return;
    }
    if (pDamageDefinition->GetDamageTypeHash() == 0x02593f1fu) {
        const int iDamaged = PillageSpecifiedImprovement(iPlotIndex,
            GameCore::RandomEventTypes(pDamageDefinition->GetRandomEventTypeHash()), eDamagePlayer);
        if (static_cast<std::uint64_t>(eDamagePlayer) <= 63ul)
            vPlayerDamages.vValues[static_cast<std::uint64_t>(eDamagePlayer)][2] += iDamaged;
        return;
    }
    if (pDamageDefinition->GetDamageTypeHash() == 0xb8eaa363u) {
        const int iDamaged = DestroySpecifiedBuilding(iPlotIndex,
            GameCore::RandomEventTypes(pDamageDefinition->GetRandomEventTypeHash()), eDamagePlayer);
        if (static_cast<std::uint64_t>(eDamagePlayer) <= 63ul)
            vPlayerDamages.vValues[static_cast<std::uint64_t>(eDamagePlayer)][18] += iDamaged;
        return;
    }
    if (pDamageDefinition->GetDamageTypeHash() == 0x94d0056fu) {
        const int iDamaged = PillageSpecifiedDistrict(iPlotIndex,
            GameCore::RandomEventTypes(pDamageDefinition->GetRandomEventTypeHash()), eDamagePlayer);
        if (static_cast<std::uint64_t>(eDamagePlayer) <= 63ul)
            vPlayerDamages.vValues[static_cast<std::uint64_t>(eDamagePlayer)][17] += iDamaged;
        return;
    }
    if (pDamageDefinition->GetDamageTypeHash() == 0xfdf34e62u) {
        const int iDamaged = DamageSpecifiedUnit(iPlotIndex,
            GameCore::RandomEventTypes(pDamageDefinition->GetRandomEventTypeHash()), eDamagePlayer,
            pDamageDefinition->GetMinHP(), pDamageDefinition->GetMaxHP());
        if (static_cast<std::uint64_t>(eDamagePlayer) <= 63ul)
            vPlayerDamages.vValues[static_cast<std::uint64_t>(eDamagePlayer)][16] += iDamaged;
        return;
    }
    if (pDamageDefinition->GetDamageTypeHash() == 0xcaf81548u) {
        const int iDamaged = DestroySpecifiedImprovement(iPlotIndex,
            GameCore::RandomEventTypes(pDamageDefinition->GetRandomEventTypeHash()), eDamagePlayer);
        if (static_cast<std::uint64_t>(eDamagePlayer) <= 63ul)
            vPlayerDamages.vValues[static_cast<std::uint64_t>(eDamagePlayer)][3] += iDamaged;
        return;
    }
    if (pDamageDefinition->GetDamageTypeHash() == 0x940c14e1u) {
        const int iDamaged = PillageBuilding(iPlotIndex, eDamagePlayer);
        if (static_cast<std::uint64_t>(eDamagePlayer) <= 63ul)
            vPlayerDamages.vValues[static_cast<std::uint64_t>(eDamagePlayer)][4] += iDamaged;
        return;
    }
    if (pDamageDefinition->GetDamageTypeHash() == 0x17548057u) {
        const int iDamaged = PillageDistrict(iPlotIndex, eDamagePlayer);
        if (static_cast<std::uint64_t>(eDamagePlayer) <= 63ul)
            vPlayerDamages.vValues[static_cast<std::uint64_t>(eDamagePlayer)][5] += iDamaged;
        vPlayerDamages.m_DistrictsPillaged.emplace_back(iPlotIndex);
        return;
    }
    if (pDamageDefinition->GetDamageTypeHash() == 0x24424839u) {
        const int iDamaged = DestroyCity(iPlotIndex, eDamagePlayer);
        if (static_cast<std::uint64_t>(eDamagePlayer) <= 63ul)
            vPlayerDamages.vValues[static_cast<std::uint64_t>(eDamagePlayer)][14] += iDamaged;
        return;
    }
    if (pDamageDefinition->GetDamageTypeHash() == 0x5c2e7a7du) {
        const int iDamaged = LosePopulation(iPlotIndex, eDamagePlayer);
        if (static_cast<std::uint64_t>(eDamagePlayer) <= 63ul)
            vPlayerDamages.vValues[static_cast<std::uint64_t>(eDamagePlayer)][6] += iDamaged;
        return;
    }
    if (pDamageDefinition->GetDamageTypeHash() == 0xb1e8a5d9u) {
        const int iDamaged = KillCivilian(iPlotIndex,
            GameCore::RandomEventTypes(pDamageDefinition->GetRandomEventTypeHash()), eDamagePlayer);
        if (static_cast<std::uint64_t>(eDamagePlayer) <= 63ul)
            vPlayerDamages.vValues[static_cast<std::uint64_t>(eDamagePlayer)][7] += iDamaged;
        return;
    }
    if (pDamageDefinition->GetDamageTypeHash() == 0xe8571d69u) {
        const int iDamaged = DamageUnit(iPlotIndex, GameCore::DomainTypes(2),
            pDamageDefinition->GetMinHP(), pDamageDefinition->GetMaxHP(),
            GameCore::RandomEventTypes(pDamageDefinition->GetRandomEventReference()->GetCollectionIndex()),
            eDamagePlayer);
        if (static_cast<std::uint64_t>(eDamagePlayer) <= 63ul)
            vPlayerDamages.vValues[static_cast<std::uint64_t>(eDamagePlayer)][8] += iDamaged;
        return;
    }
    if (pDamageDefinition->GetDamageTypeHash() == 0x5e6ed6b7u) {
        const int iDamaged = DamageUnit(iPlotIndex, GameCore::DomainTypes(0),
            pDamageDefinition->GetMinHP(), pDamageDefinition->GetMaxHP(),
            GameCore::RandomEventTypes(pDamageDefinition->GetRandomEventReference()->GetCollectionIndex()),
            eDamagePlayer);
        if (static_cast<std::uint64_t>(eDamagePlayer) <= 63ul)
            vPlayerDamages.vValues[static_cast<std::uint64_t>(eDamagePlayer)][9] += iDamaged;
        return;
    }
    if (pDamageDefinition->GetDamageTypeHash() == 0xef4e980bu) {
        const int iFalloutTurnDuration = pDamageDefinition->GetFalloutDuration();
        if (iFalloutTurnDuration > 0)
            GameCore::Game::Fallout::Manager::GetInstance().AddFallout(iPlotIndex, iFalloutTurnDuration);
        return;
    }
    if (pDamageDefinition->GetDamageTypeHash() == 0xd1597c97u) {
        const int iDamaged = DamageGarrison(iPlotIndex, pDamageDefinition->GetMinHP(),
            pDamageDefinition->GetMaxHP(),
            GameCore::RandomEventTypes(pDamageDefinition->GetRandomEventTypeHash()), eDamagePlayer);
        if (static_cast<std::uint64_t>(eDamagePlayer) <= 63ul)
            vPlayerDamages.vValues[static_cast<std::uint64_t>(eDamagePlayer)][11] += iDamaged;
        return;
    }
    if (pDamageDefinition->GetDamageTypeHash() == 0xff852d6cu) {
        const int iDamaged = DamageOuterDefenses(iPlotIndex, pDamageDefinition->GetMinHP(),
            pDamageDefinition->GetMaxHP(),
            GameCore::RandomEventTypes(pDamageDefinition->GetRandomEventTypeHash()), eDamagePlayer);
        if (static_cast<std::uint64_t>(eDamagePlayer) <= 63ul)
            vPlayerDamages.vValues[static_cast<std::uint64_t>(eDamagePlayer)][12] += iDamaged;
        return;
    }
    if (pDamageDefinition->GetDamageTypeHash() == 0x73b29801u) {
        const int iDamaged = SpreadEvent(iPlotIndex,
            GameCore::RandomEventTypes(pDamageDefinition->GetRandomEventTypeHash()), eDamagePlayer);
        if (static_cast<std::uint64_t>(eDamagePlayer) <= 63ul)
            vPlayerDamages.vValues[static_cast<std::uint64_t>(eDamagePlayer)][15] += iDamaged;
    }
}

// Linux XP2 RVA 0x2a103a0
int RandomEvents::DestroyImprovement(int iPlotIndex, GameCore::PlayerTypes& iAffectedPlayer) {
    int iReturnValue = 0;
    auto* pkPlot = Context::Globals::EditMap()->EditPlot(iPlotIndex);
    if (pkPlot->IsOwned() && pkPlot->GetImprovementType() != GameCore::ImprovementTypes(-1)) {
        auto* city = GameCore::City::CManager::EditCity(pkPlot->GetCityAttributes().GetOwningCity());
        if (city) {
            auto& kPlayer = Context::Globals::GetPlayer(city->GetOwner());
            const auto& kPlayerGovernors = GameCore::Player::Governors::Get(kPlayer);
            const auto* pkGovernor = kPlayerGovernors.GetAssignedGovernor(city);
            if (!pkGovernor || !pkGovernor->IsEstablished() || !pkGovernor->GetPreventStructuralDamage()) {
                const auto& kImprovementInfo = Definitions::GetImprovementDefinitions();
                const auto& kImprovementXP2Info = Definitions::GetImprovement_XP2Definitions();
                const auto* pkInfo = kImprovementInfo.Find(static_cast<unsigned int>(pkPlot->GetImprovementType()));
                if (pkInfo) {
                    const auto* pkXP2Info = kImprovementXP2Info.Find(pkInfo->GetImprovementTypeHash());
                    if (pkXP2Info && pkXP2Info->IsDisasterResistant())
                        iReturnValue = PillageImprovement(iPlotIndex);
                    else {
                        auto& kBuilder = Context::Globals::EditMap()->GetImprovementBuilder();
                        kBuilder.SetImprovementType(pkPlot, GameCore::ImprovementTypes(-1), GameCore::PlayerTypes(-1),
                            GameCore::DirectionTypes(-1), false);
                        iAffectedPlayer = pkPlot->GetOwner();
                        iReturnValue = 1;
                    }
                }
            }
        }
    }
    return iReturnValue;
}

// Linux XP2 RVA 0x2a10500
int RandomEvents::PillageSpecifiedImprovement(int iPlotIndex, GameCore::RandomEventTypes eEvent,
                                               GameCore::PlayerTypes& iAffectedPlayer) {
    auto* pkPlot = Context::Globals::EditMap()->EditPlot(iPlotIndex);
    const auto eImprovement = pkPlot->GetImprovementType();
    if (pkPlot->IsOwned() && eImprovement != GameCore::ImprovementTypes(-1)) {
        auto& kClimateManager = GameCore::Game::Climate::Manager::Edit();
        if (!kClimateManager.GetDroughtModel().IsDroughtRelatedImprovement(eEvent, eImprovement))
            return 0;
        auto* city = GameCore::City::CManager::EditCity(pkPlot->GetCityAttributes().GetOwningCity());
        if (!city)
            return 0;
        auto& kPlayer = Context::Globals::GetPlayer(city->GetOwner());
        const auto& kPlayerGovernors = GameCore::Player::Governors::Get(kPlayer);
        const auto* pkGovernor = kPlayerGovernors.GetAssignedGovernor(city);
        if (pkGovernor && pkGovernor->IsEstablished() && pkGovernor->GetPreventStructuralDamage())
            return 0;
        Context::Globals::EditMap()->GetImprovementBuilder().SetImprovementPillaged(
            pkPlot, true, GameCore::PlayerTypes(-1));
        iAffectedPlayer = pkPlot->GetOwner();
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2a10e40
int RandomEvents::DestroySpecifiedImprovement(int iPlotIndex, GameCore::RandomEventTypes eEvent,
                                               GameCore::PlayerTypes& iAffectedPlayer) {
    auto* pkPlot = Context::Globals::EditMap()->EditPlot(iPlotIndex);
    const auto eImprovement = pkPlot->GetImprovementType();
    if (pkPlot->IsOwned() && eImprovement != GameCore::ImprovementTypes(-1)) {
        auto& kClimateManager = GameCore::Game::Climate::Manager::Edit();
        if (!kClimateManager.GetDroughtModel().IsDroughtRelatedImprovement(eEvent, eImprovement))
            return 0;
        auto* city = GameCore::City::CManager::EditCity(pkPlot->GetCityAttributes().GetOwningCity());
        if (!city)
            return 0;
        auto& kPlayer = Context::Globals::GetPlayer(city->GetOwner());
        const auto& kPlayerGovernors = GameCore::Player::Governors::Get(kPlayer);
        const auto* pkGovernor = kPlayerGovernors.GetAssignedGovernor(city);
        if (pkGovernor && pkGovernor->IsEstablished() && pkGovernor->GetPreventStructuralDamage())
            return 0;
        auto& kBuilder = Context::Globals::EditMap()->GetImprovementBuilder();
        kBuilder.SetImprovementType(pkPlot, GameCore::ImprovementTypes(-1), GameCore::PlayerTypes(-1),
            GameCore::DirectionTypes(-1), false);
        iAffectedPlayer = pkPlot->GetOwner();
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2a10f70
int RandomEvents::PillageBuilding(int iPlotIndex, GameCore::PlayerTypes& iAffectedPlayer) {
    const auto* pkPlot = Context::Globals::GetMap()->GetPlot(iPlotIndex);
    if (!pkPlot->IsOwned() || pkPlot->GetDistrictType() == GameCore::DistrictTypes(-1) || pkPlot->IsCity()) return 0;
    auto* city = GameCore::City::CManager::EditCity(pkPlot->GetCityAttributes().GetOwningCity());
    if (city) {
        auto* pkDistrict = GameCore::City::CManager::EditDistrictAt(pkPlot->GetLocation());
        if (!pkDistrict) return 0;
        const auto eBuildingToPillage = pkDistrict->GetFirstPillagableBuilding();
        if (eBuildingToPillage == GameCore::BuildingTypes(-1)) return 0;

        const auto& buildingDefinitions = Definitions::GetBuildingDefinitions();
        // XP2 checks governor protection separately for buildings with and without an XP2 row.
        const auto* buildingDefXp2 = Definitions::GetBuilding_XP2Definitions().Find(
            buildingDefinitions.Find(static_cast<unsigned int>(eBuildingToPillage))->GetBuildingTypeHash());
        if (buildingDefXp2) {
            if (buildingDefXp2->IsPillage()) {
                auto& kPlayer = Context::Globals::GetPlayer(city->GetOwner());
                const auto* pkGovernor = GameCore::Player::Governors::Get(kPlayer).GetAssignedGovernor(city);
                if (!pkGovernor || !pkGovernor->IsEstablished() || !pkGovernor->GetPreventStructuralDamage()) {
                    city->EditBuildings().SetPillaged(eBuildingToPillage, true, false, GameCore::PlayerTypes(-1));
                    iAffectedPlayer = city->GetOwner();
                    return 1;
                }
            }
        } else {
            auto& kPlayer = Context::Globals::GetPlayer(city->GetOwner());
            const auto* pkGovernor = GameCore::Player::Governors::Get(kPlayer).GetAssignedGovernor(city);
            if (!pkGovernor || !pkGovernor->IsEstablished() || !pkGovernor->GetPreventStructuralDamage()) {
                city->EditBuildings().SetPillaged(eBuildingToPillage, true, false, GameCore::PlayerTypes(-1));
                iAffectedPlayer = city->GetOwner();
                return 1;
            }
        }
        return 0;
    }
    return 0;
}

// Linux XP2 RVA 0x2a110f0
int RandomEvents::PillageDistrict(int iPlotIndex, GameCore::PlayerTypes& iAffectedPlayer) {
    int iReturnValue = 0;
    const auto* pkPlot = Context::Globals::GetMap()->GetPlot(iPlotIndex);
    if (pkPlot->IsOwned() && pkPlot->GetDistrictType() != GameCore::DistrictTypes(-1) && !pkPlot->IsCity()) {
        auto* city = GameCore::City::CManager::EditCity(pkPlot->GetCityAttributes().GetOwningCity());
        if (city) {
            if (city->GetBuildings().GetWonderAtLocation(
                    Context::Globals::GetMap()->GetPlotIndex(pkPlot->GetLocation())) == GameCore::BuildingTypes(-1)) {
                auto& kPlayer = Context::Globals::GetPlayer(city->GetOwner());
                const auto& kPlayerGovernors = GameCore::Player::Governors::Get(kPlayer);
                const auto* pkGovernor = kPlayerGovernors.GetAssignedGovernor(city);
                if (!pkGovernor || !pkGovernor->IsEstablished() || !pkGovernor->GetPreventStructuralDamage()) {
                    auto& kDistricts = city->EditDistricts();
                    auto* pkDistrict = kDistricts.EditDistrictAt(pkPlot->GetLocation());
                    if (pkDistrict && pkDistrict->IsComplete() && pkDistrict->GetTypeHash() != 0x62f1b509u) {
                        for (auto* const& building : Definitions::GetBuildingDefinitions()) {
                            const GameCore::BuildingTypes eBuilding =
                                static_cast<GameCore::BuildingTypes>(building->GetCollectionIndex());
                            if (city->GetBuildings().HasBuilding(eBuilding) &&
                                city->GetBuildings().GetBuildingLocation(eBuilding) == iPlotIndex) {
                                [[maybe_unused]] const auto& buildingDefinitions = Definitions::GetBuildingDefinitions();
                                const auto* buildingDefXp2 = Definitions::GetBuilding_XP2Definitions().Find(
                                    building->GetBuildingTypeHash());
                                if (!buildingDefXp2 || buildingDefXp2->IsPillage())
                                    city->EditBuildings().SetPillaged(eBuilding, true, false, GameCore::PlayerTypes(-1));
                            }
                        }
                        city->EditDistricts().SetPillaged(pkDistrict, true, GameCore::PlayerTypes(-1),
                            GameCore::CityTransferTypes(-1));
                        iAffectedPlayer = city->GetOwner();
                        iReturnValue = 1;
                    }
                }
            }
        }
    }
    return iReturnValue;
}

// Linux XP2 RVA 0x2a107f0
int RandomEvents::PillageSpecifiedDistrict(int iPlotIndex, GameCore::RandomEventTypes eEvent,
                                            GameCore::PlayerTypes& iAffectedPlayer) {
    auto* pkPlot = Context::Globals::EditMap()->EditPlot(iPlotIndex);
    auto eDistrict = pkPlot->GetDistrictType();
    const auto* pkEventDef = Definitions::GetRandomEventDefinitions().Find(static_cast<unsigned int>(eEvent));
    const auto* pkDistrictDef = Definitions::GetDistrictDefinitions().Find(static_cast<unsigned int>(eDistrict));
    if (!pkEventDef || !pkDistrictDef)
        return 0;

    for (const auto* pDistrictPillageDef : Definitions::GetRandomEvent_PillagedDistrictDefinitions()) {
        if (pDistrictPillageDef->GetRandomEventTypeHash() != pkEventDef->GetTypeHash() ||
            pkDistrictDef->GetTypeHash() != pDistrictPillageDef->GetDistrictTypeHash())
            continue;
        auto* city = GameCore::City::CManager::EditCity(pkPlot->GetCityAttributes().GetOwningCity());
        if (!city)
            continue;
        if (city->GetBuildings().GetWonderAtLocation(Context::Globals::GetMap()->GetPlotIndex(
                pkPlot->GetLocation())) != GameCore::BuildingTypes(-1))
            continue;
        auto& kPlayer = Context::Globals::GetPlayer(city->GetOwner());
        const auto& kPlayerGovernors = GameCore::Player::Governors::Get(kPlayer);
        const auto* pkGovernor = kPlayerGovernors.GetAssignedGovernor(city);
        if (pkGovernor && pkGovernor->IsEstablished() && pkGovernor->GetPreventStructuralDamage())
            continue;
        auto* pkDistrict = city->EditDistricts().EditDistrictAt(pkPlot->GetLocation());
        if (!pkDistrict || !pkDistrict->IsComplete() || pkDistrict->GetTypeHash() == 0x62f1b509u)
            continue;
        const auto& buildingDefinitions = Definitions::GetBuildingDefinitions();
        for (auto* const& building : buildingDefinitions) {
            const GameCore::BuildingTypes eBuilding =
                static_cast<GameCore::BuildingTypes>(building->GetCollectionIndex());
            if (city->GetBuildings().HasBuilding(eBuilding) &&
                city->GetBuildings().GetBuildingLocation(eBuilding) == iPlotIndex)
                city->EditBuildings().SetPillaged(eBuilding, true, false, GameCore::PlayerTypes(-1));
        }
        city->EditDistricts().SetPillaged(pkDistrict, true, GameCore::PlayerTypes(-1),
            GameCore::CityTransferTypes(-1));
        iAffectedPlayer = city->GetOwner();
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2a10620
int RandomEvents::DestroySpecifiedBuilding(int iPlotIndex, GameCore::RandomEventTypes eEvent,
                                            GameCore::PlayerTypes& iAffectedPlayer) {
    auto* pkPlot = Context::Globals::EditMap()->EditPlot(iPlotIndex);
    if (pkPlot->IsOwned() && pkPlot->IsCity()) {
        auto* city = GameCore::City::CManager::EditCity(pkPlot->GetCityAttributes().GetOwningCity());
        if (city) {
            auto& kPlayer = Context::Globals::GetPlayer(city->GetOwner());
            const auto& kPlayerGovernors = GameCore::Player::Governors::Get(kPlayer);
            const auto* pkGovernor = kPlayerGovernors.GetAssignedGovernor(city);
            if (!pkGovernor || !pkGovernor->IsEstablished() || !pkGovernor->GetPreventStructuralDamage()) {
                const auto* pkEventDef = Definitions::GetRandomEventDefinitions().Find(static_cast<unsigned int>(eEvent));
                if (pkEventDef) {
                    const auto& kPillagedBuildings = Definitions::GetRandomEvent_PillagedBuildingDefinitions();
                    for (const auto* pDamageDef : kPillagedBuildings) {
                        const auto* pkBuildingDef = Definitions::GetBuildingDefinitions().Find(
                            pDamageDef->GetBuildingTypeHash());
                        if (pkBuildingDef && pDamageDef->GetRandomEventTypeHash() == pkEventDef->GetTypeHash()) {
                            if (city->EditBuildings().HasBuilding(static_cast<GameCore::BuildingTypes>(
                                    pkBuildingDef->GetCollectionIndex())))
                                city->EditBuildings().RemoveBuilding(static_cast<GameCore::BuildingTypes>(
                                    pkBuildingDef->GetCollectionIndex()));
                        }
                    }
                    iAffectedPlayer = city->GetOwner();
                    return 1;
                }
            }
        }
    }
    return 0;
}

// Linux XP2 RVA 0x2a11380
int RandomEvents::DestroyCity(int iPlotIndex, GameCore::PlayerTypes& iAffectedPlayer) {
    const auto* pkPlot = Context::Globals::GetMap()->GetPlot(iPlotIndex);
    int iReturnValue = 0;
    if (pkPlot->IsOwned()) {
        auto* city = GameCore::City::CManager::EditCity(pkPlot->GetCityAttributes().GetOwningCity());
        if (city->GetPlot()->GetIndex() == iPlotIndex) {
            iAffectedPlayer = city->GetOwner();
            Context::Globals::GetGame()->GetSignals().OnCityRazed.Dispatch(city->GetOwner(), city);
            GameCore::City::Manager::DestroyCityAndMoveCapital(city, false);
            iReturnValue = 1;
        }
    }
    return iReturnValue;
}

// Linux XP2 RVA 0x2a11440
int RandomEvents::LosePopulation(int iPlotIndex, GameCore::PlayerTypes& iAffectedPlayer) {
    const auto* pkPlot = Context::Globals::GetMap()->GetPlot(iPlotIndex);
    int iReturnValue = 0;
    if (pkPlot->IsOwned()) {
        auto* city = GameCore::City::CManager::EditCity(pkPlot->GetCityAttributes().GetOwningCity());
        if (city && city->GetPopulation() > 1) {
            city->ChangePopulation(-1);
            iAffectedPlayer = city->GetOwner();
            iReturnValue = 1;
        }
    }
    return iReturnValue;
}

// Linux XP2 RVA 0x2a114d0
int RandomEvents::KillCivilian(int iPlotIndex, GameCore::RandomEventTypes eEvent,
                               GameCore::PlayerTypes& iAffectedPlayer) {
    const auto* pkMap = Context::Globals::GetMap();
    const auto& kPlotUnits = pkMap->GetUnits().GetUnits(pkMap->GetPlot(iPlotIndex)->GetLocation(), 0u);
    ::Types::Vector<GameCore::Player::ComponentID, ::Types::LinearAlloc::Default<1, 0>> aUnitsToKill;
    aUnitsToKill.reserve(kPlotUnits.size());
    for (auto itr = kPlotUnits.begin(); itr != kPlotUnits.end(); ++itr) {
        const auto& kUnitID = *itr;
        auto* pkUnit = GameCore::Unit::CManager::EditUnit(kUnitID);
        if (!pkUnit || pkUnit->IsDelayedDeath() || pkUnit->GetFormationClass() != GameCore::FormationClassTypes(2) ||
            pkUnit->GetDefinition()->IsCanRetreatWhenCaptured())
            continue;
        const auto& kEvents = Definitions::GetRandomEventDefinitions();
        const auto* pkEventDef = kEvents.Find(static_cast<unsigned int>(eEvent));
        if (!pkEventDef)
            continue;
        const auto eEventIndex = static_cast<GameCore::RandomEventTypes>(pkEventDef->GetCollectionIndex());
        auto& kPlayer = Context::Globals::GetPlayer(pkUnit->GetOwner());
        if (kPlayer.GetRandomEventNoUnitDamage(eEventIndex))
            continue;
        aUnitsToKill.push_back(kUnitID);
        iAffectedPlayer = pkUnit->GetOwner();
    }
    for (const auto& kUnitID : aUnitsToKill)
        GameCore::Unit::Manager::Edit().Kill(GameCore::Unit::CManager::EditUnit(kUnitID), true,
            GameCore::PlayerTypes(-1));
    return static_cast<int>(aUnitsToKill.size());
}

// Linux XP2 RVA 0x2a10af0
int RandomEvents::DamageSpecifiedUnit(int iPlotIndex, GameCore::RandomEventTypes eEvent,
                                      GameCore::PlayerTypes& iAffectedPlayer, int iMin, int iMax) {
    int iNumKilled = 0;
    const auto* pkMap = Context::Globals::GetMap();
    const auto* pkEventDef = Definitions::GetRandomEventDefinitions().Find(static_cast<unsigned int>(eEvent));
    if (!pkEventDef)
        return iNumKilled;
    const auto kPlotUnits = pkMap->GetUnits().GetUnits(pkMap->GetPlot(iPlotIndex)->GetLocation(), 0u);
    for (auto itr = kPlotUnits.begin(); itr != kPlotUnits.end(); ++itr) {
        auto* pkLoopUnit = GameCore::Unit::CManager::EditUnit(*itr);
        if (!pkLoopUnit || pkLoopUnit->IsDelayedDeath())
            continue;
        for (const auto* pDamageDef : Definitions::GetRandomEvent_DamagedUnitDefinitions()) {
            const auto* pUnitDef = Definitions::GetUnitDefinitions().Find(pDamageDef->GetUnitTypeHash());
            if (!pUnitDef || pDamageDef->GetRandomEventTypeHash() != pkEventDef->GetTypeHash() ||
                pkLoopUnit->GetType() != static_cast<GameCore::UnitTypes>(pUnitDef->GetCollectionIndex()))
                continue;
            GameCore::Random::RandomNumberDelegate fcn = fastdelegate::MakeDelegate(
                Context::Globals::GetGame(), &GameCore::Game::Instance::GetRandNum);
            int iDieRoll = Context::Globals::GetGame()->GetRandNum(
                static_cast<unsigned short>(iMax - iMin), "Random Event Unit Damage Roll");
            int iDamage = iMin + iDieRoll;
            if (pkLoopUnit->GetOwner() != GameCore::PlayerTypes(-1)) {
                if (pkMap->GetPlot(iPlotIndex)->GetOwner() != GameCore::PlayerTypes(-1)) {
                    auto& kPlotPlayer = Context::Globals::GetPlayer(
                        pkMap->GetPlot(iPlotIndex)->GetOwner());
                    if (Context::Globals::GetPlayer(pkLoopUnit->GetOwner()).GetDiplomacy().IsAtWarWith(kPlotPlayer.GetID())) {
                        int iModified = kPlotPlayer.GetRandomEventModifiedDamageOpposingPlayer(eEvent);
                        iDamage = iDamage * (100 + iModified) / 100;
                    }
                }
                if (Context::Globals::GetPlayer(pkLoopUnit->GetOwner()).GetRandomEventNoUnitDamage(eEvent))
                    iDamage = 0;
                iAffectedPlayer = pkLoopUnit->GetOwner();
            }
            GameCore::Unit::Manager::Edit().ChangeDamage(pkLoopUnit, iDamage, GameCore::PlayerTypes(-1));
            if (pkLoopUnit->IsDead())
                ++iNumKilled;
        }
    }
    return iNumKilled;
}

// Linux XP2 RVA 0x2a116e0
int RandomEvents::DamageUnit(int iPlotIndex, GameCore::DomainTypes eDomain, int iMin, int iMax,
                             GameCore::RandomEventTypes eEvent, GameCore::PlayerTypes& iAffectedPlayer) {
    int iNumKilled = 0;
    const auto* pkMap = Context::Globals::GetMap();
    const auto kPlotUnits = pkMap->GetUnits().GetUnits(pkMap->GetPlot(iPlotIndex)->GetLocation(), 0u);
    for (auto itr = kPlotUnits.begin(); itr != kPlotUnits.end(); ++itr) {
        auto* pkLoopUnit = GameCore::Unit::CManager::EditUnit(*itr);
        if (!pkLoopUnit || pkLoopUnit->IsDelayedDeath() ||
            pkLoopUnit->GetFormationClass() == GameCore::FormationClassTypes(2) || pkLoopUnit->GetDomain() != eDomain)
            continue;
        GameCore::Random::RandomNumberDelegate fcn = fastdelegate::MakeDelegate(
            Context::Globals::GetGame(), &GameCore::Game::Instance::GetRandNum);
        int iDieRoll = Context::Globals::GetGame()->GetRandNum(
            static_cast<unsigned short>(iMax - iMin), "Random Event Unit Damage Roll");
        int iDamage = iMin + iDieRoll;
        if (pkLoopUnit->GetOwner() != GameCore::PlayerTypes(-1)) {
            auto& kUnitPlayer = Context::Globals::GetPlayer(pkLoopUnit->GetOwner());
            if (pkMap->GetPlot(iPlotIndex)->GetOwner() != GameCore::PlayerTypes(-1)) {
                auto& kPlotPlayer = Context::Globals::GetPlayer(
                    pkMap->GetPlot(iPlotIndex)->GetOwner());
                if (kUnitPlayer.GetDiplomacy().IsAtWarWith(kPlotPlayer.GetID())) {
                    int iModified = kPlotPlayer.GetRandomEventModifiedDamageOpposingPlayer(eEvent);
                    iDamage = iDamage * (100 + iModified) / 100;
                }
            }
            if (kUnitPlayer.GetRandomEventNoUnitDamage(eEvent))
                iDamage = 0;
            if (pkLoopUnit->GetDisasterCharges() > 0)
                iDamage = 0;
            const auto* pUnitDef = Definitions::GetUnitDefinitions().At(static_cast<unsigned int>(pkLoopUnit->GetType()));
            if (pUnitDef) {
                for (const auto* pRetreatDef : Definitions::GetUnitRetreat_XP1Definitions()) {
                    if (pRetreatDef->GetUnitTypeHash() == pUnitDef->GetTypeHash()) {
                        iDamage = 0;
                        break;
                    }
                }
            }
            iAffectedPlayer = pkLoopUnit->GetOwner();
        }
        GameCore::Unit::Manager::Edit().ChangeDamage(pkLoopUnit, iDamage, GameCore::PlayerTypes(-1));
        if (pkLoopUnit->IsDead()) {
            ++iNumKilled;
        } else {
            GameCore::Unit::Operations::Manager::Edit().Clear(pkLoopUnit);
            GameCore::Unit::Operations::Manager::Edit().SetActivityType(
                pkLoopUnit, GameCore::UnitActivityTypes::ACTIVITY_AWAKE);
        }
    }
    return iNumKilled;
}

// Linux XP2 RVA 0x2a11a50
int RandomEvents::DamageGarrison(int iPlotIndex, int iMin, int iMax, GameCore::RandomEventTypes,
                                 GameCore::PlayerTypes&) {
    const auto* pkMap = Context::Globals::GetMap();
    if (pkMap->GetPlot(iPlotIndex)->IsDistrict()) {
        auto* pkCity = GameCore::City::CManager::EditCity(
            pkMap->GetPlot(iPlotIndex)->GetCityAttributes().GetOwningCity());
        if (pkCity) {
            auto& kPlayer = Context::Globals::GetPlayer(pkCity->GetOwner());
            const auto& kPlayerGovernors = GameCore::Player::Governors::Get(kPlayer);
            const auto* pkGovernor = kPlayerGovernors.GetAssignedGovernor(pkCity);
            if (pkGovernor && pkGovernor->IsEstablished() && pkGovernor->GetPreventStructuralDamage())
                return 0;
            auto* pkDistrict = pkCity->EditDistricts().EditDistrictAt(iPlotIndex);
            if (pkDistrict && pkDistrict->IsComplete() &&
                pkDistrict->GetMaxDamage(GameCore::DefenseTypes::DISTRICT_DEFENSE_GARRISON) > 0) {
                GameCore::Random::RandomNumberDelegate fcn = fastdelegate::MakeDelegate(
                    Context::Globals::GetGame(), &GameCore::Game::Instance::GetRandNum);
                const int iDieRoll = Context::Globals::GetGame()->GetRandNum(
                    static_cast<unsigned short>(iMax - iMin), "Random Event Unit Damage Roll");
                const int iDamage = iMin + iDieRoll;
                pkDistrict->ChangeDamage(GameCore::DefenseTypes::DISTRICT_DEFENSE_GARRISON, iDamage,
                    GameCore::PlayerTypes(-1));
                return 1;
            }
        }
    }
    return 0;
}

// Linux XP2 RVA 0x2a11bb0
int RandomEvents::DamageOuterDefenses(int iPlotIndex, int iMin, int iMax, GameCore::RandomEventTypes,
                                      GameCore::PlayerTypes&) {
    const auto* pkMap = Context::Globals::GetMap();
    if (pkMap->GetPlot(iPlotIndex)->IsDistrict()) {
        auto* pkCity = GameCore::City::CManager::EditCity(
            pkMap->GetPlot(iPlotIndex)->GetCityAttributes().GetOwningCity());
        if (pkCity) {
            auto& kPlayer = Context::Globals::GetPlayer(pkCity->GetOwner());
            const auto& kPlayerGovernors = GameCore::Player::Governors::Get(kPlayer);
            const auto* pkGovernor = kPlayerGovernors.GetAssignedGovernor(pkCity);
            if (pkGovernor && pkGovernor->IsEstablished() && pkGovernor->GetPreventStructuralDamage())
                return 0;
            auto* pkDistrict = pkCity->EditDistricts().EditDistrictAt(iPlotIndex);
            const auto eDefenseType = GameCore::DefenseTypes::DISTRICT_DEFENSE_OUTER;
            if (pkDistrict && pkDistrict->IsComplete() && pkDistrict->GetMaxDamage(eDefenseType) > 0 &&
                pkDistrict->GetMaxDamage(eDefenseType) > pkDistrict->GetDamage(eDefenseType)) {
                GameCore::Random::RandomNumberDelegate fcn = fastdelegate::MakeDelegate(
                    Context::Globals::GetGame(), &GameCore::Game::Instance::GetRandNum);
                const int iDieRoll = Context::Globals::GetGame()->GetRandNum(
                    static_cast<unsigned short>(iMax - iMin), "Random Event Unit Damage Roll");
                const int iDamage = iMin + iDieRoll;
                pkDistrict->ChangeDamage(eDefenseType, iDamage, GameCore::PlayerTypes(-1));
                return 1;
            }
        }
    }
    return 0;
}

// Linux XP2 RVA 0x2a11d30
int RandomEvents::SpreadEvent(int iPlotIndex, GameCore::RandomEventTypes eEvent,
                              GameCore::PlayerTypes&) {
    const auto* pkMap = Context::Globals::GetMap();
    const auto* pEventDef = Definitions::GetRandomEventDefinitions().Find(static_cast<unsigned int>(eEvent));
    if (eEvent == GameCore::RandomEventTypes(0))
        return 0;

    GameCore::Game::PossibleEventList kPossibleEvents;
    const auto processAffectedPlotsInternalFcn = [this, &kPossibleEvents, eEvent](
        const GameCore::Map::Plot::Instance* pkPlot) {
        GameCore::Game::PossibleEvent kEvent;
        kEvent.m_eRandomEvent = eEvent;
        kEvent.m_eRiver = GameCore::NamedRiverTypes(-1);
        kEvent.m_eVolcano = GameCore::NamedVolcanoTypes(-1);
        kEvent.m_eNaturalWonderVolcano = GameCore::FeatureTypes(-1);
        kEvent.m_iLocationPlotIndex = -1;
        kEvent.m_eSeverity = GameCore::RandomEventSeverityTypes(-2);
        if (IsPossibleEventOkayForTile(kEvent, pkPlot->GetIndex())) {
            kEvent.m_iLocationPlotIndex = pkPlot->GetIndex();
            kPossibleEvents.push_back(kEvent);
        }
    };
    (void)pEventDef;
    pkMap->IterateRing(pkMap->GetPlot(iPlotIndex), 1, processAffectedPlotsInternalFcn);

    for (auto kEvent : kPossibleEvents) {
        const auto* pkPlot = Context::Globals::GetMap()->GetPlot(kEvent.m_iLocationPlotIndex);
        if (pkPlot) {
            const auto kCityID = pkPlot->GetCityAttributes().GetOwningCity();
            const auto* city = GameCore::City::CManager::GetCity(kCityID);
            if (city) {
                auto& kPlayer = Context::Globals::GetPlayer(city->GetOwner());
                const auto& kPlayerGovernors = GameCore::Player::Governors::Get(kPlayer);
                const auto* pkGovernor = kPlayerGovernors.GetAssignedGovernor(city);
                if (pkGovernor && pkGovernor->IsEstablished() && pkGovernor->GetPreventStructuralDamage())
                    continue;
            }
            if (IsPossibleEventOkayForTile(kEvent, kEvent.m_iLocationPlotIndex))
                ApplyEvent(kEvent);
        }
    }
    return static_cast<int>(kPossibleEvents.size());
}

// Linux XP2 RVA 0x2a0e190
void RandomEvents::CompilePossibleEvents(GameCore::RealismSettingTypes eRealism) {
    auto& kFeatureManager = GameCore::Map::Feature::Manager::Edit();
    auto& kRiverManager = GameCore::Map::River::Manager::Edit();
    m_xEruptionPercentChance = 0;
    m_xFloodPercentChance = 0;
    m_xStormPercentChance = 0;
    m_xDroughtPercentChance = 0;
    m_xFirePercentChance = 0;
    m_xOneOffPercentChance = 0;
    m_xEruptionClimateIncreasedChance = 0;
    m_xFloodClimateIncreasedChance = 0;
    m_xStormClimateIncreasedChance = 0;
    m_xDroughtClimateIncreasedChance = 0;
    m_xFireClimateIncreasedChance = 0;
    m_xOneOffClimateIncreasedChance = 0;
    m_aPossibleTriggerableEvents.clear();
    m_aPossibleEvents.clear();
    GameCore::Utilities::WeightedVector<int, 1> aWeightedEvents_scratch;
    m_aWeightedEvents.clear();
    const int iGameTurns = GetExpectedGameTurns();
    int iTotalWeight = iGameTurns * 10;
    int iNukeChance = 0;
    const auto& pRandomEvents = Definitions::GetRandomEventDefinitions();
    for (auto* const& kEvent : pRandomEvents) {
        float fOccurrences = GetFrequency(eRealism,
            static_cast<GameCore::RandomEventTypes>(kEvent->GetCollectionIndex()));
        const auto* const pNaturalWonderInfo = kEvent->GetNaturalWonderReference();
        int iClimateIncreasedWeight = 0;
        if (fOccurrences <= 0.0f) continue;
        if (!IsEventAllowed(*kEvent))
            continue;
        GameCore::RandomEventEffectOperatorTypes::TypeHash eEffectOperator =
            static_cast<GameCore::RandomEventEffectOperatorTypes::TypeHash>(
                kEvent->GetEffectOperatorTypeHash());
        if (eEffectOperator == GameCore::RandomEventEffectOperatorTypes::TypeHash::VOLCANO) {
            int iWeightAllocated;
            if (!kEvent->IsUnitTriggered()) {
                iWeightAllocated = kFeatureManager.PopulatePossibleEvents(eRealism,
                    static_cast<GameCore::RandomEventTypes>(kEvent->GetCollectionIndex()), fOccurrences,
                    &m_aPossibleEvents, &m_aWeightedEvents, iClimateIncreasedWeight);
                m_xEruptionPercentChance += GameCore::FixedPoint(iWeightAllocated);
                if (iClimateIncreasedWeight > 0)
                    m_xEruptionClimateIncreasedChance += GameCore::FixedPoint(iClimateIncreasedWeight);
            } else {
                kFeatureManager.PopulatePossibleEvents(eRealism,
                    static_cast<GameCore::RandomEventTypes>(kEvent->GetCollectionIndex()), fOccurrences,
                    &m_aPossibleTriggerableEvents, &aWeightedEvents_scratch, iClimateIncreasedWeight);
            }
        } else if (eEffectOperator == GameCore::RandomEventEffectOperatorTypes::TypeHash::FLOODPLAIN) {
            if (!kEvent->IsUnitTriggered()) {
                int iWeightAllocated = kRiverManager.PopulatePossibleEvents(eRealism,
                    static_cast<GameCore::RandomEventTypes>(kEvent->GetCollectionIndex()), fOccurrences,
                    &m_aPossibleEvents, &m_aWeightedEvents, iClimateIncreasedWeight);
                m_xFloodPercentChance += GameCore::FixedPoint(iWeightAllocated);
                if (iClimateIncreasedWeight > 0)
                    m_xFloodClimateIncreasedChance += GameCore::FixedPoint(iClimateIncreasedWeight);
            } else {
                kRiverManager.PopulatePossibleEvents(eRealism,
                    static_cast<GameCore::RandomEventTypes>(kEvent->GetCollectionIndex()), fOccurrences,
                    &m_aPossibleTriggerableEvents, &aWeightedEvents_scratch, iClimateIncreasedWeight);
            }
        } else if (eEffectOperator == GameCore::RandomEventEffectOperatorTypes::TypeHash::STORM) {
            if (!kEvent->IsUnitTriggered()) {
                int iWeightAllocated = GameCore::Game::Climate::Manager::Get().PopulatePossibleEvents(eRealism,
                    static_cast<GameCore::RandomEventTypes>(kEvent->GetCollectionIndex()), fOccurrences,
                    &m_aPossibleEvents, &m_aWeightedEvents, iClimateIncreasedWeight);
                m_xStormPercentChance += GameCore::FixedPoint(iWeightAllocated);
                if (iClimateIncreasedWeight > 0)
                    m_xStormClimateIncreasedChance += GameCore::FixedPoint(iClimateIncreasedWeight);
            } else {
                GameCore::Game::Climate::Manager::Get().PopulatePossibleEvents(eRealism,
                    static_cast<GameCore::RandomEventTypes>(kEvent->GetCollectionIndex()), fOccurrences,
                    &m_aPossibleTriggerableEvents, &aWeightedEvents_scratch, iClimateIncreasedWeight);
            }
        } else if (eEffectOperator == GameCore::RandomEventEffectOperatorTypes::TypeHash::DROUGHT) {
            if (!kEvent->IsUnitTriggered()) {
                int iWeightAllocated = GameCore::Game::Climate::Manager::Get().PopulatePossibleEvents(eRealism,
                    static_cast<GameCore::RandomEventTypes>(kEvent->GetCollectionIndex()), fOccurrences,
                    &m_aPossibleEvents, &m_aWeightedEvents, iClimateIncreasedWeight);
                m_xDroughtPercentChance += GameCore::FixedPoint(iWeightAllocated);
                if (iClimateIncreasedWeight > 0)
                    m_xDroughtClimateIncreasedChance += GameCore::FixedPoint(iClimateIncreasedWeight);
            } else {
                GameCore::Game::Climate::Manager::Get().PopulatePossibleEvents(eRealism,
                    static_cast<GameCore::RandomEventTypes>(kEvent->GetCollectionIndex()), fOccurrences,
                    &m_aPossibleTriggerableEvents, &aWeightedEvents_scratch, iClimateIncreasedWeight);
            }
        } else if (eEffectOperator == GameCore::RandomEventEffectOperatorTypes::TypeHash::ONE_OFF ||
                   eEffectOperator == GameCore::RandomEventEffectOperatorTypes::TypeHash::METEOR_SHOWER ||
                   eEffectOperator == GameCore::RandomEventEffectOperatorTypes::TypeHash::SOLAR_FLARE ||
                   eEffectOperator == GameCore::RandomEventEffectOperatorTypes::TypeHash::COMET_STRIKE) {
            if (!kEvent->IsUnitTriggered()) {
                int iWeightAllocated = GameCore::Game::Climate::Manager::Get().PopulatePossibleEvents(eRealism,
                    static_cast<GameCore::RandomEventTypes>(kEvent->GetCollectionIndex()), fOccurrences,
                    &m_aPossibleEvents, &m_aWeightedEvents, iClimateIncreasedWeight);
                m_xOneOffPercentChance += GameCore::FixedPoint(iWeightAllocated);
                if (iClimateIncreasedWeight > 0)
                    m_xOneOffClimateIncreasedChance += GameCore::FixedPoint(iClimateIncreasedWeight);
            } else {
                GameCore::Game::Climate::Manager::Get().PopulatePossibleEvents(eRealism,
                    static_cast<GameCore::RandomEventTypes>(kEvent->GetCollectionIndex()), fOccurrences,
                    &m_aPossibleTriggerableEvents, &aWeightedEvents_scratch, iClimateIncreasedWeight);
            }
        } else if (eEffectOperator == GameCore::RandomEventEffectOperatorTypes::TypeHash::FIRE) {
            if (!kEvent->IsUnitTriggered()) {
                int iWeightAllocated = GameCore::Game::Climate::Manager::Get().PopulatePossibleEvents(eRealism,
                    static_cast<GameCore::RandomEventTypes>(kEvent->GetCollectionIndex()), fOccurrences,
                    &m_aPossibleEvents, &m_aWeightedEvents, iClimateIncreasedWeight);
                m_xFirePercentChance += GameCore::FixedPoint(iWeightAllocated);
                if (iClimateIncreasedWeight > 0)
                    m_xFireClimateIncreasedChance += GameCore::FixedPoint(iClimateIncreasedWeight);
            } else {
                GameCore::Game::Climate::Manager::Get().PopulatePossibleEvents(eRealism,
                    static_cast<GameCore::RandomEventTypes>(kEvent->GetCollectionIndex()), fOccurrences,
                    &m_aPossibleTriggerableEvents, &aWeightedEvents_scratch, iClimateIncreasedWeight);
            }
        } else if (eEffectOperator == GameCore::RandomEventEffectOperatorTypes::TypeHash::NUCLEAR_ACCIDENT) {
            if (!kEvent->IsUnitTriggered()) {
                int iWeightAllocated = GameCore::Game::Fallout::Manager::GetInstance().PopulatePossibleNuclearAccidents(
                    eRealism, static_cast<GameCore::RandomEventTypes>(kEvent->GetCollectionIndex()),
                    &m_aPossibleEvents, &m_aWeightedEvents);
                iNukeChance += iWeightAllocated;
            } else {
                GameCore::Game::Fallout::Manager::GetInstance().PopulatePossibleNuclearAccidents(
                    eRealism, static_cast<GameCore::RandomEventTypes>(kEvent->GetCollectionIndex()),
                    &m_aPossibleTriggerableEvents, &aWeightedEvents_scratch);
            }
        } else if (eEffectOperator == GameCore::RandomEventEffectOperatorTypes::TypeHash::SEA_LEVEL) {
            continue;
        } else if (eEffectOperator == GameCore::RandomEventEffectOperatorTypes::TypeHash::FEATURE && pNaturalWonderInfo) {
            if (!kEvent->IsUnitTriggered()) {
                int iWeightAllocated = kFeatureManager.PopulatePossibleEventsNaturalWonders(eRealism,
                    static_cast<GameCore::RandomEventTypes>(kEvent->GetCollectionIndex()), fOccurrences,
                    &m_aPossibleEvents, &m_aWeightedEvents,
                    static_cast<GameCore::FeatureTypes>(pNaturalWonderInfo->GetCollectionIndex()),
                    iClimateIncreasedWeight);
                m_xEruptionPercentChance += GameCore::FixedPoint(iWeightAllocated);
                if (iClimateIncreasedWeight > 0)
                    m_xEruptionClimateIncreasedChance += GameCore::FixedPoint(iClimateIncreasedWeight);
            } else {
                kFeatureManager.PopulatePossibleEventsNaturalWonders(eRealism,
                    static_cast<GameCore::RandomEventTypes>(kEvent->GetCollectionIndex()), fOccurrences,
                    &m_aPossibleTriggerableEvents, &aWeightedEvents_scratch,
                    static_cast<GameCore::FeatureTypes>(pNaturalWonderInfo->GetCollectionIndex()),
                    iClimateIncreasedWeight);
            }
        }
    }

    bool bForceFlood = false;
    for (auto* const& kEvent : pRandomEvents) {
        float fOccurrences = GetFrequency(eRealism,
            static_cast<GameCore::RandomEventTypes>(kEvent->GetCollectionIndex()));
        if (fOccurrences <= 0.0f) continue;
        GameCore::RandomEventEffectOperatorTypes::TypeHash eEffectOperator =
            static_cast<GameCore::RandomEventEffectOperatorTypes::TypeHash>(
                    kEvent->GetEffectOperatorTypeHash());
        if (eEffectOperator !=
                GameCore::RandomEventEffectOperatorTypes::TypeHash::SEA_LEVEL)
            continue;
        int iClimateChangeForLastSeaLevelEvent =
            GameCore::Game::Climate::Manager::Get().GetClimateChangeForLastSeaLevelEvent();
        if (iClimateChangeForLastSeaLevelEvent >= kEvent->GetClimateChangePoints()) continue;
        int iCurrentClimateChangePoints = GameCore::Game::Climate::Manager::Get().GetClimateChangeLevel();
        if (iCurrentClimateChangePoints < kEvent->GetClimateChangePoints()) continue;
        m_aPossibleEvents.clear();
        m_aWeightedEvents.clear();
        GameCore::Game::PossibleEvent kNewEvent;
        kNewEvent.m_eRandomEvent = static_cast<GameCore::RandomEventTypes>(kEvent->GetCollectionIndex());
        kNewEvent.m_eRiver = GameCore::NamedRiverTypes(-1);
        kNewEvent.m_eVolcano = GameCore::NamedVolcanoTypes(-1);
        kNewEvent.m_eNaturalWonderVolcano = GameCore::FeatureTypes(-1);
        kNewEvent.m_eSeverity = static_cast<GameCore::RandomEventSeverityTypes>(kEvent->GetSeverity());
        m_aPossibleEvents.push_back(kNewEvent);
        m_aWeightedEvents.push_back(static_cast<int>(m_aPossibleEvents.size()) - 1, 1);
        bForceFlood = true;
        break;
    }

    if (m_aPossibleEvents.size() == 0)
        return;
    int iChanceOfSomething = m_xDroughtPercentChance.AsInt() + m_xEruptionPercentChance.AsInt() +
        m_xStormPercentChance.AsInt() + m_xFloodPercentChance.AsInt() + m_xOneOffPercentChance.AsInt() +
        m_xFirePercentChance.AsInt() + iNukeChance;
    if (iTotalWeight > iChanceOfSomething) {
        if (!bForceFlood) {
            GameCore::Game::PossibleEvent kNewEvent;
            kNewEvent.m_eRandomEvent = GameCore::RandomEventTypes(-1);
            kNewEvent.m_eRiver = GameCore::NamedRiverTypes(-1);
            kNewEvent.m_eVolcano = GameCore::NamedVolcanoTypes(-1);
            kNewEvent.m_eNaturalWonderVolcano = GameCore::FeatureTypes(-1);
            kNewEvent.m_eSeverity = GameCore::RandomEventSeverityTypes(-1);
            m_aPossibleEvents.push_back(kNewEvent);
            const int iWeightAllocated = iTotalWeight - iChanceOfSomething;
            m_aWeightedEvents.push_back(static_cast<int>(m_aPossibleEvents.size()) - 1, iWeightAllocated);
        }
        if (iTotalWeight == 0) iTotalWeight = 1;
        m_xEruptionPercentChance = m_xEruptionPercentChance.AsInt() * 100 / iTotalWeight;
        m_xFloodPercentChance = m_xFloodPercentChance.AsInt() * 100 / iTotalWeight;
        m_xStormPercentChance = m_xStormPercentChance.AsInt() * 100 / iTotalWeight;
        m_xDroughtPercentChance = m_xDroughtPercentChance.AsInt() * 100 / iTotalWeight;
        m_xFirePercentChance = m_xFirePercentChance.AsInt() * 100 / iTotalWeight;
        m_xOneOffPercentChance = m_xOneOffPercentChance.AsInt() * 100 / iTotalWeight;
        m_xEruptionClimateIncreasedChance = m_xEruptionClimateIncreasedChance.AsInt() * 100 / iTotalWeight;
        m_xFloodClimateIncreasedChance = m_xFloodClimateIncreasedChance.AsInt() * 100 / iTotalWeight;
        m_xStormClimateIncreasedChance = m_xStormClimateIncreasedChance.AsInt() * 100 / iTotalWeight;
        m_xDroughtClimateIncreasedChance = m_xDroughtClimateIncreasedChance.AsInt() * 100 / iTotalWeight;
        m_xFireClimateIncreasedChance = m_xFireClimateIncreasedChance.AsInt() * 100 / iTotalWeight;
        m_xOneOffClimateIncreasedChance = m_xOneOffClimateIncreasedChance.AsInt() * 100 / iTotalWeight;
    } else {
        if (iChanceOfSomething == 0) iChanceOfSomething = 1;
        m_xEruptionPercentChance = m_xEruptionPercentChance.AsInt() * 100 / iChanceOfSomething;
        m_xFloodPercentChance = m_xFloodPercentChance.AsInt() * 100 / iChanceOfSomething;
        m_xStormPercentChance = m_xStormPercentChance.AsInt() * 100 / iChanceOfSomething;
        m_xDroughtPercentChance = m_xDroughtPercentChance.AsInt() * 100 / iChanceOfSomething;
        m_xFirePercentChance = m_xFirePercentChance.AsInt() * 100 / iChanceOfSomething;
        m_xOneOffPercentChance = m_xOneOffPercentChance.AsInt() * 100 / iChanceOfSomething;
        m_xEruptionClimateIncreasedChance = m_xEruptionClimateIncreasedChance.AsInt() * 100 / iChanceOfSomething;
        m_xFloodClimateIncreasedChance = m_xFloodClimateIncreasedChance.AsInt() * 100 / iChanceOfSomething;
        m_xStormClimateIncreasedChance = m_xStormClimateIncreasedChance.AsInt() * 100 / iChanceOfSomething;
        m_xDroughtClimateIncreasedChance = m_xDroughtClimateIncreasedChance.AsInt() * 100 / iChanceOfSomething;
        m_xFireClimateIncreasedChance = m_xFireClimateIncreasedChance.AsInt() * 100 / iChanceOfSomething;
        m_xOneOffClimateIncreasedChance = m_xOneOffClimateIncreasedChance.AsInt() * 100 / iChanceOfSomething;
    }
}

// Linux XP2 RVA 0x2a122f0
eastl::vector<GameCore::Player::CityID, eastl::allocator> RandomEvents::GetCurrentAffectedCities() {
    eastl::vector<GameCore::Player::CityID, eastl::allocator> aReturnValue;
    auto* pkEvent = GetCurrentTurnEvent();
    if (pkEvent) {
        const auto& pRandomEvents = Definitions::GetRandomEventDefinitions();
        const auto& pMap = Context::Globals::GetMap();
        const auto* pkRandomEvent = pRandomEvents.Find(static_cast<unsigned int>(pkEvent->m_eRandomEvent));
        if (pkRandomEvent) {
            eastl::vector<int, eastl::allocator> aAffectedPlots;
            GameCore::RandomEventEffectOperatorTypes::TypeHash eEffectOperator =
                static_cast<GameCore::RandomEventEffectOperatorTypes::TypeHash>(
                pkRandomEvent->GetEffectOperatorTypeHash());
            if (eEffectOperator == GameCore::RandomEventEffectOperatorTypes::TypeHash::STORM) {
                auto& kClimateManager = GameCore::Game::Climate::Manager::Edit();
                GameCore::StormID kStormID = kClimateManager.GetStormModel().GetFirstActiveStorm();
                kClimateManager.GetStormModel().GetStormPlots(kStormID, aAffectedPlots);
            } else if (eEffectOperator == GameCore::RandomEventEffectOperatorTypes::TypeHash::FLOODPLAIN) {
                auto& kRiverManager = GameCore::Map::River::Manager::Edit();
                const auto* pRiver = kRiverManager.GetRiverInstanceForFloodplain(pkEvent->m_iCurrentPlot);
                if (pRiver)
                    aAffectedPlots = pRiver->GetFloodplains();
            } else if (eEffectOperator == GameCore::RandomEventEffectOperatorTypes::TypeHash::VOLCANO) {
                auto& kFeatureManager = GameCore::Map::Feature::Manager::Edit();
                const auto* pVolcano = kFeatureManager.GetVolcanoAt(pkEvent->m_iCurrentPlot);
                if (pVolcano) {
                    if (pVolcano->IsNaturalWonder()) {
                        auto& kFeatureManager = GameCore::Map::Feature::Manager::Edit();
                        const auto eNaturalWonder = pkEvent->m_eNaturalWonderVolcano;
                        aAffectedPlots = kFeatureManager.GetAffectedNaturalWonderPlots(eNaturalWonder);
                    } else {
                        aAffectedPlots = static_cast<const GameCore::Map::Feature::Volcano*>(pVolcano)->GetAffectedPlots();
                    }
                }
            } else if (eEffectOperator == GameCore::RandomEventEffectOperatorTypes::TypeHash::FEATURE &&
                       pkRandomEvent->GetNaturalWonderReference()) {
                auto& kFeatureManager = GameCore::Map::Feature::Manager::Edit();
                const auto eNaturalWonder = pkEvent->m_eNaturalWonderVolcano;
                aAffectedPlots = kFeatureManager.GetAffectedNaturalWonderPlots(eNaturalWonder);
            }

            for (int& plotIndex : aAffectedPlots) {
                const auto* pkPlot = pMap->GetPlot(plotIndex);
                if (pkPlot->IsOwned()) {
                    GameCore::Player::CityID id = pkPlot->GetCityAttributes().GetOwningCity();
                    if (eastl::find(aReturnValue.begin(), aReturnValue.end(), id) == aReturnValue.end())
                        aReturnValue.push_back(id);
                }
            }
        }
    }
    return aReturnValue;
}

// Linux XP2 RVA 0x2a12620
bool RandomEvents::IsPossibleEventOkayForTile(GameCore::Game::PossibleEvent& kPossibleEvent,
                                               int iTileLocation) const {
    auto& kFeatureManager = GameCore::Map::Feature::Manager::Edit();
    auto& kRiverManager = GameCore::Map::River::Manager::Edit();
    const auto& pRandomEvents = Definitions::GetRandomEventDefinitions();
    const auto* pkMap = Context::Globals::GetMap();
    kPossibleEvent.m_eRandomEvent = GameCore::Types::GetIndex(kPossibleEvent.m_eRandomEvent);
    kPossibleEvent.m_eRiver = GameCore::Types::GetIndex(kPossibleEvent.m_eRiver);
    kPossibleEvent.m_eVolcano = GameCore::Types::GetIndex(kPossibleEvent.m_eVolcano);
    kPossibleEvent.m_eNaturalWonderVolcano = GameCore::Types::GetIndex(kPossibleEvent.m_eNaturalWonderVolcano);
    const auto* pkEvent = pRandomEvents.Find(static_cast<unsigned int>(kPossibleEvent.m_eRandomEvent));
    if (!pkEvent)
        return false;
    const auto eEffectOperator = static_cast<GameCore::RandomEventEffectOperatorTypes::TypeHash>(
        pkEvent->GetEffectOperatorTypeHash());
    switch (eEffectOperator) {
    case GameCore::RandomEventEffectOperatorTypes::TypeHash::FEATURE: {
        if (kPossibleEvent.m_eNaturalWonderVolcano == GameCore::FeatureTypes(-1))
            break;
        auto iVolcanoPlots = kFeatureManager.GetNaturalWonderVolcanoLocation(
            kPossibleEvent.m_eNaturalWonderVolcano);
        const auto* pTile = pkMap->GetPlot(iTileLocation);
        if (!pTile)
            break;
        for (int iVolcanoPlot : iVolcanoPlots) {
            const auto* pOtherTile = pkMap->GetPlot(iVolcanoPlot);
            if (pOtherTile && pTile->IsAdjacent(pOtherTile))
                return true;
        }
        break;
    }
    case GameCore::RandomEventEffectOperatorTypes::TypeHash::VOLCANO: {
        if (kPossibleEvent.m_eVolcano == GameCore::NamedVolcanoTypes(-1))
            break;
        const auto iVolcanoPlot = kFeatureManager.GetVolcanoLocation(kPossibleEvent.m_eVolcano);
        const auto* pTile = pkMap->GetPlot(iTileLocation);
        const auto* pVolcanoTile = pkMap->GetPlot(iVolcanoPlot);
        if (pTile && pVolcanoTile && pTile->IsAdjacent(pVolcanoTile))
            return true;
        break;
    }
    case GameCore::RandomEventEffectOperatorTypes::TypeHash::FLOODPLAIN: {
        if (kPossibleEvent.m_eRiver == GameCore::NamedRiverTypes(-1))
            break;
        const auto* pRiver = kRiverManager.GetRiver(kPossibleEvent.m_eRiver);
        if (!pRiver)
            break;
        const auto kRiverFloodplains = pRiver->GetFloodplains();
        for (const int iFloodplainLocation : kRiverFloodplains) {
            if (iFloodplainLocation == iTileLocation)
                return true;
        }
        break;
    }
    case GameCore::RandomEventEffectOperatorTypes::TypeHash::NUCLEAR_ACCIDENT:
        if (kPossibleEvent.m_iLocationPlotIndex != -1 && kPossibleEvent.m_iLocationPlotIndex == iTileLocation)
            return true;
        break;
    case GameCore::RandomEventEffectOperatorTypes::TypeHash::DROUGHT: {
        const auto* pkPlot = pkMap->GetPlot(iTileLocation);
        if (!pkPlot)
            break;
        if (!GameCore::Game::Climate::Manager::Get().IsValidDroughtTile(
                kPossibleEvent.m_eRandomEvent, pkPlot))
            break;
        if (GameCore::Game::Climate::Manager::Get().ScoreDroughtPlot(
                kPossibleEvent, pkPlot, pkEvent->GetHexes(), 0) != 0)
            return true;
        break;
    }
    case GameCore::RandomEventEffectOperatorTypes::TypeHash::STORM: {
        const auto* pkPlot = pkMap->GetPlot(iTileLocation);
        if (!pkPlot)
            break;
        if (!GameCore::Game::Climate::Manager::Get().IsTerrainValid(
                kPossibleEvent.m_eRandomEvent, pkPlot->GetTerrainType()))
            break;
        if (GameCore::Game::Climate::Manager::Get().ScoreStormPlot(
                kPossibleEvent, pkPlot, pkEvent->GetHexes(), 0) != 0)
            return true;
        break;
    }
    case GameCore::RandomEventEffectOperatorTypes::TypeHash::FIRE:
    case GameCore::RandomEventEffectOperatorTypes::TypeHash::METEOR_SHOWER:
    case GameCore::RandomEventEffectOperatorTypes::TypeHash::SOLAR_FLARE:
    case GameCore::RandomEventEffectOperatorTypes::TypeHash::COMET_STRIKE:
    case GameCore::RandomEventEffectOperatorTypes::TypeHash::ONE_OFF: {
        const auto* pkPlot = pkMap->GetPlot(iTileLocation);
        if (!pkPlot)
            break;
        if (!GameCore::Game::Climate::Manager::Get().IsValidOneOffTile(
                kPossibleEvent.m_eRandomEvent, pkPlot))
            break;
        if (GameCore::Game::Climate::Manager::Get().ScoreOneOffPlot(
                kPossibleEvent, pkPlot, pkEvent->GetHexes(), 0) != 0)
            return true;
        break;
    }
    }
    return false;
}

RandomEvents::~RandomEvents() = default;
}

#include "Reconstruction/src/Types/StaticArrayIterators.inl"

namespace GameCore::Game {

// Linux XP2 RVA 0x2a12df0
void PlayerRandomDamageArray::SendSignal(GameCore::RandomEventTypes eRandomEvent) {
    GameCore::Context::Globals::GetGame()->GetSignals().OnRandomEventDamage.Dispatch(eRandomEvent, *this);
    for (GameCore::PlayerTypes player : GameCore::Player::Manager::GetInstance().GetAliveMajorIDs()) {
        GameCore::Context::Globals::GetGame()->GetSignals().OnPlayerHitByRandomEvent.Dispatch(
            eRandomEvent, player, GetAffectedTilesCount(player), GetKilledPopCount(player), GetKilledUnitsCount(player));
    }
}

// Linux XP2 RVA 0x2a12ee0
int PlayerRandomDamageArray::GetAffectedTilesCount(GameCore::PlayerTypes iPlayer) const {
    if (static_cast<unsigned int>(iPlayer) > 63u) return 0;
    return vValues[static_cast<std::size_t>(iPlayer)][0] + vValues[static_cast<std::size_t>(iPlayer)][1] + vValues[static_cast<std::size_t>(iPlayer)][4] + vValues[static_cast<std::size_t>(iPlayer)][5]
        + vValues[static_cast<std::size_t>(iPlayer)][2] + vValues[static_cast<std::size_t>(iPlayer)][11] + vValues[static_cast<std::size_t>(iPlayer)][15] + vValues[static_cast<std::size_t>(iPlayer)][2]
        + vValues[static_cast<std::size_t>(iPlayer)][17];
}

// Linux XP2 RVA 0x2a12ff0
int PlayerRandomDamageArray::GetKilledPopCount(GameCore::PlayerTypes iPlayer) const {
    if (static_cast<unsigned int>(iPlayer) <= 63u) return vValues[static_cast<std::size_t>(iPlayer)][6];
    return 0;
}

// Linux XP2 RVA 0x2a13020
int PlayerRandomDamageArray::GetKilledUnitsCount(GameCore::PlayerTypes iPlayer) const {
    if (static_cast<unsigned int>(iPlayer) > 63u) return 0;
    return vValues[static_cast<std::size_t>(iPlayer)][8] + vValues[static_cast<std::size_t>(iPlayer)][9] + vValues[static_cast<std::size_t>(iPlayer)][7] + vValues[static_cast<std::size_t>(iPlayer)][16];
}

// Linux XP2 RVA 0x2a130b0
void PlayerRandomDamageArray::AdjustFertility(GameCore::PlayerTypes iPlayer, int amount) {
    if (static_cast<unsigned int>(iPlayer) > 63u) return;
    vValues[static_cast<std::size_t>(iPlayer)][13] += amount;
}

// Linux XP2 RVA 0x2a130e0
int PlayerRandomDamageArray::GetFertilityAdded(GameCore::PlayerTypes iPlayer) const {
    if (static_cast<unsigned int>(iPlayer) <= 63u) return vValues[static_cast<std::size_t>(iPlayer)][13];
    return 0;
}

// Linux XP2 RVA 0x2a13110
const ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > & PlayerRandomDamageArray::GetDistrictsPillaged() const {
    return m_DistrictsPillaged;
}

// Linux XP2 RVA 0x2a12d70
PlayerRandomDamageArray::PlayerRandomDamageArray() {
    for (auto& row : vValues)
        for (auto& value : row)
            value = 0;
}

} // namespace GameCore::Game

namespace Types {

using LinearAlloc::Default;
using LinearAlloc::DefaultInline;
using LinearAlloc::DefaultInlineStatic;
using LinearAlloc::FixedBuffer;
using GameCore::AI::BehaviorTree::BehaviorTreePriority;
using Text = String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::ASCII>;

template void LinearAlloc::Fixed_BaseInternal<FixedPointT<8>>::FreeLinearBlock(const LINEAR_BLOCK&);
template struct LinearAlloc::FixedBuffer<FixedPointT<8>>;
template Vector<FixedPointT<8>, FixedBuffer<FixedPointT<8>>>::Vector(const FixedBuffer<FixedPointT<8>>&);

template DefaultInline<GameCore::BuildingTypes, 3, 1, 0>::DefaultInline();
template DefaultInline<GameCore::PlayerTypes, 64, 51, 0>::DefaultInline();
template struct LinearAlloc::DefaultInlineStatic<GameCore::BuildingTypes, 3, Platform::StaticHeapAllocator<1, 0>>;
template struct LinearAlloc::DefaultInlineStatic<GameCore::PlayerTypes, 64, Platform::StaticHeapAllocator<51, 0>>;
// Linux XP2 RVA 0x2860980
template bool DefaultInlineStatic<GameCore::City::BuildQueueNode, 8, Platform::StaticHeapAllocator<51, 0>>::operator==(DefaultInlineStatic&);
template bool DefaultInlineStatic<FixedPointT<8>, 64, Platform::StaticHeapAllocator<1, 0>>::operator==(DefaultInlineStatic&);
// Linux XP2 RVA 0x29449b0
template bool DefaultInlineStatic<unsigned, 4, Platform::StaticHeapAllocator<1, 51>>::operator==(DefaultInlineStatic&);

// Linux XP2 RVA 0x2a02380
template Text* Vector<Text, Default<1, 0>>::erase(Text*, Text*);
template const Text* Vector<Text, Default<1, 0>>::cbegin() const;
template const Text* Vector<Text, Default<1, 0>>::cend() const;

// Linux XP2 RVA 0x2d31d40
template GameCore::Player::ComponentID* Vector<GameCore::Player::ComponentID, Default<1, 0>>::erase(GameCore::Player::ComponentID*);
// Linux XP2 RVA 0x2d31d30
template GameCore::Player::ComponentID& Vector<GameCore::Player::ComponentID, Default<1, 0>>::operator[](size_t);
// Linux XP2 RVA 0x2bfd3b0
template GameCore::Trade::PathfinderCachingJob::WorkEntry& Vector<GameCore::Trade::PathfinderCachingJob::WorkEntry, Default<1, 0>>::at(size_t);
// Linux XP2 RVA 0x203bcb0
template const int& Vector<int, Default<1, 0>>::at(size_t) const;
// Linux XP2 RVA 0x2145260
template const short& Vector<short, Default<1, 0>>::at(size_t) const;
// Linux XP2 RVA 0x2a52780
template const GameCore::Pathfinder::ResultNode& Vector<GameCore::Pathfinder::ResultNode, Default<1, 0>>::at(size_t) const;
// Linux XP2 RVA 0x293ec60
template const unsigned& Vector<unsigned, DefaultInline<unsigned, 4, 1, 51>>::at(size_t) const;
// Linux XP2 RVA 0x26d4ee0
template const BehaviorTreePriority<GameCore::BuildingTypes>& Vector<BehaviorTreePriority<GameCore::BuildingTypes>, Default<1, 0>>::at(size_t) const;
// Linux XP2 RVA 0x26d5060
template const BehaviorTreePriority<GameCore::DistrictTypes>& Vector<BehaviorTreePriority<GameCore::DistrictTypes>, Default<1, 0>>::at(size_t) const;
// Linux XP2 RVA 0x26d7320
template const BehaviorTreePriority<GameCore::UnitTypes>& Vector<BehaviorTreePriority<GameCore::UnitTypes>, Default<1, 0>>::at(size_t) const;
// Linux XP2 RVA 0x26deb60
template const BehaviorTreePriority<GameCore::ImprovementTypes>& Vector<BehaviorTreePriority<GameCore::ImprovementTypes>, Default<1, 0>>::at(size_t) const;
// Linux XP2 RVA 0x2849950
template void Vector<GameCore::Message::Handle, Default<1, 0>>::reserve(size_t);
// Linux XP2 RVA 0x2832700
template const GameCore::Barbarian::Instance& Vector<GameCore::Barbarian::Instance, Default<1, 0>>::at(size_t) const;
// Linux XP2 RVA 0x214f1c0
template const bool& Vector<bool, DefaultInline<bool, 64, 1, 0>>::at(size_t) const;
// Linux XP2 RVA 0x1fccaa0
template GameCore::AI::BoostManager::BoostManagement* Vector<GameCore::AI::BoostManager::BoostManagement, Default<1, 0>>::erase(
    GameCore::AI::BoostManager::BoostManagement*, GameCore::AI::BoostManager::BoostManagement*);

// Linux XP2 RVA 0x2d06d30
template ArrayWrapper<GameCore::Map::Region::AreaContinentPair> Vector<GameCore::Map::Region::AreaContinentPair, Default<1, 0>>::to_array();
// Linux XP2 RVA 0x2a13440
template unsigned Vector<int, Default<1, 0>>::emplace_back<int&>(int&);
// Linux XP2 RVA 0x2d7f960
template bool Vector<GameCore::Player::ComponentID, DefaultInline<GameCore::Player::ComponentID, 8, 1, 51>>::empty() const;
// Linux XP2 RVA 0x2b9cab0
template std::pair<unsigned, unsigned>* Vector<std::pair<unsigned, unsigned>, Default<1, 0>>::erase(
    std::pair<unsigned, unsigned>*, std::pair<unsigned, unsigned>*);

template struct LinearAlloc::FixedBuffer<unsigned short>;
// Linux XP2 RVA 0x243bcc0
template void LinearAlloc::Fixed_BaseInternal<unsigned short>::FreeLinearBlock(const LINEAR_BLOCK&);
// Linux XP2 RVA 0x2d9b080
template DefaultInline<unsigned, 8, 51, 0>::DefaultInline();
template struct LinearAlloc::DefaultInlineStatic<unsigned, 8, Platform::StaticHeapAllocator<51, 0>>;

// Linux XP2 RVA 0x28e8d60
template uint HashTable<unsigned, 1, 0>::size() const;

// Linux XP2 RVA 0x2a13400
template int& StaticArray<int, 19>::operator[](size_t);
// Linux XP2 RVA 0x2a133f0
template StaticArray<int, 19>& StaticArray<StaticArray<int, 19>, 64>::operator[](size_t);
// Linux XP2 RVA 0x2add530
template const unsigned& StaticArray<unsigned, 64>::operator[](size_t) const;
// Linux XP2 RVA 0x2add4b0
template void StaticArray<unsigned, 64>::fill(const unsigned&);
// Linux XP2 RVA 0x2a13b50
template const int& StaticArray<int, 19>::operator[](size_t) const;
// Linux XP2 RVA 0x2a13b40
template const StaticArray<int, 19>& StaticArray<StaticArray<int, 19>, 64>::operator[](size_t) const;
// Linux XP2 RVA 0x2ab6b30
template GameCore::Player::CasusBelliData& StaticArray<GameCore::Player::CasusBelliData, 64>::operator[](size_t);

} // namespace Types

// Linux XP2 RVA 0x2ab6b40
template GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion>, &GameCore::Definitions::GetDiscussionDefinitions, void>& Types::StaticArray<GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion>, &GameCore::Definitions::GetDiscussionDefinitions, void>, 64ul>::operator[](std::uint64_t);
// Linux XP2 RVA 0x2ab6b90
template void Types::StaticArray<int, 64ul>::fill(int const&);

// Linux XP2 RVA 0x2a0d770
template AutoVariableString& operator<<(AutoVariableString&, const eastl::fixed_vector<GameCore::PlayerTypes, 65, true>&);
// Linux XP2 RVA 0x2b54140
template<class T>
std::size_t eastl::hash<T>::operator()(const T& value) const { return static_cast<std::size_t>(value); }
template struct eastl::hash<GameCore::TeamTypes>;
// Linux XP2 RVA 0x29b5ca0
template struct eastl::hash<GameCore::GossipTypes>;

// These copy constructors are inline. Using them here emits them for other files.
 static void EmitCopies(void* memory, const GameCore::Player::ComponentID& id,
                                     const GameCore::Game::Gossip::TurnVisibility& visibility) {
    new (memory) GameCore::Player::ComponentID(id);
    new (memory) GameCore::Game::Gossip::TurnVisibility(visibility);
}

// Linux XP2 RVA 0x2cedac0
template const GameCore::Map::Area::Instance* RecycledIDContainer<GameCore::Map::Area::Instance, 8, 16>::EndIndex(int*) const;
// Linux XP2 RVA 0x2cedb90
template const GameCore::Map::Area::Instance* RecycledIDContainer<GameCore::Map::Area::Instance, 8, 16>::PrevIndex(int*) const;
// Linux XP2 RVA 0x294d2f0
template RecycledIDContainer<GameCore::City::Instance, 8, 16>::const_iterator RecycledIDContainer<GameCore::City::Instance, 8, 16>::cbegin() const;

// Linux XP2 RVA 0x2a0f450
void GameCore::Game::RandomEvents::Uninitialize() {
}
