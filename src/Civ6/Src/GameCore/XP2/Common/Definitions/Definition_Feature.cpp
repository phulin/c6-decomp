#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include <utility>
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/Feature.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/FeatureHash.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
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
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_CityPlots.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Plot_Instance.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Upgrade_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_PlotYields.h"
#include "CivTech/Libs/Math/Common/Math_HexGrid.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/ActionEvalVector.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CityKnowledge.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CityKnowledgeOwner.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CivKnowledge.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CivArmyKnowledge.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.parts/CollectionIndexData.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Handle.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/CultureAiAnalyzers.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.parts/DiplomaticEvaluators.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/DiplomaticActionHandler.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/DiplomaticState.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/GrandStrategicRegions.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/StateVector.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/TargetList.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/TargetsIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/TargetListAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Trade.parts/City.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/TradeKnowledge.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Visibility_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress_Resolutions.parts/Resolution.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature_Remove.parts/Feature_Remove.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature_XP2.parts/Feature_XP2.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernmentSlot.parts/GovernmentSlot.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government_XP2.parts/Government_XP2.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidBuildUnit.parts/Improvement_ValidBuildUnit.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy_XP1.parts/Policy_XP1.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_BuildingCost.parts/ProjectBuildingCost.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_XP2.parts/ProjectBuilding.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_Harvest.parts/HarvestPrerequisite.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TerrainClass.parts/TerrainClass.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotion.parts/UnitPromotion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionClass.parts/UnitPromotionClass.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_XP2.parts/Unit_XP2Resources.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_XP2.parts/Unit_XP2Disasters.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/EconomicParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersTrade.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/BombardParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/BarbarianCampParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/TreasuryParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersGoodyHut.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/RiverDefense.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersStrategy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersCapture.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/CombatParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersUnitProduction.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/CostEscalation.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.parts/Volcano.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstanceIsPlot.inl"
#include "Reconstruction/src/GameCore/Map/PlotIndex.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstancePlotXY.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/ContinentAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/GeographyAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/FeatureAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/LandmassAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/ImprovementOwner.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/UnitCount.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/RouteType.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/CollectorDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.parts/OneOffID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/OffMapSpy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.parts/EmergencyReference.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValueLoad.inl"
#include "CivTech/Libs/Types/Types_BlockAllocator.parts/BlockAllocator.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/BufferVector.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/FixedBuffer.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/ActionEvalVector.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/ArmyKnowledge.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.parts/BeliefAnalysisJob.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.parts/CityBuild.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.parts/CityEvaluationJob.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CityKnowledge.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/CityPlanner.auto.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/GrandStrategic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.parts/Military.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/PolicyAnalyzer.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.parts/Religious.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.parts/Research.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/ResolutionAnalyzer.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/RockBandAnalyzer.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/StateVector.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/TargetList.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/Targets.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.parts/TechAnalyzer.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/TriggeredTransition.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitProduction.parts/UnitProduction.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/VictoryStrategy.parts/VictoryStrategy.auto.inl"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature_AdjacentYield.parts/Feature_AdjacentYield.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature_Remove.parts/Feature_Remove.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature_XP2.parts/Feature_XP2.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernmentSlot.parts/GovernmentSlot.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government_SlotCount.parts/Government_SlotCount.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government_XP2.parts/Government_XP2.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkSlotType.parts/GreatWorkSlotType.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidBuildUnit.parts/Improvement_ValidBuildUnit.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidResource.parts/Improvement_ValidResource.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_YieldChange.parts/Improvement_YieldChange.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy_XP1.parts/Policy_XP1.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ProjectPrereq.parts/ProjectPrereq.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_BuildingCost.parts/Project_BuildingCost.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_GreatPersonPoint.parts/Project_GreatPersonPoint.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_XP1.parts/Project_XP1.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_XP2.parts/Project_XP2.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_Harvest.parts/Resource_Harvest.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_ValidFeature.parts/Resource_ValidFeature.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TerrainClass.parts/TerrainClass.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitCapture.parts/UnitCapture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotion.parts/UnitPromotion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionClass.parts/UnitPromotionClass.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitUpgrade.parts/UnitUpgrade.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_MODE.parts/Unit_MODE.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_XP2.parts/Unit_XP2.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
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
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.parts/Eruption.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.parts/IRiverDataModel.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.parts/Manager.auto.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedRiver.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Sparse_Plot_Vector.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.parts/Instance.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/BeliefYield.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/CapturedSpy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/CityWithSources.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/Espionage.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/MissionHistoryRecord.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/ReligionBuildingYieldModifier.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_WMDs.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.parts/StormID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_DatabaseUtility.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_MetaDataProvider.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_PlotYields.parts/PlotYieldData.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TextProvider.inl"
#include "CivTech/Libs/Math/Common/Math_HexGrid.parts/GridPolicy_Base.auto.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartBiasFeature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature_UnitMovement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature_UnitMovement.parts/Feature_UnitMovement.auto.inl"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class FeatureAddCivicReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::FeatureAddCivicReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2292990
    static const char * GetPropertySql();
    // XP2 declaration 0x22929c0
    static void AssignProperty(GameCore::Definition::Feature * feature, const GameCore::Definition::Civic * addCivicReference);
};

inline const char * FeatureAddCivicReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Civics as T1 "
           "inner join Features as T2 on T2.AddCivic = T1.CivicType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void FeatureAddCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::Feature * row, const GameCore::Definition::Civic * value) {
    row->SetAddCivicReference(value);
}

class FeatureAdjacentFeaturesPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::FeatureAdjacentFeaturesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature> > {
public:
    // XP2 declaration 0x22929e0
    static const char * GetPropertySql();
    // XP2 declaration 0x22929f0
    static void AssignProperty(GameCore::Definition::Feature * feature, GameCore::Definition::FeatureReferenceCollection && adjacentFeatures);
};

inline const char * FeatureAdjacentFeaturesPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Features as T1 "
           "inner join Feature_AdjacentFeatures as T2 on T2.FeatureTypeAdjacent = T1.FeatureType "
           "inner join Features as T3 on T3.FeatureType = T2.FeatureType "
           "where T3.rowid = ? ORDER BY T1.rowid ASC";
}

inline void FeatureAdjacentFeaturesPropertyBuilder::AssignProperty(Feature * feature, FeatureReferenceCollection && adjacentFeatures) {
    feature->SetAdjacentFeatures(std::move(adjacentFeatures));
}

class FeatureAdjacentTerrainsPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::FeatureAdjacentTerrainsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain> > {
public:
    // XP2 declaration 0x2292a10
    static const char * GetPropertySql();
    // XP2 declaration 0x2292a20
    static void AssignProperty(GameCore::Definition::Feature * feature, GameCore::Definition::TerrainReferenceCollection && adjacentTerrains);
};

inline const char * FeatureAdjacentTerrainsPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Terrains as T1 "
           "inner join Feature_AdjacentTerrains as T2 on T2.TerrainType = T1.TerrainType "
           "inner join Features as T3 on T3.FeatureType = T2.FeatureType "
           "where T3.rowid = ? ORDER BY T1.rowid ASC";
}

inline void FeatureAdjacentTerrainsPropertyBuilder::AssignProperty(Feature * feature, TerrainReferenceCollection && adjacentTerrains) {
    feature->SetAdjacentTerrains(std::move(adjacentTerrains));
}

class FeatureAdjacentYieldsPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::FeatureAdjacentYieldsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature_AdjacentYield> > {
public:
    // XP2 declaration 0x2292a40
    static const char * GetPropertySql();
    // XP2 declaration 0x2292ad0
    static void AssignProperty(GameCore::Definition::Feature * feature, GameCore::Definition::Feature_AdjacentYieldReferenceCollection && adjacentYields);
};

inline const char * FeatureAdjacentYieldsPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Feature_AdjacentYields as T1 "
           "inner join Features as T2 on T2.FeatureType = T1.FeatureType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

inline void FeatureAdjacentYieldsPropertyBuilder::AssignProperty(Feature * feature, Feature_AdjacentYieldReferenceCollection && adjacentYields) {
    feature->SetAdjacentYields(std::move(adjacentYields));
}

class FeatureFeatureRemoveCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::FeatureFeatureRemoveCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature_Remove> > {
public:
    // XP2 declaration 0x2292dc0
    static const char * GetPropertySql();
    // XP2 declaration 0x2292e50
    static void AssignProperty(GameCore::Definition::Feature * feature, GameCore::Definition::Feature_RemoveReferenceCollection && featureRemoveCollection);
};

inline const char * FeatureFeatureRemoveCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Feature_Removes as T1 "
           "inner join Features as T2 on T2.FeatureType = T1.FeatureType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

inline void FeatureFeatureRemoveCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Feature * feature, GameCore::Definition::Feature_RemoveReferenceCollection && featureRemoveCollection) {
    feature->SetFeatureRemoveCollection(std::move(featureRemoveCollection));
}

class FeatureNotAdjacentTerrainsPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::FeatureNotAdjacentTerrainsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain> > {
public:
    // XP2 declaration 0x2293140
    static const char * GetPropertySql();
    // XP2 declaration 0x2293150
    static void AssignProperty(GameCore::Definition::Feature * feature, GameCore::Definition::TerrainReferenceCollection && notAdjacentTerrains);
};

inline const char * FeatureNotAdjacentTerrainsPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Terrains as T1 "
           "inner join Feature_NotAdjacentTerrains as T2 on T2.TerrainType = T1.TerrainType "
           "inner join Features as T3 on T3.FeatureType = T2.FeatureType "
           "where T3.rowid = ? ORDER BY T1.rowid ASC";
}

inline void FeatureNotAdjacentTerrainsPropertyBuilder::AssignProperty(Feature * feature, TerrainReferenceCollection && notAdjacentTerrains) {
    feature->SetNotAdjacentTerrains(std::move(notAdjacentTerrains));
}

class FeatureNotNearFeaturesPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::FeatureNotNearFeaturesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature> > {
public:
    // XP2 declaration 0x2293170
    static const char * GetPropertySql();
    // XP2 declaration 0x2293180
    static void AssignProperty(GameCore::Definition::Feature * feature, GameCore::Definition::FeatureReferenceCollection && notNearFeatures);
};

inline const char * FeatureNotNearFeaturesPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Features as T1 "
           "inner join Feature_NotNearFeatures as T2 on T2.FeatureTypeAvoid = T1.FeatureType "
           "inner join Features as T3 on T3.FeatureType = T2.FeatureType "
           "where T3.rowid = ? ORDER BY T1.rowid ASC";
}

inline void FeatureNotNearFeaturesPropertyBuilder::AssignProperty(Feature * feature, FeatureReferenceCollection && notNearFeatures) {
    feature->SetNotNearFeatures(std::move(notNearFeatures));
}

class FeatureRemoveTechReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::FeatureRemoveTechReferencePropertyBuilder> {
public:
    // XP2 declaration 0x22931a0
    static const char * GetPropertySql();
    // XP2 declaration 0x22931b0
    static void AssignProperty(GameCore::Definition::Feature * feature, const GameCore::Definition::Technology * removeTechReference);
};

inline const char * FeatureRemoveTechReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Technologies as T1 "
           "inner join Features as T2 on T2.RemoveTech = T1.TechnologyType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void FeatureRemoveTechReferencePropertyBuilder::AssignProperty(GameCore::Definition::Feature * row, const GameCore::Definition::Technology * value) {
    row->SetRemoveTechReference(value);
}

class FeatureStartBiasFeatureCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::FeatureStartBiasFeatureCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasFeature> > {
public:
    // XP2 declaration 0x22931d0
    static const char * GetPropertySql();
    // XP2 declaration 0x22931e0
    static void AssignProperty(GameCore::Definition::Feature * feature, GameCore::Definition::StartBiasFeatureReferenceCollection && startBiasFeatureCollection);
};

inline const char * FeatureStartBiasFeatureCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from StartBiasFeatures as T1 "
           "inner join Features as T2 on T2.FeatureType = T1.FeatureType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

inline void FeatureStartBiasFeatureCollectionPropertyBuilder::AssignProperty(Feature * feature, StartBiasFeatureReferenceCollection && startBiasFeatureCollection) {
    feature->SetStartBiasFeatureCollection(std::move(startBiasFeatureCollection));
}

class FeatureUnitMovementsPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::FeatureUnitMovementsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature_UnitMovement> > {
public:
    // XP2 declaration 0x2293200
    static const char * GetPropertySql();
    // XP2 declaration 0x2293290
    static void AssignProperty(GameCore::Definition::Feature * feature, GameCore::Definition::Feature_UnitMovementReferenceCollection && unitMovements);
};

inline const char * FeatureUnitMovementsPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Feature_UnitMovements as T1 "
           "inner join Features as T2 on T2.FeatureType = T1.FeatureType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

inline void FeatureUnitMovementsPropertyBuilder::AssignProperty(Feature * feature, Feature_UnitMovementReferenceCollection && unitMovements) {
    feature->SetUnitMovements(std::move(unitMovements));
}

class FeatureValidTerrainsPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::FeatureValidTerrainsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain> > {
public:
    // XP2 declaration 0x2293580
    static const char * GetPropertySql();
    // XP2 declaration 0x2293590
    static void AssignProperty(GameCore::Definition::Feature * feature, GameCore::Definition::TerrainReferenceCollection && validTerrains);
};

inline const char * FeatureValidTerrainsPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Terrains as T1 "
           "inner join Feature_ValidTerrains as T2 on T2.TerrainType = T1.TerrainType "
           "inner join Features as T3 on T3.FeatureType = T2.FeatureType "
           "where T3.rowid = ? ORDER BY T1.rowid ASC";
}

inline void FeatureValidTerrainsPropertyBuilder::AssignProperty(Feature * feature, TerrainReferenceCollection && validTerrains) {
    feature->SetValidTerrains(std::move(validTerrains));
}

class FeatureYieldChangesPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::FeatureYieldChangesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature_YieldChange> > {
public:
    // XP2 declaration 0x22935b0
    static const char * GetPropertySql();
    // XP2 declaration 0x2293640
    static void AssignProperty(GameCore::Definition::Feature * feature, GameCore::Definition::Feature_YieldChangeReferenceCollection && yieldChanges);
};

inline const char * FeatureYieldChangesPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Feature_YieldChanges as T1 "
           "inner join Features as T2 on T2.FeatureType = T1.FeatureType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

inline void FeatureYieldChangesPropertyBuilder::AssignProperty(Feature * feature, Feature_YieldChangeReferenceCollection && yieldChanges) {
    feature->SetYieldChanges(std::move(yieldChanges));
}

// Linux XP2 RVA 0x227bce0
// Linux XP2 RVA 0x227bdd0

// Linux XP2 RVA 0x21f8940
void Feature::SetAddCivic(const char * addCivic) {
    if (addCivic) {
        m_AddCivic = ::String::Basic(addCivic);
        m_AddCivicHash = GameCore::Utilities::MakeHash(addCivic);
    } else {
        m_AddCivic.Clear();
        m_AddCivicHash = 0;
    }
}

// Linux XP2 RVA 0x21f89c0
void Feature::SetCustomPlacement(const char * customPlacement) {
    if (customPlacement) m_CustomPlacement = ::String::Basic(customPlacement);
    else m_CustomPlacement.Clear();
}

// Linux XP2 RVA 0x21f8a20
void Feature::SetDescription(const char * description) {
    if (description) m_Description = ::String::Basic(description);
    else m_Description.Clear();
}

// Linux XP2 RVA 0x21f8ae0
void Feature::SetQuote(const char * quote) {
    if (quote) m_Quote = ::String::Basic(quote);
    else m_Quote.Clear();
}

// Linux XP2 RVA 0x21f8b50
void Feature::SetQuoteAudio(const char * quoteAudio) {
    if (quoteAudio) m_QuoteAudio = ::String::Basic(quoteAudio);
    else m_QuoteAudio.Clear();
}

// Linux XP2 RVA 0x21f8bc0
void Feature::SetRemoveTech(const char * removeTech) {
    if (removeTech) {
        m_RemoveTech = ::String::Basic(removeTech);
        m_RemoveTechHash = GameCore::Utilities::MakeHash(removeTech);
    } else {
        m_RemoveTech.Clear();
        m_RemoveTechHash = 0;
    }
}

// Linux XP2 RVA 0x21f8c40
GameCore::Definition::Feature * FeatureCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2233700
    auto* row = new Feature();
    row->SetDatabaseRowId(query->GetInt(0));
    if (query->ColumnType(1) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetAddCivic(nullptr);
    } else {
        row->SetAddCivic(query->GetText(1));
    }
    row->SetIsAddsFreshWater(query->GetBool(2));
    row->SetIsAdjacent(query->GetBool(3));
    row->SetAntiquityPriority(query->GetInt(4));
    row->SetAppeal(query->GetInt(5));
    row->SetIsCoast(query->GetBool(6));
    if (query->ColumnType(7) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetCustomPlacement(nullptr);
    } else {
        row->SetCustomPlacement(query->GetText(7));
    }
    row->SetDangerValue(query->GetInt(8));
    row->SetDefenseModifier(query->GetInt(9));
    if (query->ColumnType(10) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetDescription(nullptr);
    } else {
        row->SetDescription(query->GetText(10));
    }
    row->SetIsDoubleAdjacentTerrainYield(query->GetBool(11));
    row->SetFeatureType(query->GetText(12));
    row->SetIsFollowRulesInWB(query->GetBool(13));
    row->SetIsForest(query->GetBool(14));
    row->SetIsImpassable(query->GetBool(15));
    row->SetIsLake(query->GetBool(16));
    row->SetMaxDistanceLand(query->GetInt(17));
    row->SetMinDistanceLand(query->GetInt(18));
    row->SetMinDistanceNW(query->GetInt(19));
    row->SetMovementChange(query->GetInt(20));
    row->SetName(query->GetText(21));
    row->SetIsNaturalWonder(query->GetBool(22));
    row->SetIsNoAdjacentFeatures(query->GetBool(23));
    row->SetIsNoCoast(query->GetBool(24));
    row->SetIsNoResource(query->GetBool(25));
    row->SetIsNoRiver(query->GetBool(26));
    row->SetIsNotCliff(query->GetBool(27));
    row->SetIsNotNearFeature(query->GetBool(28));
    if (query->ColumnType(29) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetQuote(nullptr);
    } else {
        row->SetQuote(query->GetText(29));
    }
    if (query->ColumnType(30) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetQuoteAudio(nullptr);
    } else {
        row->SetQuoteAudio(query->GetText(30));
    }
    row->SetIsRemovable(query->GetBool(31));
    if (query->ColumnType(32) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetRemoveTech(nullptr);
    } else {
        row->SetRemoveTech(query->GetText(32));
    }
    row->SetIsRequiresRiver(query->GetBool(33));
    row->SetIsSettlement(query->GetBool(34));
    row->SetSightThroughModifier(query->GetInt(35));
    row->SetTiles(query->GetInt(36));
    return row;
}

// Linux XP2 RVA 0x21f9160
void ResolveReferences_FeatureAddCivicReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::FeatureCollection & rows, const GameCore::Definition::CivicCollection & targets) {
    FeatureAddCivicReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f9170
void ResolveReferences_FeatureAdjacentFeatures(::Database::IDatabaseConnection1 * db, GameCore::Definition::FeatureCollection & rows, const GameCore::Definition::FeatureCollection & targets) {
    FeatureAdjacentFeaturesPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f9180
void ResolveReferences_FeatureAdjacentTerrains(::Database::IDatabaseConnection1 * db, GameCore::Definition::FeatureCollection & rows, const GameCore::Definition::TerrainCollection & targets) {
    FeatureAdjacentTerrainsPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f9190
void ResolveReferences_FeatureAdjacentYields(::Database::IDatabaseConnection1 * db, GameCore::Definition::FeatureCollection & rows, const GameCore::Definition::Feature_AdjacentYieldCollection & targets) {
    FeatureAdjacentYieldsPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f91a0
void ResolveReferences_FeatureFeatureRemoveCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::FeatureCollection & rows, const GameCore::Definition::Feature_RemoveCollection & targets) {
    FeatureFeatureRemoveCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f91b0
void ResolveReferences_FeatureNotAdjacentTerrains(::Database::IDatabaseConnection1 * db, GameCore::Definition::FeatureCollection & rows, const GameCore::Definition::TerrainCollection & targets) {
    FeatureNotAdjacentTerrainsPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f91c0
void ResolveReferences_FeatureNotNearFeatures(::Database::IDatabaseConnection1 * db, GameCore::Definition::FeatureCollection & rows, const GameCore::Definition::FeatureCollection & targets) {
    FeatureNotNearFeaturesPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f91d0
void ResolveReferences_FeatureRemoveTechReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::FeatureCollection & rows, const GameCore::Definition::TechnologyCollection & targets) {
    FeatureRemoveTechReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f91e0
void ResolveReferences_FeatureStartBiasFeatureCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::FeatureCollection & rows, const GameCore::Definition::StartBiasFeatureCollection & targets) {
    FeatureStartBiasFeatureCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f91f0
void ResolveReferences_FeatureUnitMovements(::Database::IDatabaseConnection1 * db, GameCore::Definition::FeatureCollection & rows, const GameCore::Definition::Feature_UnitMovementCollection & targets) {
    FeatureUnitMovementsPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f9200
void ResolveReferences_FeatureValidTerrains(::Database::IDatabaseConnection1 * db, GameCore::Definition::FeatureCollection & rows, const GameCore::Definition::TerrainCollection & targets) {
    FeatureValidTerrainsPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f9210
void ResolveReferences_FeatureYieldChanges(::Database::IDatabaseConnection1 * db, GameCore::Definition::FeatureCollection & rows, const GameCore::Definition::Feature_YieldChangeCollection & targets) {
    FeatureYieldChangesPropertyBuilder::ResolveReferences(db, rows, targets);
}

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/Feature.auto.inl"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f8a80
void Feature::SetFeatureType(const char * featureType) {
    if (featureType) {
        m_FeatureType = featureType;
        m_FeatureTypeHash = GameCore::Utilities::MakeHash(featureType);
    } else {
        m_FeatureType.Empty();
        m_FeatureTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21f8ac0
void Feature::SetName(const char * name) {
    if (name) m_Name = name;
    else m_Name.Empty();
}

// Linux XP2 RVA 0x21f9140
const char * FeatureCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Features";
}

// Linux XP2 RVA 0x21f9150
const char * FeatureCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AddCivic, AddsFreshWater, Adjacent, AntiquityPriority, Appeal, Coast, CustomPlacement,"
           " DangerValue, DefenseModifier, Description, DoubleAdjacentTerrainYield, FeatureType, "
           "FollowRulesInWB, Forest, Impassable, Lake, MaxDistanceLand, MinDistanceLand, MinDistanceNW, "
           "MovementChange, Name, NaturalWonder, NoAdjacentFeatures, NoCoast, NoResource, NoRiver, NotCliff, "
           "NotNearFeature, Quote, QuoteAudio, Removable, RemoveTech, RequiresRiver, Settlement, "
           "SightThroughModifier, Tiles FROM Features ORDER BY rowid";
}

} // namespace GameCore::Definition
