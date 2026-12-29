#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Reconstruction/src/ASL/StdLib/Sort.inl"
#ifdef C6_LINUX
// Instantiate the copy here so XP2's callers retain their exception cleanups.
#include "Reconstruction/src/FixedPointTCopy.inl"
#else
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#endif
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CityKnowledge.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CivKnowledge.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAiCongressSupport.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAiProjectModifiers.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/GrandStrategicUnitProduction.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/ReligiousManager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameCollectionAnalyzers.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_CityPlots.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Combat.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Adjacency_YieldChange.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AppealHousingChange.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/Building.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingRegionalRange.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_GreatPersonPoint.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_GreatWork.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_YieldChange.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Reconstruction/src/GameCore/Definition/DefinitionCollectionWithTypeIndexIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/District.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_Adjacency.parts/District_Adjacency.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_GreatPersonPoint.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_GreatPersonPoint.parts/District_GreatPersonPointValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_XP2.parts/District_XP2Value.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyScoreSource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature_AdjacentYield.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature_Remove.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature_YieldChange.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernmentSlot.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government_SlotCount.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorCannotAssign.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.parts/GreatPersonClassDistrictValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkObjectType.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkSlotType.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementBuild.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementDefense.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_Adjacency.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_Tourism.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidBuildUnit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidBuildUnit.parts/Improvement_ValidBuildUnit.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidResource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_YieldChange.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy.parts/Policy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy_XP1.parts/Policy_XP1.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/Project.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_XP2.parts/ProjectBuilding.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_BuildingCost.parts/ProjectBuildingCost.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ProjectPrereq.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/ProjectSpaceRace.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_BuildingCost.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_GreatPersonPoint.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_XP1.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PseudoYield.parts/PseudoYield.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resolution.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/Resource.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/ResourceDistrictValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_Consumption.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_Harvest.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_ValidFeature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_YieldChange.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TerrainClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain_YieldChange.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitCapture.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitUpgrade.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_MODE.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersDistrictValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_NationalParks.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributesWonder.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Reconstruction/src/GameCore/Map/PlotIndex.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.parts/InstanceDistrictValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/ObjectPairingManager.h"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Eras.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/ErasAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Improvements.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceResources.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerMinorIDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_WMDs.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/XP2/Common/Requirement_Results.h"
#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Reconstruction/inc/GameCore/Rules/Era/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Era.h"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Era_Shared.h"
#include "Reconstruction/inc/GameCore/Rules/Units/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Units.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Unit_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Upgrade_Manager.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_PlotYields.h"
#include "CivTech/Libs/Math/Common/Math_Hex.parts/HEXVecConstructors.inl"
#include "CivTech/Libs/Math/Common/Math_Hex.parts/HEXVec_i.inl"
#include "CivTech/Libs/Math/Common/Math_HexGrid.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/ActionEvalVector.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BoostSupport.parts/BoostSupport.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CityKnowledgeOwner.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CivArmyKnowledge.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.parts/CollectionIndexData.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Handle.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/CultureAiAnalyzers.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/CultureAi.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.parts/DiplomaticEvaluators.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.parts/Diplomatic.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/DiplomaticActionHandler.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/DiplomaticState.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.parts/GameEffectAnalysis.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAiUnitEfficiency.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAi.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/WarKnowledgeOpponent.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/World_Congress_Resolutions.parts/Resolution.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_GreatWork.parts/Building_GreatWork.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_XP2.parts/Building_XP2Maintenance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_XP2.parts/BuildingPower.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_XP2.parts/Building_XP2.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/CivicCosts.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/Civic.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/CivicReferences.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictPlacement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictOnePerCity.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictTravel.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictHolyCity.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictCapture.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance.parts/EmergencyAlliance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance.parts/EmergencyAllianceText.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance_XP2.parts/EmergencyAlliance_XP2.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance_XP2.parts/EmergencyAlliance_XP2Scores.inl"
#include "Reconstruction/src/GameCore/Definition/GrievanceEra.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.parts/EraReferences.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.parts/Era.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/FeatureRemovalTech.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/FeatureHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/Feature.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature_Remove.parts/Feature_Remove.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature_XP2.parts/Feature_XP2.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernmentSlot.parts/GovernmentSlot.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government_XP2.parts/Government_XP2.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.parts/Governor.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotion.parts/GovernorPromotion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.parts/GreatPersonClassName.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.parts/GreatPersonClass.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkObjectType.parts/GreatWorkObjectType.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/Improvement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementTerritory.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_Adjacency.parts/Improvement_Adjacency.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_Tourism.parts/ImprovementTourismSource.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_Tourism.parts/ImprovementTourismPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidResource.parts/Improvement_ValidResource.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/ProjectDistrict.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/ProjectTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resolution.parts/ResolutionEras.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resolution.parts/Resolution.inl"
#include "Reconstruction/src/GameCore/Definition/TechGoalPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_Consumption.parts/Resource_Consumption.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_Consumption.parts/ResourcePower.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_Harvest.parts/HarvestPrerequisite.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/TechnologyCosts.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/TechnologyReferences.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/Technology.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TerrainClass.parts/TerrainClass.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitCombatRange.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitSettlement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitMeleeStrength.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitEvangelize.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitMaintenance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitPseudoYield.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitProductionTraits.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitAiInfoCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotion.parts/UnitPromotion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionClass.parts/UnitPromotionClass.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_XP2.parts/Unit_XP2Resources.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_XP2.parts/Unit_XP2Disasters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.parts/Yield.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.parts/InstanceProposal.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/InstanceLocation.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.parts/DroughtID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.parts/InstanceData.inl"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.parts/InstanceState.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.parts/InstanceEstablished.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.parts/Volcano.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.parts/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.parts/Hexspace_Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstanceIsPlot.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstancePlotXY.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.parts/Instance.inl"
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
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Sparse_Plot_Vector.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.parts/CoastalLowlandDataHandler.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.parts/UnitContainer.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/CollectorDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.parts/OneOffID.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/UrbanDefenses.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/CitiesOwner.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/Culture.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/DiplomacyPlayerAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/Diplomacy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/GrievanceDecay.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/Districts.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Eras.parts/Eras.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/EspionageAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/ReligionAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/ScoringAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceCultureAI.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceScratch.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/HeroesAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/AliveIDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerTeams.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerLocalPlayer.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/OffMapSpy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.parts/ResourcesAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.parts/Treasury.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.parts/TreasuryUnitMaintenance.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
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
#include "CivTech/Libs/Types/Types_HashTable.parts/ConstHashTableForwardIterator.inl"
#include "CivTech/Libs/Types/Types_BitField.parts/DynamicBitField.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/ActionEvalVector.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/AiTarget.auto.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/WarKnowledge.auto.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.parts/Placement.auto.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/Civic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/District.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_Adjacency.parts/District_Adjacency.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_GreatPersonPoint.parts/District_GreatPersonPoint.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_XP2.parts/District_XP2.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance.parts/EmergencyAlliance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance_XP2.parts/EmergencyAlliance_XP2.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyScoreSource.parts/EmergencyScoreSource.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.parts/Era.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/Feature.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature_AdjacentYield.parts/Feature_AdjacentYield.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature_Remove.parts/Feature_Remove.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature_XP2.parts/Feature_XP2.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature_YieldChange.parts/Feature_YieldChange.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government.parts/Government.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernmentSlot.parts/GovernmentSlot.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government_SlotCount.parts/Government_SlotCount.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government_XP2.parts/Government_XP2.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.parts/Governor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorCannotAssign.parts/GovernorCannotAssign.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotion.parts/GovernorPromotion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.parts/GreatPersonClass.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkObjectType.parts/GreatWorkObjectType.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkSlotType.parts/GreatWorkSlotType.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/Project.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ProjectPrereq.parts/ProjectPrereq.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_BuildingCost.parts/Project_BuildingCost.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_GreatPersonPoint.parts/Project_GreatPersonPoint.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_XP1.parts/Project_XP1.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_XP2.parts/Project_XP2.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PseudoYield.parts/PseudoYield.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resolution.parts/Resolution.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/Resource.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_Consumption.parts/Resource_Consumption.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_Harvest.parts/Resource_Harvest.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_ValidFeature.parts/Resource_ValidFeature.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_YieldChange.parts/Resource_YieldChange.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/Technology.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TerrainClass.parts/TerrainClass.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain_YieldChange.parts/Terrain_YieldChange.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitCapture.parts/UnitCapture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotion.parts/UnitPromotion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionClass.parts/UnitPromotionClass.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitUpgrade.parts/UnitUpgrade.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_MODE.parts/Unit_MODE.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_XP2.parts/Unit_XP2.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.parts/Yield.auto.inl"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Instance.parts/Instance.auto.inl"
#include "Reconstruction/inc/Data/TypedVariantManager.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/ItemCreator.hpp"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/ItemCreatorArray.hpp"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/ItemCreatorMap.hpp"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/PendingDeal.hpp"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/PendingDealList.hpp"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/PlayerDeals.hpp"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/PlayerDealsArray.hpp"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/PlayerWorkingDeals.hpp"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/PlayerWorkingDealsArray.hpp"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/WorkingDeal.hpp"
#include "Reconstruction/inc/GameCore/Diplomacy/Deal/_INTERNAL/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Agreements.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Captive.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Favor.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Gold.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_GreatWork.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Session.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_MakeDeal.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_MakeDemand.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_DiplomacyDeal.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_Manager.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.inl"
#include "Civ6/Src/GameCore/Shared/Base/Notifications/Notification_DiplomacySession.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Reconstruction/inc/Serialization/Functions.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.parts/DroughtID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.parts/Instance.auto.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Game_NationalParks.parts/ParkData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.parts/Eruption.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.parts/Ice.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.parts/Manager.auto.inl"
#include "Reconstruction/auto/GameCore/Map/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributes.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.parts/IRiverDataModel.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedRiver.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.parts/CoastalLowlandDataHandler.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.parts/CoastalLowlandDataModel.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/BeliefYield.auto.inl"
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
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/DistrictID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictUnlockCivic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictUnlockTech.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/Districts.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Eras.parts/Eras.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/Espionage.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaForCivic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Visibility.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Initializer.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/FeatureUnlock.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/GreatWorkObjectTourismModifier.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Improvements.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/MissionHistoryRecord.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/PolicyFavor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/ReligionBuildingYieldModifier.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.parts/Resources.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/TourismIntoFavor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.parts/Treasury.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.parts/Units.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_WMDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Requirement_Results.inl"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Units_Shared.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitReplace.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/SightModifiers.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.inl"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_DatabaseUtility.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_MetaDataProvider.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_PlotYields.parts/PlotYieldData.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TextProvider.inl"
#include "CivTech/Libs/Math/Common/Math_Hex.parts/HEXVec_i.auto.inl"
#include "CivTech/Libs/Math/Common/Math_HexGrid.parts/GridPolicy_Base.auto.inl"
#include "Reconstruction/auto/Platform/Job.inl"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Repository.h"

#include <functional>
#include <type_traits>

namespace GameCore {
extern YieldTypes YIELD_PRODUCTION;
extern YieldTypes YIELD_GOLD;
extern YieldTypes YIELD_SCIENCE;
extern YieldTypes YIELD_CULTURE;
extern YieldTypes YIELD_FOOD;
extern PseudoYieldTypes PSEUDOYIELD_CITY_POPULATION;
extern PseudoYieldTypes PSEUDOYIELD_CITY_BASE;
extern PseudoYieldTypes PSEUDOYIELD_CITY_ORIGINAL_CAPITAL;
extern PseudoYieldTypes PSEUDOYIELD_HAPPINESS;
extern PseudoYieldTypes PSEUDOYIELD_GPP_SCIENTIST;
extern PseudoYieldTypes PSEUDOYIELD_GOLDENAGE_POINT;
extern PseudoYieldTypes PSEUDOYIELD_DIPLOMATIC_FAVOR;
extern PseudoYieldTypes PSEUDOYIELD_DIPLOMATIC_BONUS;
extern PseudoYieldTypes PSEUDOYIELD_UNIT_ARCHAEOLOGIST;
extern PseudoYieldTypes PSEUDOYIELD_WONDER;
extern PseudoYieldTypes PSEUDOYIELD_RESOURCE_LUXURY;
extern PseudoYieldTypes PSEUDOYIELD_CIVIC;
extern PseudoYieldTypes PSEUDOYIELD_TECHNOLOGY;
extern PseudoYieldTypes PSEUDOYIELD_DISTRICT;
extern PseudoYieldTypes PSEUDOYIELD_UNIT_NAVAL_COMBAT;
extern PseudoYieldTypes PSEUDOYIELD_UNIT_AIR_COMBAT;
extern PseudoYieldTypes PSEUDOYIELD_IMPROVEMENT;
extern PseudoYieldTypes PSEUDOYIELD_UNIT_COMBAT;
extern PseudoYieldTypes PSEUDOYIELD_UNIT_EXPLORER;
extern PseudoYieldTypes PSEUDOYIELD_UNIT_RELIGIOUS;
extern PseudoYieldTypes PSEUDOYIELD_UNIT_SETTLER;
extern PseudoYieldTypes PSEUDOYIELD_UNIT_SPY;
extern PseudoYieldTypes PSEUDOYIELD_UNIT_TRADE;
extern PseudoYieldTypes PSEUDOYIELD_SPACE_RACE;
extern PseudoYieldTypes PSEUDOYIELD_CITY_DEFENSES;
extern PseudoYieldTypes PSEUDOYIELD_CITY_DEFENDING_UNITS;
extern PseudoYieldTypes PSEUDOYIELD_TOURISM;
extern PseudoYieldTypes PSEUDOYIELD_NUCLEAR_WEAPON;
extern PseudoYieldTypes PSEUDOYIELD_DIPLOMATIC_VICTORY_POINT;
}

// XP2 accesses the modifier list without a cleanup edge at 0x21cbfd0 + 0xb4a.
using ModifierVector = ::Types::Vector<GameCore::AI::ModifierAnalyzer, ::Types::LinearAlloc::Default<1, 0>>;
// (conversion instantiation removed)

namespace GameCore::AI {

extern GameCore::AI::AiTargetType TARGET_CIVILIAN;
extern GameCore::AI::AiTargetType TARGET_NEUTRAL_CIVILIAN;

// Linux XP2 RVA 0x21d3750
GameCore::FixedPoint ValueManager::GetBestTradeRouteValue(const GameCore::Player::Instance * player) {
    return player->GetTargets().GetKnowledgeBase().GetTradeKnowledge().GetBestTradeCity().m_xTotalValue;
}

// Linux XP2 RVA 0x21d3220
GameCore::FixedPoint ValueManager::WarCost(
    GameCore::FixedPoint discountRate, int startTurn,
    const GameCore::Player::Instance & player, GameCore::PlayerTypes opponent) {
    GameCore::FixedPoint value{0};
    const auto & opponentPlayer =
        GameCore::Player::Manager::GetInstance().GetPlayer(opponent);
    const int myMilitaryStrength =
        player.GetStats().GetMilitaryStrength(static_cast<GameCore::DomainTypes>(-1), true);
    const int hisMilitaryStrength =
        opponentPlayer.GetStats().GetMilitaryStrength(static_cast<GameCore::DomainTypes>(-1), true);
    const int hisRegionalStrength = player.GetMilitaryAI().GetRegionalStrengthOf(opponent);
    if (static_cast<float>(hisRegionalStrength) < static_cast<float>(hisMilitaryStrength) * 0.25f) {
        value -= GameCore::FixedPoint{hisRegionalStrength};
    } else if (hisMilitaryStrength + 30 > myMilitaryStrength) {
        value -= GameCore::FixedPoint{std::min(hisMilitaryStrength, myMilitaryStrength)};
    }
    const int difference = static_cast<int>(static_cast<unsigned>(myMilitaryStrength) -
                                            static_cast<unsigned>(hisMilitaryStrength));
    value += GameCore::FixedPoint{
        difference * (myMilitaryStrength > hisMilitaryStrength ? 1 : 2)};
    for (auto * const & deal : GameCore::Diplomacy::Deal::Manager::GetPlayerDeals(player.GetID())) {
        if (!deal || deal->GetOtherPlayer(player.GetID()) != opponent) continue;
        for (const auto & dealItem : deal->GetItems()) {
            if (!dealItem || dealItem->IsExpired()) continue;
            value -= player.GetDiplomaticAI().EvaluateDealItem(*dealItem, false);
        }
    }
    return value;
}

// Linux XP2 RVA 0x21c7290
GameCore::FixedPoint ValueManager::NetValue(
    GameCore::BuildingTypes building, GameCore::FixedPoint discountRate,
    int startTurn, int endTurn, const GameCore::Player::Instance & player,
    const GameCore::City::Instance & city, const GameCore::PlotCoord & plot) {
    GameCore::FixedPoint runningTotal(0);
    bool isBuildingPillaged = false;
    if (startTurn > endTurn) return INVALID_PV;

    const auto & buildingDef = Definitions::GetBuildingDefinitions().At(static_cast<uint32_t>(building));
    if (plot.IsValid()) {
        const auto & owner = Context::Globals::GetPlayer(city.GetOwner());
        const GameCore::Map::Plot::Instance * const mapPlot = Context::Globals::GetMap()->GetPlot(plot);
        if (mapPlot) {
            GameCore::FeatureTypes plotFeature = mapPlot->GetFeatureType();
            if (plotFeature != static_cast<GameCore::FeatureTypes>(-1)) {
                bool mustRemove = !city.GetBuildQueue().GetValidFeatureForWonder(mapPlot->GetFeatureType());
                for (const auto & validFeature : buildingDef->GetValidFeatures()) {
                    if (validFeature && static_cast<GameCore::FeatureTypes>(validFeature->GetCollectionIndex()) == plotFeature)
                        mustRemove = false;
                }

                if (mustRemove) {
                    if (!Definitions::GetFeatureDefinitions().At(static_cast<uint32_t>(plotFeature))->IsRemovable()) {
                        const auto & xp2FeatureDefs = Definitions::GetFeature_XP2Definitions();
                        const GameCore::Definition::Feature_XP2 * const xp2FeatureInfo = xp2FeatureDefs.Find(
                            Definitions::GetFeatureDefinitions().At(static_cast<uint32_t>(plotFeature))
                                ->GetFeatureTypeHash());
                        if (!xp2FeatureInfo || !xp2FeatureInfo->IsValidWonderPlacement())
                            return GameCore::FixedPoint(0);
                    }
                    runningTotal += HarvestFeatureValue(plotFeature, discountRate, mapPlot, startTurn, endTurn, owner);
                }
            }

            GameCore::ResourceTypes plotResource = mapPlot->GetResourceType();
            if (plotResource != static_cast<GameCore::ResourceTypes>(-1) &&
                owner.GetResources().IsResourceVisible(plotResource)) {
                const auto * resourceDef = Definitions::GetResourceDefinitions().At(static_cast<uint32_t>(plotResource));
                if (resourceDef->GetHarvests().GetCount() == 0) return GameCore::FixedPoint(0);
                runningTotal += HarvestResourceValue(plotResource, discountRate, startTurn, endTurn, owner);
            }

            GameCore::ImprovementTypes plotImprovement = mapPlot->GetImprovementType();
            if (plotImprovement != static_cast<GameCore::ImprovementTypes>(-1) && !mapPlot->IsImprovementPillaged()) {
                GameCore::AI::AiMapChanges noChanges;
                runningTotal -= Value(plotImprovement, discountRate, startTurn, endTurn, mapPlot, city,
                                      noChanges);
                runningTotal -= GainResourceValue(owner, plotResource, -1, discountRate, startTurn, endTurn);
            }
        }
    } else if (city.GetBuildings().HasBuilding(building) &&
               (city.GetBuildings().IsPillaged(building) ||
                (city.GetCombat().GetHighestOuterDefenseDamage() > 0 &&
                 buildingDef->GetOuterDefenseHitPoints().IsValid() &&
                 buildingDef->GetOuterDefenseHitPoints().Get() > 0))) {
        isBuildingPillaged = true;
    }

    GameCore::AI::AiMapChanges changes;
    runningTotal += Value(building, discountRate, startTurn, endTurn, player, city, plot, changes);
    if (isBuildingPillaged) runningTotal *= GameCore::FixedPoint(2);
    return runningTotal;
}

// Linux XP2 RVA 0x21c31b0
GameCore::FixedPoint ValueManager::Value(
    GameCore::BuildingTypes building, GameCore::FixedPoint discountRate,
    int startTurn, int endTurn, const GameCore::Player::Instance & player,
    const GameCore::City::Instance & city, const GameCore::PlotCoord & plot,
    GameCore::AI::AiMapChanges & changes) {
    if (startTurn >= endTurn) return INVALID_PV;

    const auto & buildingDef = Definitions::GetBuildingDefinitions().At(static_cast<uint32_t>(building));
    const auto * buildingDefXp2 = Definitions::GetBuilding_XP2Definitions().Find(
        buildingDef->GetBuildingTypeHash());
    if (!buildingDef) return INVALID_PV;

    const auto & mods = Context::Globals::GetGame()->GetGlobalAi().GetBuildingModifierAnalyzers().at(
        static_cast<size_t>(building));
    GameCore::FixedPoint income(0);
    const auto & gameEras = GameCore::Game::Eras::Get();

    for (const auto * yieldChange : buildingDef->GetYieldChanges()) {
        if (!yieldChange) continue;

        const auto yieldType = static_cast<GameCore::YieldTypes>(
            yieldChange->GetYieldReference()->GetCollectionIndex());
        GameCore::FixedPoint cityModifier(1.0f + city.GetYieldModifier(yieldType) * 0.01f);
        GameCore::FixedPoint buildingModifier(
            1.0f + city.GetBuildings().GetYieldModifier(building, yieldType) * 0.01f);
        income += NormalizeYields(cityModifier * buildingModifier *
            GameCore::FixedPoint{yieldChange->GetYieldChange()}, yieldType, &player);

        GameCore::FixedPoint eraScore{0};
        if (buildingDef->GetGreatWorkCollection().GetCount()) {
            eraScore += NormalizePseudoYields(
                GameCore::FixedPoint(gameEras.GetPlayerEraScorePerCultureBuildingConstructed(city.GetOwner())),
                GameCore::PSEUDOYIELD_GOLDENAGE_POINT,
                &player, static_cast<GameCore::PlayerTypes>(-1));
        }
        if (yieldType == GameCore::YIELD_SCIENCE) {
            eraScore += NormalizePseudoYields(
                GameCore::FixedPoint(gameEras.GetPlayerEraScorePerScienceBuildingConstructed(city.GetOwner())),
                GameCore::PSEUDOYIELD_GOLDENAGE_POINT,
                &player, static_cast<GameCore::PlayerTypes>(-1));
        }
        if (buildingDef->GetPrereqDistrictReference() &&
            Definition::Utility::NameToDomainType(
                buildingDef->GetPrereqDistrictReference()->GetMilitaryDomainHash()) ==
                static_cast<GameCore::DomainTypes>(1)) {
            eraScore += NormalizePseudoYields(
                GameCore::FixedPoint(gameEras.GetPlayerEraScorePerAerodromeBuildingConstructed(city.GetOwner())),
                GameCore::PSEUDOYIELD_GOLDENAGE_POINT, &player, static_cast<GameCore::PlayerTypes>(-1));
        }
        const int INDUSTRIAL_ERA_CHRONOLOGY = 5;
        if ((buildingDef->GetPrereqTechReference() &&
             buildingDef->GetPrereqTechReference()->GetEraReference()->GetChronologyIndex() >=
                 INDUSTRIAL_ERA_CHRONOLOGY) ||
            (buildingDef->GetPrereqCivicReference() &&
             buildingDef->GetPrereqCivicReference()->GetEraReference()->GetChronologyIndex() >=
                 INDUSTRIAL_ERA_CHRONOLOGY)) {
            eraScore += NormalizePseudoYields(
                GameCore::FixedPoint(gameEras.GetPlayerEraScorePerIndustrialBuildingConstructed(city.GetOwner())),
                GameCore::PSEUDOYIELD_GOLDENAGE_POINT, &player, static_cast<GameCore::PlayerTypes>(-1));
        }
        income += eraScore;
    }

    const auto & cityBuildings = city.GetBuildings();
    for (auto * yieldDef : Definitions::GetYieldDefinitions()) {
        const auto yieldType = static_cast<GameCore::YieldTypes>(yieldDef->GetCollectionIndex());
        const int yieldChange = cityBuildings.GetYieldChange(building, yieldType);
        if (yieldChange <= 0) continue;
        income += NormalizeYields(GameCore::FixedPoint(yieldChange), yieldType, &player);
    }

    GameCore::Requirements::Results buildResults;
    city.GetBuildQueue().CanConstruct(building, buildResults, false, false, false, false, false);
    if (buildResults.NeededDistrict == static_cast<GameCore::DistrictTypes>(-1) &&
        buildResults.NeededCivic == static_cast<GameCore::CivicTypes>(-1) &&
        buildResults.NeededTech == static_cast<GameCore::TechTypes>(-1)) {
        income += GameCore::FixedPoint(static_cast<int>(player.GetEra()));
    }

    for (const auto & point : buildingDef->GetGreatPersonPointsReference()) {
        if (!point) continue;
        const auto * pseudoYield = point->GetGreatPersonClassReference()->GetPseudoYieldReference();
        if (!pseudoYield) continue;
        income += NormalizePseudoYields(GameCore::FixedPoint(point->GetPointsPerTurn()),
                                        static_cast<GameCore::PseudoYieldTypes>(pseudoYield->GetCollectionIndex()), &player,
                                        static_cast<GameCore::PlayerTypes>(-1));
    }

    if (buildingDef->IsIsWonder()) {
        income += NormalizePseudoYields(GameCore::FixedPoint(1), GameCore::PSEUDOYIELD_WONDER,
                                        &player, static_cast<GameCore::PlayerTypes>(-1));
        const auto era = GameCore::Rules::Era::Get().GetEraOfPrereqs(building);
        GameCore::MomentTypes moment = static_cast<GameCore::MomentTypes>(0xd455d571);
        if (era != static_cast<GameCore::EraTypes>(-1)) {
            const auto gameEra = player.GetEras().GetGameEra();
            if (GameCore::Rules::Era::Get().GetMaxEra(gameEra, era) == era)
                moment = static_cast<GameCore::MomentTypes>(0xd26a4edd);
        }
        const int points = GameCore::Game::History::Manager::Get().GetEraScore(moment, player.GetID());
        if (points > 0) {
            income += NormalizePseudoYields(GameCore::FixedPoint(points),
                                            GameCore::PSEUDOYIELD_GOLDENAGE_POINT, &player,
                                            static_cast<GameCore::PlayerTypes>(-1));
        }
    }

    if (buildingDef->GetOuterDefenseHitPoints().IsValid()) {
        GameCore::FixedPoint priority(0);
        if (city.GetDistricts().GetList().size() >= 2) priority += GameCore::FixedPoint(1);
        if (city.IsCapital()) priority += GameCore::FixedPoint(2);
        if (city.GetBuildings().HasAnyWonders()) priority += GameCore::FixedPoint(1);
        priority += GameCore::FixedPoint(1 + city.GetPopulation() / 5);
        if (city.GetCityBuildAI().IsUnderThreat())
            priority += GameCore::FixedPoint(city.GetCityBuildAI().GetCityThreat());
        if (player.GetDiplomacy().IsAtWarWithAnyMajorCiv()) {
            priority += GameCore::FixedPoint(2);
            for (const auto & playerCity : player.GetCities()) {
                if (playerCity.GetCityBuildAI().IsUnderThreat()) {
                    priority += GameCore::FixedPoint(4);
                    break;
                }
            }
        }
        if (city.GetBuildings().HasBuilding(building) &&
            city.GetCombat().GetHighestOuterDefenseDamage() > 0) {
            priority *= GameCore::FixedPoint(4);
        }

        const int defense = city.GetDistrict().GetDefenseStrength(true).AsInt();
        for (const auto & major : GameCore::Player::Manager::GetInstance().GetAliveMajors()) {
            if (!player.GetDiplomacy().IsAtWarWith(major->GetID()) &&
                !player.GetDiplomacy().HasDenounced(major->GetID()) &&
                !player.GetDiplomacy().HasBeenDenouncedBy(major->GetID())) continue;
            if (major->GetStats().GetMaxMeleeStrengthTrained() > defense) {
                priority *= GameCore::FixedPoint(2);
                break;
            }
        }
        income += priority;
    }
    income += GameCore::FixedPoint(buildingDef->GetOuterDefenseStrength());

    for (const auto & greatWork : buildingDef->GetGreatWorkCollection()) {
        if (!greatWork) continue;
        auto slotValue = GameCore::FixedPoint(greatWork->GetNumSlots()).ScaleByPercentage(
            GameCore::FixedPoint{35}, nullptr);
        const auto slotType = Definition::Utility::NameToGreatWorkSlotType(
            greatWork->GetGreatWorkSlotTypeHash());
        for (const auto & playerCity : player.GetCities()) {
            if (playerCity.GetBuildings().GetNumFreeSlots(slotType) > 0) {
                slotValue = slotValue.ScaleByPercentage(GameCore::FixedPoint{80}, nullptr);
                break;
            }
        }
        GameCore::FixedPoint baseValue(0);
        for (const auto & object : greatWork->GetValidObjectTypes()) {
            if (!object) continue;
            const auto greatWorkValue = NormalizePseudoYields(slotValue,
                static_cast<GameCore::PseudoYieldTypes>(
                    object->GetPseudoYieldReference()->GetCollectionIndex()),
                &player, static_cast<GameCore::PlayerTypes>(-1));
            baseValue = std::max(baseValue, greatWorkValue);
        }
        income += baseValue;
    }

    int numPrereqsNeeded = 0;
    const auto * firstPrereqBuilding = buildingDef;
    const auto * prereqBuildingCollection = &firstPrereqBuilding->GetPrereqBuildingCollection();
    while (prereqBuildingCollection->GetCount()) {
        firstPrereqBuilding = prereqBuildingCollection->At(0);
        if (!firstPrereqBuilding) break;
        ++numPrereqsNeeded;
        prereqBuildingCollection = &firstPrereqBuilding->GetPrereqBuildingCollection();
    }
    income *= GameCore::FixedPoint(2 * numPrereqsNeeded + 1);
    income -= NormalizeYields(GameCore::FixedPoint(buildingDef->GetMaintenance()),
                              GameCore::YIELD_GOLD, &player);

    GameCore::FixedPoint totalValue = DiscountIncomeStream(income, discountRate, endTurn) -
                                      DiscountIncomeStream(income, discountRate, startTurn);
    if (buildingDef->GetEntertainment() > 0) {
        if (buildingDef->GetRegionalRange() <= 1) {
            totalValue += AmenityValue(player, city, 1, discountRate, startTurn, endTurn);
        } else {
            GameCore::FixedPoint cityValue(0);
            for (const auto & playerCity : player.GetCities()) {
                if (playerCity.IsDelayedDeath()) continue;
                if (Context::Globals::GetMap()->GetPlotDistance(playerCity.GetLocation(), city.GetLocation()) >
                    buildingDef->GetRegionalRange()) continue;
                cityValue += AmenityValue(player, playerCity, 1, discountRate, startTurn, endTurn);
            }
            totalValue += std::min(cityValue, GameCore::FixedPoint{50});
        }
    } else if (buildingDef->GetRegionalRange() >= 2) {
        bool hasNeededResource = false;
        bool lookForCitiesThatNeedPower = false;
        if (buildingDefXp2) {
            if (buildingDefXp2->GetResourceTypeConvertedToPowerReference()) {
                hasNeededResource = player.GetResources().HasResource(
                    static_cast<GameCore::ResourceTypes>(buildingDefXp2->GetResourceTypeConvertedToPowerReference()->GetCollectionIndex()),
                    GameCore::ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED);
                lookForCitiesThatNeedPower = true;
            }
        }
        if (!lookForCitiesThatNeedPower || hasNeededResource) {
            int numCities = 0;
            for (const auto & playerCity : player.GetCities()) {
                if (Context::Globals::GetMap()->GetPlotDistance(playerCity.GetLocation(), city.GetLocation()) >
                    buildingDef->GetRegionalRange()) continue;
                if (!lookForCitiesThatNeedPower ||
                    playerCity.GetPower().GetMissingPower() > GameCore::FixedPoint(0) ||
                    city.GetID() == playerCity.GetID()) ++numCities;
            }
            totalValue *= GameCore::FixedPoint{numCities};
        } else {
            totalValue = 0;
        }
    }

    if (buildingDefXp2 && buildingDefXp2->GetRequiredPower() > 0) {
        totalValue += PowerValue(player, city, -buildingDefXp2->GetRequiredPower(),
                                 discountRate, startTurn, endTurn);
    }
    if (buildingDefXp2 && buildingDefXp2->IsBlocksCoastalFlooding()) {
        int numFloodablePlots = 0;
        int numFloodablePlotsWithDistricts = 0;
        const auto & coastalLowlands = GameCore::Map::Terrain::Manager::Get().GetCoastalLowlands();
        auto countFloodPlots = [&numFloodablePlots, &numFloodablePlotsWithDistricts,
                                &coastalLowlands](GameCore::PlotCoord location) {
            const auto * const plot = GameCore::Map::GetInstance().GetPlot(location);
            if (coastalLowlands.GetCoastalLowlandType(plot->GetIndex()) ==
                    static_cast<GameCore::CoastalLowlandTypes>(-1) ||
                coastalLowlands.IsSubmerged(plot->GetIndex())) return;
            ++numFloodablePlots;
            if (plot->GetDistrictType() !=
                static_cast<GameCore::DistrictTypes>(-1)) ++numFloodablePlotsWithDistricts;
        };
        coastalLowlands.EnumerateCityCoastalLowlands(city.GetComponentID(),
                                          countFloodPlots);
        const int numFloodedPlots = numFloodablePlots * 100 + numFloodablePlotsWithDistricts * 1500;
        totalValue += GameCore::FixedPoint(numFloodedPlots);
        if (numFloodablePlots == 0) totalValue = 0;
    }

    for (const auto & unit : buildingDef->GetUnitsPermittedCollection()) {
        if (!unit) continue;
        if (unit->GetPseudoYieldReference() && static_cast<GameCore::PseudoYieldTypes>(
                unit->GetPseudoYieldReference()->GetCollectionIndex()) ==
                               GameCore::PSEUDOYIELD_UNIT_ARCHAEOLOGIST)
            continue;
        totalValue += Value(static_cast<GameCore::UnitTypes>(unit->GetCollectionIndex()), discountRate,
                            startTurn, endTurn, player, city);
    }
    if (buildingDef->GetHousing() > 0) {
        totalValue += HousingModifierValue(city.GetCityBuildAI(), city.GetGrowth(), discountRate,
                                           city.GetPopulation(), buildingDef->GetHousing(), startTurn, endTurn);
    }
    if (player.GetCulture().IsCultureBombTrigger(building, nullptr)) {
        const auto * mapPlot = plot.IsValid() ? Context::Globals::GetMap()->GetPlot(plot)
                                             : Context::Globals::GetMap()->GetPlot(city.GetLocation());
        totalValue += CultureBombValue(discountRate, startTurn, endTurn, mapPlot, city);
    }

    GameCore::AI::GameModifierAnalysis analysis;
    analysis.StartTurn = startTurn;
    analysis.TimeHorizon = endTurn;
    analysis.Building = building;
    analysis.City = &city;
    analysis.CityId = city.GetComponentID();
    analysis.Player = &player;
    analysis.DiscountRate = discountRate.AsFloat();
    if (plot.IsValid()) analysis.Plot = Context::Globals::GetMap()->GetPlot(plot);
    totalValue += ModifierValue(analysis, mods, changes);
    if (changes.size() == 0 && plot.IsValid()) {
        auto & change = changes.emplace_back();
        change.Location = plot;
        change.PlotIndex = Context::Globals::GetMap()->GetPlotIndex(plot);
        change.AddedWonder = building;
        totalValue += AdjacenciesWithChanges(plot, changes, discountRate, startTurn, endTurn, player, city);
    }
    return totalValue;
}

// Linux XP2 RVA 0x21cf190
GameCore::FixedPoint ValueManager::Value(
    GameCore::WarTypes war, GameCore::FixedPoint discountRate, int startTurn,
    const GameCore::Player::Instance & player, GameCore::PlayerTypes opponent, bool ignoreCosts) {
    auto value = WarValue(discountRate, startTurn, player, opponent);
    if (value != INVALID_PV && !ignoreCosts) {
        value += WarCost(discountRate, startTurn, player, opponent);
        if (war != static_cast<GameCore::WarTypes>(-1))
            value += WarmongerCost(war, discountRate, startTurn, player, opponent);
    }
    return value;
}

// Linux XP2 RVA 0x21ca0b0
GameCore::FixedPoint ValueManager::DiscountTimedIncomeStream(
    GameCore::FixedPoint initial, GameCore::FixedPoint discount, int startTime, int endTime) {
    if (startTime == endTime) return DiscountFixedAmount(initial, discount, startTime);
    return DiscountIncomeStream(initial, discount, endTime) -
           DiscountIncomeStream(initial, discount, startTime);
}

// Linux XP2 RVA 0x21cd260
GameCore::FixedPoint ValueManager::DiscountFixedAmount(
    GameCore::FixedPoint initial, GameCore::FixedPoint discount, int time) {
    if (time == 0) return initial;
    if (time < 0) return GameCore::FixedPoint{0};
    GameCore::FixedPoint firstOrder =
        discount * GameCore::FixedPoint{time} * GameCore::FixedPoint{0.01f};
    GameCore::FixedPoint secondOrder =
        firstOrder * discount * GameCore::FixedPoint{time - 1} * GameCore::FixedPoint{0.01f};
    GameCore::FixedPoint thirdOrder =
        secondOrder * discount * GameCore::FixedPoint{time - 2} * GameCore::FixedPoint{0.01f};
    GameCore::FixedPoint base =
        thirdOrder * GameCore::FixedPoint{-0.16667f} +
        secondOrder * GameCore::FixedPoint{0.5f} - firstOrder + GameCore::FixedPoint{1};
    base = std::max(base, GameCore::FixedPoint{0});
    if (base > GameCore::FixedPoint{1}) {
        return GameCore::FixedPoint{0};
    }
    return initial * base;
}

// Linux XP2 RVA 0x21c4a50
GameCore::FixedPoint ValueManager::NormalizePseudoYields(
    GameCore::FixedPoint initial, GameCore::PseudoYieldTypes yield,
    const GameCore::Player::Instance * player, GameCore::PlayerTypes opponent) {
    if (yield != static_cast<GameCore::PseudoYieldTypes>(-1) ||
        !GameCore::Definitions::GetPseudoYieldDefinitions().At(static_cast<unsigned>(yield))) {
        GameCore::FixedPoint weight{
            GameCore::Definitions::GetPseudoYieldDefinitions().At(static_cast<unsigned>(yield))->GetDefaultValue()};
        GameCore::FixedPoint factor{1};
        if (player) {
            factor += player->GetGrandStrategicAI().PseudoYieldBonus(yield);
            const auto diplomatic = player->GetDiplomaticAI().PseudoYieldBonus(yield, opponent);
            if (factor * diplomatic < GameCore::FixedPoint{0} && diplomatic.Abs() > factor.Abs())
                factor = factor.IsPositive() ? 0.1f : -0.1f;
            else
                factor += diplomatic;
        }
        initial *= weight * factor;
        return initial;
    }
    return GameCore::FixedPoint{0};
}

// Linux XP2 RVA 0x21c4950
GameCore::FixedPoint ValueManager::NormalizeYields(
    GameCore::FixedPoint initial, GameCore::YieldTypes yield,
    const GameCore::Player::Instance * player) {
    if (yield == static_cast<GameCore::YieldTypes>(-1)) return GameCore::FixedPoint{0};

    const auto * const & definition =
        GameCore::Definitions::GetYieldDefinitions().At(static_cast<unsigned>(yield));
    initial *= GameCore::FixedPoint{definition->GetDefaultValue()};
    if (player) {
        const GameCore::FixedPoint bonus = std::min(
            player->GetGrandStrategicAI().YieldBonus(yield), GameCore::FixedPoint{9});
        initial *= bonus + GameCore::FixedPoint{1};
    }
    return initial;
}

// Linux XP2 RVA 0x21ca190
GameCore::FixedPoint ValueManager::Value(
    GameCore::CommemorationTypes commemoration,
    const GameCore::Player::Instance & player, const ModList * mods) {
    (void)commemoration;
    GameCore::FixedPoint value{0};
    GameCore::AI::GameModifierAnalysis modAnalysis;
    modAnalysis.StartTurn = 0;
    modAnalysis.TimeHorizon = 1;
    modAnalysis.Player = &player;
    modAnalysis.DiscountRate = 0.0f;
    if (mods) {
        GameCore::AI::AiMapChanges changes;
        value += ModifierValue(modAnalysis, *mods, changes);
    }
    return value;
}

// Linux XP2 RVA 0x21c2ee0
GameCore::FixedPoint ValueManager::Value(
    GameCore::BeliefTypes belief, GameCore::FixedPoint discountRate,
    int startTurn, int endTurn, const GameCore::Player::Instance & player,
    const ModList * mods) {
    if (startTurn >= endTurn) return INVALID_PV;

    GameCore::AI::GameModifierAnalysis modAnalysis;
    modAnalysis.StartTurn = startTurn;
    modAnalysis.TimeHorizon = endTurn;
    modAnalysis.Player = &player;
    modAnalysis.Opponent = player.GetID();
    modAnalysis.DiscountRate = discountRate.AsFloat();
    auto religion = player.GetReligion().GetReligionTypeCreated();
    if (religion == GameCore::ReligionTypes::NO_RELIGION)
        religion = player.GetReligion().GetReligionInMajorityOfCities();
    modAnalysis.Religion = religion;

    GameCore::FixedPoint beliefValue{0};
    if (mods) {
        GameCore::AI::AiMapChanges changes;
        beliefValue += ModifierValue(modAnalysis, *mods, changes);
    }
    return beliefValue;
}

// Linux XP2 RVA 0x21cfab0
GameCore::FixedPoint ValueManager::Value(
    GameCore::GovernorTypes governor, GameCore::FixedPoint discountRate,
    int startTurn, int endTurn, const GameCore::Player::Instance & player,
    const GameCore::City::Instance * city, const ModList * mods) {
    const int VALUE_NO_CITY = 10;
    const int VALUE_CANNOT_ASSIGN = 20;
    const int TURNS_TO_ESTABLISH = 5;
    const int MINIMUM_CITY_VALUE = 20;

    GameCore::FixedPoint baseValue{0};
    const auto * governorDef = GameCore::Definitions::GetGovernorDefinitions().At(
        static_cast<unsigned>(governor));
    const auto * cannotAssignDef = GameCore::Definitions::GetGovernorCannotAssignDefinitions().Find(
        governorDef->GetGovernorTypeHash());
    GameCore::FixedPoint governorValue{city ? 0
        : !cannotAssignDef || !cannotAssignDef->IsCannotAssign() ? VALUE_NO_CITY : VALUE_CANNOT_ASSIGN};
    if (governorDef) {
        const GameCore::FixedPoint identityPressure{governorDef->GetIdentityPressure()};
        GameCore::FixedPoint pressureNeeded{0};

        if (city && cannotAssignDef && cannotAssignDef->IsCannotAssign()) return INVALID_PV;

        if (city && !(cannotAssignDef && cannotAssignDef->IsCannotAssign())) {
            const auto cityId = city->GetComponentID();
            const auto & governors = GameCore::Player::Governors::Get(player);
            // Linux XP2 RVA 0x21d3d40
            auto assigned = std::find_if(governors.begin(), governors.end(),
                [cityId](const GameCore::Governor::Instance & other) {
                    return other.GetAssignedCityID() == cityId;
                });
            if (assigned == governors.end() || assigned->GetType() == governor) {
                if (city->GetOwner() == player.GetID()) {
                    GameCore::FixedPoint loyalty = city->GetCulturalIdentity().CalculateLoyaltyPerTurn();
                    if (assigned != governors.end()) loyalty -= identityPressure;
                    pressureNeeded = loyalty <= GameCore::FixedPoint{0}
                        ? identityPressure + loyalty : GameCore::FixedPoint{0};

                    const int arrivalTurn = startTurn + (assigned != governors.end() ? 0 : TURNS_TO_ESTABLISH);
                    governorValue = std::max(
                        DiscountTimedIncomeStream(
                            baseValue + (loyalty < GameCore::FixedPoint{0}
                                ? identityPressure - pressureNeeded : GameCore::FixedPoint{0}),
                            discountRate, arrivalTurn, endTurn),
                        GameCore::FixedPoint{MINIMUM_CITY_VALUE});

                    if (loyalty < GameCore::FixedPoint{0} && pressureNeeded > GameCore::FixedPoint{0})
                        governorValue += CityCaptureValue(city->GetComponentID(), discountRate, player, true, false);
                }
            }
        }

        GameCore::AI::GameModifierAnalysis modAnalysis;
        modAnalysis.Player = &player;
        modAnalysis.City = city;
        modAnalysis.DiscountRate = discountRate.AsFloat();
        modAnalysis.Governor = governor;
        modAnalysis.StartTurn = startTurn;
        modAnalysis.TimeHorizon = endTurn;
        modAnalysis.DiscountRate = discountRate.AsFloat();
        if (mods) {
            GameCore::AI::AiMapChanges changes;
            governorValue += ModifierValue(modAnalysis, *mods, changes);
        }
    }
    return governorValue;
}

// Linux XP2 RVA 0x21d0010
GameCore::FixedPoint ValueManager::Value(
    GameCore::GovernorPromotionTypes govPromotion, GameCore::FixedPoint discountRate,
    int startTurn, int endTurn, const GameCore::Player::Instance & player,
    const ModList * mods) {
    if (govPromotion == GameCore::GovernorPromotionTypes::NO_GOVERNOR_PROMOTION) return 0;

    const int MINIMUM_VALUE = 5;
    const int SECRET_SOCIETY_LEVEL_VALUE = 250;
    const auto & governors = GameCore::Player::Governors::Get(player);
    const auto * promotionDef = GameCore::Definitions::GetGovernorPromotionDefinitions().At(
        static_cast<unsigned>(govPromotion));
    GameCore::FixedPoint bestValue{MINIMUM_VALUE};
    for (const auto * const & governorDef : promotionDef->GetGovernorCollection()) {
        const auto governor = static_cast<GameCore::GovernorTypes>(governorDef->GetCollectionIndex());
        if (governor == GameCore::GovernorTypes::NO_GOVERNOR || !governors.HasGovernor(governor)) return -1;

        GameCore::FixedPoint promotionValue{0};
        if (governorDef->GetSecretSocietyCollection().GetCount() != 0)
            promotionValue = promotionDef->GetLevel() * SECRET_SOCIETY_LEVEL_VALUE;

        GameCore::AI::GameModifierAnalysis modAnalysis;
        modAnalysis.Player = &player;
        modAnalysis.City = governors.GetAssignedCity(governors.GetGovernor(governor));
        modAnalysis.DiscountRate = discountRate.AsFloat();
        modAnalysis.StartTurn = 0;
        modAnalysis.TimeHorizon = endTurn;
        modAnalysis.DiscountRate = discountRate.AsFloat();
        if (mods) {
            GameCore::AI::AiMapChanges changes;
            promotionValue += ModifierValue(modAnalysis, *mods, changes);
        }
        bestValue = std::max(bestValue, promotionValue);
    }
    return bestValue;
}

// Linux XP2 RVA 0x21d0d00
GameCore::FixedPoint ValueManager::Value(
    GameCore::ResolutionTypes resolution, int option, GameCore::FixedPoint discount,
    int startTurn, int endTurn, const GameCore::Player::Instance & player) {
    switch (option) {
    case 1:
    case 2:
        break;
    default:
        return INVALID_PV;
    }
    const auto & globalAi = GameCore::Context::Globals::GetGame()->GetGlobalAi();
    const auto & resolutionMod = (option == 1
        ? globalAi.GetCongressResolutionOptionOneModifierAnalyzers()
        : globalAi.GetCongressResolutionOptionTwoModifierAnalyzers()).at(
            static_cast<std::uint64_t>(static_cast<int>(resolution)));
    const auto & resDef = GameCore::Definitions::GetResolutionDefinitions().At(
        static_cast<unsigned>(resolution));

    GameCore::AI::GameModifierAnalysis modAnalysis;
    modAnalysis.Player = &player;
    modAnalysis.Opponent = static_cast<GameCore::PlayerTypes>(player.GetID());
    modAnalysis.StartTurn = startTurn;
    modAnalysis.TimeHorizon = endTurn;
    modAnalysis.DiscountRate = discount.AsFloat();

    GameCore::FixedPoint resValue{0};
    if (GameCore::Game::GetInstance().GetGlobalAi().GetCongressSupport().FindTarget(
            resDef->GetAITargetChooserHash(), player, option, modAnalysis)) {
        GameCore::AI::AiMapChanges changes;
        resValue += ModifierValue(modAnalysis, resolutionMod, changes);
    }
    return resValue;
}

// Linux XP2 RVA 0x21d0b10
GameCore::FixedPoint ValueManager::Value(
    GameCore::PolicyTypes policy, GameCore::FixedPoint discountRate,
    int startTurn, int endTurn, const GameCore::Player::Instance & player,
    const ModList * mods) {
    if (startTurn >= endTurn || player.GetCulture().IsPolicyObsolete(policy))
        return INVALID_PV;

    GameCore::FixedPoint policyValue{0};
    GameCore::AI::GameModifierAnalysis modAnalysis;
    modAnalysis.Player = &player;
    modAnalysis.StartTurn = startTurn;
    modAnalysis.TimeHorizon = endTurn;
    modAnalysis.DiscountRate = discountRate.AsFloat();

    const GameCore::Definition::Policy * const & policyDef = GameCore::Definitions::GetPolicyDefinitions().At(
        static_cast<unsigned>(policy));
    const auto * const & policyDefXP1 =
        GameCore::Definitions::GetPolicy_XP1Definitions().Find(policyDef->GetPolicyTypeHash());
    const int DARK_AGE_POLICY_BONUS = 250;
    if (policyDefXP1) {
        if (policyDefXP1->IsRequiresDarkAge() && player.GetEras().HasDarkAge()) {
            policyValue += DARK_AGE_POLICY_BONUS;
        } else if (policyDefXP1->IsRequiresGoldenAge() && player.GetEras().HasGoldenAge()) {
            policyValue += DARK_AGE_POLICY_BONUS;
        }
    }
    if (mods) {
        GameCore::AI::AiMapChanges changes;
        policyValue += ModifierValue(modAnalysis, *mods, changes);
    }
    return policyValue;
}

// Linux XP2 RVA 0x21cf6a0
GameCore::FixedPoint ValueManager::Value(
    GameCore::GovernmentTypes government, GameCore::FixedPoint discountRate,
    int startTurn, int endTurn, const GameCore::Player::Instance & player,
    const ModList * mods) {
    if (startTurn >= endTurn) return INVALID_PV;

    if (player.GetCulture().GetGovernmentUsageCount(government) &&
        player.GetCulture().GetCurrentGovernment() != government) return INVALID_PV;

    const auto & governmentDef = GameCore::Definitions::GetGovernmentDefinitions().At(
        static_cast<unsigned>(government));
    const auto * const governmentDefXP2 =
        GameCore::Definitions::GetGovernment_XP2Definitions().Find(
            static_cast<unsigned>(government));
    GameCore::FixedPoint value{0};
    GameCore::FixedPoint policyValue{0};
    for (const auto * const & slots : governmentDef->GetGovernmentSlotsReference()) {
        const int numSlotsOfType = slots->GetNumSlots();
        const bool isWildCard = slots->GetSlotReference()->IsAllowsAnyPolicy();
        const auto slotType = static_cast<GameCore::GovernmentSlotTypes>(
            slots->GetSlotReference()->GetCollectionIndex());
        const GameCore::FixedPoint bestPolicyValue =
            player.GetCultureAI().BestPolicyValue(slotType) / GameCore::FixedPoint{10};
        for (int i = 0; i < numSlotsOfType; ++i) {
            const int divisor = isWildCard ? std::min(std::max(i, 1), 3) : i + 1;
            value += bestPolicyValue / GameCore::FixedPoint{divisor};
        }
    }

    if (governmentDefXP2) {
        value += DiscountTimedIncomeStream(
            NormalizePseudoYields(
                GameCore::FixedPoint{governmentDefXP2->GetFavor()},
                GameCore::PSEUDOYIELD_DIPLOMATIC_FAVOR, &player, static_cast<GameCore::PlayerTypes>(-1)),
            discountRate, startTurn, endTurn);
    }
    value += DiscountTimedIncomeStream(
        NormalizePseudoYields(
            GameCore::FixedPoint{GameCore::Game::Eras::GetThresholdShiftFromGovernment(government)},
            GameCore::PSEUDOYIELD_GOLDENAGE_POINT, &player, static_cast<GameCore::PlayerTypes>(-1)),
        discountRate, startTurn, endTurn);

    GameCore::AI::GameModifierAnalysis modAnalysis;
    modAnalysis.Player = &player;
    modAnalysis.DiscountRate = discountRate.AsFloat();
    modAnalysis.StartTurn = startTurn;
    modAnalysis.TimeHorizon = endTurn;
    modAnalysis.DiscountRate = discountRate.AsFloat();
    if (mods) {
        GameCore::AI::AiMapChanges changes;
        value += ModifierValue(modAnalysis, *mods, changes);
    }
    return value;
}

// Linux XP2 RVA 0x21c6b00
GameCore::FixedPoint ValueManager::HousingModifierValue(
    const CityBuild& cityAi, const GameCore::City::Growth& cityGrowth,
    GameCore::FixedPoint discountRate, int currentPopulation, int housingIncrease,
    int startTurn, int endTurn) {
    GameCore::FixedPoint value{0};
    int turn = -1;
    int nextTurn = endTurn;
    const GameCore::FixedPoint xCityFoodSurplus = cityGrowth.GetFoodSurplus();
    const int iCityHousing = cityGrowth.GetHousing();
    GameCore::FixedPoint lostFood =
        -xCityFoodSurplus *
        (GameCore::Rules::Economic::Get().GetHousingSurplusReduction(
             iCityHousing - currentPopulation) - GameCore::FixedPoint{1});
    GameCore::FixedPoint curLostFood{lostFood};
    int nextPopulation = 0;

    while (cityAi.GetNextFoodBoundary(turn, nextTurn, nextPopulation, curLostFood) &&
           nextTurn < startTurn) {
        turn = nextTurn;
        lostFood = curLostFood;
        currentPopulation = nextPopulation;
    }

    while (cityAi.GetNextFoodBoundary(turn, nextTurn, nextPopulation, curLostFood) &&
           turn < endTurn) {
        GameCore::FixedPoint bonusFood =
            xCityFoodSurplus *
                (GameCore::Rules::Economic::Get().GetHousingSurplusReduction(
                     iCityHousing + housingIncrease - currentPopulation) -
                 GameCore::FixedPoint{1}) +
            lostFood;
        bonusFood = NormalizeYields(bonusFood, GameCore::YIELD_FOOD, nullptr) *
                    GameCore::FixedPoint{2};
        value += DiscountIncomeStream(bonusFood, discountRate, (nextTurn > endTurn ? endTurn : nextTurn)) -
                 DiscountIncomeStream(bonusFood, discountRate, std::max(startTurn, turn));
        turn = nextTurn;
        lostFood = curLostFood;
        currentPopulation = nextPopulation;
    }

    if (curLostFood > GameCore::FixedPoint{0}) {
        GameCore::FixedPoint bonusFood =
            xCityFoodSurplus *
                (GameCore::Rules::Economic::Get().GetHousingSurplusReduction(
                     iCityHousing + housingIncrease - currentPopulation) -
                 GameCore::FixedPoint{1}) +
            lostFood;
        bonusFood = NormalizeYields(bonusFood, GameCore::YIELD_FOOD, nullptr) *
                    GameCore::FixedPoint{2};
        value += DiscountIncomeStream(bonusFood, discountRate, endTurn) -
                 DiscountIncomeStream(bonusFood, discountRate, std::max(startTurn, turn));
    }
    return value;
}

// Linux XP2 RVA 0x21ccc80
GameCore::FixedPoint ValueManager::NetValue(
    GameCore::DistrictTypes district, GameCore::FixedPoint discountRate,
    int startTurn, int endTurn, const GameCore::Map::Plot::Instance * plot,
    const GameCore::City::Instance & city) {
    GameCore::FixedPoint runningTotal(0);
    if (startTurn > endTurn) return INVALID_PV;

    const auto & player = GameCore::Context::Globals::GetPlayer(city.GetOwner());
    const auto & districtDef = GameCore::Definitions::GetDistrictDefinitions().At(
        static_cast<unsigned>(district));
    bool isPillagedDistrict;
    if (plot) {
        if (plot->GetOwner() == static_cast<GameCore::PlayerTypes>(-1)) {
            const int cost = city.GetGold().GetPlotPurchaseCost(plot->GetLocation(), false);
            runningTotal -= DiscountFixedAmount(
                NormalizeYields(GameCore::FixedPoint{cost}, GameCore::YIELD_GOLD, nullptr),
                discountRate, startTurn);
        }

        const auto plotFeature = plot->GetFeatureType();
        if (plotFeature != static_cast<GameCore::FeatureTypes>(-1)) {
            bool mustRemove = !city.GetBuildQueue().GetValidFeatureForDistrict(
                district, plot->GetFeatureType());
            for (const auto * const & required : districtDef->GetRequiredFeatures()) {
                if (required && static_cast<GameCore::FeatureTypes>(required->GetCollectionIndex()) == plotFeature)
                    mustRemove = false;
            }
            if (mustRemove) {
                const auto & featureDef = GameCore::Definitions::GetFeatureDefinitions().At(
                    static_cast<unsigned>(plotFeature));
                if (!featureDef->IsRemovable()) {
                    const auto & xp2FeatureDefs = GameCore::Definitions::GetFeature_XP2Definitions();
                    const auto & featureDefForHash = GameCore::Definitions::GetFeatureDefinitions().At(
                        static_cast<unsigned>(plotFeature));
                    const auto * const featureDefXP2 =
                        xp2FeatureDefs.Find(featureDefForHash->GetFeatureTypeHash());
                    if (!featureDefXP2 || !featureDefXP2->IsValidDistrictPlacement())
                        return GameCore::FixedPoint{0};
                }
                runningTotal += HarvestFeatureValue(
                    plotFeature, discountRate, plot, startTurn, endTurn, player);
            }
        }

        const auto resource = player.GetResources().GetVisibleResource(plot->GetResourceType());
        if (resource != static_cast<GameCore::ResourceTypes>(-1)) {
            const auto & resourceDef = GameCore::Definitions::GetResourceDefinitions().At(
                static_cast<unsigned>(resource));
            if (resourceDef->GetHarvests().GetCount() == 0) return GameCore::FixedPoint{0};
            runningTotal += HarvestResourceValue(resource, discountRate, startTurn, endTurn, player);
        }

        const auto plotImprovement = plot->GetImprovementType();
        if (plotImprovement != static_cast<GameCore::ImprovementTypes>(-1) && !plot->IsImprovementPillaged()) {
            GameCore::AI::AiMapChanges changes;
            runningTotal -= Value(
                plotImprovement, discountRate, startTurn, endTurn, plot, city, changes);
            runningTotal -= GainResourceValue(player, resource, -1, discountRate, startTurn, endTurn);
            GameCore::YieldTypes yield = static_cast<GameCore::YieldTypes>(-1);
            const int amount = player.GetDistricts().GetDistrictCreationYield(yield, district, plot);
            if (amount > 0 && yield != static_cast<GameCore::YieldTypes>(-1)) {
                runningTotal += DiscountFixedAmount(
                    NormalizeYields(GameCore::FixedPoint{amount}, yield, nullptr),
                    discountRate, startTurn);
            }
        }

        const GameCore::DistrictTypes plotDistrict =
            plot->GetCityAttributes().GetDistrictType();
        if (plotDistrict == district) {
            const auto * const placedDistrict = city.GetDistricts().GetDistrictAt(plot->GetLocation());
            isPillagedDistrict = placedDistrict->IsPillaged();
            if (isPillagedDistrict && plot->IsCity()) runningTotal += GameCore::FixedPoint{50000};
        } else isPillagedDistrict = false;
    } else isPillagedDistrict = false;

    GameCore::AI::AiMapChanges changes;
    runningTotal += Value(district, discountRate, startTurn, endTurn, plot, city, changes);
    if (isPillagedDistrict) runningTotal *= GameCore::FixedPoint{2};
    return runningTotal;
}

// Linux XP2 RVA 0x21c8a90
GameCore::FixedPoint ValueManager::GainResourceValue(
    const GameCore::Player::Instance & player, GameCore::ResourceTypes resource,
    int addResource, GameCore::FixedPoint discountRate, int startTurn, int endTurn) {
    if (resource == static_cast<GameCore::ResourceTypes>(-1)) return GameCore::FixedPoint{0};

    const auto * const & resourceDef = GameCore::Definitions::GetResourceDefinitions().At(
        static_cast<unsigned>(resource));
    GameCore::FixedPoint totalValue{0};
    const GameCore::Player::Resources & playerResources = player.GetResources();
    GameCore::FixedPoint curResource{playerResources.GetAvailableResourceAmount(resource, true)};
    if (GameCore::Definition::Utility::IsResourceBonus(resource)) {
    } else if (GameCore::Definition::Utility::IsResourceLuxury(resource)) {
        GameCore::FixedPoint amenities{0};
        GameCore::FixedPoint minLuxuryValue =
            DiscountTimedIncomeStream(
                NormalizePseudoYields(
                    GameCore::FixedPoint{1}, GameCore::PSEUDOYIELD_RESOURCE_LUXURY,
                    &player, static_cast<GameCore::PlayerTypes>(-1)),
                discountRate, startTurn, endTurn);
        if (player.GetResources().IsBannedResource(resource) && addResource > 0) {
            amenities = 0;
        } else if (!GameCore::Context::Globals::GetParameters()->MONOPOLY_REQUIRED_RESOURCE_CONTROL_PERCENTAGE() &&
                   ((addResource > 0 && curResource > GameCore::FixedPoint{0}) ||
                    (addResource < 0 && curResource > GameCore::FixedPoint{1}))) {
            amenities = minLuxuryValue;
            if (addResource < 0) amenities *= GameCore::FixedPoint{-1};
        } else {
            if (player.IsMajor() || player.IsMinor()) {
                const GameCore::EraTypes era = static_cast<GameCore::EraTypes>(player.GetEra());
                const GameCore::EraTypes nextEra = static_cast<GameCore::EraTypes>(
                    std::min(static_cast<int>(era) + 1,
                        static_cast<int>(GameCore::Definitions::GetEraDefinitions().GetCount()) - 1));
                const int currentHappiness =
                    GameCore::Rules::Economic::Get().GetHappinessInEra(resource, era);
                const int nextHappiness =
                    GameCore::Rules::Economic::Get().GetHappinessInEra(resource, nextEra);
                const int amenityDelta = (0 < GameCore::Rules::Economic::Get().GetHappinessInEra(
                        resource, currentHappiness > nextHappiness ? era : nextEra) ? GameCore::Rules::Economic::Get().GetHappinessInEra(
                        resource, currentHappiness > nextHappiness ? era : nextEra) : 0);

                struct CityHappinessSurplus {
                    unsigned int cityID;
                    int surplus;
                };
                ::Types::Vector<CityHappinessSurplus, ::Types::LinearAlloc::Default<1, 0> > cityHappiness;
                cityHappiness.reserve(player.GetCities().GetCount());
                for (const auto & city : player.GetCities().GetList()) {
                    cityHappiness.push_back();
                    cityHappiness.back().cityID = city.GetID();
                    cityHappiness.back().surplus = city.GetGrowth().GetAmenities() -
                        GameCore::Rules::Economic::Get().GetAmenitiesNeeded(city.GetPopulation());
                }
                ASL::StdLib::Sort::sort(cityHappiness.begin(), cityHappiness.end(),
                    [](const CityHappinessSurplus & lhs, const CityHappinessSurplus & rhs) {
                        return lhs.surplus < rhs.surplus;
                    });
                int firstIndex = 0;
                if (addResource < 0) {
                    const int count = static_cast<int>(cityHappiness.size());
                    if (count >= amenityDelta) firstIndex = count - amenityDelta;
                }
                for (int i = firstIndex; i < (addResource < 0 ? static_cast<int>(cityHappiness.size())
                    : std::min(amenityDelta, static_cast<int>(cityHappiness.size()))); ++i) {
                    const auto * const & city =
                        player.GetCities().Find(cityHappiness[static_cast<unsigned>(i)].cityID);
                    amenities += AmenityValue(player, *city, 1, discountRate, startTurn, endTurn);
                }
            }
            amenities = std::max(amenities, minLuxuryValue);
        }
        totalValue += amenities;
        totalValue = std::min(totalValue, GameCore::FixedPoint{200});
    } else if (GameCore::Definition::Utility::IsResourceStrategic(resource)) {
        int numResourcesNeeded = 0;
        bool goodResource = false;
        const bool isTimeStream = startTurn != endTurn && endTurn != 0;
        const auto & unitXP2 = GameCore::Definitions::GetUnit_XP2Definitions();
        const GameCore::AI::UnitProduction & unitEfficiency =
            player.GetGrandStrategicAI().GetUnitProduction();
        for (const auto & unitDef : resourceDef->GetStrategicUnitCollection()) {
            if (!unitDef || !unitEfficiency.IsUnitOfConcern(
                    static_cast<GameCore::UnitTypes>(unitDef->GetCollectionIndex()), true)) continue;
            goodResource = true;
            const auto * const unitDefXP2 = unitXP2.Find(unitDef->GetTypeHash());
            if (!unitDefXP2) continue;
            const int unitResources = unitDefXP2->GetResourceCost() +
                10 * unitDefXP2->GetResourceMaintenanceAmount();
            numResourcesNeeded = std::max(unitResources, numResourcesNeeded);
        }

        const int availableResource = playerResources.GetAvailableResourceAmount(resource, true);
        if (playerResources.GetResourceAccumulationPerTurn(resource) -
                playerResources.GetUnitResourceDemandPerTurn(resource) < GameCore::FixedPoint{0} &&
            availableResource < numResourcesNeeded * 0.5f) {
            numResourcesNeeded = std::max(numResourcesNeeded,
                (playerResources.GetUnitResourceDemandPerTurn(resource) -
                 playerResources.GetResourceAccumulationPerTurn(resource)).AsInt());
            goodResource = true;
        }

        if (availableResource < 2 * numResourcesNeeded && !isTimeStream && addResource <= 0) {
            totalValue = INVALID_PV;
        } else {
            if (addResource > 0) {
                addResource = std::min(addResource, 2 * numResourcesNeeded - availableResource);
                addResource = std::max(0, addResource);
            }
            if (goodResource) {
                const auto * const & era = GameCore::Definitions::GetEraDefinitions().At(
                    static_cast<unsigned>(player.GetEra()));
                GameCore::FixedPoint playerEraValue{25 * era->GetChronologyIndex()};
                if (numResourcesNeeded > 0)
                    playerEraValue /= GameCore::FixedPoint{numResourcesNeeded};
                if (!availableResource) playerEraValue *= GameCore::FixedPoint{2};
                if (!isTimeStream && addResource > 0) {
                    const int stockpileCap = player.GetResources().GetResourceStockpileCap(resource);
                    const int currentAmount = player.GetResources().GetResourceAmount(resource,
                        GameCore::ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, true);
                    addResource = std::min(addResource, stockpileCap - currentAmount);
                }
                if (resourceDef->GetResourceProjectCollection().GetCount())
                    playerEraValue += GameCore::FixedPoint{50};
                if (curResource > GameCore::FixedPoint{numResourcesNeeded} &&
                    curResource + GameCore::FixedPoint{addResource} <
                        GameCore::FixedPoint{numResourcesNeeded})
                    playerEraValue *= GameCore::FixedPoint{1.5f};
                totalValue += DiscountFixedAmount(playerEraValue, discountRate, startTurn) *
                    GameCore::FixedPoint{addResource};
            }
        }
    } else if (GameCore::Definition::Utility::IsResourceArtifact(resource) ||
               GameCore::Definition::Utility::IsResourceLeyline(resource)) {
        totalValue = 0;
    } else {
        return 0;
    }
    return std::min(totalValue, GameCore::FixedPoint{800});
}

// Linux XP2 RVA 0x21d0270
GameCore::FixedPoint ValueManager::NetValue(
    GameCore::ImprovementTypes improvement, GameCore::FixedPoint discountRate,
    int startTurn, int endTurn, const GameCore::Map::Plot::Instance * plot,
    const GameCore::City::Instance & city) {
    if (startTurn >= endTurn) return INVALID_PV;

    const auto & climate = GameCore::Game::Climate::Manager::Get();
    const auto droughtType = climate.GetDroughtModel().GetActiveDroughtTypeAtPlot(plot->GetIndex());
    if (droughtType == static_cast<GameCore::RandomEventTypes>(-1) &&
        climate.GetDroughtModel().IsDroughtRelatedImprovement(droughtType, improvement)) {
        const auto & player = GameCore::Context::Globals::GetPlayer(city.GetOwner());
        const auto builder = GetCheapestBuilderForImprovement(improvement, player);
        if (builder == static_cast<GameCore::UnitTypes>(-1)) return INVALID_PV;
        const int extraBuildCharges = GameCore::Context::Globals::GetPlayer(city.GetOwner())
            .GetUnits().GetExtraBuildCharges(builder);
        auto resource = player.GetResources().GetVisibleResource(plot->GetResourceType());
        GameCore::FixedPoint net{0};

        if (plot->GetImprovementType() == improvement) {
            if (!plot->IsImprovementPillaged()) return GameCore::FixedPoint{0};
            GameCore::AI::AiMapChanges changes;
            return Value(improvement, discountRate, startTurn, endTurn, plot, city, changes) +
                   GainResourceValue(player, resource, 1, discountRate, startTurn, endTurn);
        }
        if (plot->GetImprovementType() != static_cast<GameCore::ImprovementTypes>(-1) &&
            !plot->IsImprovementPillaged()) {
            GameCore::AI::AiMapChanges changes;
            net -= Value(
                plot->GetImprovementType(), discountRate, startTurn, endTurn, plot, city, changes) +
                GainResourceValue(player, resource, -1, discountRate, startTurn, endTurn);
        }

        const auto& defs_ = GameCore::Definitions::GetImprovementDefinitions();
        const auto & improvementDef = defs_.At(
            static_cast<unsigned>(improvement));
        GameCore::FixedPoint quantity{1};
        bool mustRemoveFeature = true;
        if (resource != static_cast<GameCore::ResourceTypes>(-1)) {
            bool harvestResource = true;
            for (const auto * const & validResource : improvementDef->GetValidResources()) {
                if (static_cast<GameCore::ResourceTypes>(
                        validResource->GetResourceReference()->GetCollectionIndex()) != resource)
                    continue;
                harvestResource = false;
                mustRemoveFeature = validResource->IsMustRemoveFeature();
            }
            if (harvestResource) {
                if (GameCore::Definitions::GetResourceDefinitions().At(
                static_cast<unsigned>(resource))->GetHarvests().GetCount() == 0) return GameCore::FixedPoint{0};
                net += HarvestResourceValue(resource, discountRate, startTurn, endTurn, player);
                resource = static_cast<GameCore::ResourceTypes>(-1);
            } else {
                const auto * const consumption =
                    GameCore::Definitions::GetResource_ConsumptionDefinitions().Find(
                        GameCore::Definitions::GetResourceDefinitions().At(
                static_cast<unsigned>(resource))->GetResourceTypeHash());
                const int terrainModifier = city.GetResources().GetExtraAccumulationTerrainModifier(
                    plot->GetTerrainType());
                const GameCore::FixedPoint factor{1.0f + terrainModifier * 0.01f};
                if (consumption && consumption->IsAccumulate()) {
                    quantity = DiscountTimedIncomeStream(
                        factor * GameCore::FixedPoint{consumption->GetImprovedExtractionRate()},
                        discountRate, startTurn, endTurn);
                }
            }
        }

        const auto feature = plot->GetFeatureType();
        if (mustRemoveFeature && feature != static_cast<GameCore::FeatureTypes>(-1)) {
            for (const auto * const & candidate : improvementDef->GetValidFeatures()) {
                if (candidate && static_cast<GameCore::FeatureTypes>(candidate->GetCollectionIndex()) == feature)
                    mustRemoveFeature = false;
            }
            if (mustRemoveFeature) {
                const auto & featureDef = GameCore::Definitions::GetFeatureDefinitions().At(
                    static_cast<unsigned>(feature));
                if (!featureDef->IsRemovable()) return GameCore::FixedPoint{0};
                net += HarvestFeatureValue(feature, discountRate, plot, startTurn, endTurn, player);
            }
        }

        GameCore::AI::AiMapChanges changes;
        const GameCore::FixedPoint builderChargeCost{
            player.GetUnits().GetCost(builder) / std::max(extraBuildCharges + 3, 1)};
        net -= DiscountFixedAmount(
            NormalizeYields(builderChargeCost, GameCore::YIELD_PRODUCTION, nullptr),
            discountRate, startTurn);
        net += Value(improvement, discountRate, startTurn, endTurn, plot, city, changes);
        net += GainResourceValue(player, resource, quantity.AsInt(), discountRate, startTurn, endTurn);
        return net;
    }
    return GameCore::FixedPoint{0};
}

// Linux XP2 RVA 0x21c3030
GameCore::FixedPoint ValueManager::ModifierValue(
    GameCore::AI::GameModifierAnalysis & modInfo, const ModList & mods,
    GameCore::AI::AiMapChanges & changes) {
    GameCore::FixedPoint modValue{0};
    const GameCore::AI::GameEffectAnalyzer & effectAnalyzer =
        GameCore::Context::Globals::GetGame()->GetGlobalAi().GetEffectAnalyzer();
    for (const auto & analyzer : mods) {
        GameCore::AI::GameModifierAnalysis tempAnalysis(modInfo);
        if (!effectAnalyzer.AnalyzeModifier(tempAnalysis, analyzer, changes)) continue;
        if (tempAnalysis.Yield != static_cast<GameCore::YieldTypes>(-1)) {
            modValue += NormalizeYields(
                GameCore::FixedPoint{tempAnalysis.ExpectedBonusValue}, tempAnalysis.Yield, nullptr);
            tempAnalysis.Yield = static_cast<GameCore::YieldTypes>(-1);
        } else {
            int maxMag = tempAnalysis.ExpectedBonusValue;
            if (maxMag < -0x7fffff) maxMag = -0x7fffff;
            if (maxMag > 0x7fffff) maxMag = 0x7fffff;
            modValue += GameCore::FixedPoint{maxMag};
        }

    }
    return modValue;
}

// Linux XP2 RVA 0x21d0a00
GameCore::UnitTypes ValueManager::GetCheapestBuilderForImprovement(
    GameCore::ImprovementTypes improvement, const GameCore::Player::Instance & player) {
    const auto * const & improvementDef =
        GameCore::Definitions::GetImprovementDefinitions().At(static_cast<unsigned>(improvement));
    if (improvementDef) {
        int bestCost = 0;
        GameCore::UnitTypes bestBuilder = static_cast<GameCore::UnitTypes>(-1);
        for (const auto * const & validBuilder : improvementDef->GetValidBuildUnits()) {
            if (!validBuilder) continue;
            const auto builder = static_cast<GameCore::UnitTypes>(
                validBuilder->GetUnitReference()->GetCollectionIndex());
            if (player.GetUnits().CanEverTrain(builder) || player.GetUnits().GetNumUnitsOfType(builder) > 0) {
                const int builderCost = validBuilder->IsConsumesCharge() ? player.GetUnits().GetCost(builder) : 0;
                if (bestBuilder == static_cast<GameCore::UnitTypes>(-1) || builderCost < bestCost) {
                    bestCost = builderCost;
                    bestBuilder = builder;
                }
            }
        }
        return bestBuilder;
    }
    return static_cast<GameCore::UnitTypes>(-1);
}

// Linux XP2 RVA 0x21d2470
GameCore::FixedPoint ValueManager::TradeRouteValue(
    const GameCore::Player::Instance * player, GameCore::FixedPoint discount,
    int startTurn, int endTurn, int extraRoutes) {
    if (!player) return GameCore::FixedPoint{0};
    int numTraders = 0;
    const auto & units = player->GetUnits();
    for (const auto & unit : units)
        if (unit.GetDefinition()->IsMakeTradeRoute()) ++numTraders;
    if (numTraders >= player->GetTrade().GetOutgoingRouteCapacity() + extraRoutes)
        return GameCore::FixedPoint{0};

    auto bestTradeValue = GetBestTradeRouteValue(player);
    bestTradeValue = DiscountTimedIncomeStream(
        bestTradeValue, discount, startTurn, std::min(startTurn + 30, endTurn));
    bestTradeValue += NormalizePseudoYields(
        GameCore::FixedPoint{
            GameCore::Game::Eras::Get().GetPlayerEraScorePerTradeRouteCompleted(player->GetID())},
        GameCore::PSEUDOYIELD_GOLDENAGE_POINT, player, static_cast<GameCore::PlayerTypes>(-1));
    const int TRADE_ROUTE_VALUE_MULTIPLIER = 4;
    return bestTradeValue * GameCore::FixedPoint{TRADE_ROUTE_VALUE_MULTIPLIER};
}

// Linux XP2 RVA 0x21d2640
GameCore::FixedPoint ValueManager::AllianceValue(
    GameCore::FixedPoint discountRate, int startTurn,
    const GameCore::Player::Instance & player, GameCore::PlayerTypes opponent) {
    GameCore::FixedPoint worth{0};
    const auto & playerDiplomacy = player.GetDiplomaticAI();
    GameCore::FixedPoint baseTrust = playerDiplomacy.GetTrustValue(opponent);
    GameCore::FixedPoint scaleValue{20};
    GameCore::FixedPoint trustValue = baseTrust * GameCore::FixedPoint{0.02f} * scaleValue;
    trustValue = std::max(trustValue, -scaleValue);
    trustValue = std::min(trustValue, scaleValue);
    worth = trustValue;
    if (!(worth > GameCore::FixedPoint{0})) return worth;

    int numCurrentAlliances = player.GetDiplomacy().GetNumAlliances();
    int currentAllianceLevel = player.GetDiplomacy().GetAllianceLevelWithPlayer(opponent);
    int myThreatLevel = playerDiplomacy.GetThreatRanking(static_cast<GameCore::PlayerTypes>(player.GetID()));
    int opponentThreatLevel = playerDiplomacy.GetThreatRanking(opponent);
    if (myThreatLevel > 1 && numCurrentAlliances < playerDiplomacy.GetNumMajorsMet() / 3)
        worth *= GameCore::FixedPoint{2};
    if (currentAllianceLevel > 1 && opponentThreatLevel < myThreatLevel)
        worth *= GameCore::FixedPoint{2};
    else
        worth *= GameCore::FixedPoint{
            static_cast<float>(playerDiplomacy.GetNumMajorsMet()) /
            static_cast<float>(std::abs(myThreatLevel - opponentThreatLevel) + 3)};
    return worth;
}

// Linux XP2 RVA 0x21d2860
GameCore::FixedPoint ValueManager::AllianceBenefits(
    GameCore::AllianceTypes alliance, GameCore::FixedPoint discountRate, int startTurn,
    const GameCore::Player::Instance & player, GameCore::PlayerTypes opponent, const ModList * mods) {
    GameCore::FixedPoint value{0};
    GameCore::AI::GameModifierAnalysis analysis;
    analysis.StartTurn = startTurn;
    analysis.TimeHorizon = 30;
    analysis.Player = &player;
    analysis.Opponent = opponent;
    analysis.DiscountRate = discountRate.AsFloat();
    if (mods) {
        GameCore::AI::AiMapChanges changes;
        value += ModifierValue(analysis, *mods, changes);
    }
    return value;
}

// Linux XP2 RVA 0x21d3430
GameCore::FixedPoint ValueManager::WarmongerCost(
    GameCore::WarTypes war, GameCore::FixedPoint discountRate, int startTurn,
    const GameCore::Player::Instance & player, GameCore::PlayerTypes opponent) {
    GameCore::FixedPoint value{0};
    const auto & diplomacy = GameCore::Game::DiplomaticRelations::Get();
    for (const auto playerId : GameCore::Player::Manager::GetInstance().GetAliveMajorIDs()) {
        if (playerId == player.GetID() || playerId == opponent ||
            !diplomacy.HasMet(player.GetID(), playerId)) continue;
        value += NormalizePseudoYields(GameCore::FixedPoint{0},
            GameCore::PSEUDOYIELD_DIPLOMATIC_BONUS, &player, opponent);
    }
    return value;
}

// Linux XP2 RVA 0x21d35e0
GameCore::FixedPoint ValueManager::InfluenceValue(
    int numTokens, GameCore::FixedPoint discountRate, int startTurn, int endTurn,
    const GameCore::Player::Instance & player, const GameCore::Player::Instance & recipient,
    const ModList * mods) {
    if (player.IsAtWarWith(recipient.GetID())) return GameCore::FixedPoint{0};
    GameCore::FixedPoint value{0};
    GameCore::AI::GameModifierAnalysis analysis;
    analysis.StartTurn = startTurn;
    analysis.TimeHorizon = endTurn;
    analysis.Player = &player;
    analysis.Opponent = static_cast<GameCore::PlayerTypes>(recipient.GetID());
    analysis.Count = numTokens;
    analysis.DiscountRate = discountRate.AsFloat();
    if (mods) {
        GameCore::AI::AiMapChanges changes;
        value += ModifierValue(analysis, *mods, changes);
    }
    return value;
}

// Linux XP2 RVA 0x21c7040
GameCore::FixedPoint ValueManager::CultureBombValue(
    GameCore::FixedPoint discountRate, int startTurn, int,
    const GameCore::Map::Plot::Instance * plot, const GameCore::City::Instance & city) {
    auto & cityOwner = GameCore::Player::Manager::GetInstance().GetPlayer(city.GetOwner());
    const GameCore::PlayerTypes ownerId = cityOwner.GetID();
    const GameCore::PlotCoord cityLocation = city.GetLocation();
    const auto * map = GameCore::Context::Globals::GetMap();
    GameCore::FixedPoint cultureBombValue{0};
    const GameCore::FixedPoint oneGoldValue = DiscountFixedAmount(
        NormalizeYields(GameCore::FixedPoint{0.5f}, GameCore::YIELD_GOLD, &cityOwner),
        discountRate, startTurn);
    const auto cultureBombPlotValue =
        [&cultureBombValue, &city, ownerId, cityLocation, map, oneGoldValue](
            const GameCore::Map::Plot::Instance * neighbor) {
            if (neighbor->GetOwner() == ownerId ||
                map->GetPlotDistance(cityLocation, neighbor->GetLocation()) > 3 ||
                (neighbor->GetCityAttributes().GetWonderType() != static_cast<GameCore::BuildingTypes>(-1) &&
                 neighbor->GetCityAttributes().IsWonderComplete()) ||
                (neighbor->GetCityAttributes().GetDistrictType() != static_cast<GameCore::DistrictTypes>(-1) &&
                 neighbor->GetCityAttributes().IsDistrictComplete())) return;
            const GameCore::FixedPoint & oneGoldValueRef = oneGoldValue;
            const auto quote = city.GetGold().GetPlotPurchaseCost(neighbor->GetLocation(), true);
            cultureBombValue += oneGoldValueRef * GameCore::FixedPoint{quote};
            if (neighbor->GetOwner() == static_cast<GameCore::PlayerTypes>(-1)) return;
            const auto foreignQuote = city.GetGold().GetPlotPurchaseCost(neighbor->GetLocation(), true);
            cultureBombValue += oneGoldValueRef * GameCore::FixedPoint{foreignQuote};
            if (neighbor->GetImprovementType() == static_cast<GameCore::ImprovementTypes>(-1)) return;
            const auto improvementQuote = city.GetGold().GetPlotPurchaseCost(neighbor->GetLocation(), true);
            cultureBombValue += oneGoldValueRef * GameCore::FixedPoint{improvementQuote};
        };
    map->IterateNeighbors(plot, 1, cultureBombPlotValue);
    return cultureBombValue;
}

// Linux XP2 RVA 0x21d2130
GameCore::FixedPoint ValueManager::Value(
    GameCore::UnitPromotionTypes promotion, GameCore::FixedPoint discountRate,
    int startTurn, int endTurn, const GameCore::Unit::Instance & unit,
    const ModList * mods) {
    if (startTurn > endTurn) return INVALID_PV;
    if (!unit.GetExperience().CanEarnPromotion(promotion, false))
        return GameCore::FixedPoint{0};

    const GameCore::Player::Instance & owningPlayer =
        GameCore::Context::Globals::GetPlayer(unit.GetOwner());
    const auto & unitProduction = owningPlayer.GetGrandStrategicAI().GetUnitProduction();
    GameCore::FixedPoint baseEfficiency =
        unitProduction.GetUnitEfficiency(static_cast<GameCore::UnitTypes>(unit.GetType()));
    int healAmount = unit.GetDamage();
    if (healAmount >= GameCore::Context::Globals::GetParameters()->EXPERIENCE_PROMOTE_HEALED()) {
        healAmount = GameCore::Context::Globals::GetParameters()->EXPERIENCE_PROMOTE_HEALED();
    } else {
        healAmount = unit.GetDamage();
    }
    GameCore::FixedPoint healingValue =
        baseEfficiency * GameCore::FixedPoint{healAmount} /
        GameCore::FixedPoint{unit.GetMaxDamage()};
    GameCore::FixedPoint promotionValue =
        DiscountIncomeStream(healingValue, discountRate, endTurn) -
        DiscountIncomeStream(healingValue, discountRate, startTurn);

    GameCore::AI::GameModifierAnalysis modAnalysis;
    modAnalysis.StartTurn = startTurn;
    modAnalysis.TimeHorizon = endTurn;
    modAnalysis.DiscountRate = discountRate.AsFloat();
    modAnalysis.Player = &owningPlayer;
    modAnalysis.Unit = &unit;
    if (mods) {
        GameCore::AI::AiMapChanges changes;
        promotionValue += ModifierValue(modAnalysis, *mods, changes) >
                GameCore::FixedPoint{5 * Definitions::GetUnitPromotionDefinitions()
                    .At(static_cast<unsigned>(promotion))->GetLevel()}
            ? ModifierValue(modAnalysis, *mods, changes)
            : GameCore::FixedPoint{5 * Definitions::GetUnitPromotionDefinitions()
                .At(static_cast<unsigned>(promotion))->GetLevel()};
    }
    return promotionValue;
}

// Linux XP2 RVA 0x21c4bf0
GameCore::FixedPoint ValueManager::DiscountIncomeStream(
    GameCore::FixedPoint initial, GameCore::FixedPoint discount, int time) {
    if (time == 0) return initial;
    if (time < 0) return GameCore::FixedPoint{0};

    if (discount == GameCore::FixedPoint{0})
        return initial * GameCore::FixedPoint{time};
    if (discount >= GameCore::FixedPoint{50} ||
        discount * GameCore::FixedPoint{time} * GameCore::FixedPoint{0.01f} >=
            GameCore::FixedPoint{10.0f}) {
        return initial / (discount * GameCore::FixedPoint{0.01f});
    }

    const int n = std::min(time, 400);
    const GameCore::FixedPoint firstOrder =
        GameCore::FixedPoint{n}.ScaleByPercentage(discount, nullptr);
    const GameCore::FixedPoint secondOrder =
        firstOrder.ScaleByPercentage(discount, nullptr) * GameCore::FixedPoint{n - 1};
    const GameCore::FixedPoint thirdOrder =
        secondOrder.ScaleByPercentage(discount, nullptr) * GameCore::FixedPoint{n - 2};
    GameCore::FixedPoint base =
        thirdOrder * GameCore::FixedPoint{0.16667f} +
        secondOrder * GameCore::FixedPoint{0.5f} + firstOrder +
        GameCore::FixedPoint{1};
    if (!(base >= GameCore::FixedPoint{1})) return GameCore::FixedPoint{0};
    return initial * (base - GameCore::FixedPoint{1}) /
        std::max(base.ScaleByPercentage(discount, nullptr), GameCore::FixedPoint{0.01f});
}

// Linux XP2 RVA 0x21c4f40
GameCore::FixedPoint ValueManager::AmenityValue(
    const GameCore::Player::Instance & player, const GameCore::City::Instance & city,
    int addResource, GameCore::FixedPoint discountRate, int startTurn, int endTurn) {
    (void)player.GetEra();
    (void)static_cast<GameCore::EraTypes>(
        Definitions::GetEraDefinitions().GetCount());

    int happinessSurplus = city.GetGrowth().GetAmenities() -
        GameCore::Rules::Economic::Get().GetAmenitiesNeeded(city.GetPopulation());
    int amenityDelta = addResource;
    GameCore::HappinessTypes currentHappiness =
        GameCore::Rules::Economic::Get().GetHappinessFromSurplusAmenities(happinessSurplus);
    GameCore::HappinessTypes newHappiness =
        GameCore::Rules::Economic::Get().GetHappinessFromSurplusAmenities(
            happinessSurplus + amenityDelta);
    GameCore::FixedPoint income{0};
    const GameCore::AI::CityBuild & cityAi = city.GetCityBuildAI();

    if (currentHappiness != newHappiness) {
        income = NormalizePseudoYields(
            GameCore::FixedPoint{static_cast<int>(newHappiness) -
                                 static_cast<int>(currentHappiness)},
            GameCore::PSEUDOYIELD_HAPPINESS, &player, static_cast<GameCore::PlayerTypes>(-1));
        for (GameCore::Definition::Yield * const & yield : Definitions::GetYieldDefinitions()) {
            GameCore::YieldTypes yieldType =
                static_cast<GameCore::YieldTypes>(yield->GetCollectionIndex());
            if (yieldType == GameCore::YIELD_FOOD) continue;

            GameCore::FixedPoint currentYieldModifier =
                GameCore::Rules::Economic::Get().GetHappinessNonFoodYieldModifier(
                    city, currentHappiness, yieldType);
            GameCore::FixedPoint ratio =
                GameCore::Rules::Economic::Get().GetHappinessNonFoodYieldModifier(
                    city, newHappiness, yieldType);
            if (currentYieldModifier != GameCore::FixedPoint{-100}) {
                ratio = (ratio + GameCore::FixedPoint{100}) /
                            (currentYieldModifier + GameCore::FixedPoint{100}) -
                        GameCore::FixedPoint{1};
            }
            income += NormalizeYields(ratio * cityAi.GetCityBaseYield(yieldType),
                                      yieldType, &player);
        }
        income = std::max(income, GameCore::FixedPoint{amenityDelta});
    } else {
        income = NormalizePseudoYields(
            GameCore::FixedPoint{amenityDelta}, GameCore::PSEUDOYIELD_HAPPINESS,
            &player, static_cast<GameCore::PlayerTypes>(-1));
    }

    if (amenityDelta > 0) {
        if (happinessSurplus < 0) {
            int happinessMissing =
                -happinessSurplus *
                GameCore::Context::Globals::GetParameters()
                    ->THRESHOLD_SHIFT_PER_MISSING_AMENITY();
            income += NormalizePseudoYields(
                          GameCore::FixedPoint{happinessMissing},
                          GameCore::PSEUDOYIELD_GOLDENAGE_POINT,
                          &player, static_cast<GameCore::PlayerTypes>(-1)).Abs();
        }
    }
    if (amenityDelta < 0) {
        if (happinessSurplus <= 0) {
            const int happinessMissing =
                -happinessSurplus *
                GameCore::Context::Globals::GetParameters()
                    ->THRESHOLD_SHIFT_PER_MISSING_AMENITY();
            income -= NormalizePseudoYields(
                          GameCore::FixedPoint{happinessMissing},
                          GameCore::PSEUDOYIELD_GOLDENAGE_POINT,
                          &player, static_cast<GameCore::PlayerTypes>(-1)).Abs();
        }
    }

    return DiscountTimedIncomeStream(income, discountRate, startTurn, endTurn);
}

// Linux XP2 RVA 0x21c53f0
GameCore::FixedPoint ValueManager::PowerValue(
    const GameCore::Player::Instance & player, const GameCore::City::Instance & city,
    int powerChange, GameCore::FixedPoint discountRate, int startTurn, int endTurn) {
    const GameCore::City::Power & cityPower = city.GetPower();
    if (powerChange < 0) {
        GameCore::FixedPoint powerFromResources{0};
        if (cityPower.GetFreePower() <
            cityPower.GetRequiredPower() - GameCore::FixedPoint{powerChange}) {
            const GameCore::Player::Resources & playerResources = player.GetResources();
            for (const auto & consumableResource :
                 Definitions::GetResource_ConsumptionDefinitions()) {
                const GameCore::ResourceTypes res = static_cast<GameCore::ResourceTypes>(
                    consumableResource->GetResourceReference()->GetCollectionIndex());
                if (consumableResource->GetPowerProvided() > 0 &&
                    playerResources.GetResourceAccumulationPerTurn(res) > 0) {
                    powerFromResources +=
                        playerResources.GetResourceAccumulationPerTurn(res) *
                        GameCore::FixedPoint{consumableResource->GetPowerProvided()};
                }
            }
            if (powerFromResources < GameCore::FixedPoint{-powerChange}) {
                const GameCore::FixedPoint currentProduction =
                    city.GetYield(GameCore::YieldTypes::OLD_YIELD_PRODUCTION);
                return -DiscountTimedIncomeStream(
                    NormalizeYields(
                        currentProduction * GameCore::FixedPoint{0.5f},
                        GameCore::YieldTypes::OLD_YIELD_PRODUCTION, &player),
                    discountRate, startTurn, endTurn);
            }
        }
    } else if (powerChange > 0) {
        GameCore::FixedPoint powerValue{0};
        if (cityPower.GetFreePower() < cityPower.GetRequiredPower()) {
            const GameCore::FixedPoint currentProduction =
                city.GetYield(GameCore::YieldTypes::OLD_YIELD_PRODUCTION);
            powerValue = DiscountTimedIncomeStream(
                NormalizeYields(
                    currentProduction * GameCore::FixedPoint{0.5f},
                    GameCore::YieldTypes::OLD_YIELD_PRODUCTION, &player),
                discountRate, startTurn, endTurn);
        }
        powerValue = std::max(
            powerValue,
            DiscountTimedIncomeStream(
                NormalizePseudoYields(
                    GameCore::FixedPoint{powerChange},
                    GameCore::PSEUDOYIELD_GPP_SCIENTIST,
                    &player, static_cast<GameCore::PlayerTypes>(-1)),
                discountRate, startTurn, endTurn));
        return powerValue;
    }
    return GameCore::FixedPoint{0};
}

// Linux XP2 RVA 0x21cf260
GameCore::FixedPoint ValueManager::CityValue(
    const GameCore::AI::CityKnowledge & cityKnowledge,
    const GameCore::Player::Instance * player) {
    const int populationBase = cityKnowledge.GetPopulation() / 5;
    GameCore::FixedPoint cityValue = NormalizePseudoYields(
        GameCore::FixedPoint{populationBase}, GameCore::PSEUDOYIELD_CITY_POPULATION,
        player, static_cast<GameCore::PlayerTypes>(-1));
    cityValue += NormalizePseudoYields(
        GameCore::FixedPoint{1}, GameCore::PSEUDOYIELD_CITY_BASE,
        player, static_cast<GameCore::PlayerTypes>(-1));

    if (cityKnowledge.IsOriginalCapitalCity()) {
        cityValue += NormalizePseudoYields(
            GameCore::FixedPoint{1}, GameCore::PSEUDOYIELD_CITY_ORIGINAL_CAPITAL,
            player, static_cast<GameCore::PlayerTypes>(-1));
    } else if (cityKnowledge.IsCapitalCity()) {
        cityValue += NormalizePseudoYields(
            GameCore::FixedPoint{0.5f}, GameCore::PSEUDOYIELD_CITY_ORIGINAL_CAPITAL,
            player, static_cast<GameCore::PlayerTypes>(-1));
    }

    const int wonderValue = cityKnowledge.GetNumWonders() * 40;
    cityValue += NormalizePseudoYields(
        GameCore::FixedPoint{wonderValue}, GameCore::PSEUDOYIELD_WONDER,
        player, static_cast<GameCore::PlayerTypes>(-1));

    cityValue += NormalizeYields(
        GameCore::FixedPoint{7 * cityKnowledge.GetExpectedYield(GameCore::YIELD_PRODUCTION)},
        GameCore::YIELD_PRODUCTION, player);
    cityValue += NormalizeYields(
        GameCore::FixedPoint{7 * cityKnowledge.GetExpectedYield(GameCore::YIELD_SCIENCE)},
        GameCore::YIELD_SCIENCE, player);
    cityValue += NormalizeYields(
        GameCore::FixedPoint{7 * cityKnowledge.GetExpectedYield(GameCore::YIELD_CULTURE)},
        GameCore::YIELD_CULTURE, player);

    if (!player) return cityValue;

    int expectedLoyalty = GameCore::City::CulturalIdentity::CalculateLoyaltyPerTurnAtPlot(
                              player->GetID(), cityKnowledge.GetLocation(), true).AsInt();
    if (expectedLoyalty <=
        -GameCore::Context::Globals::GetParameters()
             ->LOYALTY_PER_TURN_FROM_NEARBY_CITIZEN_PRESSURE_MAX_LOYALTY()) {
        cityValue = 0;
    } else {
        cityValue += GameCore::FixedPoint{std::min(expectedLoyalty, 5) * 10};
        for (int loyaltyPenalty = expectedLoyalty; loyaltyPenalty < -5;
             loyaltyPenalty += 5) {
            cityValue += GameCore::FixedPoint{loyaltyPenalty * 10};
        }
    }

    for (const auto & greatWork : cityKnowledge.GetCityGreatWorks()) {
        cityValue += player->GetCultureAI().GetGreatWorkValue(
            greatWork, cityKnowledge.GetOwner() == player->GetID());
    }

    const auto & ownedResources = cityKnowledge.GetOwnedResources();
    for (uint i = 0; i < Definitions::GetResourceDefinitions().GetCount(); ++i) {
        if (ownedResources[static_cast<int>(i)] > 0) {
            cityValue += GainResourceValue(
                *player, static_cast<GameCore::ResourceTypes>(i), 1,
                GameCore::FixedPoint{2}, 0, 100);
        }
    }
    return cityValue;
}

// Linux XP2 RVA 0x21c77d0
GameCore::FixedPoint ValueManager::HarvestFeatureValue(
    GameCore::FeatureTypes feature, GameCore::FixedPoint discountRate,
    const GameCore::Map::Plot::Instance * plot, int startTurn, int endTurn,
    const GameCore::Player::Instance & player) {
    const GameCore::UnitTypes eBuilderType = GetBuilderType();
    if (eBuilderType == static_cast<GameCore::UnitTypes>(-1)) return GameCore::FixedPoint{0};
    int baseBuilderCharges =
        player.GetUnits().GetExtraBuildCharges(eBuilderType);
    const auto & featureDef =
        Definitions::GetFeatureDefinitions().At(static_cast<unsigned>(feature));
    if (!featureDef->IsRemovable()) return GameCore::FixedPoint{0};

    GameCore::FixedPoint income{0};
    for (const GameCore::Definition::Feature_YieldChange * const & featureYield :
         featureDef->GetYieldChanges()) {
        if (!featureYield) continue;
        income += NormalizeYields(
            GameCore::FixedPoint{featureYield->GetYieldChange()},
            static_cast<GameCore::YieldTypes>(
                featureYield->GetYieldReference()->GetCollectionIndex()), nullptr);
    }

    if (featureDef->GetAppeal()) {
        bool hasHousingNeighbor = false;
        const auto housingNeighborFcn = [&hasHousingNeighbor](
            const GameCore::Map::Plot::Instance * neighbor) {
            if (neighbor->GetCityAttributes().GetDistrictType() ==
                static_cast<GameCore::DistrictTypes>(-1)) return;
            const auto * district = Definitions::GetDistrictDefinitions().At(
                static_cast<unsigned>(neighbor->GetCityAttributes().GetDistrictType()));
            hasHousingNeighbor |= district->GetHousing() > 0;
        };
        Context::Globals::GetMap()->IterateNeighbors(plot, 1, housingNeighborFcn);
        if (hasHousingNeighbor) {
            income += NormalizeYields(
                GameCore::FixedPoint{featureDef->GetAppeal() * 0.5f},
                GameCore::YIELD_FOOD, nullptr);
        }
    }

    baseBuilderCharges += 3;
    GameCore::FixedPoint totalValue{0};
    const auto & kFeatureRemoveCollection = featureDef->GetFeatureRemoveCollection();
    for (const GameCore::Definition::Feature_Remove * const & featureRemove :
         kFeatureRemoveCollection) {
        if (!featureRemove->GetYieldReference()) continue;
        const auto * yieldReference = featureRemove->GetYieldReference();
        const int yieldAmount = featureRemove->GetYield();
        const int percentCivics = player.GetCulture().GetPercentCompleteAllCivics();
        const int percentComplete = std::max(player.GetTechs().GetPercentCompleteAllTechs(), percentCivics);
        const int scaledCost = Rules::Economic::Get().ComputeCostEscalation(
            static_cast<GameCore::CostProgressionModels>(1), yieldAmount,
            Context::Globals::GetParameters()->GAME_COST_ESCALATION(), percentComplete, &player);
        const int adjustedCost = Rules::Economic::Get().AdjustForGameSpeed(scaledCost);
        totalValue += DiscountFixedAmount(
            NormalizeYields(GameCore::FixedPoint{adjustedCost}, static_cast<GameCore::YieldTypes>(
            yieldReference->GetCollectionIndex()), nullptr),
            discountRate, startTurn);
    }

    totalValue -= DiscountFixedAmount(
        NormalizeYields(
            GameCore::FixedPoint{player.GetUnits().GetCost(eBuilderType) / baseBuilderCharges},
            GameCore::YIELD_PRODUCTION, nullptr),
        discountRate, startTurn);
    totalValue -= DiscountIncomeStream(income, discountRate, endTurn) -
                  DiscountIncomeStream(income, discountRate, startTurn);
    return totalValue;
}

// Linux XP2 RVA 0x21c7c50
GameCore::FixedPoint ValueManager::HarvestResourceValue(
    GameCore::ResourceTypes resource, GameCore::FixedPoint discountRate,
    int startTurn, int endTurn, const GameCore::Player::Instance & player) {
    GameCore::UnitTypes eBuilderType = GetBuilderType();
    if (eBuilderType == static_cast<GameCore::UnitTypes>(-1)) return GameCore::FixedPoint{0};
    int baseBuilderCharges =
        player.GetUnits().GetExtraBuildCharges(eBuilderType);
    const auto & resourceDef =
        Definitions::GetResourceDefinitions().At(static_cast<unsigned>(resource));
    if (resourceDef->GetHarvests().GetCount() == 0)
        return GameCore::FixedPoint{0};

    baseBuilderCharges += 3;
    GameCore::FixedPoint income{0};
    for (const GameCore::Definition::Resource_Harvest * const & resourceHarvest :
         resourceDef->GetHarvests()) {
        if (!resourceHarvest) continue;
        income += DiscountFixedAmount(
            NormalizeYields(
                GameCore::FixedPoint{resourceHarvest->GetAmount()},
                static_cast<GameCore::YieldTypes>(
                    resourceHarvest->GetYieldReference()->GetCollectionIndex()), nullptr),
            discountRate, startTurn);
    }

    income -= DiscountFixedAmount(
        NormalizeYields(
            GameCore::FixedPoint{player.GetUnits().GetCost(eBuilderType) / baseBuilderCharges},
            GameCore::YIELD_PRODUCTION, nullptr),
        discountRate, startTurn);

    GameCore::FixedPoint resourceYieldValue{0};
    for (const GameCore::Definition::Resource_YieldChange * const & resourceYield :
         resourceDef->GetYieldChangeCollection()) {
        if (!resourceYield) continue;
        resourceYieldValue += NormalizeYields(
            GameCore::FixedPoint{resourceYield->GetYieldChange()},
            static_cast<GameCore::YieldTypes>(
                resourceYield->GetYieldReference()->GetCollectionIndex()), nullptr);
    }

    income -= DiscountIncomeStream(resourceYieldValue, discountRate, endTurn) -
              DiscountIncomeStream(resourceYieldValue, discountRate, startTurn);
    return income;
}

// Linux XP2 RVA 0x21d3790
GameCore::FixedPoint ValueManager::LevyValue(
    const GameCore::Player::Instance & player, GameCore::PlayerTypes minorCiv,
    GameCore::FixedPoint discountRate, int startTurn, int endTurn) {
    const GameCore::Player::Influence & influence = player.GetInfluence();
    const bool canLevy = influence.CanLevyMilitary(minorCiv);
    GameCore::FixedPoint armyValue{0};
    if (canLevy) {
        const GameCore::Player::Instance & minorCivPlayer =
            GameCore::Player::Manager::GetInstance().GetPlayer(minorCiv);
        GameCore::City::Instance * const capitalCity =
            minorCivPlayer.GetCities().GetCapitalCity();
        if (capitalCity) {
            for (const auto & unit : minorCivPlayer.GetUnits()) {
                if (!unit.CanBeLevied(minorCiv)) continue;
                armyValue += Value(static_cast<GameCore::UnitTypes>(unit.GetType()),
                                   discountRate, startTurn, endTurn, player, *capitalCity);
            }
        }
    }
    return armyValue;
}

// Linux XP2 RVA 0x21c7f90
GameCore::FixedPoint ValueManager::Value(
    GameCore::ImprovementTypes improvement, GameCore::FixedPoint discountRate,
    int startTurn, int endTurn, const GameCore::Map::Plot::Instance * plot,
    const GameCore::City::Instance & city, GameCore::AI::AiMapChanges & changes) {
    if (startTurn >= endTurn) return INVALID_PV;

    const auto & climateManager = GameCore::Game::Climate::Manager::Get();
    const auto droughtEvent = climateManager.GetDroughtModel().GetActiveDroughtTypeAtPlot(plot->GetIndex());
    if (droughtEvent != static_cast<GameCore::RandomEventTypes>(-1) &&
        climateManager.GetDroughtModel().IsDroughtRelatedImprovement(droughtEvent, improvement))
        return GameCore::FixedPoint{0};

    const auto * const & definition = GameCore::Definitions::GetImprovementDefinitions().At(
        static_cast<unsigned>(improvement));
    auto * const game = GameCore::Context::Globals::GetGame();
    const auto & allMods = game->GetGlobalAi().GetImprovementModifierAnalyzers();
    const auto & mods = allMods.at(static_cast<size_t>(improvement));

    const auto & riverManager = GameCore::Map::River::Manager::Get();
    if (riverManager.IsPlotFloodable(plot->GetIndex())) {
        const GameCore::FixedPoint floodPeriod = riverManager.GetFloodPeriod(plot->GetIndex(), 1);
        if (floodPeriod < GameCore::FixedPoint{endTurn}) {
            endTurn = floodPeriod.AsInt();
            if (endTurn <= startTurn) return GameCore::FixedPoint{0};
        }
    }
    const auto & featureManager = GameCore::Map::Feature::Manager::Get();
    if (featureManager.GetVolcanosEffecting(plot->GetIndex()).size() != 0) {
        const GameCore::FixedPoint eruptionPeriod = featureManager.GetVolcanicPeriod(plot->GetIndex(), 0);
        if (eruptionPeriod < GameCore::FixedPoint{endTurn}) {
            endTurn = eruptionPeriod.AsInt();
            if (endTurn <= startTurn) return GameCore::FixedPoint{0};
        }
    }

    const auto & player = GameCore::Player::Manager::GetInstance().GetPlayer(city.GetOwner());
    GameCore::FixedPoint totalValue = NormalizePseudoYields(
        GameCore::FixedPoint{1}, GameCore::PSEUDOYIELD_IMPROVEMENT, &player,
        static_cast<GameCore::PlayerTypes>(-1));
    for (const auto * const & yieldImprovement : definition->GetYieldChanges()) {
        if (!yieldImprovement) continue;
        totalValue += NormalizeYields(
            GameCore::FixedPoint{yieldImprovement->GetYieldChange()},
            static_cast<GameCore::YieldTypes>(
                yieldImprovement->GetYieldReference()->GetCollectionIndex()), &player);
    }
    const auto & yieldManager = GameCore::Context::Globals::GetMap()->GetImprovementYields();
    const auto & yieldChanges = definition->GetAdjacencyYieldChanges();
    for (const auto * const & change : yieldChanges) {
        if (!change) continue;
        const auto yield = static_cast<GameCore::YieldTypes>(
            change->GetYieldChangeReference()->GetYieldTypeReference()->GetCollectionIndex());
        const int amount = yieldManager.GetPlayerYieldFrom(
            city.GetOwner(), change->GetYieldChangeReference(), yield, plot, &changes, nullptr);
        totalValue += NormalizeYields(GameCore::FixedPoint{amount}, yield, &player);
    }
    if (definition->GetYieldFromAppealReference()) {
        const auto yield = static_cast<GameCore::YieldTypes>(
            definition->GetYieldFromAppealReference()->GetCollectionIndex());
        const GameCore::FixedPoint appealPercent{
            definition->GetYieldFromAppealPercent() * 0.01f};
        totalValue += NormalizeYields(appealPercent * GameCore::FixedPoint{plot->GetAppeal()}, yield, &player);
    }
    for (const auto * const & tourism : definition->GetTourismCollection()) {
        const GameCore::EraTypes playerEra = player.GetEra();
        const float tourismMultiplier =
            1.0f - 0.1f * std::max(0, 5 - static_cast<int>(playerEra));
        const auto tourismType = GameCore::Definition::Utility::NameToTourismSourceType(
            static_cast<int>(tourism->GetTourismSourceHash()));
        (void)city.GetCulture();
        const int tourismAmount = GameCore::City::Culture::GetTourismFromImprovementOnPlot(
            tourismType, plot, tourism->GetScalingFactor());
        totalValue += NormalizePseudoYields(GameCore::FixedPoint{tourismAmount},
            GameCore::PSEUDOYIELD_TOURISM, &player, static_cast<GameCore::PlayerTypes>(-1)) *
            GameCore::FixedPoint{tourismMultiplier};
    }
    const int numMajorWars = player.GetDiplomacy().NumMajorCivWars();
    totalValue += GameCore::FixedPoint{
        std::min(definition->GetDefenseModifier(), std::max(1, numMajorWars))};
    totalValue += GameCore::FixedPoint{
        std::min(definition->GetGrantFortification(), numMajorWars)};

    const Data::TypedVariant * const damageProperty = definition->FindProperty(0x7d27db83);
    if (damageProperty && static_cast<int>(*damageProperty) > 0) {
        const GameCore::FixedPoint warScore = player.GetTargets().GetKnowledgeBase().GetWarKnowledge(
            static_cast<GameCore::PlayerTypes>(0x3f)).CurrentWarScore();
        if (warScore < GameCore::FixedPoint{0}) {
            totalValue -= warScore * GameCore::FixedPoint{static_cast<int>(*damageProperty)};
        }
        const Data::TypedVariant * const adjacentDamage = definition->FindProperty(0x8634aa0f);
        if (adjacentDamage && static_cast<int>(*adjacentDamage) > 0) {
            totalValue -= warScore * GameCore::FixedPoint{static_cast<int>(*adjacentDamage)};
        }
    }

    for (const auto * const & validBuilder : definition->GetValidBuildUnits()) {
        if (!validBuilder->IsConsumesCharge()) {
            totalValue *= GameCore::FixedPoint{3};
            break;
        }
    }
    GameCore::FixedPoint income = DiscountIncomeStream(totalValue, discountRate, endTurn) -
        DiscountIncomeStream(totalValue, discountRate, startTurn);
    if (definition->GetHousing() > 0) {
        income += HousingModifierValue(city.GetCityBuildAI(), city.GetGrowth(), discountRate,
                                       city.GetPopulation(), definition->GetHousing(), startTurn, endTurn) /
            GameCore::FixedPoint{definition->GetTilesRequired()};
    }
    if (player.GetCulture().IsCultureBombTrigger(improvement, nullptr))
        income += CultureBombValue(discountRate, startTurn, endTurn, plot, city);

    GameCore::AI::GameModifierAnalysis analysis;
    analysis.StartTurn = startTurn;
    analysis.TimeHorizon = endTurn;
    analysis.Player = &player;
    analysis.City = &city;
    analysis.Plot = plot;
    analysis.DiscountRate = discountRate.AsFloat();
    income += ModifierValue(analysis, mods, changes);
    if (!changes.size()) {
        auto & change = changes.emplace_back();
        change.Location = plot->GetLocation();
        change.PlotIndex = plot->GetIndex();
        change.AddedImprovement = improvement;
        income += AdjacenciesWithChanges(plot->GetLocation(), changes, discountRate,
                                         startTurn, endTurn, player, city);
    }
    return income;
}

// Linux XP2 RVA 0x21ca260
GameCore::FixedPoint ValueManager::Value(
    GameCore::DistrictTypes district, GameCore::FixedPoint discountRate,
    int startTurn, int endTurn, const GameCore::Map::Plot::Instance * plot,
    const GameCore::City::Instance & city, GameCore::AI::AiMapChanges & changes) {
    if (startTurn >= endTurn) return INVALID_PV;

    const auto * const & districtDef = GameCore::Definitions::GetDistrictDefinitions().At(
        static_cast<unsigned>(district));
    const auto * const districtDefXp2 = GameCore::Definitions::GetDistrict_XP2Definitions().Find(
        districtDef->GetDistrictTypeHash());
    const unsigned int numYields = GameCore::Definitions::GetYieldDefinitions().GetCount();
    const auto & yieldCalculator = GameCore::Context::Globals::GetMap()->GetImprovementYields();
    const auto & builder = GameCore::Context::Globals::GetMap()->GetImprovementBuilder();
    const auto & cityOwner = GameCore::Player::Manager::GetInstance().GetPlayer(city.GetOwner());
    const auto & globalAi = GameCore::Context::Globals::GetGame()->GetGlobalAi();
    const auto & mods = globalAi.GetDistrictModifierAnalyzers().at(static_cast<size_t>(district));
    GameCore::FixedPoint districtDesire{0};

    if (districtDef->IsCoast() && plot->IsLake()) return INVALID_PV;

    const auto & riverManager = GameCore::Map::River::Manager::Get();
    if ((!districtDefXp2 || !districtDefXp2->IsPreventsFloods()) &&
        riverManager.IsPlotFloodable(plot->GetIndex())) {
        const GameCore::FixedPoint floodPeriod = riverManager.GetFloodPeriod(plot->GetIndex(), 1);
        if (floodPeriod < GameCore::FixedPoint{endTurn}) {
            endTurn = floodPeriod.AsInt();
            if (endTurn <= startTurn) return GameCore::FixedPoint{0};
        }
    }

    const auto & featureManager = GameCore::Map::Feature::Manager::Get();
    if (featureManager.GetVolcanosEffecting(plot->GetIndex()).size() != 0) {
        const GameCore::FixedPoint eruptionPeriod = featureManager.GetVolcanicPeriod(plot->GetIndex(), 0);
        if (eruptionPeriod < GameCore::FixedPoint{endTurn}) {
            endTurn = eruptionPeriod.AsInt();
            if (endTurn <= startTurn) return GameCore::FixedPoint{0};
        }
    }

    const auto baseDistrictDesire = NormalizePseudoYields(GameCore::FixedPoint{1},
        GameCore::PSEUDOYIELD_DISTRICT, &cityOwner, static_cast<GameCore::PlayerTypes>(-1));
    districtDesire += baseDistrictDesire;
    districtDesire += NormalizePseudoYields(GameCore::FixedPoint{
        GameCore::Game::Eras::Get().GetPlayerEraScorePerDistrictConstructed(cityOwner.GetID())},
        GameCore::PSEUDOYIELD_GOLDENAGE_POINT, &cityOwner, static_cast<GameCore::PlayerTypes>(-1));

    const GameCore::District::Instance * sampleDistrict = nullptr;
    for (const auto & ownedDistrict : cityOwner.GetDistricts()) {
        if (ownedDistrict.GetType() == district) {
            sampleDistrict = &ownedDistrict;
            break;
        }
    }

    using DistrictIndexList = GameCore::IndexList<GameCore::FixedPoint,
        GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>,
        &GameCore::Definitions::GetDistrictDefinitions, void>;
    DistrictIndexList adjacencyValues{GameCore::FixedPoint{0}};
    for (unsigned int yield = 0; yield < numYields; ++yield) {
        const auto yieldType = static_cast<GameCore::YieldTypes>(yield);
        const int baseYield = yieldCalculator.GetYieldFrom(district, yieldType, plot, &changes);
        districtDesire += NormalizeYields(GameCore::FixedPoint{baseYield}, yieldType, &cityOwner);

        for (const auto * const & adjacency : districtDef->GetAdjacencyYieldChanges()) {
            if (!adjacency) continue;
            adjacencyValues[static_cast<int>(district)] += NormalizeYields(
                GameCore::FixedPoint{yieldCalculator.GetPlayerYieldFrom(city.GetOwner(),
                    adjacency->GetYieldChangeReference(), yieldType, plot, &changes, nullptr)},
                yieldType, &cityOwner);
        }

        if (sampleDistrict) {
            districtDesire += NormalizeYields(
                GameCore::FixedPoint{sampleDistrict->GetYieldChange(yieldType)}, yieldType, &cityOwner);
            districtDesire += NormalizeYields(
                GameCore::FixedPoint{sampleDistrict->GetBaseYieldChange(yieldType)}, yieldType, &cityOwner);
        } else if (baseYield > 0) {
            const int MINOR_CIV_INCREASE_VALUE = 2;
            for (auto * const & minorCiv : GameCore::Player::Manager::GetInstance().GetAliveMinors()) {
                if (minorCiv->GetGrandStrategicAI().GetCityPlanner().GetDistrictPreference(district) !=
                    static_cast<GameCore::AI::BuildingPreference>(1)) continue;
                if (minorCiv->GetInfluence().GetTokensReceived(cityOwner.GetID()) >= 6)
                    districtDesire += NormalizeYields(GameCore::FixedPoint{MINOR_CIV_INCREASE_VALUE},
                        yieldType, &cityOwner);
                if (minorCiv->GetInfluence().GetSuzerain() == cityOwner.GetID())
                    districtDesire += NormalizeYields(GameCore::FixedPoint{4}, yieldType, &cityOwner);
            }
        }
    }

    for (auto * const & otherDistrictDef : GameCore::Definitions::GetDistrictDefinitions()) {
        const auto otherDistrict = static_cast<GameCore::DistrictTypes>(
            otherDistrictDef->GetCollectionIndex());
        if (otherDistrict == district) continue;
        if (!cityOwner.GetDistricts().CanEverZone(otherDistrict)) continue;
        if (city.GetDistricts().HasDistrict(otherDistrict, false, true)) continue;
        if (!builder.CanHaveDistrict(plot, otherDistrict, city.GetOwner(), true, true, true, false, &city))
            continue;
        for (const auto * const & adjacency : otherDistrictDef->GetAdjacencyYieldChanges()) {
            if (!adjacency) continue;
            for (unsigned int yield = 0; yield < numYields; ++yield) {
                const auto yieldType = static_cast<GameCore::YieldTypes>(yield);
                adjacencyValues[static_cast<int>(otherDistrict)] += NormalizeYields(
                    GameCore::FixedPoint{yieldCalculator.GetPlayerYieldFrom(city.GetOwner(),
                        adjacency->GetYieldChangeReference(), yieldType, plot, &changes, nullptr)},
                    yieldType, &cityOwner);
            }
        }
    }
    districtDesire += adjacencyValues[static_cast<int>(district)];
    const auto & maxValue = std::max_element(adjacencyValues.begin(), adjacencyValues.end());
    if (maxValue != adjacencyValues.end() && *maxValue > adjacencyValues[static_cast<int>(district)] &&
        !districtDef->IsAqueduct()) districtDesire -= *maxValue;

    if (districtDef->GetHitPoints().IsValid()) {
        GameCore::FixedPoint hpValue{
            static_cast<float>(districtDef->GetHitPoints().Get()) * 0.02f};
        const GameCore::FixedPoint baseDesire = NormalizePseudoYields(GameCore::FixedPoint{1},
            GameCore::PSEUDOYIELD_CITY_DEFENSES, nullptr, static_cast<GameCore::PlayerTypes>(-1));
        const GameCore::FixedPoint ownerDesire = NormalizePseudoYields(GameCore::FixedPoint{1},
            GameCore::PSEUDOYIELD_CITY_DEFENSES, &cityOwner, static_cast<GameCore::PlayerTypes>(-1));
        hpValue *= (baseDesire - ownerDesire) / baseDesire + GameCore::FixedPoint{1};
        districtDesire += hpValue;
    }

    const int numCurrentDistricts = city.GetDistricts().GetNumDistricts(true, false, true, false, false);
    const int eraChronology = GameCore::Definitions::GetEraDefinitions().At(
        static_cast<unsigned>(cityOwner.GetEra()))->GetChronologyIndex();
    if (!districtDef->IsRequiresPopulation() ||
        city.GetDistricts().GetNumAllowedDistricts() > numCurrentDistricts) {
        districtDesire += baseDistrictDesire * GameCore::FixedPoint{eraChronology} * GameCore::FixedPoint{0.5f};
    }
    if (plot->GetCityAttributes().GetDistrictType() == district)
        districtDesire += baseDistrictDesire * GameCore::FixedPoint{eraChronology};

    int regionRange = 0;
    for (const auto * const & districtBldg : districtDef->GetBuildingCollectionReference()) {
        if (!districtBldg) continue;
        if (cityOwner.GetCities().GetBuildBuilding(static_cast<GameCore::BuildingTypes>(
                districtBldg->GetCollectionIndex())) ==
            static_cast<GameCore::BuildingTypes>(districtBldg->GetCollectionIndex()))
            regionRange = std::max(regionRange, districtBldg->GetRegionalRange());
    }
    if (regionRange > 0) {
        int numCitiesInRange = 0;
        for (const auto & playerCityInstance : cityOwner.GetCities()) {
            if (&playerCityInstance == &city) continue;
            if (GameCore::Context::Globals::GetMap()->GetPlotDistance(
                    playerCityInstance.GetLocation(), city.GetLocation()) > regionRange) continue;
            bool alreadyCovered = false;
            for (const auto & curDistrict : cityOwner.GetDistricts()) {
                if (curDistrict.GetType() == district &&
                    GameCore::Context::Globals::GetMap()->GetPlotDistance(
                        curDistrict.GetLocation(), playerCityInstance.GetLocation()) <= regionRange) {
                    alreadyCovered = true;
                    break;
                }
            }
            if (!alreadyCovered) ++numCitiesInRange;
        }
        districtDesire *= GameCore::FixedPoint{static_cast<float>(numCitiesInRange + 1) * 0.5f};
    }

    if (districtDef->GetAppeal() != 0) {
        bool hasHousingNeighbor = false;
        auto housingNeighbor = [&hasHousingNeighbor](const GameCore::Map::Plot::Instance * neighbor) {
            if (neighbor->GetCityAttributes().GetDistrictType() == static_cast<GameCore::DistrictTypes>(-1))
                return;
            const auto * const neighborDef = GameCore::Definitions::GetDistrictDefinitions().At(
                static_cast<unsigned>(neighbor->GetCityAttributes().GetDistrictType()));
            hasHousingNeighbor |= neighborDef->GetHousing() > 0;
        };
        const auto * const map = GameCore::Context::Globals::GetMap();
        map->IterateNeighbors(plot, 1, housingNeighbor);
        if (hasHousingNeighbor)
            districtDesire += NormalizeYields(
                GameCore::FixedPoint{static_cast<float>(districtDef->GetAppeal()) * 0.5f},
                GameCore::YIELD_FOOD, &cityOwner);
    }

    GameCore::FixedPoint militaryUnitValue{0};
    if (districtDef->GetMilitaryDomain()) {
        const auto domain = static_cast<GameCore::DomainTypes>(
            GameCore::Definition::Utility::NameToDomainType(districtDef->GetMilitaryDomainHash()));
        bool canBuildUnitsOfDomain = city.CanBuildUnitsOfDomain(domain);
        if (!canBuildUnitsOfDomain) {
            GameCore::FixedPoint domainBonus{5};
            if (domain == GameCore::DomainTypes::DOMAIN_SEA) {
                domainBonus = NormalizePseudoYields(domainBonus, GameCore::PSEUDOYIELD_UNIT_NAVAL_COMBAT,
                    &cityOwner, static_cast<GameCore::PlayerTypes>(-1));
            } else if (domain == GameCore::DomainTypes::DOMAIN_AIR) {
                domainBonus = NormalizePseudoYields(domainBonus, GameCore::PSEUDOYIELD_UNIT_AIR_COMBAT,
                    &cityOwner, static_cast<GameCore::PlayerTypes>(-1));
            }
            for (const auto & cityInDomain : cityOwner.GetCities())
                canBuildUnitsOfDomain |= cityInDomain.CanBuildUnitsOfDomain(domain);
            if (!canBuildUnitsOfDomain) domainBonus *= GameCore::FixedPoint{2};
            districtDesire += domainBonus;
        }

        if (domain != static_cast<GameCore::DomainTypes>(-1)) {
            if (!canBuildUnitsOfDomain) {
                const unsigned int airHash = GameCore::Utilities::MakeHash("DOMAIN_AIR");
                const unsigned int seaHash = GameCore::Utilities::MakeHash("DOMAIN_SEA");
                const unsigned int districtDomainHash = domain == static_cast<GameCore::DomainTypes>(1)
                    ? airHash : (domain == static_cast<GameCore::DomainTypes>(0) ? seaHash : 0xffffffffu);
                for (auto * const & unitDef : GameCore::Definitions::GetUnitDefinitions()) {
                    if (unitDef->GetDomainHash() != districtDomainHash) continue;
                    militaryUnitValue += std::max(city.GetCityBuildAI().PresentValueOf(
                        static_cast<GameCore::UnitTypes>(unitDef->GetCollectionIndex())), GameCore::FixedPoint{0});
                }
            } else {
                ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0>> resourceAmounts;
                cityOwner.GetResources().GetAvailableResourceAmounts(resourceAmounts);
                for (auto * const & resourceDef : GameCore::Definitions::GetResourceDefinitions()) {
                    for (const auto * const & unitDef : resourceDef->GetStrategicUnitCollection()) {
                        if (resourceAmounts[static_cast<size_t>(resourceDef->GetCollectionIndex())] == 0 ||
                            resourceAmounts[static_cast<size_t>(resourceDef->GetCollectionIndex())] >=
                                GameCore::Context::Globals::GetParameters()
                                    ->STRATEGIC_RESOURCE_MINIMUM_FOR_PRODUCTION_ANYWHERE() ||
                            !unitDef) continue;
                        militaryUnitValue += std::max(city.GetCityBuildAI().PresentValueOf(
                            static_cast<GameCore::UnitTypes>(unitDef->GetCollectionIndex())), GameCore::FixedPoint{0});
                    }
                }
            }
        }
    }

    districtDesire -= NormalizeYields(GameCore::FixedPoint{districtDef->GetMaintenance()},
        GameCore::YIELD_GOLD, &cityOwner);
    for (const auto * const & gppRef : districtDef->GetGreatPersonPointsReference()) {
        if (!gppRef) continue;
        const auto * const & yieldRef = gppRef->GetGreatPersonClassReference()->GetPseudoYieldReference();
        if (!yieldRef) continue;
        districtDesire += NormalizePseudoYields(GameCore::FixedPoint{gppRef->GetPointsPerTurn()},
            static_cast<GameCore::PseudoYieldTypes>(yieldRef->GetCollectionIndex()),
            &cityOwner, static_cast<GameCore::PlayerTypes>(-1));
    }

    GameCore::FixedPoint totalValue = DiscountIncomeStream(districtDesire, discountRate, endTurn) -
        DiscountIncomeStream(districtDesire, discountRate, startTurn);
    totalValue += militaryUnitValue;
    int housing = districtDef->GetHousing();
    if (districtDef->IsAqueduct())
        housing += GameCore::Context::Globals::GetParameters()->CITY_POPULATION_AQUEDUCT_BOOST();
    if (housing > 0) {
        const auto & cityGrowth = city.GetGrowth();
        const int finalHousingIncrease = cityGrowth.AdjustHousingForAppeal(
            plot->GetLocation(), district, housing);
        totalValue += HousingModifierValue(city.GetCityBuildAI(), city.GetGrowth(), discountRate,
            city.GetPopulation(), finalHousingIncrease, startTurn, endTurn);
    }
    if (cityOwner.GetCulture().IsCultureBombTrigger(district, nullptr))
        totalValue += CultureBombValue(discountRate, startTurn, endTurn, plot, city);

    if (districtDefXp2 && districtDefXp2->IsPreventsFloods()) {
        const auto * const map = GameCore::Context::Globals::GetMap();
        for (const auto & riverName : riverManager.GetRiverTypes(plot->GetIndex())) {
            const auto * const river = riverManager.GetRiver(riverName);
            if (!river) continue;
            for (const int & floodPlotIndex : river->GetRiverFloodplains()) {
                const auto * const floodPlot = map->GetPlot(floodPlotIndex);
                if (!floodPlot || floodPlot->GetOwner() != city.GetOwner()) continue;
                if (floodPlot->GetImprovementType() != static_cast<GameCore::ImprovementTypes>(-1)) {
                    totalValue += GameCore::FixedPoint{100};
                } else if (floodPlot->GetDistrictType() != static_cast<GameCore::DistrictTypes>(-1) &&
                           !GameCore::Definitions::GetDistrictDefinitions().At(
                               static_cast<unsigned>(floodPlot->GetDistrictType()))->IsInternalOnly()) {
                    totalValue += GameCore::FixedPoint{300};
                }
            }
        }
    }
    if (districtDefXp2 && districtDefXp2->IsCanal()) {
        const int numTradeRoutes = cityOwner.GetTrade().GetOutgoingRouteCapacity();
        totalValue += GameCore::FixedPoint{numTradeRoutes * 100};
    }

    GameCore::FixedPoint projectTotalValue{0};
    int maxNumDistricts = -1;
    for (const auto * const & project : districtDef->GetProjectCollection()) {
        if (!project) continue;
        auto projectValue = Value(static_cast<GameCore::ProjectTypes>(
            project->GetCollectionIndex()), discountRate, startTurn, endTurn,
            cityOwner, city, &globalAi.GetProjectModifierAnalyzers()[
                static_cast<size_t>(project->GetCollectionIndex())]) * GameCore::FixedPoint{0.1f};
        if (project->IsSpaceRace() && projectValue > GameCore::FixedPoint{0})
            maxNumDistricts = std::max(1, maxNumDistricts + 1);
        if (cityOwner.GetGrandStrategicAI().IsProjectFavored(
                static_cast<GameCore::ProjectTypes>(project->GetCollectionIndex())))
            projectValue *= GameCore::FixedPoint{3};
        projectTotalValue += std::max(projectValue, GameCore::FixedPoint{0});
    }
    maxNumDistricts = static_cast<int>(std::ceil(static_cast<float>(maxNumDistricts) * 0.5f));
    if (maxNumDistricts > 0 && plot->GetCityAttributes().GetDistrictType() != district) {
        if (cityOwner.GetDistricts().GetNumDistrictsOfType(district, true, true) <= maxNumDistricts) {
            totalValue += projectTotalValue / GameCore::FixedPoint{
                cityOwner.GetDistricts().GetNumDistrictsOfType(district, false, false) + 1};
        } else {
            totalValue = 0;
        }
    }

    GameCore::AI::GameModifierAnalysis modAnalysis;
    modAnalysis.StartTurn = startTurn;
    modAnalysis.TimeHorizon = endTurn;
    modAnalysis.City = &city;
    modAnalysis.District = district;
    modAnalysis.Player = &cityOwner;
    modAnalysis.DiscountRate = discountRate.AsFloat();
    totalValue += ModifierValue(modAnalysis, mods, changes);
    if (!changes.size()) {
        auto & districtChange = changes.emplace_back();
        districtChange.Location = plot->GetLocation();
        districtChange.PlotIndex = plot->GetIndex();
        districtChange.AddedDistrict = district;
        totalValue += AdjacenciesWithChanges(plot->GetLocation(), changes, discountRate,
            startTurn, endTurn, cityOwner, city);
    }
    return totalValue;
}

// Linux XP2 RVA 0x21cbfd0
GameCore::FixedPoint ValueManager::Value(
    GameCore::ProjectTypes project, GameCore::FixedPoint discountRate,
    int startTurn, int endTurn, const GameCore::Player::Instance & player,
    const GameCore::City::Instance & city, const ModList * mods) {
    if (startTurn >= endTurn) return INVALID_PV;
    GameCore::FixedPoint projectValue{0};
    const auto * const & projectDef = GameCore::Definitions::GetProjectDefinitions().At(
        static_cast<unsigned>(project));
    const auto * const & projectDef_XP2 = GameCore::Definitions::GetProject_XP2Definitions().Find(
        projectDef->GetProjectTypeHash());
    if (projectDef->GetMaxPlayerInstances().IsValid() &&
        projectDef->GetMaxPlayerInstances().Get() <= player.GetStats().GetNumProjectsAdvanced(project))
        return INVALID_PV;

    for (const auto * const & descendant : projectDef->GetAntecedantProjectCollectionReference()) {
        if (!descendant) continue;
        const auto * const descendantProject = descendant->GetProjectReference();
        const auto projectType = static_cast<GameCore::ProjectTypes>(descendantProject->GetCollectionIndex());
        const int timeToBuild = city.GetBuildQueue().GetTurnsLeft(projectType, GameCore::FixedPoint{0});
        projectValue += std::max(
            Value(projectType, discountRate, startTurn + timeToBuild, endTurn, player, city, nullptr),
            GameCore::FixedPoint{200});
        if (descendantProject->GetPrereqResourceReference()) {
            projectValue += NormalizePseudoYields(GameCore::FixedPoint{250.0f},
                GameCore::PSEUDOYIELD_NUCLEAR_WEAPON, &player, static_cast<GameCore::PlayerTypes>(-1));
            projectValue += NormalizePseudoYields(GameCore::FixedPoint{500},
                GameCore::PSEUDOYIELD_NUCLEAR_WEAPON, &player, static_cast<GameCore::PlayerTypes>(-1)) -
                NormalizePseudoYields(GameCore::FixedPoint{500},
                    GameCore::PSEUDOYIELD_NUCLEAR_WEAPON, nullptr, static_cast<GameCore::PlayerTypes>(-1));
        }
    }

    if (projectDef->IsSpaceRace()) {
        std::function<int(int, const GameCore::Definition::Project * const &)> prereqLevelCheck =
            // Linux XP2 RVA 0x21d3e40
            [&prereqLevelCheck](int level, const GameCore::Definition::Project * const & current) {
                ++level;
                for (const auto * const & link : current->GetPrereqProjectCollectionReference()) {
                    if (link) {
                        const auto * const descendantProject = link->GetPrereqProjectReference();
                        level = std::max(level, prereqLevelCheck(level, descendantProject));
                    }
                }
                return level;
            };
        const int level = prereqLevelCheck(0, projectDef);
        projectValue += NormalizePseudoYields(GameCore::FixedPoint{level * level},
            GameCore::PSEUDOYIELD_SPACE_RACE, &player, static_cast<GameCore::PlayerTypes>(-1));
        const auto & playerStats = player.GetStats();
        for (auto * const & candidate : GameCore::Definitions::GetProjectDefinitions()) {
            if (candidate->IsSpaceRace() &&
                playerStats.GetNumProjectsAdvanced(static_cast<GameCore::ProjectTypes>(
                    candidate->GetCollectionIndex())) > 0)
                projectValue += NormalizePseudoYields(GameCore::FixedPoint{1},
                    GameCore::PSEUDOYIELD_SPACE_RACE, &player, static_cast<GameCore::PlayerTypes>(-1));
        }
    }
    for (const auto * const & gppPoint : projectDef->GetGreatPersonPointsReference()) {
        if (!gppPoint) continue;
        const auto yieldType = static_cast<GameCore::PseudoYieldTypes>(
            gppPoint->GetGreatPersonClassReference()->GetPseudoYieldReference()->GetCollectionIndex());
        const int basePoints = gppPoint->GetPoints();
        const int param1 = gppPoint->GetPointProgressionParam1();
        int data1 = player.GetTechs().GetPercentCompleteAllTechs() >
                player.GetCulture().GetPercentCompleteAllCivics()
            ? player.GetTechs().GetPercentCompleteAllTechs()
            : player.GetCulture().GetPercentCompleteAllCivics();
        data1 = GameCore::Rules::Economic::Get().ComputeCostEscalation(
            GameCore::CostProgressionModels::COST_PROGRESSION_GAME_PROGRESS,
            basePoints, param1, data1, &player);
        projectValue += NormalizePseudoYields(GameCore::FixedPoint{data1}, yieldType,
            &player, static_cast<GameCore::PlayerTypes>(-1)) * GameCore::FixedPoint{4};
    }

    if (projectDef->IsOuterDefenseRepair() && city.GetCombat().GetHighestOuterDefenseDamage() > 0) {
        projectValue += GameCore::FixedPoint{
            10 * city.GetCombat().GetHighestOuterDefenseDamage() * city.GetPopulation() *
            city.GetDistricts().GetNumDistricts(false, true, false, false, false)};
    }

    const GameCore::FixedPoint VALUE_PER_ERA_PER_EMERGENCY{0.5f};
    const auto & emergencyManager = GameCore::Emergency::Manager::Get();
    if ((projectDef->IsUnlocksFromEffect() ||
         (projectDef_XP2 && projectDef_XP2->IsUnlocksFromEffect())) &&
        player.GetSpecialAllowedProject(project)) {
        const int eraChronology = player.GetEra() != static_cast<GameCore::EraTypes>(-1)
            ? GameCore::Definitions::GetEraDefinitions().At(
                static_cast<unsigned>(player.GetEra()))->GetChronologyIndex() : 1;
        if (projectDef_XP2) {
            for (const auto * const & scoreSource : projectDef_XP2->GetEmergencyScoreCollectionReference()) {
                // CollectionPropertyBuilder stores only resolved score source rows.
                const auto * const actualEmergency =
                    GameCore::Definitions::GetEmergencyAllianceDefinitions().Find(
                        scoreSource->GetEmergencyTypeHash());
                if (!actualEmergency) continue;
                const auto curEmergencies = emergencyManager.GetPlayersEmergencies(
                    player.GetID(), static_cast<GameCore::EmergencyTypes>(
                        actualEmergency->GetCollectionIndex()));
                projectValue += NormalizePseudoYields(
                    VALUE_PER_ERA_PER_EMERGENCY * GameCore::FixedPoint{eraChronology},
                    GameCore::PSEUDOYIELD_DIPLOMATIC_VICTORY_POINT,
                    &player, static_cast<GameCore::PlayerTypes>(-1)) *
                    GameCore::FixedPoint{static_cast<int>(curEmergencies.size())};
            }
        }
    }

    projectValue = DiscountFixedAmount(projectValue, discountRate, startTurn);
    const auto * const projectDef_XP1 = GameCore::Definitions::GetProject_XP1Definitions().Find(
        projectDef->GetProjectTypeHash());
    if (projectDef_XP1 && projectDef_XP1->GetIdentityPerCitizenChange() != 0.0f &&
        city.GetCulturalIdentity().CalculateLoyaltyPerTurn() < GameCore::FixedPoint{0}) {
        projectValue += DiscountTimedIncomeStream(
            GameCore::FixedPoint{
                city.GetPopulation() * projectDef_XP1->GetIdentityPerCitizenChange()},
            discountRate, 0, startTurn);
    }

    GameCore::AI::AiMapChanges buildingChanges;
    if (projectDef_XP2 && projectDef_XP2->GetCreateBuilding()) {
        int neededConsumableBuilding = 0;
        bool hasConsumableBuilding = false;
        projectValue += Value(static_cast<GameCore::BuildingTypes>(
                                  projectDef_XP2->GetCreateBuildingReference()->GetCollectionIndex()),
                              discountRate, startTurn, endTurn, player, city,
                              GameCore::PlotCoord{}, buildingChanges);
        for (const auto & cost : projectDef_XP2->GetBuildingCostCollectionReference()) {
            ++neededConsumableBuilding;
            if (city.GetBuildings().HasBuilding(static_cast<GameCore::BuildingTypes>(
                    cost->GetConsumedBuildingReference()->GetCollectionIndex()))) {
                projectValue -= Value(static_cast<GameCore::BuildingTypes>(
                                          cost->GetConsumedBuildingReference()->GetCollectionIndex()),
                                      discountRate, startTurn, endTurn, player, city,
                                      GameCore::PlotCoord{}, buildingChanges);
                hasConsumableBuilding = true;
            }
        }
        if (neededConsumableBuilding && !hasConsumableBuilding) return INVALID_PV;
    }

    const auto & projectMods = mods ? *mods : GameCore::Game::GetInstance().GetGlobalAi()
        .GetProjectModifierAnalyzers()[static_cast<size_t>(project)];
    GameCore::AI::GameModifierAnalysis modAnalysis;
    modAnalysis.Player = &player;
    modAnalysis.City = &city;
    modAnalysis.StartTurn = startTurn;
    modAnalysis.TimeHorizon = endTurn;
    modAnalysis.DiscountRate = discountRate.AsFloat();
    if (projectMods.size()) {
        GameCore::AI::AiMapChanges changes;
        projectValue += ModifierValue(modAnalysis, projectMods, changes);
    }
    return projectValue;
}

// Linux XP2 RVA 0x21c9530
GameCore::FixedPoint ValueManager::Value(
    GameCore::CivicTypes civic, GameCore::FixedPoint discountRate,
    int startTurn, int endTurn, const GameCore::Player::Instance & player,
    const ::Types::Vector<GameCore::PolicyTypes, ::Types::LinearAlloc::Default<1, 0>> & policies,
    const ::Types::Vector<GameCore::GovernmentTypes, ::Types::LinearAlloc::Default<1, 0>> & governments,
    const ::Types::Vector<ModList, ::Types::LinearAlloc::Default<1, 0>> & policyMods,
    const ::Types::Vector<ModList, ::Types::LinearAlloc::Default<1, 0>> & governmentMods,
    const ModList * mods) {
    if (startTurn >= endTurn) return INVALID_PV;
    GameCore::FixedPoint value = DiscountTimedIncomeStream(
        NormalizePseudoYields(GameCore::FixedPoint{1}, GameCore::PSEUDOYIELD_CIVIC,
                              &player, static_cast<GameCore::PlayerTypes>(-1)),
        discountRate, startTurn, endTurn);

    const auto & culture = player.GetCulture();
    const auto & cultureAi = player.GetCultureAI();
    if (governments.size()) {
        const auto current = culture.GetCurrentGovernment();
        const auto reference = current == static_cast<GameCore::GovernmentTypes>(-1)
            ? GameCore::FixedPoint{0} : cultureAi.GetValueOfGovt(current);
        for (const auto & candidate : governments) {
            value += std::max(cultureAi.GetValueOfGovt(candidate) - reference,
                              cultureAi.GetValueOfGovt(candidate) * GameCore::FixedPoint{0.5f});
        }
    }

    const auto * const definition = GameCore::Definitions::GetCivicDefinitions().At(
        static_cast<unsigned>(civic));
    int eraIndex = -1;
    if (definition->GetEraReference())
        eraIndex = static_cast<int>(definition->GetEraReference()->GetCollectionIndex());
    const int eraDifference = static_cast<int>(player.GetEras().GetGameEra()) - eraIndex;
    if (eraDifference > 0) {
        value *= GameCore::FixedPoint{eraDifference};
    } else {
        const int eraScore = GameCore::Game::Eras::Get().GetPlayerEraScorePerCurrentCivic(
            player.GetID());
        value += NormalizePseudoYields(GameCore::FixedPoint{eraScore},
            GameCore::PSEUDOYIELD_GOLDENAGE_POINT, &player, static_cast<GameCore::PlayerTypes>(-1));
    }

    for (const auto * const & unitLink : definition->GetUnitCollection()) {
        if (!unitLink) continue;
        const auto unit = static_cast<GameCore::UnitTypes>(unitLink->GetCollectionIndex());
        GameCore::FixedPoint sum{0};
        int count = 0;
        for (const auto & city : player.GetCities().GetList()) {
            if (!player.GetUnits().CanEverTrain(unit)) continue;
            if (!city.GetBuildQueue().IsValidDomainForUnit(unit)) continue;
            const auto bid = city.GetCityBuildAI().PresentValueOf(unit);
            if (bid > GameCore::FixedPoint{0}) {
                ++count;
                sum += bid;
            }
        }
        if (count > 0) {
            sum /= GameCore::FixedPoint{count};
            value += sum;
        }

        for (const auto * const & baseLink : unitLink->GetBaseUnitCollection()) {
            if (!baseLink) continue;
            const auto base = static_cast<GameCore::UnitTypes>(
                baseLink->GetUnitReference()->GetCollectionIndex());
            const int owned = player.GetUnits().GetNumUnitsOfType(base);
            if (owned <= 0) continue;
            const int cost = GameCore::Rules::Units::Get().GetUpgradeCost(
                base, unit, &player, 0, static_cast<GameCore::MilitaryFormationTypes>(-1), nullptr);
            value += std::max(sum - NormalizeYields(
                GameCore::FixedPoint{cost}, GameCore::YIELD_GOLD, &player), GameCore::FixedPoint{20}) *
                GameCore::FixedPoint{owned};
        }
    }
    if (!GameCore::Rules::Units::Get().CanFormMilitaryFormation(
            player.GetID(), GameCore::DomainTypes::DOMAIN_LAND,
            GameCore::MilitaryFormationTypes::CORPS_MILITARY_FORMATION, nullptr) &&
        player.GetUnits().GetCorpsArmyUnlockCivic(true, true) == civic) {
        value += NormalizePseudoYields(GameCore::FixedPoint{100},
            GameCore::PSEUDOYIELD_UNIT_COMBAT, &player, static_cast<GameCore::PlayerTypes>(-1));
    }
    if (!GameCore::Rules::Units::Get().CanFormMilitaryFormation(
            player.GetID(), GameCore::DomainTypes::DOMAIN_LAND,
            GameCore::MilitaryFormationTypes::ARMY_MILITARY_FORMATION, nullptr) &&
        player.GetUnits().GetCorpsArmyUnlockCivic(true, false) == civic) {
        value += NormalizePseudoYields(GameCore::FixedPoint{100},
            GameCore::PSEUDOYIELD_UNIT_COMBAT, &player, static_cast<GameCore::PlayerTypes>(-1));
    }

    for (const auto * const & building : definition->GetBuildingCollectionReference()) {
        if (!building || !player.GetCities().CanEverConstruct(
                static_cast<GameCore::BuildingTypes>(building->GetCollectionIndex()))) continue;
        if (building->IsIsWonder()) {
            value += DiscountTimedIncomeStream(
                NormalizePseudoYields(GameCore::FixedPoint{0.5f},
                    GameCore::PSEUDOYIELD_WONDER, &player, static_cast<GameCore::PlayerTypes>(-1)),
                discountRate, startTurn, endTurn);
        } else {
            value += DiscountTimedIncomeStream(GameCore::FixedPoint{0.5f},
                                               discountRate, startTurn, endTurn);
        }
    }
    for (const auto * const & district : definition->GetDistrictCollectionReference()) {
        if (!district || !player.GetDistricts().CanEverZone(
                static_cast<GameCore::DistrictTypes>(district->GetCollectionIndex()))) continue;
        value += DiscountTimedIncomeStream(
            NormalizePseudoYields(GameCore::FixedPoint{0.5f},
                GameCore::PSEUDOYIELD_DISTRICT, &player, static_cast<GameCore::PlayerTypes>(-1)),
            discountRate, startTurn, endTurn);
    }

    GameCore::FixedPoint leastPolicy{0};
    bool hasPolicy = false;
    for (int i = 0; i < culture.GetNumPolicySlots(); ++i) {
        const auto policy = culture.GetSlotPolicy(i);
        if (policy == static_cast<GameCore::PolicyTypes>(-1)) continue;
        const auto currentValue = player.GetCultureAI().GetValueOfPolicy(policy);
        if (!hasPolicy || currentValue < leastPolicy) {
            leastPolicy = currentValue;
            hasPolicy = true;
        }
    }
    leastPolicy = std::max(leastPolicy, GameCore::FixedPoint{0});
    GameCore::FixedPoint bestPolicy{0};
    for (const auto & policy : policies)
        bestPolicy = std::max(bestPolicy, player.GetCultureAI().GetValueOfPolicy(policy));
    value += std::max(bestPolicy - leastPolicy, GameCore::FixedPoint{20});

    GameCore::AI::GameModifierAnalysis analysis;
    analysis.StartTurn = startTurn;
    analysis.TimeHorizon = endTurn;
    analysis.Player = &player;
    analysis.DiscountRate = discountRate.AsFloat();
    if (mods) {
        GameCore::AI::AiMapChanges changes;
        value += ModifierValue(analysis, *mods, changes);
    }
    return value;
}

// Linux XP2 RVA 0x21d0ec0
GameCore::FixedPoint ValueManager::Value(
    GameCore::TechTypes technology, GameCore::FixedPoint discountRate,
    int startTurn, int endTurn, const GameCore::Player::Instance & player,
    const ModList * mods) {
    if (startTurn > endTurn) return INVALID_PV;
    GameCore::FixedPoint value = NormalizePseudoYields(
        GameCore::FixedPoint{1}, GameCore::PSEUDOYIELD_TECHNOLOGY,
        &player, static_cast<GameCore::PlayerTypes>(-1));
    const auto * const & definition = GameCore::Definitions::GetTechnologyDefinitions().At(
        static_cast<unsigned>(technology));
    if (definition->GetEmbarkUnitReference()) value += GameCore::FixedPoint{1};
    if (definition->IsEmbarkAll()) {
        value += GameCore::FixedPoint{5};
        if (player.GetResearchAI().IsFavoredTech(technology)) value += GameCore::FixedPoint{5};
    }
    int eraIndex = -1;
    if (definition->GetEraReference())
        eraIndex = static_cast<int>(definition->GetEraReference()->GetCollectionIndex());
    const int gameEra = static_cast<int>(player.GetEras().GetGameEra());
    if (eraIndex < gameEra) {
        value *= GameCore::FixedPoint{1 - eraIndex + gameEra};
    } else {
        const int eraScore = GameCore::Game::Eras::Get().GetPlayerEraScorePerCurrentTech(
            player.GetID());
        value += NormalizePseudoYields(GameCore::FixedPoint{eraScore},
            GameCore::PSEUDOYIELD_GOLDENAGE_POINT, &player, static_cast<GameCore::PlayerTypes>(-1));
    }
    value = DiscountTimedIncomeStream(value, discountRate, startTurn, endTurn);

    for (const auto * const & unitLink : definition->GetUnitCollection()) {
        if (!unitLink) continue;
        const auto unit = static_cast<GameCore::UnitTypes>(unitLink->GetCollectionIndex());
        if (!player.GetUnits().CanEverTrain(unit)) continue;
        int count = 0;
        GameCore::FixedPoint sum{0};
        for (const auto & city : player.GetCities().GetList()) {
            if (!city.GetBuildQueue().IsValidDomainForUnit(unit)) continue;
            const auto bid = std::min(GameCore::FixedPoint{50},
                                      city.GetCityBuildAI().PresentValueOf(unit));
            if (bid > GameCore::FixedPoint{0}) {
                sum += bid;
                ++count;
            }
        }
        if (count > 0) {
            sum /= GameCore::FixedPoint{count};
            value += sum * GameCore::FixedPoint{10};
        }

        for (const auto * const & baseLink : unitLink->GetBaseUnitCollection()) {
            if (!baseLink) continue;
            const auto base = static_cast<GameCore::UnitTypes>(
                baseLink->GetUnitReference()->GetCollectionIndex());
            const int owned = player.GetUnits().GetNumUnitsOfType(base);
            if (owned <= 0) continue;
            const int cost = GameCore::Rules::Units::Get().GetUpgradeCost(
                base, unit, &player, 0, static_cast<GameCore::MilitaryFormationTypes>(-1), nullptr);
            value += std::max(sum - NormalizeYields(
                GameCore::FixedPoint{cost}, GameCore::YIELD_GOLD, &player), GameCore::FixedPoint{20}) *
                GameCore::FixedPoint{owned};
        }
    }

    if (!GameCore::Rules::Units::Get().CanFormMilitaryFormation(
            player.GetID(), GameCore::DomainTypes::DOMAIN_LAND,
            GameCore::MilitaryFormationTypes::CORPS_MILITARY_FORMATION, nullptr) &&
        player.GetUnits().GetCorpsArmyUnlockTech(true, true) == technology) {
        value += NormalizePseudoYields(GameCore::FixedPoint{100},
            GameCore::PSEUDOYIELD_UNIT_COMBAT, &player, static_cast<GameCore::PlayerTypes>(-1));
    }
    if (!GameCore::Rules::Units::Get().CanFormMilitaryFormation(
            player.GetID(), GameCore::DomainTypes::DOMAIN_LAND,
            GameCore::MilitaryFormationTypes::ARMY_MILITARY_FORMATION, nullptr) &&
        player.GetUnits().GetCorpsArmyUnlockTech(true, false) == technology) {
        value += NormalizePseudoYields(GameCore::FixedPoint{100},
            GameCore::PSEUDOYIELD_UNIT_COMBAT, &player, static_cast<GameCore::PlayerTypes>(-1));
    }

    int tourism = 0;
    const auto & map = GameCore::Context::Globals::GetMap();
    for (const auto * const & link : definition->GetImprovementTourismCollection()) {
        if (!link) continue;
        const int source = static_cast<int>(GameCore::Definition::Utility::NameToTourismSourceType(
            static_cast<int>(link->GetTourismSourceHash())));
        const auto * const improvement = link->GetImprovementReference();
        const auto improvementType = static_cast<GameCore::ImprovementTypes>(
            improvement->GetCollectionIndex());
        for (const auto & plotIndex : player.GetImprovements().GetImprovementPlots()) {
            const auto * const plot = map->GetPlot(plotIndex);
            if (!plot || plot->GetOwner() != player.GetID() ||
                plot->GetImprovementType() != improvementType) continue;
            tourism += GameCore::City::Culture::GetTourismFromImprovementOnPlot(
                static_cast<GameCore::TourismSourceTypes>(source), plot, link->GetScalingFactor());
        }
    }
    value += DiscountTimedIncomeStream(
        NormalizePseudoYields(GameCore::FixedPoint{tourism}, GameCore::PSEUDOYIELD_TOURISM,
                              &player, static_cast<GameCore::PlayerTypes>(-1)),
        discountRate, startTurn, endTurn);

    for (const auto * const & building : definition->GetBuildingCollectionReference()) {
        if (!building || !player.GetCities().CanEverConstruct(
                static_cast<GameCore::BuildingTypes>(building->GetCollectionIndex()))) continue;
        if (building->IsIsWonder()) {
            value += DiscountTimedIncomeStream(
                NormalizePseudoYields(GameCore::FixedPoint{0.5f},
                    GameCore::PSEUDOYIELD_WONDER, &player, static_cast<GameCore::PlayerTypes>(-1)),
                discountRate, startTurn, endTurn);
        } else {
            value += DiscountTimedIncomeStream(GameCore::FixedPoint{0.5f},
                                                discountRate, startTurn, endTurn);
        }
    }
    for (const auto * const & district : definition->GetDistrictCollectionReference()) {
        if (!district || !player.GetDistricts().CanEverZone(
                static_cast<GameCore::DistrictTypes>(district->GetCollectionIndex()))) continue;
        value += DiscountTimedIncomeStream(
            NormalizePseudoYields(GameCore::FixedPoint{0.5f},
                GameCore::PSEUDOYIELD_DISTRICT, &player, static_cast<GameCore::PlayerTypes>(-1)),
            discountRate, startTurn, endTurn);
    }

    for (const auto * const & project : definition->GetProjectCollection()) {
        if (!project) continue;
        GameCore::FixedPoint projectValue{player.GetGrandStrategicAI().IsProjectFavored(
            static_cast<GameCore::ProjectTypes>(project->GetCollectionIndex())) ? 4 : 1};
        if (project->IsSpaceRace()) {
            std::function<int(int, const GameCore::Definition::Project * const &)> depth =
                // Linux XP2 RVA 0x21d3f90
                [&depth](int level, const GameCore::Definition::Project * const & current) {
                    ++level;
                    for (const auto * const & link : current->GetPrereqProjectCollectionReference()) {
                        if (link) {
                            const auto * const descendantProject = link->GetPrereqProjectReference();
                            level = std::max(level, depth(level, descendantProject));
                        }
                    }
                    return level;
                };
            const int steps = depth(0, project);
            projectValue = NormalizePseudoYields(GameCore::FixedPoint{steps * steps},
                GameCore::PSEUDOYIELD_SPACE_RACE, &player, static_cast<GameCore::PlayerTypes>(-1)) *
                GameCore::FixedPoint{0.1f};
        }
        value += DiscountTimedIncomeStream(projectValue, discountRate, startTurn, endTurn);
        if (project->GetPrereqResourceReference()) {
            value += DiscountTimedIncomeStream(
                NormalizePseudoYields(GameCore::FixedPoint{1},
                    GameCore::PSEUDOYIELD_NUCLEAR_WEAPON, &player,
                    static_cast<GameCore::PlayerTypes>(-1)),
                discountRate, startTurn, endTurn);
        }
    }

    for (const auto * const & improvement : definition->GetImprovementCollection()) {
        if (!improvement) continue;
        if (!GameCore::Map::Improvement::Builder::CanEverHave(
                static_cast<GameCore::ImprovementTypes>(improvement->GetCollectionIndex()),
                player.GetID())) continue;
        for (const auto * const & validResource : improvement->GetValidResources()) {
            if (!validResource) continue;
            const auto resource = static_cast<GameCore::ResourceTypes>(
                validResource->GetResourceReference()->GetCollectionIndex());
            int count = 0;
            for (const auto & playerCity : player.GetCities().GetList())
                count += playerCity.GetCityBuildAI().NumUnimprovedResources(resource);
            if (count > 0) value += GainResourceValue(player, resource, 1,
                                                      discountRate, startTurn, endTurn);
        }
    }

    const auto & policies = definition->GetPolicyCollection();
    if (policies.GetCount()) {
        GameCore::FixedPoint weakest{0};
        bool occupied = false;
        const auto & culture = player.GetCulture();
        auto * const game = GameCore::Context::Globals::GetGame();
        for (int slot = 0; slot < culture.GetNumPolicySlots(); ++slot) {
            const auto current = culture.GetSlotPolicy(slot);
            if (current == static_cast<GameCore::PolicyTypes>(-1)) continue;
            const auto score = Value(current, discountRate, startTurn, endTurn,
                                     player, &game->GetGlobalAi().GetPolicyModifierAnalyzers()[static_cast<size_t>(current)]);
            if (!occupied || score < weakest) {
                weakest = score;
                occupied = true;
            }
        }
        if (weakest > GameCore::FixedPoint{0}) {
            GameCore::FixedPoint best{0};
            for (const auto * const & policy : policies) {
                if (!policy) continue;
                const int index = static_cast<int>(policy->GetCollectionIndex());
                best = std::max(best, Value(static_cast<GameCore::PolicyTypes>(index),
                    discountRate, startTurn, endTurn, player, &game->GetGlobalAi().GetPolicyModifierAnalyzers()[index]));
            }
            value += std::max(best - weakest, GameCore::FixedPoint{0});
        }
    }

    if (player.GetMilitaryAI().GetDesiredTech() == technology &&
        player.GetDiplomacy().IsAtWarWithAnyMajorCiv())
        value *= GameCore::FixedPoint{1.5f};

    GameCore::AI::GameModifierAnalysis analysis;
    analysis.StartTurn = startTurn;
    analysis.TimeHorizon = endTurn;
    analysis.DiscountRate = discountRate.AsFloat();
    analysis.Player = &player;
    analysis.DiscountRate = discountRate.AsFloat();
    if (mods) {
        GameCore::AI::AiMapChanges changes;
        value += ModifierValue(analysis, *mods, changes);
    }
    return value;
}

// Linux XP2 RVA 0x21c5840
GameCore::FixedPoint ValueManager::Value(
    GameCore::UnitTypes unit, GameCore::FixedPoint discountRate,
    int startTurn, int endTurn, const GameCore::Player::Instance & player,
    const GameCore::City::Instance & city) {
    if (startTurn >= endTurn) return INVALID_PV;
    if (!player.GetUnits().CanEverTrain(unit) ||
        !city.GetBuildQueue().IsValidDomainForUnit(unit)) return INVALID_PV;
    if (!player.IsMajor() && !player.IsBarbarian() &&
        !player.GetDiplomacy().IsAtWarWithAnyMajorCiv() && player.GetUnits().GetCount() >= 6)
        return INVALID_PV;

    const auto * const & definition = GameCore::Definitions::GetUnitDefinitions().At(
        static_cast<unsigned>(unit));
    const auto * const & unitXP2 = GameCore::Definitions::GetUnit_XP2Definitions().Find(
        definition->GetUnitType());
    if (definition->IsSpy()) {
        if (!player.IsMajor() || player.GetEspionage().GetSpyCapacity() <=
            player.GetStats().GetNumUnitsOfType(unit,
                static_cast<GameCore::MilitaryFormationTypes>(0), false, false) +
            player.GetEspionage().GetNumSpiesOffMap()) return INVALID_PV;
    }

    const auto & modifierLists = GameCore::Context::Globals::GetGame()->GetGlobalAi()
        .GetUnitAbilityModifierAnalyzers();
    const auto & modifiers = modifierLists.at(static_cast<size_t>(unit));
    auto unitYield = GameCore::PSEUDOYIELD_UNIT_COMBAT;
    if (definition->GetPseudoYieldReference())
        unitYield = static_cast<GameCore::PseudoYieldTypes>(
            definition->GetPseudoYieldReference()->GetCollectionIndex());
    GameCore::FixedPoint income{0};
    const auto & eras = GameCore::Game::Eras::Get();

    if (unitYield == GameCore::PSEUDOYIELD_UNIT_COMBAT ||
        unitYield == GameCore::PSEUDOYIELD_UNIT_NAVAL_COMBAT ||
        unitYield == GameCore::PSEUDOYIELD_UNIT_AIR_COMBAT) {
        income = player.GetGrandStrategicAI().GetUnitProduction().GetUnitEfficiency(unit);
        if (player.GetGrandStrategicAI().GetUnitProduction().IsObsoleteUnitOfConcern(unit))
            income *= GameCore::FixedPoint{3};
        if (definition->GetCombat() > player.GetStats().GetMaxMeleeStrengthTrained()) {
            income += GameCore::FixedPoint{
                static_cast<float>(player.GetCities().GetCount()) * 0.5f};
        }

        if (unitYield == GameCore::PSEUDOYIELD_UNIT_AIR_COMBAT) {
            if (definition->GetPrereqDistrictReference()) {
                const auto * const district = city.GetDistricts().GetDistrict(
                    static_cast<GameCore::DistrictTypes>(
                        definition->GetPrereqDistrictReference()->GetCollectionIndex()), false);
                if (district) {
                    const int children = static_cast<int>(GameCore::ObjectPairing::Manager::GetInstance()
                        .GetChildren(district->GetComponentID()).size());
                    if (children == 0) {
                        income += GameCore::FixedPoint{30};
                    } else if (children < district->GetAirSlots()) {
                        income += GameCore::FixedPoint{
                            static_cast<float>(district->GetAirSlots() - children) * 5.0f};
                    }
                }
            }
        } else if (unitYield == GameCore::PSEUDOYIELD_UNIT_NAVAL_COMBAT &&
                   !city.GetPlot()->IsCoastalLand(-1)) {
            const auto * const harbor = city.GetDistricts().GetDistrict(
                GameCore::DistrictTypes::DISTRICT_HARBOR, true);
            if ((!harbor || harbor->GetPlot()->IsLake()) && !definition->GetRangedCombat())
                return INVALID_PV;
        }
    } else if (unitYield == GameCore::PSEUDOYIELD_UNIT_TRADE) {
        income = TradeRouteValue(&player, discountRate, startTurn, startTurn, 0);
        income = NormalizePseudoYields(income, GameCore::PSEUDOYIELD_UNIT_TRADE,
                                       &player, static_cast<GameCore::PlayerTypes>(-1));
    } else if (unitYield == GameCore::PSEUDOYIELD_UNIT_RELIGIOUS) {
        income = static_cast<float>(definition->GetReligiousStrength()) * 0.01f;
        if (definition->GetSpreadCharges() > 0) {
            income *= GameCore::FixedPoint{definition->GetSpreadCharges()};
        } else if (definition->GetReligiousHealCharges() > 0) {
            const int regularUnits = player.GetStats().GetNumReligiousUnits(false);
            const int healers = player.GetStats().GetNumReligiousUnits(true) - regularUnits;
            if (3 * healers < regularUnits)
                income *= GameCore::FixedPoint{2 * definition->GetReligiousHealCharges()};
            else if (2 * healers >= regularUnits)
                income = 0;
        }
        if (!definition->IsRequiresInquisition()) {
            const auto goldenAgeBonus = NormalizePseudoYields(
                GameCore::FixedPoint{eras.GetPlayerEraScorePerCityReligionConversion(player.GetID())},
                GameCore::PSEUDOYIELD_GOLDENAGE_POINT, &player, static_cast<GameCore::PlayerTypes>(-1));
            income *= goldenAgeBonus + GameCore::FixedPoint{1};
        }

        const auto favoredReligion = player.GetReligiousAI().GetFavoredReligion();
        if (favoredReligion == static_cast<GameCore::ReligionTypes>(-1) ||
            city.GetReligion().GetMajorityReligion() != favoredReligion) {
            income = 0;
        } else if (definition->IsEvangelizeBelief() && player.GetReligion().HasCreatedPantheon() &&
                   !player.GetReligiousAI().IsReligionComplete()) {
            income += GameCore::FixedPoint{10};
        } else if (city.GetPopulation() - city.GetReligion().GetNumFollowers(favoredReligion) >
                   city.GetReligion().GetNumFollowers(static_cast<GameCore::ReligionTypes>(-1))) {
            income += GameCore::FixedPoint{
                static_cast<float>(definition->GetReligionEvictPercent()) * 0.01f};
        }

        if (definition->IsRequiresInquisition()) {
            if (player.GetReligion().HasLaunchedInquisition())
                income += GameCore::FixedPoint{
                    player.GetGrandStrategicAI().GetUnitPriorityBoost(unit)};
            else
                income = 0;
        }
        income += NormalizePseudoYields(
            GameCore::FixedPoint{definition->GetParkCharges() * player.GetCultureAI().GetBestParkTourism()},
            GameCore::PSEUDOYIELD_TOURISM, &player, static_cast<GameCore::PlayerTypes>(-1));
        const auto * const & unitMode = GameCore::Definitions::GetUnit_MODEDefinitions().Find(
            definition->GetUnitTypeHash());
        if (unitMode && unitMode->GetActionCharges() > 0) {
            income += NormalizePseudoYields(
                GameCore::FixedPoint{100 * unitMode->GetActionCharges()},
                GameCore::PSEUDOYIELD_TOURISM, &player, static_cast<GameCore::PlayerTypes>(-1));
        }
        if (unitXP2) {
            income += NormalizePseudoYields(
                GameCore::FixedPoint{unitXP2->GetTourismBomb() +
                    (unitXP2->IsTourismBombPossible() ? 10 : 0)},
                GameCore::PSEUDOYIELD_TOURISM, &player, static_cast<GameCore::PlayerTypes>(-1));
        }
    } else if (unitYield == GameCore::PSEUDOYIELD_UNIT_ARCHAEOLOGIST) {
        income = std::min(10, static_cast<int>(
            GameCore::Game::Archaeology::Get().GetArchaeologyList().size()));
        const auto goldenAgeBonus = NormalizePseudoYields(
            GameCore::FixedPoint{eras.GetPlayerEraScorePerArtifactExtracted(player.GetID())},
            GameCore::PSEUDOYIELD_GOLDENAGE_POINT, &player, static_cast<GameCore::PlayerTypes>(-1));
        income *= goldenAgeBonus + GameCore::FixedPoint{1};
    } else if (unitYield == GameCore::PSEUDOYIELD_UNIT_EXPLORER ||
               unitYield == GameCore::PSEUDOYIELD_UNIT_SETTLER ||
               unitYield == GameCore::PSEUDOYIELD_UNIT_SPY) {
        income = 1;
        const auto goldenAgeBonus = NormalizePseudoYields(
            GameCore::FixedPoint{eras.GetPlayerEraScorePerSpySuccessfulMission(player.GetID())},
            GameCore::PSEUDOYIELD_GOLDENAGE_POINT, &player, static_cast<GameCore::PlayerTypes>(-1));
        income *= goldenAgeBonus + GameCore::FixedPoint{1};
    }

    if (definition->IsWMDCapable()) {
        if (GameCore::PSEUDOYIELD_NUCLEAR_WEAPON >= static_cast<GameCore::PseudoYieldTypes>(0)) {
            const auto * const nuclearDefinition = GameCore::Definitions::GetPseudoYieldDefinitions().At(
                static_cast<unsigned>(GameCore::PSEUDOYIELD_NUCLEAR_WEAPON));
            const GameCore::FixedPoint base{nuclearDefinition->GetDefaultValue()};
            const auto weight = NormalizePseudoYields(
                GameCore::FixedPoint{1}, GameCore::PSEUDOYIELD_NUCLEAR_WEAPON, &player, static_cast<GameCore::PlayerTypes>(-1));
            income += weight / base * GameCore::FixedPoint{2};
        }
    }

    income *= GameCore::FixedPoint{city.GetBuildQueue().GetExtraUnitCopy(unit) + 1};
    const auto promotion = definition->GetPromotionClassReference()
        ? static_cast<GameCore::UnitPromotionClassTypes>(
              definition->GetPromotionClassReference()->GetCollectionIndex())
        : static_cast<GameCore::UnitPromotionClassTypes>(-1);
    income *= player.GetMilitaryAI().GetUnitPreference(promotion);

    if (definition->GetStrategicResourceReference() &&
        player.GetResources().GetResourceAmount(
            static_cast<GameCore::ResourceTypes>(definition->GetStrategicResourceReference()->GetCollectionIndex()),
            GameCore::ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, true) == 0 &&
        player.GetResources().GetResourceAmount(
            static_cast<GameCore::ResourceTypes>(definition->GetStrategicResourceReference()->GetCollectionIndex()),
            GameCore::ResourceOwnershipTypes::RESOURCE_OWNERSHIP_IMPORTED, true) == 0) {
        const auto resource = static_cast<GameCore::ResourceTypes>(
            definition->GetStrategicResourceReference()->GetCollectionIndex());
        bool available = false;
        for (const auto & ownedCity : player.GetCities().GetList()) {
            if (ownedCity.GetCityBuildAI().NumUnimprovedResources(resource) > 0) {
                available = true;
                break;
            }
        }
        if (!available) return GameCore::FixedPoint{0};
    }

    income = NormalizePseudoYields(income, unitYield, &player, static_cast<GameCore::PlayerTypes>(-1));

    if (player.GetHandicap() <= static_cast<GameCore::HandicapTypes>(2)) {
        const int maintenance = std::max(0, definition->GetMaintenance() -
            player.GetTreasury().GetMaintDiscountPerUnit());
        income -= NormalizeYields(
            GameCore::FixedPoint{maintenance}, GameCore::YIELD_GOLD, &player);
    }

    auto value = DiscountIncomeStream(income, discountRate, endTurn) -
                 DiscountIncomeStream(income, discountRate, startTurn);
    if (definition->IsFoundCity()) {
        GameCore::PlotCoord settleLocation;
        value += GameCore::FixedPoint{
            player.GetGrandStrategicAI().GetBestSettleLocation(settleLocation, GameCore::PlotCoord{})};
        value += GameCore::FixedPoint{city.GetBuildQueue().GetProgress(unit)};
    }

    if (definition->GetParkCharges() > 0) {
        const int bestParkSpot = player.GetCultureAI().GetBestParkSpot();
        if (bestParkSpot >= 0) {
            const auto * const parkPlot = GameCore::Context::Globals::GetMap()->GetPlot(bestParkSpot);
            if (parkPlot) {
                const auto & cities = player.GetCities();
                const auto parkOwnerId = parkPlot->GetCityAttributes().GetOwningCity().GetID();
                auto * const parkOwner = cities.Find(parkOwnerId);
                if (parkOwner) {
                    const int owningCityAmenities = GameCore::Context::Globals::GetParameters()
                        ->NATIONAL_PARK_AMENITIES_OWNING_CITY();
                    value += AmenityValue(player, *parkOwner, owningCityAmenities,
                                          discountRate, startTurn, endTurn);
                    ::Types::Vector<GameCore::City::Instance *,
                        ::Types::LinearAlloc::Default<1, 0>> nearbyCities;
                    GameCore::Game::NationalParks::Get().GetCitiesToReceiveExtraAmeneties(
                        player.GetID(), parkPlot, parkOwner, nearbyCities);
                    for (const auto * const nearbyCity : nearbyCities)
                        value += AmenityValue(player, *nearbyCity, 1,
                                              discountRate, startTurn, endTurn);
                }
            }
        }
        if (player.GetCultureAI().HasNaturalist()) value = 0;
    }

    if (unitXP2 && unitXP2->GetResourceReference()) {
        const auto resource = static_cast<GameCore::ResourceTypes>(
            unitXP2->GetResourceReference()->GetCollectionIndex());
        const auto & resources = player.GetResources();
        if (resources.GetResourceAccumulationPerTurn(resource) -
            resources.GetUnitResourceDemandPerTurn(resource) <= GameCore::FixedPoint{0})
            value = 0;
    }

    GameCore::AI::GameModifierAnalysis analysis;
    analysis.StartTurn = startTurn;
    analysis.TimeHorizon = endTurn;
    analysis.Player = &player;
    analysis.Unit1 = unit;
    analysis.DiscountRate = discountRate.AsFloat();
    GameCore::AI::AiMapChanges changes;
    value += ModifierValue(analysis, modifiers, changes);
    return value;
}

// Linux XP2 RVA 0x21ce800
GameCore::FixedPoint ValueManager::CityCaptureValue(
    const GameCore::Player::CityID & city, GameCore::FixedPoint discountRate,
    const GameCore::Player::Instance & player, bool ignoreDefenses, bool checkStartingPoint) {
    GameCore::FixedPoint value = INVALID_PV;
    const auto & opponent =
        GameCore::Player::Manager::GetInstance().GetPlayer(city.GetOwner());
    const auto & knowledge = player.GetTargets().GetKnowledgeBase();
    for (const auto & target : knowledge.GetKnownCities()) {
        if (!(target.GetId() == city)) continue;
        const auto * const map = GameCore::Context::Globals::GetMap();
        value = CityValue(target, &player);
        if (!ignoreDefenses) {
            const auto warScore =
                knowledge.GetWarKnowledge(opponent.GetID()).CurrentWarScore();
            const int ourStrength = player.GetStats().GetMilitaryStrength(
                static_cast<GameCore::DomainTypes>(2), true);
            const int enemyStrength = opponent.GetStats().GetMilitaryStrength(
                static_cast<GameCore::DomainTypes>(2), true);
            const int melee = player.GetStats().GetMaxMeleeStrengthTrained();
            const int enemyMelee = opponent.GetStats().GetMaxMeleeStrengthTrained();

            int nearestCityDistance = 0;
            const GameCore::City::Instance * nearestCity = nullptr;
            for (const auto & ownCity : player.GetCities()) {
                const int distance = map->GetPlotDistance(
                    ownCity.GetLocation(), target.GetLocation());
                if (nearestCityDistance == 0 || distance < nearestCityDistance) {
                    nearestCity = &ownCity;
                    nearestCityDistance = distance;
                }
            }

            GameCore::AI::CivKnowledge::ArmyInfo army;
            const GameCore::FixedPoint cityDefense{target.GetDefense(true)};
            GameCore::FixedPoint defenders{knowledge.GetArmyAt(
                city.GetOwner(), target.GetLocation(), 3, army, melee - 30, 2, true) + enemyMelee};
            if (enemyStrength >
                (defenders * GameCore::FixedPoint{2}).AsInt()) {
                defenders += std::min(
                    GameCore::FixedPoint{1},
                    GameCore::FixedPoint{nearestCityDistance * 2} /
                        GameCore::FixedPoint{
                            GameCore::Rules::Economic::Get().AdjustForGameSpeed(25)}) *
                    GameCore::FixedPoint{enemyStrength};
            }

            if (0 < melee && cityDefense >= GameCore::FixedPoint{melee}) {
                value -= NormalizePseudoYields(
                    cityDefense / GameCore::FixedPoint{melee},
                    GameCore::PSEUDOYIELD_CITY_DEFENSES, &player,
                    static_cast<GameCore::PlayerTypes>(-1));
            }

            if (melee > 0 && nearestCity && checkStartingPoint) {
                const HEXVec_i startHex{
                    nearestCity->GetLocation().x, nearestCity->GetLocation().y};
                const HEXVec_i targetHex{
                    target.GetLocation().x, target.GetLocation().y};
                const int directionRange = startHex.hex_distance(targetHex);
                for (const auto & supportingCity : knowledge.GetKnownCities()) {
                    if (supportingCity.GetOwner() != city.GetOwner() ||
                        supportingCity.GetId().GetID() == city.GetID() ||
                        map->GetPlotDistance(supportingCity.GetLocation(), target.GetLocation()) >
                            directionRange) continue;
                    const HEXVec_i supportingLocation{
                        supportingCity.GetLocation().x, supportingCity.GetLocation().y};
                    if ((targetHex - startHex).dot(targetHex - supportingLocation) > 0) {
                        value -= NormalizePseudoYields(
                            GameCore::FixedPoint{supportingCity.GetDefense(false)} / GameCore::FixedPoint{melee},
                            GameCore::PSEUDOYIELD_CITY_DEFENSES, &player,
                            static_cast<GameCore::PlayerTypes>(-1)) * GameCore::FixedPoint{2};

                        if (supportingLocation.hex_distance(targetHex) <= 5) {
                            value -= NormalizePseudoYields(
                                GameCore::FixedPoint{supportingCity.GetDefense(false)} / GameCore::FixedPoint{melee},
                                GameCore::PSEUDOYIELD_CITY_DEFENSES, &player,
                                static_cast<GameCore::PlayerTypes>(-1)) * GameCore::FixedPoint{2};
                        }
                    }
                }
            }

            if (melee > 0 && melee < enemyMelee + 30) {
                if (enemyStrength > ourStrength * 3 || melee < enemyMelee - 15)
                    value *= GameCore::FixedPoint{0.25f};
                value -= NormalizePseudoYields(
                    defenders / GameCore::FixedPoint{melee},
                    GameCore::PSEUDOYIELD_CITY_DEFENDING_UNITS, &player,
                    static_cast<GameCore::PlayerTypes>(-1));
            }
            value += warScore;
        }
        break;
    }
    (void)discountRate;
    return std::max(value, GameCore::FixedPoint{0});
}

// Linux XP2 RVA 0x21d2950
GameCore::FixedPoint ValueManager::WarValue(
    GameCore::FixedPoint discountRate, int startTurn,
    const GameCore::Player::Instance & player, GameCore::PlayerTypes opponent) {
    GameCore::FixedPoint value{0};
    bool found = false;
    for (const auto & target : player.GetTargets()) {
        if (target.TargetId.GetOwner() == opponent &&
            (target.TargetType == GameCore::AI::TARGET_CIVILIAN ||
             target.TargetType == GameCore::AI::TARGET_NEUTRAL_CIVILIAN)) {
            const auto * const unit = GameCore::Unit::CManager::GetUnit(target.TargetId);
            if (!unit || unit->IsDelayedDeath()) continue;
            const auto type = static_cast<GameCore::UnitTypes>(unit->GetType());
            const auto * const definition = GameCore::Definitions::GetUnitDefinitions().At(
                static_cast<unsigned>(type));
            const auto & capturesForUnit = definition->GetCaptureCollection();
            const auto capture = capturesForUnit.begin();
            found = true;
            if (capture != capturesForUnit.end()) {
                const int capturedType = (*capture)->GetBecomeUnitReference()->GetCollectionIndex();
                if (capturedType != -1) {
                    value = std::max(value, GameCore::FixedPoint{player.GetUnits().GetCost(
                        static_cast<GameCore::UnitTypes>(capturedType))});
                }
            }
        }
    }
    (void)GameCore::Context::Globals::GetMap();
    const auto & opponentPlayer = GameCore::Player::Manager::GetInstance().GetPlayer(opponent);
    const auto & knowledge = player.GetTargets().GetKnowledgeBase();
    const auto turnsSinceFounding = player.GetGrandStrategicAI().GetCityPlanner()
        .GetTurnsSinceLastCityFounding();
    const float foundingWeight = 1.0f + static_cast<float>(turnsSinceFounding) * 0.02f;
    ::Types::Vector<GameCore::FixedPoint, ::Types::LinearAlloc::Default<1, 0>> captures;
    for (const auto & knownCity : knowledge.GetKnownCities()) {
        if (knownCity.GetOwner() != opponent) continue;
        captures.push_back(CityCaptureValue(knownCity.GetId(), discountRate, player, false, true) *
                           GameCore::FixedPoint{foundingWeight});
        found = true;
    }
    ASL::StdLib::Sort::sort(captures.begin(), captures.end());
    int divisor = static_cast<int>(captures.size()) + 1;
    for (const auto & capture : captures) {
        if (capture >= GameCore::FixedPoint{0}) value += capture / GameCore::FixedPoint{divisor};
        --divisor;
    }

    if (opponentPlayer.IsMajor()) {
        for (const auto & other : GameCore::Player::Manager::GetInstance().GetAliveMajorIDs()) {
            if (other != opponent && player.GetDiplomacy().IsAtWarWith(other))
                value *= GameCore::FixedPoint(0.5f);
        }
        for (const auto & other : GameCore::Player::Manager::GetInstance().GetAliveMinorIDs()) {
            if (other != opponent && player.GetDiplomacy().IsAtWarWith(other))
                value *= GameCore::FixedPoint{0.8f};
        }
    } else if (!opponentPlayer.IsBarbarian()) {
        for (const auto & other : GameCore::Player::Manager::GetInstance().GetAliveMajorIDs()) {
            if (other != opponent && player.GetDiplomacy().IsAtWarWith(other))
                value *= GameCore::FixedPoint{0.75f};
        }
        for (const auto & other : GameCore::Player::Manager::GetInstance().GetAliveMinorIDs()) {
            if (other != opponent && player.GetDiplomacy().IsAtWarWith(other))
                value *= GameCore::FixedPoint{0.9f};
        }
    }
    for (const auto & other : GameCore::Player::Manager::GetInstance().GetAlive()) {
        if (other->GetID() == player.GetID() || !opponentPlayer.GetDiplomacy().IsAtWarWith(other->GetID())) continue;
        if (other->IsMajor()) value *= GameCore::FixedPoint{1.25f};
        else if (other->IsMinor()) value *= GameCore::FixedPoint{1.1f};
    }
    const auto warScore = player.GetTargets().GetKnowledgeBase().GetWarKnowledge(opponent).CurrentWarScore();
    if (warScore > GameCore::FixedPoint{0} && warScore > value) value = warScore;
    else if (warScore < GameCore::FixedPoint{0} && warScore.Abs() > value)
        value = std::min(value, GameCore::FixedPoint{0});
    if (player.GetStats().GetOtherPlayerKnownWMDCount(opponent) > 0 ||
        player.GetDiplomacy().NukesUsedAgainstMe(opponent) > 0) {
        if (!player.GetWMDs().GetAllWMDCounts()) value -= GameCore::FixedPoint{10000};
        value = std::min(GameCore::FixedPoint{0}, value);
    } else if (player.GetWMDs().GetAllWMDCounts() > 0 &&
               player.GetStats().GetOtherPlayerKnownWMDCount(opponent) == 0) {
        value = std::max(GameCore::FixedPoint{0}, value);
    }
    (void)startTurn;
    return found ? value : INVALID_PV;
}

// Linux XP2 RVA 0x21cd4b0
GameCore::FixedPoint ValueManager::Value(
    GameCore::EmergencyTypes emergencyType, GameCore::FixedPoint discountRate,
    int startTurn, int endTurn, const GameCore::Player::Instance & owner,
    GameCore::PlayerTypes target, bool & ignoreFavored) {
    GameCore::FixedPoint value = INVALID_PV;
    (void)value;
    const auto * const & definition = GameCore::Definitions::GetEmergencyAllianceDefinitions().At(
        static_cast<unsigned>(emergencyType));
    const auto * const & extension = GameCore::Definitions::GetEmergencyAlliance_XP2Definitions().Find(
        definition->GetTypeHash());
    const auto & manager = GameCore::Emergency::Manager::Get();
    const auto * const emergency = manager.GetEmergency(target, emergencyType);
    // Linux XP2 RVA 0x21ce770
    const auto getEmergencyStrength = [&definition](const GameCore::Player::Instance & player) {
        if (definition->GetGoalTriggerHash() == 0xda9861cd)
            return player.GetStats().GetNumReligiousUnits(false);
        if (definition->GetTriggerHash() == 0x63e0b202)
            return player.GetTreasury().GetGoldBalance().AsInt();
        return player.GetStats().GetMilitaryStrength(static_cast<GameCore::DomainTypes>(-1), false);
    };
    ignoreFavored = false;
    if (emergency && emergency->ContainsPlayerID(owner.GetID())) {
        const bool active = emergency->IsActive();
        const int ownerStrength = getEmergencyStrength(owner);
        (void)ownerStrength;
        int memberStrength = 0;
        for (const auto & member : *emergency) {
            if (member != owner.GetID())
                memberStrength += getEmergencyStrength(
                    GameCore::Player::Manager::GetInstance().GetPlayer(member));
        }

        if (emergency->GetTarget() == owner.GetID() &&
            emergency->GetTarget() != static_cast<GameCore::PlayerTypes>(-1)) {
            auto & targetPlayer = GameCore::Context::Globals::GetPlayer(emergency->GetTarget());
            const int targetStrength = getEmergencyStrength(targetPlayer);
            ignoreFavored = true;
            if (extension && extension->IsHostile()) {
                if (!active) {
                    if (targetStrength > memberStrength * 2) return -1;
                    if (targetStrength > memberStrength) return -50;
                    return -1000;
                }
                return 0;
            }
            return 100;
        }

        if (emergency->GetTarget() == static_cast<GameCore::PlayerTypes>(-1)) {
            if (!active) return 50;
            return 0;
        }
        auto & targetPlayer = GameCore::Context::Globals::GetPlayer(emergency->GetTarget());
        GameCore::FixedPoint allies{0};
        GameCore::FixedPoint ours{0};
        GameCore::FixedPoint strongest{0};
        GameCore::FixedPoint previous{0};
        const int targetStrength = getEmergencyStrength(
            extension == nullptr || extension->IsHostile() ? targetPlayer : owner);
        if (targetStrength == 0) return 1000;
        for (const auto & member : *emergency) {
            auto & memberPlayer = GameCore::Context::Globals::GetPlayer(member);
            const GameCore::FixedPoint power{getEmergencyStrength(memberPlayer)};
            GameCore::FixedPoint commitment{0.5f};
            if (((extension == nullptr || extension->IsHostile()) &&
                 memberPlayer.GetDiplomacy().IsAtWarWith(emergency->GetTarget())) ||
                (extension != nullptr && !extension->IsHostile() &&
                 memberPlayer.GetDiplomacy().HasAllied(emergency->GetTarget()))) {
                commitment *= GameCore::FixedPoint{1.8f};
            } else if (memberPlayer.GetDiplomacy().HasDenounced(emergency->GetTarget()) ||
                       (extension != nullptr && !extension->IsHostile() &&
                        memberPlayer.GetDiplomacy().HasDeclaredFriendship(emergency->GetTarget()))) {
                commitment *= GameCore::FixedPoint{1.2f};
            }
            commitment = active ? GameCore::FixedPoint{1} : commitment;

            float fronts = 1.0f;
            for (const auto * const other : GameCore::Player::Manager::GetInstance().GetAlive()) {
                if (other->GetID() == memberPlayer.GetID() ||
                    other->GetID() == targetPlayer.GetID()) continue;
                if (!memberPlayer.GetDiplomacy().IsAtWarWith(other->GetID())) continue;
                fronts += other->IsMajor() ? 1.0f : 0.25f;
            }

            const auto probability = power / GameCore::FixedPoint{targetStrength} * GameCore::FixedPoint{0.5f};
            const auto successChance = probability * commitment / GameCore::FixedPoint{fronts};
            if (memberPlayer.GetID() != owner.GetID()) {
                if (successChance > strongest) {
                    previous = strongest;
                    strongest = successChance;
                }
                allies += successChance;
            } else {
                ours = successChance;
            }
        }

        if (ours > previous) {
            if (allies - strongest > GameCore::FixedPoint{1.5f}) return 1000;
        } else if (allies + ours - previous - strongest > GameCore::FixedPoint{1.5f}) {
            return 1000;
        }

        const GameCore::City::Instance * city = nullptr;
        if (extension == nullptr || extension->IsHostile()) {
            const auto cityPlot = emergency->GetData(GameCore::Emergency::Instance::CITY_ID);
            if (cityPlot != emergency->GetDataEnd()) city = GameCore::City::CManager::GetCityAt(*cityPlot);
            else city = GameCore::Context::Globals::GetPlayer(emergency->GetTarget())
                .GetCities().GetCapitalCity();
        }

        GameCore::FixedPoint local{0};
        (void)GameCore::Context::Globals::GetMap();
        bool ourCity = false;
        if (city) {
            if (city->GetOwner() == owner.GetID() ||
                city->GetOwnerBeforeOccupation() == owner.GetID() ||
                city->GetOriginalOwner() == owner.GetID()) {
                ourCity = true;
                ignoreFavored = true;
            }
            if (owner.GetVisibility().IsRevealed(city->GetLocation())) {
                const auto & ownerKnowledge = owner.GetTargets().GetKnowledgeBase();
                GameCore::AI::CivKnowledge::ArmyInfo armyInfo;
                const int range = (endTurn - startTurn) / 2;
                const GameCore::FixedPoint attack{ownerKnowledge.GetArmyAt(owner.GetID(), city->GetLocation(),
                    static_cast<unsigned>(range), armyInfo, 0, 2, false)};
                local = attack / GameCore::FixedPoint{targetStrength};
            } else {
                const auto & ownerKnowledge = owner.GetTargets().GetKnowledgeBase();
                GameCore::FixedPoint bestCityAttack{0};
                GameCore::Player::CityID bestCityToAttack;
                for (const auto & knownCity : ownerKnowledge.GetKnownCities()) {
                    if (knownCity.GetOwner() != emergency->GetTarget()) continue;
                    GameCore::AI::CivKnowledge::ArmyInfo armyInfo;
                    const GameCore::FixedPoint attack{ownerKnowledge.GetArmyAt(
                        emergency->GetTarget(), knownCity.GetLocation(), 3, armyInfo, 0, 2, false)};
                    if (attack > bestCityAttack && CityCaptureValue(knownCity.GetId(), discountRate,
                            owner, false, true) > GameCore::FixedPoint{0}) {
                        bestCityAttack = attack;
                        bestCityToAttack = knownCity.GetId();
                    }
                }
                (void)bestCityToAttack;
                local = allies * GameCore::FixedPoint{0.5f} * bestCityAttack / GameCore::FixedPoint{targetStrength};
            }
        }

        const int targetKnownWMDs = owner.GetStats().GetOtherPlayerKnownWMDCount(target);
        const bool targetHasNukes = targetKnownWMDs > 0 ||
            owner.GetDiplomacy().NukesUsedAgainstMe(target) > 0;
        const bool ownerHasNukes = owner.GetWMDs().GetAllWMDCounts() > 0;
        local = std::max(ours, local);
        if (targetHasNukes && !ownerHasNukes) {
            if (local + allies < GameCore::FixedPoint{0.7f} && !ourCity)
                return -1000;
        }

        GameCore::FixedPoint totalWarValue{0};
        GameCore::FixedPoint memberThreat{0};
        auto threat = owner.GetDiplomaticAI().GetThreatValue(emergency->GetTarget());
        auto warValue = Value(static_cast<GameCore::WarTypes>(-1), discountRate,
            startTurn, owner, emergency->GetTarget(), false);
        warValue *= GameCore::FixedPoint{
            warValue > GameCore::FixedPoint{0} ? 1.5f : 0.5f};
        if (owner.GetDiplomacy().IsAtWarWith(emergency->GetTarget())) {
            warValue = std::max(0.0f, warValue.AsFloat() * 1.8f);
            threat *= GameCore::FixedPoint{1.8f};
        } else if (owner.GetDiplomacy().HasDenounced(emergency->GetTarget())) {
            if (warValue > GameCore::FixedPoint{0}) warValue *= GameCore::FixedPoint{1.2f};
            threat *= GameCore::FixedPoint{1.2f};
        }

        totalWarValue += warValue;
        for (const auto & member : *emergency) {
            auto & memberPlayer = GameCore::Context::Globals::GetPlayer(member);
            GameCore::FixedPoint weight{0.5f};
            if (memberPlayer.GetDiplomacy().IsAtWarWith(emergency->GetTarget())) {
                weight *= GameCore::FixedPoint{1.8f};
            } else if (memberPlayer.GetDiplomacy().HasDenounced(emergency->GetTarget())) {
                weight *= GameCore::FixedPoint{1.2f};
            }
            weight *= allies + ours;
            weight = active ? 1.0f : std::min(1.0f, weight.AsFloat());
            memberThreat += owner.GetDiplomaticAI().GetThreatValue(member) * weight;
            GameCore::FixedPoint memberWar{0};
            if (memberPlayer.IsAtWarWith(owner.GetID())) {
                memberWar += -Value(static_cast<GameCore::WarTypes>(-1), discountRate,
                    startTurn, owner, member, false);
            }
            totalWarValue += memberWar * weight;
        }

        const auto benefit = (local + allies) * (threat - memberThreat);
        if (extension == nullptr || extension->IsHostile()) {
            auto result = ourCity ? std::max(benefit + totalWarValue, GameCore::FixedPoint{10})
                                  : benefit + totalWarValue;

            if (active && city) {
                const auto & cityKnowledge = owner.GetTargets().GetKnowledgeBase().GetKnownCities();
                for (const auto & knownCity : cityKnowledge) {
                    if (!(knownCity.GetId() == city->GetComponentID())) continue;
                    result += CityValue(knownCity, &owner);
                    if (ourCity) result *= GameCore::FixedPoint{2};
                }
            }
            return result;
        }
        return benefit * GameCore::FixedPoint{-1};
    }
    return -1000;
}

const GameCore::FixedPoint ValueManager::INVALID_PV(-9999);

// Linux XP2 RVA 0x21c71b0
GameCore::FixedPoint ValueManager::AdjacenciesWithChanges(
    const GameCore::PlotCoord & location, GameCore::AI::AiMapChanges & changes,
    GameCore::FixedPoint discountRate, int startTurn, int endTurn,
    const GameCore::Player::Instance & player, const GameCore::City::Instance & city) {
    GameCore::FixedPoint extraValue{0};
    const auto neighborCheckFcn =
        [&extraValue, &changes, discountRate, startTurn, endTurn, &player, &city](
            const GameCore::Map::Plot::Instance * neighbor) {
            const auto changedPlot = std::find_if(changes.begin(), changes.end(),
                [neighbor](const GameCore::AI::AiMapChange & change) {
                    return change.PlotIndex == neighbor->GetIndex();
                });
            // XP2 checks the end iterator and evaluates the neighbor either way.
            (void)(changedPlot != changes.end());
            GameCore::AI::AiMapChanges noRecursion;
            noRecursion.push_back();
            if (neighbor->GetCityAttributes().GetWonderType() !=
                static_cast<GameCore::BuildingTypes>(-1)) {
                extraValue +=
                    Value(neighbor->GetCityAttributes().GetWonderType(), discountRate, startTurn,
                          endTurn, player, city, neighbor->GetLocation(), changes) -
                    Value(neighbor->GetCityAttributes().GetWonderType(), discountRate, startTurn,
                          endTurn, player, city, neighbor->GetLocation(), noRecursion);
            } else if (neighbor->GetImprovementType() !=
                       static_cast<GameCore::ImprovementTypes>(-1)) {
                extraValue +=
                    Value(neighbor->GetImprovementType(), discountRate, startTurn, endTurn,
                          neighbor, city, changes) -
                    Value(neighbor->GetImprovementType(), discountRate, startTurn, endTurn,
                          neighbor, city, noRecursion);
            }
        };
    const auto * map = GameCore::Context::Globals::GetMap();
    const auto * plot = map->GetPlot(location);
    map->IterateRing(plot, 1, neighborCheckFcn);
    return extraValue;
}

// Linux XP2 RVA 0x21d3720
GameCore::UnitTypes ValueManager::GetBuilderType() {
    return Types::GetIndex(static_cast<UnitTypes>(0x11d57532));
}

} // namespace GameCore::AI
