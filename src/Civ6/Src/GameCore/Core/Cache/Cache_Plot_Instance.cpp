#include "Civ6/Src/GameCore/XP2/Common/City_Placement.parts/Placement.auto.inl"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Plot_Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/GeographyAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.h"
#include "Reconstruction/inc/GameCore/City/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributesWonder.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Reconstruction/inc/GameCore/Player/Functions.hpp"
#include "Reconstruction/inc/GameCore/Cache/Map/EventStream/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributes.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.inl"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Reconstruction/inc/GameCore/Cache/Map/Functions.hpp"
#include "Reconstruction/inc/GameCore/Cache/Context/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Plot_Instance.h"
#include "Reconstruction/inc/Data/VariantContainer.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/ReligiousManager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameCollectionAnalyzers.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_CityPlots.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_EventStream.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Adjacency_YieldChange.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AppealHousingChange.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_GreatPersonPoint.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_GreatWork.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_YieldChange.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_Adjacency.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_GreatPersonPoint.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyScoreSource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature_AdjacentYield.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature_Remove.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature_YieldChange.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernmentSlot.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government_SlotCount.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkObjectType.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkSlotType.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_Adjacency.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_Tourism.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidBuildUnit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidResource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_YieldChange.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy_XP1.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ProjectPrereq.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_BuildingCost.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_GreatPersonPoint.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_XP1.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PseudoYield.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_Harvest.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_ValidFeature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_YieldChange.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TerrainClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain_YieldChange.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitCapture.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitUpgrade.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_MODE.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_WMDs.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Upgrade_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_PlotYields.h"
#include "CivTech/Libs/Math/Common/Math_HexGrid.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/ActionEvalVector.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BoostSupport.parts/BoostSupport.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CityKnowledge.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CityKnowledgeOwner.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CivKnowledge.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CivArmyKnowledge.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.parts/CollectionIndexData.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Handle.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/CultureAiAnalyzers.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/CultureAi.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.parts/DiplomaticEvaluators.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.parts/Diplomatic.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/DiplomaticActionHandler.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/DiplomaticState.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAiCongressSupport.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAiUnitEfficiency.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAiProjectModifiers.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAi.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/GrandStrategicUnitProduction.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/GrandStrategicRegions.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/GrandStrategic.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Utilities_ListManagement.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.parts/Military.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.parts/RegionEvaluator.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.parts/Research.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/StateVector.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/TargetList.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/TargetsIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/TargetListAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Trade.parts/City.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/TradeKnowledge.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/AiTypes.parts/TriggeredTreeInfo.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Visibility_Manager.parts/Manager.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/World_Congress_Resolutions.parts/Resolution.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_GreatWork.parts/Building_GreatWork.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_XP2.parts/Building_XP2Maintenance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_XP2.parts/BuildingPower.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_XP2.parts/Building_XP2.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_Adjacency.parts/District_Adjacency.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_GreatPersonPoint.parts/District_GreatPersonPointValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_XP2.parts/District_XP2Value.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance.parts/EmergencyAlliance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance.parts/EmergencyAllianceText.inl"
#include "Reconstruction/src/GameCore/Definition/GrievanceEra.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.parts/EraReferences.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.parts/Era.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature_Remove.parts/Feature_Remove.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature_XP2.parts/Feature_XP2.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernmentSlot.parts/GovernmentSlot.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government_XP2.parts/Government_XP2.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.parts/GreatPersonClassDistrictValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.parts/GreatPersonClassName.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.parts/GreatPersonClass.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkObjectType.parts/GreatWorkObjectType.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/Improvement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementTerritory.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementBuild.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementDefense.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_Adjacency.parts/Improvement_Adjacency.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_Tourism.parts/ImprovementTourismSource.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_Tourism.parts/ImprovementTourismPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidBuildUnit.parts/Improvement_ValidBuildUnit.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidResource.parts/Improvement_ValidResource.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy.parts/Policy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy_XP1.parts/Policy_XP1.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_BuildingCost.parts/ProjectBuildingCost.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_XP2.parts/ProjectBuilding.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PseudoYield.parts/PseudoYield.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_Harvest.parts/HarvestPrerequisite.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TerrainClass.parts/TerrainClass.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotion.parts/UnitPromotion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionClass.parts/UnitPromotionClass.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_XP2.parts/Unit_XP2Resources.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_XP2.parts/Unit_XP2Disasters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.parts/Yield.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.parts/InstanceProposal.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.parts/DroughtID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/ClimateDataModel.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/Drought.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/ManagerResourceModel.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/OneOff.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/ResourceModel.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.parts/DiplomaticRelationship.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/TradeParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/WaterDamageParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersDistrictValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GrievanceParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GarrisonParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/BuyPlotRange.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/EconomicParameters.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.parts/Volcano.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.parts/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstanceIsPlot.inl"
#include "Reconstruction/src/GameCore/Map/PlotIndex.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstancePlotXY.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributesAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributesWorking.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributes.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/FeatureAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/TerrainAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/UnitCount.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Sparse_Plot_Vector.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.parts/UnitContainer.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/CollectorDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.parts/OneOffID.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/Culture.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/DiplomacyPlayerAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/Diplomacy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/GrievanceDecay.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/OffMapSpy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.parts/ResourcesAccess.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/Shared/Random.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Modifiers.inl"
#include "Reconstruction/src/GameCore/Types/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_Movement_PlotList.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.parts/EmergencyReference.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.inl"
#include "Reconstruction/src/MSVC2012.inl"
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.inl"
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
#include "CivTech/Libs/Types/Types_BitField.parts/DynamicBitField.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/FixedBuffer.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/ActionEvalVector.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/ArmyKnowledge.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.parts/BeliefAnalysisJob.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.parts/CityBuild.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.parts/CityEvaluationJob.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CityKnowledge.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/CityPlanner.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.parts/CitySiteEvaluation.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CityTradeInfo.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CivKnowledge.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/CivicAnalyzer.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Handle.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/CultureAi.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Culture_GreatWorks.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.parts/Diplomatic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/DiplomaticActionHandler.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/DiplomaticState.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/DiplomaticTransition.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/EspionageManager.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAi.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/GrandStrategic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/MayhemTracker.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.parts/Military.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/PolicyAnalyzer.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.parts/Religious.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/ReligiousManager.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.parts/Research.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/ResolutionAnalyzer.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/RockBandAnalyzer.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/StateVector.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/TargetList.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/Targets.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.parts/TechAnalyzer.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/TriggeredTransition.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitProduction.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitProduction.parts/UnitProduction.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/VictoryStrategy.parts/VictoryStrategy.auto.inl"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_EventStream.inl"
#include "Reconstruction/auto/GameCore/Cache/Map/Functions.inl"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_Instance.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Adjacency_YieldChange.parts/Adjacency_YieldChange.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AppealHousingChange.parts/AppealHousingChange.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/Building.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_GreatPersonPoint.parts/Building_GreatPersonPoint.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_GreatWork.parts/Building_GreatWork.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_XP2.parts/Building_XP2.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_YieldChange.parts/Building_YieldChange.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/District.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_Adjacency.parts/District_Adjacency.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_GreatPersonPoint.parts/District_GreatPersonPoint.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_XP2.parts/District_XP2.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance.parts/EmergencyAlliance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyScoreSource.parts/EmergencyScoreSource.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.parts/Era.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature_AdjacentYield.parts/Feature_AdjacentYield.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature_Remove.parts/Feature_Remove.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature_XP2.parts/Feature_XP2.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature_YieldChange.parts/Feature_YieldChange.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernmentSlot.parts/GovernmentSlot.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government_SlotCount.parts/Government_SlotCount.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government_XP2.parts/Government_XP2.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.parts/GreatPersonClass.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkObjectType.parts/GreatWorkObjectType.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkSlotType.parts/GreatWorkSlotType.auto.inl"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/Improvement.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_Adjacency.parts/Improvement_Adjacency.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_Tourism.parts/Improvement_Tourism.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidBuildUnit.parts/Improvement_ValidBuildUnit.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidResource.parts/Improvement_ValidResource.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_YieldChange.parts/Improvement_YieldChange.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy.parts/Policy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy_XP1.parts/Policy_XP1.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ProjectPrereq.parts/ProjectPrereq.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_BuildingCost.parts/Project_BuildingCost.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_GreatPersonPoint.parts/Project_GreatPersonPoint.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_XP1.parts/Project_XP1.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_XP2.parts/Project_XP2.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PseudoYield.parts/PseudoYield.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_Harvest.parts/Resource_Harvest.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_ValidFeature.parts/Resource_ValidFeature.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_YieldChange.parts/Resource_YieldChange.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TerrainClass.parts/TerrainClass.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain_YieldChange.parts/Terrain_YieldChange.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitCapture.parts/UnitCapture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotion.parts/UnitPromotion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionClass.parts/UnitPromotionClass.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitUpgrade.parts/UnitUpgrade.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_MODE.parts/Unit_MODE.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_XP2.parts/Unit_XP2.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.parts/Yield.auto.inl"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.parts/DroughtID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Archaeology.parts/ArchaeologicalRecord.auto.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.parts/DiplomaticRelations.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParameters.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.parts/Eruption.auto.inl"
#include "Reconstruction/auto/GameCore/Map/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.parts/IRiverDataModel.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedRiver.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/BeliefYield.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/BuildingFavor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/CapturedSpy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/CasusBelliData.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/CityWithSources.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/CultureBombTrigger.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/Diplomacy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.parts/DiplomacyBlackboard.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/Espionage.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaForCivic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Visibility.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Initializer.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/FeatureUnlock.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/GreatWorkObjectTourismModifier.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/MissionHistoryRecord.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/PolicyFavor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/ReligionBuildingYieldModifier.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.parts/Resources.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/TourismIntoFavor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_WMDs.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.parts/StormID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_DatabaseUtility.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_MetaDataProvider.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_PlotYields.parts/PlotYieldData.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TextProvider.inl"
#include "CivTech/Libs/Math/Common/Math_HexGrid.parts/GridPolicy_Base.auto.inl"
#include "Reconstruction/auto/Platform/Job.inl"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.auto.inl"

namespace GameCore::Cache::Map::Plot {

// Linux XP2 RVA 0x27f7df0
Instance::Instance() : m_pkCachedProperties(nullptr) {}

} // namespace GameCore::Cache::Map::Plot

namespace GameCore::Cache::Map::Plot {

// Linux XP2 RVA 0x27f7e70
bool Instance::IsKindOf(uint uiType) const {
    if (uiType == 0x49ec56a8) return true;
    return GameCore::Map::Plot::Instance::IsKindOf(uiType);
}

// Linux XP2 RVA 0x27f7e80
bool Instance::IsFinalKindOf(uint uiType) const {
    return uiType == 0x49ec56a8;
}

// Linux XP2 RVA 0x27f8cb0
int Instance::GetAppeal() const {
    return m_kVariants.m_iPlotAppeal;
}

// Linux XP2 RVA 0x27f8b30
const GameCore::Cache::Map::Plot::CityAttributes & Instance::GetCityAttributes() const {
    return GameCore::Cache::Map::CityPlots::GetAttributes(m_iCityAttributeIndex);
}

// Linux XP2 RVA 0x27f8b40
GameCore::Cache::Map::Plot::CityAttributes & Instance::EditCityAttributes() {
    using GameCore::Cache::Map::CityPlots;
    if (!m_iCityAttributeIndex) m_iCityAttributeIndex = static_cast<uint16>(CityPlots::AllocateAttributes());
    return CityPlots::EditAttributes(m_iCityAttributeIndex);
}

// Linux XP2 RVA 0x27f8b60
void Instance::ClearCityAttributes() {
    CityPlots::DeallocateAttributes(m_iCityAttributeIndex);
    m_iCityAttributeIndex = 0;
}

// Linux XP2 RVA 0x27f8b80
void Instance::InitializeCityAttributes() {
    m_iCityAttributeIndex = 0;
}

} // namespace GameCore::Cache::Map::Plot

namespace GameCore::Cache::Map::Plot {

// Linux XP2 RVA 0x27f7e20
// Linux XP2 RVA 0x27f7e50
Instance::~Instance() {
    delete m_pkCachedProperties;
}

} // namespace GameCore::Cache::Map::Plot

namespace GameCore::Cache::Map::Plot {

// Linux XP2 RVA 0x27f7e90
void Instance::Initialize(const GameCore::Map::Plot::Instance* plot, bool) {
    m_pkArea = plot->m_pkArea;
    m_pkLandmass = plot->m_pkLandmass;
    m_pkRegion = plot->m_pkRegion;
    Fill(plot, &m_kConstants);
    Fill(plot, &m_kVariants, false);
    Fill(plot, &m_kCacheVariants);
    InitializeCityAttributes();
    const auto& city = plot->GetCityAttributes();
    if (city.IsValid()) EditCityAttributes().Update(city.m_kValues);
    delete m_pkCachedProperties;
    m_pkCachedProperties = nullptr;
}

// Linux XP2 RVA 0x27f8440
void Instance::ClearCachedProperties(uint key) {
    if (m_pkCachedProperties) m_pkCachedProperties->RemoveVariant(key);
}

// Linux XP2 RVA 0x27f8b90
const GameCore::Map::Plot::Instance::PropertyMap & Instance::GetDynamicProperties() const {
    return GameCore::Map::GetInstance().GetPlot(GetIndex())->GetDynamicProperties();
}

// Linux XP2 RVA 0x27f8bd0
const GameCore::Map::IInstance & Instance::GetMap() const { return GameCore::Cache::Map::GetInstance(); }

// Linux XP2 RVA 0x27f8be0
GameCore::Map::IInstance & Instance::EditMap() {
    return const_cast<GameCore::Cache::Map::Instance &>(GameCore::Cache::Map::GetInstance());
}

} // namespace GameCore::Cache::Map::Plot

namespace GameCore::Cache::Map::Plot {

// Linux XP2 RVA 0x27f8690
void Instance::Fill(GameCore::Map::Plot::Reflection::TerrainVis1 * pkData) const {
    pkData->m_iX = m_kConstants.m_iX;
    pkData->m_iY = m_kConstants.m_iY;
    pkData->m_eTerrainType = static_cast<int16>(m_kConstants.m_eTerrainType);
    pkData->m_eFeatureType = static_cast<int16>(m_kVariants.m_eFeatureType);
    pkData->m_uiFeatureLayoutIndex = m_kVariants.m_uiFeatureLayoutIndex;
    pkData->m_eContinentType = m_kConstants.m_eContinentType;
    pkData->m_eResourceType = static_cast<int16>(m_kVariants.m_eResourceType);
    pkData->m_iResourceNum = m_kVariants.m_iResourceNum;
    pkData->m_iMovementCost = GetMovementCost();
    pkData->m_iDefenseModifier = GetDefenseModifier();
    pkData->m_eImprovementType = static_cast<int16>(m_kVariants.m_eImprovementType);
    pkData->m_eDistrictType = static_cast<GameCore::Map::Plot::PackedDistrictType>(GetCityAttributes().GetDistrictType());
    pkData->m_eWonderType = static_cast<GameCore::Map::Plot::PackedBuildingType>(GetCityAttributes().GetWonderType());
    pkData->m_eRouteType = static_cast<char>(m_kVariants.m_eRouteType);
    pkData->m_eRiverEFlowDirection = m_kConstants.m_eRiverEFlowDirection;
    pkData->m_eRiverSEFlowDirection = m_kConstants.m_eRiverSEFlowDirection;
    pkData->m_eRiverSWFlowDirection = m_kConstants.m_eRiverSWFlowDirection;
    pkData->m_iRiverCrossingCount = m_kConstants.m_iRiverCrossingCount;
    pkData->m_cRiverCrossing = m_kConstants.m_cRiverCrossing;
    pkData->m_bWOfCliff = (pkData->m_bWOfCliff & true) | m_kVariants.m_bIsFeatureVolatile;
    pkData->m_bWOfCliff = (((pkData->m_bWOfCliff & true) | m_kVariants.m_bIsFeatureVolatile) & true) | (m_kVariants.m_bIsFeatureVolatile & true);
    pkData->m_bWOfCliff = (((((pkData->m_bWOfCliff & true) | m_kVariants.m_bIsFeatureVolatile) & true) | (m_kVariants.m_bIsFeatureVolatile & true)) & true) + m_kConstants.m_bNEOfCliff * 4;
    pkData->m_bWOfCliff = (((((((pkData->m_bWOfCliff & true) | m_kVariants.m_bIsFeatureVolatile) & true) | (m_kVariants.m_bIsFeatureVolatile & true)) & true) + m_kConstants.m_bNEOfCliff * 4) & -9) | ((m_kConstants.m_bNEOfCliff >> true) & true);
    pkData->m_bWOfCliff = (((((((((pkData->m_bWOfCliff & true) | m_kVariants.m_bIsFeatureVolatile) & true) | (m_kVariants.m_bIsFeatureVolatile & true)) & true) + m_kConstants.m_bNEOfCliff * 4) & -9) | ((m_kConstants.m_bNEOfCliff >> true) & true)) & -17) | ((m_kConstants.m_bNEOfCliff >> true) & true);
    pkData->m_bWOfCliff = (((((((((((pkData->m_bWOfCliff & true) | m_kVariants.m_bIsFeatureVolatile) & true) | (m_kVariants.m_bIsFeatureVolatile & true)) & true) + m_kConstants.m_bNEOfCliff * 4) & -9) | ((m_kConstants.m_bNEOfCliff >> true) & true)) & -17) | ((m_kConstants.m_bNEOfCliff >> true) & true)) & -33) | ((m_kConstants.m_bNEOfCliff >> true) & true);
    pkData->m_bWOfCliff = (((((((((((((pkData->m_bWOfCliff & true) | m_kVariants.m_bIsFeatureVolatile) & true) | (m_kVariants.m_bIsFeatureVolatile & true)) & true) + m_kConstants.m_bNEOfCliff * 4) & -9) | ((m_kConstants.m_bNEOfCliff >> true) & true)) & -17) | ((m_kConstants.m_bNEOfCliff >> true) & true)) & -33) | ((m_kConstants.m_bNEOfCliff >> true) & true)) & -65) | ((m_kConstants.m_bNEOfCliff >> true) & true);
    pkData->m_bWOfCliff = (((((((((((((((pkData->m_bWOfCliff & true) | m_kVariants.m_bIsFeatureVolatile) & true) | (m_kVariants.m_bIsFeatureVolatile & true)) & true) + m_kConstants.m_bNEOfCliff * 4) & -9) | ((m_kConstants.m_bNEOfCliff >> true) & true)) & -17) | ((m_kConstants.m_bNEOfCliff >> true) & true)) & -33) | ((m_kConstants.m_bNEOfCliff >> true) & true)) & -65) | ((m_kConstants.m_bNEOfCliff >> true) & true)) & -129) | ((m_kConstants.m_bNEOfCliff >> true) & true);
    pkData->m_bWOfCliff = (((((((((((((((((pkData->m_bWOfCliff & true) | m_kVariants.m_bIsFeatureVolatile) & true) | (m_kVariants.m_bIsFeatureVolatile & true)) & true) + m_kConstants.m_bNEOfCliff * 4) & -9) | ((m_kConstants.m_bNEOfCliff >> true) & true)) & -17) | ((m_kConstants.m_bNEOfCliff >> true) & true)) & -33) | ((m_kConstants.m_bNEOfCliff >> true) & true)) & -65) | ((m_kConstants.m_bNEOfCliff >> true) & true)) & -129) | ((m_kConstants.m_bNEOfCliff >> true) & true)) & -257) | ((m_kConstants.m_bNEOfCliff >> true) & false);
    pkData->m_bWOfCliff = (((((((((((((((((((pkData->m_bWOfCliff & true) | m_kVariants.m_bIsFeatureVolatile) & true) | (m_kVariants.m_bIsFeatureVolatile & true)) & true) + m_kConstants.m_bNEOfCliff * 4) & -9) | ((m_kConstants.m_bNEOfCliff >> true) & true)) & -17) | ((m_kConstants.m_bNEOfCliff >> true) & true)) & -33) | ((m_kConstants.m_bNEOfCliff >> true) & true)) & -65) | ((m_kConstants.m_bNEOfCliff >> true) & true)) & -129) | ((m_kConstants.m_bNEOfCliff >> true) & true)) & -257) | ((m_kConstants.m_bNEOfCliff >> true) & false)) & -513) | ((m_kConstants.m_bNEOfCliff & true) << true);
    pkData->m_bWOfCliff = (((((((((((((((((((((pkData->m_bWOfCliff & true) | m_kVariants.m_bIsFeatureVolatile) & true) | (m_kVariants.m_bIsFeatureVolatile & true)) & true) + m_kConstants.m_bNEOfCliff * 4) & -9) | ((m_kConstants.m_bNEOfCliff >> true) & true)) & -17) | ((m_kConstants.m_bNEOfCliff >> true) & true)) & -33) | ((m_kConstants.m_bNEOfCliff >> true) & true)) & -65) | ((m_kConstants.m_bNEOfCliff >> true) & true)) & -129) | ((m_kConstants.m_bNEOfCliff >> true) & true)) & -257) | ((m_kConstants.m_bNEOfCliff >> true) & false)) & -513) | ((m_kConstants.m_bNEOfCliff & true) << true)) & -1025) | ((m_kConstants.m_bNEOfCliff & true) << true);
    pkData->m_bWOfCliff = (((((((((((((((((((((((pkData->m_bWOfCliff & true) | m_kVariants.m_bIsFeatureVolatile) & true) | (m_kVariants.m_bIsFeatureVolatile & true)) & true) + m_kConstants.m_bNEOfCliff * 4) & -9) | ((m_kConstants.m_bNEOfCliff >> true) & true)) & -17) | ((m_kConstants.m_bNEOfCliff >> true) & true)) & -33) | ((m_kConstants.m_bNEOfCliff >> true) & true)) & -65) | ((m_kConstants.m_bNEOfCliff >> true) & true)) & -129) | ((m_kConstants.m_bNEOfCliff >> true) & true)) & -257) | ((m_kConstants.m_bNEOfCliff >> true) & false)) & -513) | ((m_kConstants.m_bNEOfCliff & true) << true)) & -1025) | ((m_kConstants.m_bNEOfCliff & true) << true)) & -2049) | ((m_kConstants.m_bNEOfCliff & true) << true);
    pkData->m_bWOfCliff = (((((((((((((((((((((((((pkData->m_bWOfCliff & true) | m_kVariants.m_bIsFeatureVolatile) & true) | (m_kVariants.m_bIsFeatureVolatile & true)) & true) + m_kConstants.m_bNEOfCliff * 4) & -9) | ((m_kConstants.m_bNEOfCliff >> true) & true)) & -17) | ((m_kConstants.m_bNEOfCliff >> true) & true)) & -33) | ((m_kConstants.m_bNEOfCliff >> true) & true)) & -65) | ((m_kConstants.m_bNEOfCliff >> true) & true)) & -129) | ((m_kConstants.m_bNEOfCliff >> true) & true)) & -257) | ((m_kConstants.m_bNEOfCliff >> true) & false)) & -513) | ((m_kConstants.m_bNEOfCliff & true) << true)) & -1025) | ((m_kConstants.m_bNEOfCliff & true) << true)) & -2049) | ((m_kConstants.m_bNEOfCliff & true) << true)) & -4097) | ((m_kVariants.m_bIsFeatureVolatile >> true) << true);
    pkData->m_bWOfCliff = (((((((((((((((((((((((((((pkData->m_bWOfCliff & true) | m_kVariants.m_bIsFeatureVolatile) & true) | (m_kVariants.m_bIsFeatureVolatile & true)) & true) + m_kConstants.m_bNEOfCliff * 4) & -9) | ((m_kConstants.m_bNEOfCliff >> true) & true)) & -17) | ((m_kConstants.m_bNEOfCliff >> true) & true)) & -33) | ((m_kConstants.m_bNEOfCliff >> true) & true)) & -65) | ((m_kConstants.m_bNEOfCliff >> true) & true)) & -129) | ((m_kConstants.m_bNEOfCliff >> true) & true)) & -257) | ((m_kConstants.m_bNEOfCliff >> true) & false)) & -513) | ((m_kConstants.m_bNEOfCliff & true) << true)) & -1025) | ((m_kConstants.m_bNEOfCliff & true) << true)) & -2049) | ((m_kConstants.m_bNEOfCliff & true) << true)) & -4097) | ((m_kVariants.m_bIsFeatureVolatile >> true) << true)) & -8193) | ((m_kVariants.m_bIsFeatureVolatile >> true) << true);
}

// Linux XP2 RVA 0x27f8040
void Instance::Fill(const GameCore::Map::Plot::Instance * pkPlot, GameCore::Map::Plot::Reflection::Variants1 * pkData, bool bOnlyChanged) {
    pkData->m_cUnitCount = pkPlot->m_kVariants.m_cUnitCount;
    pkData->m_eFeatureType = pkPlot->m_kVariants.m_eFeatureType;
    pkData->m_uiFeatureLayoutIndex = pkPlot->m_kVariants.m_uiFeatureLayoutIndex;
    pkData->m_eResourceType = pkPlot->m_kVariants.m_eResourceType;
    pkData->m_iResourceNum = pkPlot->m_kVariants.m_iResourceNum;
    pkData->m_eImprovementType = pkPlot->m_kVariants.m_eImprovementType;
    pkData->m_eImprovementOwner = pkPlot->m_kVariants.m_eImprovementOwner;
    pkData->m_eRouteType = pkPlot->m_kVariants.m_eRouteType;
    pkData->m_eRouteEra = pkPlot->m_kVariants.m_eRouteEra;
    pkData->m_iPlotAppeal = pkPlot->m_kVariants.m_iPlotAppeal;
    pkData->m_bIsFeatureVolatile = (pkData->m_bIsFeatureVolatile & true) | pkPlot->m_kVariants.m_bIsFeatureVolatile;
    pkData->m_bIsFeatureVolatile = (((pkData->m_bIsFeatureVolatile & true) | pkPlot->m_kVariants.m_bIsFeatureVolatile) & true) | (pkPlot->m_kVariants.m_bIsFeatureVolatile & true);
    pkData->m_bIsFeatureVolatile = (((((pkData->m_bIsFeatureVolatile & true) | pkPlot->m_kVariants.m_bIsFeatureVolatile) & true) | (pkPlot->m_kVariants.m_bIsFeatureVolatile & true)) & true) | (pkPlot->m_kVariants.m_bIsFeatureVolatile & true);
    pkData->m_bIsFeatureVolatile = (((((((pkData->m_bIsFeatureVolatile & true) | pkPlot->m_kVariants.m_bIsFeatureVolatile) & true) | (pkPlot->m_kVariants.m_bIsFeatureVolatile & true)) & true) | (pkPlot->m_kVariants.m_bIsFeatureVolatile & true)) & true) | (pkPlot->m_kVariants.m_bIsFeatureVolatile & true);
    pkData->m_bIsFeatureVolatile = (((((((((pkData->m_bIsFeatureVolatile & true) | pkPlot->m_kVariants.m_bIsFeatureVolatile) & true) | (pkPlot->m_kVariants.m_bIsFeatureVolatile & true)) & true) | (pkPlot->m_kVariants.m_bIsFeatureVolatile & true)) & true) | (pkPlot->m_kVariants.m_bIsFeatureVolatile & true)) & true) | (pkPlot->m_kVariants.m_bIsFeatureVolatile & true);
    pkData->m_bIsFeatureVolatile = (((((((((((pkData->m_bIsFeatureVolatile & true) | pkPlot->m_kVariants.m_bIsFeatureVolatile) & true) | (pkPlot->m_kVariants.m_bIsFeatureVolatile & true)) & true) | (pkPlot->m_kVariants.m_bIsFeatureVolatile & true)) & true) | (pkPlot->m_kVariants.m_bIsFeatureVolatile & true)) & true) | (pkPlot->m_kVariants.m_bIsFeatureVolatile & true)) & true) | (pkPlot->m_kVariants.m_bIsFeatureVolatile & true);
    pkData->m_iPlotAppeal = pkPlot->GetAppeal();
}

// Linux XP2 RVA 0x27f7f40
void Instance::Fill(const GameCore::Map::Plot::Instance * pkPlot, GameCore::Map::Plot::Reflection::Constants1 * pkData) {
    pkData->m_iX = pkPlot->m_kConstants.m_iX;
    pkData->m_iY = pkPlot->m_kConstants.m_iY;
    pkData->m_eTerrainType = pkPlot->m_kConstants.m_eTerrainType;
    pkData->m_eContinentType = pkPlot->m_kConstants.m_eContinentType;
    pkData->m_eRiverEFlowDirection = pkPlot->m_kConstants.m_eRiverEFlowDirection;
    pkData->m_eRiverSEFlowDirection = pkPlot->m_kConstants.m_eRiverSEFlowDirection;
    pkData->m_eRiverSWFlowDirection = pkPlot->m_kConstants.m_eRiverSWFlowDirection;
    pkData->m_iRiverCrossingCount = pkPlot->m_kConstants.m_iRiverCrossingCount;
    pkData->m_cRiverCrossing = pkPlot->m_kConstants.m_cRiverCrossing;
    pkData->m_bNEOfCliff = (pkData->m_bNEOfCliff & true) | (pkPlot->m_kConstants.m_bNEOfCliff & true);
    pkData->m_bNEOfCliff = (((pkData->m_bNEOfCliff & true) | (pkPlot->m_kConstants.m_bNEOfCliff & true)) & true) | (pkPlot->m_kConstants.m_bNEOfCliff & true);
    pkData->m_bNEOfCliff = (((((pkData->m_bNEOfCliff & true) | (pkPlot->m_kConstants.m_bNEOfCliff & true)) & true) | (pkPlot->m_kConstants.m_bNEOfCliff & true)) & true) | (pkPlot->m_kConstants.m_bNEOfCliff & true);
    pkData->m_bNEOfCliff = (((((((pkData->m_bNEOfCliff & true) | (pkPlot->m_kConstants.m_bNEOfCliff & true)) & true) | (pkPlot->m_kConstants.m_bNEOfCliff & true)) & true) | (pkPlot->m_kConstants.m_bNEOfCliff & true)) & true) | (pkPlot->m_kConstants.m_bNEOfCliff & true);
    pkData->m_bNEOfCliff = (((((((((pkData->m_bNEOfCliff & true) | (pkPlot->m_kConstants.m_bNEOfCliff & true)) & true) | (pkPlot->m_kConstants.m_bNEOfCliff & true)) & true) | (pkPlot->m_kConstants.m_bNEOfCliff & true)) & true) | (pkPlot->m_kConstants.m_bNEOfCliff & true)) & true) | (pkPlot->m_kConstants.m_bNEOfCliff & false);
    pkData->m_bNEOfCliff = (((((((((((pkData->m_bNEOfCliff & true) | (pkPlot->m_kConstants.m_bNEOfCliff & true)) & true) | (pkPlot->m_kConstants.m_bNEOfCliff & true)) & true) | (pkPlot->m_kConstants.m_bNEOfCliff & true)) & true) | (pkPlot->m_kConstants.m_bNEOfCliff & true)) & true) | (pkPlot->m_kConstants.m_bNEOfCliff & false)) & true) | (pkPlot->m_kConstants.m_bNEOfCliff & false);
    pkData->m_bNEOfCliff = (((((((((((((pkData->m_bNEOfCliff & true) | (pkPlot->m_kConstants.m_bNEOfCliff & true)) & true) | (pkPlot->m_kConstants.m_bNEOfCliff & true)) & true) | (pkPlot->m_kConstants.m_bNEOfCliff & true)) & true) | (pkPlot->m_kConstants.m_bNEOfCliff & true)) & true) | (pkPlot->m_kConstants.m_bNEOfCliff & false)) & true) | (pkPlot->m_kConstants.m_bNEOfCliff & false)) & true) | pkPlot->m_kConstants.m_bNEOfCliff;
    pkData->m_bNEOfCliff = (((((((((((((((pkData->m_bNEOfCliff & true) | (pkPlot->m_kConstants.m_bNEOfCliff & true)) & true) | (pkPlot->m_kConstants.m_bNEOfCliff & true)) & true) | (pkPlot->m_kConstants.m_bNEOfCliff & true)) & true) | (pkPlot->m_kConstants.m_bNEOfCliff & true)) & true) | (pkPlot->m_kConstants.m_bNEOfCliff & false)) & true) | (pkPlot->m_kConstants.m_bNEOfCliff & false)) & true) | pkPlot->m_kConstants.m_bNEOfCliff) & true) | (pkPlot->m_kConstants.m_bNEOfCliff & true);
    pkData->m_bNEOfCliff = (((((((((((((((((pkData->m_bNEOfCliff & true) | (pkPlot->m_kConstants.m_bNEOfCliff & true)) & true) | (pkPlot->m_kConstants.m_bNEOfCliff & true)) & true) | (pkPlot->m_kConstants.m_bNEOfCliff & true)) & true) | (pkPlot->m_kConstants.m_bNEOfCliff & true)) & true) | (pkPlot->m_kConstants.m_bNEOfCliff & false)) & true) | (pkPlot->m_kConstants.m_bNEOfCliff & false)) & true) | pkPlot->m_kConstants.m_bNEOfCliff) & true) | (pkPlot->m_kConstants.m_bNEOfCliff & true)) & true) | (pkPlot->m_kConstants.m_bNEOfCliff & true);
    pkData->m_bNEOfCliff = (((((((((((((((((((pkData->m_bNEOfCliff & true) | (pkPlot->m_kConstants.m_bNEOfCliff & true)) & true) | (pkPlot->m_kConstants.m_bNEOfCliff & true)) & true) | (pkPlot->m_kConstants.m_bNEOfCliff & true)) & true) | (pkPlot->m_kConstants.m_bNEOfCliff & true)) & true) | (pkPlot->m_kConstants.m_bNEOfCliff & false)) & true) | (pkPlot->m_kConstants.m_bNEOfCliff & false)) & true) | pkPlot->m_kConstants.m_bNEOfCliff) & true) | (pkPlot->m_kConstants.m_bNEOfCliff & true)) & true) | (pkPlot->m_kConstants.m_bNEOfCliff & true)) & true) | (pkPlot->m_kConstants.m_bNEOfCliff & true);
}

// Linux XP2 RVA 0x27f8990
void Instance::Fill(GameCore::Map::Plot::Reflection::Variants1 * pkData, bool bOnlyChanged) const {
    pkData->m_cUnitCount = m_kVariants.m_cUnitCount;
    pkData->m_eFeatureType = m_kVariants.m_eFeatureType;
    pkData->m_uiFeatureLayoutIndex = m_kVariants.m_uiFeatureLayoutIndex;
    pkData->m_eResourceType = m_kVariants.m_eResourceType;
    pkData->m_iResourceNum = m_kVariants.m_iResourceNum;
    pkData->m_eImprovementType = m_kVariants.m_eImprovementType;
    pkData->m_eImprovementOwner = m_kVariants.m_eImprovementOwner;
    pkData->m_eRouteType = m_kVariants.m_eRouteType;
    pkData->m_eRouteEra = m_kVariants.m_eRouteEra;
    pkData->m_iPlotAppeal = m_kVariants.m_iPlotAppeal;
    pkData->m_bIsFeatureVolatile = (pkData->m_bIsFeatureVolatile & true) | m_kVariants.m_bIsFeatureVolatile;
    pkData->m_bIsFeatureVolatile = (((pkData->m_bIsFeatureVolatile & true) | m_kVariants.m_bIsFeatureVolatile) & true) | (m_kVariants.m_bIsFeatureVolatile & true);
    pkData->m_bIsFeatureVolatile = (((((pkData->m_bIsFeatureVolatile & true) | m_kVariants.m_bIsFeatureVolatile) & true) | (m_kVariants.m_bIsFeatureVolatile & true)) & true) | (m_kVariants.m_bIsFeatureVolatile & true);
    pkData->m_bIsFeatureVolatile = (((((((pkData->m_bIsFeatureVolatile & true) | m_kVariants.m_bIsFeatureVolatile) & true) | (m_kVariants.m_bIsFeatureVolatile & true)) & true) | (m_kVariants.m_bIsFeatureVolatile & true)) & true) | (m_kVariants.m_bIsFeatureVolatile & true);
    pkData->m_bIsFeatureVolatile = (((((((((pkData->m_bIsFeatureVolatile & true) | m_kVariants.m_bIsFeatureVolatile) & true) | (m_kVariants.m_bIsFeatureVolatile & true)) & true) | (m_kVariants.m_bIsFeatureVolatile & true)) & true) | (m_kVariants.m_bIsFeatureVolatile & true)) & true) | (m_kVariants.m_bIsFeatureVolatile & true);
    pkData->m_bIsFeatureVolatile = (((((((((((pkData->m_bIsFeatureVolatile & true) | m_kVariants.m_bIsFeatureVolatile) & true) | (m_kVariants.m_bIsFeatureVolatile & true)) & true) | (m_kVariants.m_bIsFeatureVolatile & true)) & true) | (m_kVariants.m_bIsFeatureVolatile & true)) & true) | (m_kVariants.m_bIsFeatureVolatile & true)) & true) | (m_kVariants.m_bIsFeatureVolatile & true);
    pkData->m_iPlotAppeal = GetAppeal();
}

// Linux XP2 RVA 0x27f8670
void Instance::Fill(const GameCore::Map::Plot::Instance * pkPlot, GameCore::Map::Plot::Reflection::CityAttributes1 * pkData, bool bOnlyChanged) {
    auto& cityAttributes = pkPlot->GetCityAttributes();
    pkData->m_idWorkingCity = cityAttributes.m_kValues.m_idWorkingCity;
    pkData->m_uiPlotYieldEffect = cityAttributes.m_kValues.m_uiPlotYieldEffect;
}

// Linux XP2 RVA 0x27f8470
void Instance::Fill(const GameCore::Map::Plot::Instance * pkPlot, GameCore::Map::Plot::Reflection::TerrainVis1 * pkData) {
    pkData->m_iX = pkPlot->m_kConstants.m_iX;
    pkData->m_iY = pkPlot->m_kConstants.m_iY;
    pkData->m_eTerrainType = static_cast<int16>(pkPlot->m_kConstants.m_eTerrainType);
    pkData->m_eFeatureType = static_cast<int16>(pkPlot->m_kVariants.m_eFeatureType);
    pkData->m_uiFeatureLayoutIndex = pkPlot->m_kVariants.m_uiFeatureLayoutIndex;
    pkData->m_eContinentType = pkPlot->m_kConstants.m_eContinentType;
    pkData->m_eResourceType = static_cast<int16>(pkPlot->m_kVariants.m_eResourceType);
    pkData->m_iResourceNum = pkPlot->m_kVariants.m_iResourceNum;
    pkData->m_iMovementCost = pkPlot->GetMovementCost();
    pkData->m_iDefenseModifier = pkPlot->GetDefenseModifier();
    pkData->m_eImprovementType = static_cast<int16>(pkPlot->m_kVariants.m_eImprovementType);
    pkData->m_eDistrictType = static_cast<GameCore::Map::Plot::PackedDistrictType>(pkPlot->GetCityAttributes().GetDistrictType());
    pkData->m_eWonderType = static_cast<GameCore::Map::Plot::PackedBuildingType>(pkPlot->GetCityAttributes().GetWonderType());
    pkData->m_eRouteType = static_cast<char>(pkPlot->m_kVariants.m_eRouteType);
    pkData->m_eRiverEFlowDirection = pkPlot->m_kConstants.m_eRiverEFlowDirection;
    pkData->m_eRiverSEFlowDirection = pkPlot->m_kConstants.m_eRiverSEFlowDirection;
    pkData->m_eRiverSWFlowDirection = pkPlot->m_kConstants.m_eRiverSWFlowDirection;
    pkData->m_iRiverCrossingCount = pkPlot->m_kConstants.m_iRiverCrossingCount;
    pkData->m_cRiverCrossing = pkPlot->m_kConstants.m_cRiverCrossing;
    pkData->m_bWOfCliff = (pkData->m_bWOfCliff & true) | pkPlot->m_kVariants.m_bIsFeatureVolatile;
    pkData->m_bWOfCliff = (((pkData->m_bWOfCliff & true) | pkPlot->m_kVariants.m_bIsFeatureVolatile) & true) | (pkPlot->m_kVariants.m_bIsFeatureVolatile & true);
    pkData->m_bWOfCliff = (((((pkData->m_bWOfCliff & true) | pkPlot->m_kVariants.m_bIsFeatureVolatile) & true) | (pkPlot->m_kVariants.m_bIsFeatureVolatile & true)) & true) + pkPlot->m_kConstants.m_bNEOfCliff * 4;
    pkData->m_bWOfCliff = (((((((pkData->m_bWOfCliff & true) | pkPlot->m_kVariants.m_bIsFeatureVolatile) & true) | (pkPlot->m_kVariants.m_bIsFeatureVolatile & true)) & true) + pkPlot->m_kConstants.m_bNEOfCliff * 4) & -9) | ((pkPlot->m_kConstants.m_bNEOfCliff >> true) & true);
    pkData->m_bWOfCliff = (((((((((pkData->m_bWOfCliff & true) | pkPlot->m_kVariants.m_bIsFeatureVolatile) & true) | (pkPlot->m_kVariants.m_bIsFeatureVolatile & true)) & true) + pkPlot->m_kConstants.m_bNEOfCliff * 4) & -9) | ((pkPlot->m_kConstants.m_bNEOfCliff >> true) & true)) & -17) | ((pkPlot->m_kConstants.m_bNEOfCliff >> true) & true);
    pkData->m_bWOfCliff = (((((((((((pkData->m_bWOfCliff & true) | pkPlot->m_kVariants.m_bIsFeatureVolatile) & true) | (pkPlot->m_kVariants.m_bIsFeatureVolatile & true)) & true) + pkPlot->m_kConstants.m_bNEOfCliff * 4) & -9) | ((pkPlot->m_kConstants.m_bNEOfCliff >> true) & true)) & -17) | ((pkPlot->m_kConstants.m_bNEOfCliff >> true) & true)) & -33) | ((pkPlot->m_kConstants.m_bNEOfCliff >> true) & true);
    pkData->m_bWOfCliff = (((((((((((((pkData->m_bWOfCliff & true) | pkPlot->m_kVariants.m_bIsFeatureVolatile) & true) | (pkPlot->m_kVariants.m_bIsFeatureVolatile & true)) & true) + pkPlot->m_kConstants.m_bNEOfCliff * 4) & -9) | ((pkPlot->m_kConstants.m_bNEOfCliff >> true) & true)) & -17) | ((pkPlot->m_kConstants.m_bNEOfCliff >> true) & true)) & -33) | ((pkPlot->m_kConstants.m_bNEOfCliff >> true) & true)) & -65) | ((pkPlot->m_kConstants.m_bNEOfCliff >> true) & true);
    pkData->m_bWOfCliff = (((((((((((((((pkData->m_bWOfCliff & true) | pkPlot->m_kVariants.m_bIsFeatureVolatile) & true) | (pkPlot->m_kVariants.m_bIsFeatureVolatile & true)) & true) + pkPlot->m_kConstants.m_bNEOfCliff * 4) & -9) | ((pkPlot->m_kConstants.m_bNEOfCliff >> true) & true)) & -17) | ((pkPlot->m_kConstants.m_bNEOfCliff >> true) & true)) & -33) | ((pkPlot->m_kConstants.m_bNEOfCliff >> true) & true)) & -65) | ((pkPlot->m_kConstants.m_bNEOfCliff >> true) & true)) & -129) | ((pkPlot->m_kConstants.m_bNEOfCliff >> true) & true);
    pkData->m_bWOfCliff = (((((((((((((((((pkData->m_bWOfCliff & true) | pkPlot->m_kVariants.m_bIsFeatureVolatile) & true) | (pkPlot->m_kVariants.m_bIsFeatureVolatile & true)) & true) + pkPlot->m_kConstants.m_bNEOfCliff * 4) & -9) | ((pkPlot->m_kConstants.m_bNEOfCliff >> true) & true)) & -17) | ((pkPlot->m_kConstants.m_bNEOfCliff >> true) & true)) & -33) | ((pkPlot->m_kConstants.m_bNEOfCliff >> true) & true)) & -65) | ((pkPlot->m_kConstants.m_bNEOfCliff >> true) & true)) & -129) | ((pkPlot->m_kConstants.m_bNEOfCliff >> true) & true)) & -257) | ((pkPlot->m_kConstants.m_bNEOfCliff >> true) & false);
    pkData->m_bWOfCliff = (((((((((((((((((((pkData->m_bWOfCliff & true) | pkPlot->m_kVariants.m_bIsFeatureVolatile) & true) | (pkPlot->m_kVariants.m_bIsFeatureVolatile & true)) & true) + pkPlot->m_kConstants.m_bNEOfCliff * 4) & -9) | ((pkPlot->m_kConstants.m_bNEOfCliff >> true) & true)) & -17) | ((pkPlot->m_kConstants.m_bNEOfCliff >> true) & true)) & -33) | ((pkPlot->m_kConstants.m_bNEOfCliff >> true) & true)) & -65) | ((pkPlot->m_kConstants.m_bNEOfCliff >> true) & true)) & -129) | ((pkPlot->m_kConstants.m_bNEOfCliff >> true) & true)) & -257) | ((pkPlot->m_kConstants.m_bNEOfCliff >> true) & false)) & -513) | ((pkPlot->m_kConstants.m_bNEOfCliff & true) << true);
    pkData->m_bWOfCliff = (((((((((((((((((((((pkData->m_bWOfCliff & true) | pkPlot->m_kVariants.m_bIsFeatureVolatile) & true) | (pkPlot->m_kVariants.m_bIsFeatureVolatile & true)) & true) + pkPlot->m_kConstants.m_bNEOfCliff * 4) & -9) | ((pkPlot->m_kConstants.m_bNEOfCliff >> true) & true)) & -17) | ((pkPlot->m_kConstants.m_bNEOfCliff >> true) & true)) & -33) | ((pkPlot->m_kConstants.m_bNEOfCliff >> true) & true)) & -65) | ((pkPlot->m_kConstants.m_bNEOfCliff >> true) & true)) & -129) | ((pkPlot->m_kConstants.m_bNEOfCliff >> true) & true)) & -257) | ((pkPlot->m_kConstants.m_bNEOfCliff >> true) & false)) & -513) | ((pkPlot->m_kConstants.m_bNEOfCliff & true) << true)) & -1025) | ((pkPlot->m_kConstants.m_bNEOfCliff & true) << true);
    pkData->m_bWOfCliff = (((((((((((((((((((((((pkData->m_bWOfCliff & true) | pkPlot->m_kVariants.m_bIsFeatureVolatile) & true) | (pkPlot->m_kVariants.m_bIsFeatureVolatile & true)) & true) + pkPlot->m_kConstants.m_bNEOfCliff * 4) & -9) | ((pkPlot->m_kConstants.m_bNEOfCliff >> true) & true)) & -17) | ((pkPlot->m_kConstants.m_bNEOfCliff >> true) & true)) & -33) | ((pkPlot->m_kConstants.m_bNEOfCliff >> true) & true)) & -65) | ((pkPlot->m_kConstants.m_bNEOfCliff >> true) & true)) & -129) | ((pkPlot->m_kConstants.m_bNEOfCliff >> true) & true)) & -257) | ((pkPlot->m_kConstants.m_bNEOfCliff >> true) & false)) & -513) | ((pkPlot->m_kConstants.m_bNEOfCliff & true) << true)) & -1025) | ((pkPlot->m_kConstants.m_bNEOfCliff & true) << true)) & -2049) | ((pkPlot->m_kConstants.m_bNEOfCliff & true) << true);
    pkData->m_bWOfCliff = (((((((((((((((((((((((((pkData->m_bWOfCliff & true) | pkPlot->m_kVariants.m_bIsFeatureVolatile) & true) | (pkPlot->m_kVariants.m_bIsFeatureVolatile & true)) & true) + pkPlot->m_kConstants.m_bNEOfCliff * 4) & -9) | ((pkPlot->m_kConstants.m_bNEOfCliff >> true) & true)) & -17) | ((pkPlot->m_kConstants.m_bNEOfCliff >> true) & true)) & -33) | ((pkPlot->m_kConstants.m_bNEOfCliff >> true) & true)) & -65) | ((pkPlot->m_kConstants.m_bNEOfCliff >> true) & true)) & -129) | ((pkPlot->m_kConstants.m_bNEOfCliff >> true) & true)) & -257) | ((pkPlot->m_kConstants.m_bNEOfCliff >> true) & false)) & -513) | ((pkPlot->m_kConstants.m_bNEOfCliff & true) << true)) & -1025) | ((pkPlot->m_kConstants.m_bNEOfCliff & true) << true)) & -2049) | ((pkPlot->m_kConstants.m_bNEOfCliff & true) << true)) & -4097) | ((pkPlot->m_kVariants.m_bIsFeatureVolatile >> true) << true);
    pkData->m_bWOfCliff = (((((((((((((((((((((((((((pkData->m_bWOfCliff & true) | pkPlot->m_kVariants.m_bIsFeatureVolatile) & true) | (pkPlot->m_kVariants.m_bIsFeatureVolatile & true)) & true) + pkPlot->m_kConstants.m_bNEOfCliff * 4) & -9) | ((pkPlot->m_kConstants.m_bNEOfCliff >> true) & true)) & -17) | ((pkPlot->m_kConstants.m_bNEOfCliff >> true) & true)) & -33) | ((pkPlot->m_kConstants.m_bNEOfCliff >> true) & true)) & -65) | ((pkPlot->m_kConstants.m_bNEOfCliff >> true) & true)) & -129) | ((pkPlot->m_kConstants.m_bNEOfCliff >> true) & true)) & -257) | ((pkPlot->m_kConstants.m_bNEOfCliff >> true) & false)) & -513) | ((pkPlot->m_kConstants.m_bNEOfCliff & true) << true)) & -1025) | ((pkPlot->m_kConstants.m_bNEOfCliff & true) << true)) & -2049) | ((pkPlot->m_kConstants.m_bNEOfCliff & true) << true)) & -4097) | ((pkPlot->m_kVariants.m_bIsFeatureVolatile >> true) << true)) & -8193) | ((pkPlot->m_kVariants.m_bIsFeatureVolatile >> true) << true);
}

// Linux XP2 RVA 0x27f8890
void Instance::Fill(GameCore::Map::Plot::Reflection::Constants1 * pkData) const {
    pkData->m_iX = m_kConstants.m_iX;
    pkData->m_iY = m_kConstants.m_iY;
    pkData->m_eTerrainType = m_kConstants.m_eTerrainType;
    pkData->m_eContinentType = m_kConstants.m_eContinentType;
    pkData->m_eRiverEFlowDirection = m_kConstants.m_eRiverEFlowDirection;
    pkData->m_eRiverSEFlowDirection = m_kConstants.m_eRiverSEFlowDirection;
    pkData->m_eRiverSWFlowDirection = m_kConstants.m_eRiverSWFlowDirection;
    pkData->m_iRiverCrossingCount = m_kConstants.m_iRiverCrossingCount;
    pkData->m_cRiverCrossing = m_kConstants.m_cRiverCrossing;
    pkData->m_bNEOfCliff = (pkData->m_bNEOfCliff & true) | (m_kConstants.m_bNEOfCliff & true);
    pkData->m_bNEOfCliff = (((pkData->m_bNEOfCliff & true) | (m_kConstants.m_bNEOfCliff & true)) & true) | (m_kConstants.m_bNEOfCliff & true);
    pkData->m_bNEOfCliff = (((((pkData->m_bNEOfCliff & true) | (m_kConstants.m_bNEOfCliff & true)) & true) | (m_kConstants.m_bNEOfCliff & true)) & true) | (m_kConstants.m_bNEOfCliff & true);
    pkData->m_bNEOfCliff = (((((((pkData->m_bNEOfCliff & true) | (m_kConstants.m_bNEOfCliff & true)) & true) | (m_kConstants.m_bNEOfCliff & true)) & true) | (m_kConstants.m_bNEOfCliff & true)) & true) | (m_kConstants.m_bNEOfCliff & true);
    pkData->m_bNEOfCliff = (((((((((pkData->m_bNEOfCliff & true) | (m_kConstants.m_bNEOfCliff & true)) & true) | (m_kConstants.m_bNEOfCliff & true)) & true) | (m_kConstants.m_bNEOfCliff & true)) & true) | (m_kConstants.m_bNEOfCliff & true)) & true) | (m_kConstants.m_bNEOfCliff & false);
    pkData->m_bNEOfCliff = (((((((((((pkData->m_bNEOfCliff & true) | (m_kConstants.m_bNEOfCliff & true)) & true) | (m_kConstants.m_bNEOfCliff & true)) & true) | (m_kConstants.m_bNEOfCliff & true)) & true) | (m_kConstants.m_bNEOfCliff & true)) & true) | (m_kConstants.m_bNEOfCliff & false)) & true) | (m_kConstants.m_bNEOfCliff & false);
    pkData->m_bNEOfCliff = (((((((((((((pkData->m_bNEOfCliff & true) | (m_kConstants.m_bNEOfCliff & true)) & true) | (m_kConstants.m_bNEOfCliff & true)) & true) | (m_kConstants.m_bNEOfCliff & true)) & true) | (m_kConstants.m_bNEOfCliff & true)) & true) | (m_kConstants.m_bNEOfCliff & false)) & true) | (m_kConstants.m_bNEOfCliff & false)) & true) | m_kConstants.m_bNEOfCliff;
    pkData->m_bNEOfCliff = (((((((((((((((pkData->m_bNEOfCliff & true) | (m_kConstants.m_bNEOfCliff & true)) & true) | (m_kConstants.m_bNEOfCliff & true)) & true) | (m_kConstants.m_bNEOfCliff & true)) & true) | (m_kConstants.m_bNEOfCliff & true)) & true) | (m_kConstants.m_bNEOfCliff & false)) & true) | (m_kConstants.m_bNEOfCliff & false)) & true) | m_kConstants.m_bNEOfCliff) & true) | (m_kConstants.m_bNEOfCliff & true);
    pkData->m_bNEOfCliff = (((((((((((((((((pkData->m_bNEOfCliff & true) | (m_kConstants.m_bNEOfCliff & true)) & true) | (m_kConstants.m_bNEOfCliff & true)) & true) | (m_kConstants.m_bNEOfCliff & true)) & true) | (m_kConstants.m_bNEOfCliff & true)) & true) | (m_kConstants.m_bNEOfCliff & false)) & true) | (m_kConstants.m_bNEOfCliff & false)) & true) | m_kConstants.m_bNEOfCliff) & true) | (m_kConstants.m_bNEOfCliff & true)) & true) | (m_kConstants.m_bNEOfCliff & true);
    pkData->m_bNEOfCliff = (((((((((((((((((((pkData->m_bNEOfCliff & true) | (m_kConstants.m_bNEOfCliff & true)) & true) | (m_kConstants.m_bNEOfCliff & true)) & true) | (m_kConstants.m_bNEOfCliff & true)) & true) | (m_kConstants.m_bNEOfCliff & true)) & true) | (m_kConstants.m_bNEOfCliff & false)) & true) | (m_kConstants.m_bNEOfCliff & false)) & true) | m_kConstants.m_bNEOfCliff) & true) | (m_kConstants.m_bNEOfCliff & true)) & true) | (m_kConstants.m_bNEOfCliff & true)) & true) | (m_kConstants.m_bNEOfCliff & true);
}

// Linux XP2 RVA 0x27f82e0
void Instance::Update(const GameCore::Cache::Map::EventStream::PlotPropertiesEntry & kEventData, bool bUpdateChildObjects) {
    if (kEventData.m_hKey != 0) {
        if (kEventData.m_pkProperties) {
            SetCachedProperties(kEventData.m_hKey, *kEventData.m_pkProperties);
            return;
        }
        ClearCachedProperties(kEventData.m_hKey);
    }
}

// Linux XP2 RVA 0x27f81c0
void Instance::Update(const GameCore::Map::Plot::Instance * pkPlot, bool bUpdateChildObjects) {
    m_pkArea = pkPlot->m_pkArea;
    m_pkLandmass = pkPlot->m_pkLandmass;
    m_pkRegion = pkPlot->m_pkRegion;
    Fill(pkPlot, &m_kConstants);
    Fill(pkPlot, &m_kVariants, false);
    Fill(pkPlot, &m_kCacheVariants);
    auto& cityAttributes = pkPlot->GetCityAttributes();
    if (cityAttributes.IsValid()) {
        auto& cityAttributes2 = EditCityAttributes();
        cityAttributes2.Update(cityAttributes.m_kValues);
        return;
    }
    ClearCityAttributes();
}

// Linux XP2 RVA 0x27f8250
void Instance::Update(const GameCore::Cache::Map::EventStream::PlotEntry & kEventData, bool bUpdateChildObjects) {
    GameCore::Cache::Context::EditMap().Update(kEventData, *this);
    m_kConstants.m_cRiverCrossing = kEventData.m_kConstants.m_cRiverCrossing;
    m_kConstants.m_iX = kEventData.m_kConstants.m_iX;
    m_kVariants.m_cUnitCount = kEventData.m_kVariants.m_cUnitCount;
    m_kVariants.m_eFeatureType = kEventData.m_kVariants.m_eFeatureType;
    m_kCacheVariants = kEventData.m_kCacheVariants;
    if (kEventData.m_kCityAttributes.IsValid()) {
        EditCityAttributes().Update(kEventData.m_kCityAttributes);
        return;
    }
    ClearCityAttributes();
}

// Linux XP2 RVA 0x27f8460
void Instance::Update(const GameCore::Cache::Map::EventStream::PlotAppealEntryValue & kEventData, bool bUpdateChildObjects) {
    m_kVariants.m_iPlotAppeal = kEventData.m_iAppeal;
}

} // namespace GameCore::Cache::Map::Plot

namespace GameCore::Cache::Map::Plot {

// Linux XP2 RVA 0x27f80f0
void Instance::Fill(const GameCore::Map::Plot::Instance * pkPlot, GameCore::Map::Plot::Reflection::CacheVariants1 * pkData) {
    pkData->m_iMovementCost = pkPlot->GetMovementCost();
    if (pkPlot->GetRegion()) {
        auto* region = pkPlot->GetRegion();
        const auto chokepoint = region->IsChokepoint(pkPlot->GetLocation());
        pkData->m_bWorkedOverride = (pkData->m_bWorkedOverride & true) | (chokepoint + chokepoint);
    } else {
        pkData->m_bWorkedOverride &= true;
    }
    pkData->m_cWorkerCount = pkPlot->GetWorkerCount();
    pkData->m_iDefenseModifier = pkPlot->GetDefenseModifier();
    pkData->m_bWorkedOverride = (pkData->m_bWorkedOverride & true) | (GameCore::City::Placement::IsValidFoundLocation(static_cast<GameCore::PlayerTypes>(-1), pkPlot->GetX(), pkPlot->GetY()) == static_cast<GameCore::City::Placement::PLACEMENT_RESULT>(1));
    pkData->m_bWorkedOverride = (pkData->m_bWorkedOverride & true) | (pkPlot->IsForcedWorkedState() << true);
}

// Linux XP2 RVA 0x27f8a60
void Instance::Fill(GameCore::Map::Plot::Reflection::CacheVariants1 * pkData) const {
    pkData->m_iMovementCost = GetMovementCost();
    if (GetRegion()) {
        auto* region = GetRegion();
        const auto chokepoint = region->IsChokepoint(GetLocation());
        pkData->m_bWorkedOverride = (pkData->m_bWorkedOverride & true) | (chokepoint + chokepoint);
    } else {
        pkData->m_bWorkedOverride &= true;
    }
    pkData->m_cWorkerCount = GetWorkerCount();
    pkData->m_iDefenseModifier = GetDefenseModifier();
    pkData->m_bWorkedOverride = (pkData->m_bWorkedOverride & true) | (GameCore::City::Placement::IsValidFoundLocation(static_cast<GameCore::PlayerTypes>(-1), GetX(), GetY()) == static_cast<GameCore::City::Placement::PLACEMENT_RESULT>(1));
    pkData->m_bWorkedOverride = (pkData->m_bWorkedOverride & true) | (IsForcedWorkedState() << true);
}

} // namespace GameCore::Cache::Map::Plot

#ifdef _MSC_VER

namespace GameCore::Cache::Map::Plot {

void Instance::Fill(GameCore::Map::Plot::Reflection::CityAttributes1* data, bool) const {
    *data = GetCityAttributes().m_kValues;
}

} // namespace GameCore::Cache::Map::Plot
#endif

#ifdef _MSC_VER
#include "Host/Windows/PlotProperties.inl"
namespace GameCore::Cache::Map::Plot {

void Instance::SetCachedProperties(uint key, const ::Data::VariantContainer& source) {
    if (!m_pkCachedProperties) m_pkCachedProperties = new ::Data::TypedVariantVectorMap;
    ::Data::CopyPlotProperty(*m_pkCachedProperties, key, source);
}

} // namespace GameCore::Cache::Map::Plot
#endif

namespace GameCore::Cache::Map::Plot {

// The empty map uses the host's constructor and destructor. Keep its
// static initialization with the two accessors that return it.
static ::Data::TypedVariantVectorMap ms_kEmptyProperties;

// Linux XP2 RVA 0x27f8bf0
const GameCore::Map::Plot::Instance::PropertyMap & Instance::GetCachedProperties() const {
    return m_pkCachedProperties ? *m_pkCachedProperties : ms_kEmptyProperties;
}

// Linux XP2 RVA 0x27f8c10
const GameCore::Map::Plot::Instance::PropertyMap & Instance::GetCachedProperties(uint hKey) const {
    if (m_pkCachedProperties) {
        auto* variant = m_pkCachedProperties->FindVariant(hKey);
        if (variant) {
            auto* properties = static_cast<::Data::TypedVariantKeyedContainer*>(*variant);
            if (properties) return *properties;
        }
    }
    return ms_kEmptyProperties;
}

} // namespace GameCore::Cache::Map::Plot
