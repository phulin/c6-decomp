#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/BehaviorTreePriority.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Reconstruction/src/GameCore/Definition/DefinitionCollectionWithTypeIndexIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitAiInfoCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.parts/InstanceData.inl"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.parts/InstanceState.inl"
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
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/OldPromiseData_Do_Not_Use.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/PromiseData.auto.inl"
#include "Reconstruction/auto/Serialization/Functions.inl"
#include "Reconstruction/auto/Serialization/IStream.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.parts/EmergencySignal.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.parts/EmergencyReference.inl"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance.parts/EmergencyAlliance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Signals.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_DealTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BuildingReplace.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DistrictReplace.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Religion.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyScoreSource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyBuff.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyReward.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance_XP2.parts/EmergencyAlliance_XP2.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ModifierSystem.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Modifier.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierDefinition.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_RequirementSystem.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementSet.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.h"
#include "Civ6/Src/GameCore/Shared/Reporting_Value.h"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Reconstruction/src/ASL/StdLib/Sort.inl"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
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
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/ReligionCombatBonus.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.parts/Resources.inl"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.parts/Member.inl"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.parts/MemberDamage.inl"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.parts/ResultsFinalDamage.inl"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.parts/AttackType.inl"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.parts/ResultsDamage.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BuildingReplace.parts/BuildingReplaceAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BuildingReplace.parts/BuildingReplace.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/District.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictPlacement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictOnePerCity.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictTravel.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictHolyCity.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictCapture.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DistrictReplace.parts/DistrictReplaceBase.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance.parts/EmergencyAllianceText.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance_XP2.parts/EmergencyAlliance_XP2Scores.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyReward.parts/EmergencyRewardTiers.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.parts/GreatPersonClassDistrictValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.parts/GreatPersonClassName.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.parts/GreatPersonClass.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/Project.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/ProjectDistrict.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/ProjectSpaceRace.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/ProjectTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.parts/InstanceProposal.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/InstanceLocation.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.parts/DroughtID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/ClimateDataModel.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/Drought.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/ManagerResourceModel.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/OneOff.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/ResourceModel.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.parts/DiplomaticRelationship.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/ReligionData.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/ReligionCondemnFavor.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstanceIsPlot.inl"
#include "Reconstruction/src/GameCore/Map/PlotIndex.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstancePlotXY.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.parts/VisibilityUpdates.inl"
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
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.parts/OneOffID.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/UrbanDefenses.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/CitiesOwner.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.parts/Units.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/Shared/Random.inl"
#include "Civ6/Src/GameCore/Shared/Reporting_Value.parts/Value.inl"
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
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_FactoryRepository.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_RequirementLibrary.inl"
#include "CivTech/Libs/FileSystem/Common/Path_Buffer.inl"
#include "CivTech/Libs/Platform/Common/Platform_Atomics.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValueLoad.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValueShrinkToFit.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "CivTech/Libs/String/Common/String_Palette.inl"
#include "CivTech/Libs/Types/Types_BlockAllocator.parts/BlockAllocator.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/BufferVector.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/ConstHashTableForwardIterator.inl"
#include "CivTech/Libs/Types/Types_List.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashTable.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashTableForwardIterator.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/FixedBuffer.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.parts/Member.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.parts/Results.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Map.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/Building.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BuildingReplace.parts/BuildingReplace.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/District.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DistrictReplace.parts/DistrictReplace.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance.parts/EmergencyAlliance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance_XP2.parts/EmergencyAlliance_XP2.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyBuff.parts/EmergencyBuff.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyReward.parts/EmergencyReward.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyScoreSource.parts/EmergencyScoreSource.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.parts/GreatPersonClass.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/Project.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Instance.parts/Instance.auto.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.parts/DiplomaticRelations.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParameters.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/ReligionData.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributes.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/BeliefYield.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/CasusBelliData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/Diplomacy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.parts/DiplomacyBlackboard.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictAndBuildingsCreateUnitWithAbilityByClass.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictCreateUnit.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictCreateYield.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictUnlockCivic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictUnlockTech.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/Districts.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/ReligionBuildingYieldModifier.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.parts/Units.auto.inl"
#include "Reconstruction/auto/GameCore/Reporting/Notification/Functions.inl"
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
#include "Reconstruction/auto/GameEffects/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierDefinition.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementSet.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_MetaDataProvider.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ModifierLibrary.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ModifierSystem.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_RequirementSystem.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TextProvider.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.auto.inl"
#include <algorithm>
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Fortify.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_CombatProposals.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.parts/BaseHandler.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_CombatProposals.parts/CaptureCombat.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaForCivic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Visibility.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Initializer.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.parts/BaseHandler.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_CombatProposals.parts/ProposedCombat.auto.inl"

namespace Serialization {

static const int InstanceCurrentVersion = 10;

// Linux XP2 RVA 0x2929f00
OStream& operator<<(OStream& stream, const GameCore::Emergency::Instance& value) {
    stream << InstanceCurrentVersion;
    stream << value.eTarget;
    stream << value.eEmergencyType;
    stream << value.iStartingTurn;
    stream << value.iEndingTurn;
    stream << value.bComplete;
    stream << value.bExpired;
    stream << value.m_Members;
    stream << value.m_Data;
    stream << value.m_Success;
    stream << static_cast<unsigned int>(value.m_DataType);
    stream << value.m_InviteesLooked;
    stream << value.m_sStringData;
    stream << value.bForceTargetWin;
    stream << value.m_PlayerScores;
    return stream;
}

// Linux XP2 RVA 0x2929fe0
IStream& operator>>(IStream& stream, GameCore::Emergency::Instance& value) {
    int iVersion;
    stream >> iVersion;
    const auto& kEmergencyDefinitions = GameCore::Definitions::GetEmergencyAllianceDefinitions();
    stream >> value.eTarget;
    stream >> value.eEmergencyType;
    stream >> value.iStartingTurn;
    ReadVersioned(stream, value.iEndingTurn, iVersion, 4, value.iStartingTurn);
    stream >> value.bComplete;
    stream >> value.bExpired;
    if (iVersion <= 4) {
        bool randomBool;
        stream >> randomBool;
    }
    stream >> value.m_Members;
    stream >> value.m_Data;
    stream >> value.m_Success;
    uint32 tempdude;
    stream >> tempdude;
    value.m_DataType = static_cast<GameCore::Emergency::Instance::DataTypes>(tempdude);
    if (iVersion >= 2 && iVersion <= 8) {
        ::Types::Vector<GameCore::PlayerTypes, ::Types::LinearAlloc::Default<1, 0> > tempPlayerVec;
        stream >> tempPlayerVec;
    }
    value.m_InviteesLooked.clear();
    ReadVersioned(stream, value.m_InviteesLooked, iVersion, 3, value.m_InviteesLooked);
    value.m_sStringData.clear();
    ReadVersioned(stream, value.m_sStringData, iVersion, 6, value.m_sStringData);
    if (iVersion >= 7 && iVersion <= 8) {
        int tempInt;
        ReadVersioned(stream, tempInt, iVersion, 7, 0);
    }
    ReadVersioned(stream, value.bForceTargetWin, iVersion, 8, false);
    value.m_PlayerScores.clear();
    value.m_PlayerScores.resize(0x40, 0);
    ReadVersioned(stream, value.m_PlayerScores, iVersion, 10, value.m_PlayerScores);
    return stream;
}

static const int SignalStructCurrentVersion = 1;

// Linux XP2 RVA 0x292a200
OStream& operator<<(OStream& stream, const GameCore::Emergency::EmergencySignal& value) {
    stream << SignalStructCurrentVersion;
    stream << value.ePlayer;
    stream << value.eEmergency;
    stream << value.eTarget;
    stream << value.iStartingTurn;
    stream << static_cast<int>(value.eEvent);
    return stream;
}

// Linux XP2 RVA 0x292a270
IStream& operator>>(IStream& stream, GameCore::Emergency::EmergencySignal& value) {
    int version;
    stream >> version;
    if (version > 0) {
        stream >> value.ePlayer;
        stream >> value.eEmergency;
        stream >> value.eTarget;
        stream >> value.iStartingTurn;
        int event;
        stream >> event;
        value.eEvent = static_cast<GameCore::Events::EventTypes>(event);
    }
    return stream;
}

// Linux XP2 RVA 0x292a320
IStream& operator>>(IStream& stream, GameCore::Emergency::Manager& value) {
    int version;
    stream >> version;
    ReadVersioned(stream, value.m_Emergencies, version, 2, value.m_Emergencies);
    ReadVersioned(stream, value.m_EmergencySignals, version, 3, value.m_EmergencySignals);
    return stream;
}

static const int ManagerCurrentVersion = 3;

// Linux XP2 RVA 0x292a2e0
OStream& operator<<(OStream& stream, const GameCore::Emergency::Manager& value) {
    stream << ManagerCurrentVersion;
    stream << value.m_Emergencies;
    stream << value.m_EmergencySignals;
    return stream;
}

} // namespace Serialization

namespace GameCore::Reporting::Event {
int Send(Type kEvent, int iData1, int iData2);
int Send(Type kEvent, int iData1, int iData2, int iData3);
}

namespace GameCore::Emergency {

// Linux XP2 RVA 0x292a390
const Manager & Manager::Get() {
    return *static_cast<const Manager*>(Game::GetInstance().GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x292a3b0
Manager & Manager::Edit() {
    return *static_cast<Manager*>(Game::GetInstance().EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x292c440
void Manager::Reset() {
    auto* parent = m_pkParent;
    Uninitialize();
    Initialize(parent);
}

// Linux XP2 RVA 0x292c1b0
void Manager::DetachScoreListeners() {
    for (auto& handle : m_scoreHandles) handle.Unsubscribe();
    m_scoreHandles.clear();
}

// Linux XP2 RVA 0x292ebc0
const Instance * Manager::GetEmergency(const GameEffects::EmergencyReference emergency) const {
    const auto& c6b0 = emergency; auto& target = std::get<0>(c6b0); (void)target; auto& type = std::get<1>(c6b0); (void)type; auto& turn = std::get<2>(c6b0); (void)turn;
    if (turn == -1) return GetEmergency(target, type);
    return GetEmergency(target, type, turn);
}

// Linux XP2 RVA 0x292ea00
Instance * Manager::EditEmergency(const GameEffects::EmergencyReference emergency) {
    const auto& c6b1 = emergency; auto& target = std::get<0>(c6b1); (void)target; auto& type = std::get<1>(c6b1); (void)type; auto& turn = std::get<2>(c6b1); (void)turn;
    if (turn == -1) return EditEmergency(target, type);
    return EditEmergency(target, type, turn);
}

// Linux XP2 RVA 0x2933560
void Manager::PrepareEmergencyForCongress(PlayerTypes eTarget, EmergencyTypes eEmergencyType) {
    ExpandEmergencyInvitees(EditEmergency(eTarget, eEmergencyType));
}

// Linux XP2 RVA 0x292ea20
const Instance * Manager::GetEmergency(PlayerTypes eTarget, EmergencyTypes eEmergencyType) const {
    for (auto& entry : m_Emergencies)
        if (entry.eTarget == eTarget && (int(eEmergencyType) == -1 || entry.eEmergencyType == eEmergencyType) &&
            !entry.bExpired) return &entry;
    for (auto& entry : m_tempEmergencies)
        if (entry.eTarget == eTarget && entry.eEmergencyType == eEmergencyType) return &entry;
    return nullptr;
}

// Linux XP2 RVA 0x292e830
Instance * Manager::EditEmergency(PlayerTypes eTarget, EmergencyTypes eEmergencyType) {
    for (auto& entry : m_Emergencies)
        if (entry.eTarget == eTarget && (int(eEmergencyType) == -1 || entry.eEmergencyType == eEmergencyType) &&
            !entry.bExpired) return &entry;
    for (auto& entry : m_tempEmergencies)
        if (entry.eTarget == eTarget && entry.eEmergencyType == eEmergencyType) return &entry;
    return nullptr;
}

// Linux XP2 RVA 0x292eb20
const Instance * Manager::GetEmergency(PlayerTypes eTarget, EmergencyTypes eEmergencyType, int iStartingTurn) const {
    for (auto& entry : m_Emergencies)
        if (entry.eTarget == eTarget && (int(eEmergencyType) == -1 || entry.eEmergencyType == eEmergencyType) &&
            entry.iStartingTurn == iStartingTurn) return &entry;
    return nullptr;
}

// Linux XP2 RVA 0x292ebe0
void Manager::GetPlayersEmergencies(::Types::Vector<const Instance *, ::Types::LinearAlloc::Default<1, 0> > & arrayToFill, PlayerTypes eMember) const {
    arrayToFill.clear();
    for (auto& entry : m_Emergencies)
        if (!entry.bExpired && entry.ContainsPlayerID(eMember)) arrayToFill.push_back(&entry);
}

// Linux XP2 RVA 0x292eee0
void Manager::EditPlayersEmergencies(::Types::Vector<Instance *, ::Types::LinearAlloc::Default<1, 0> > & arrayToFill, PlayerTypes eMember) {
    arrayToFill.clear();
    for (auto& entry : m_Emergencies)
        if (!entry.bExpired && entry.ContainsPlayerID(eMember)) arrayToFill.push_back(&entry);
}

// Linux XP2 RVA 0x292ecf0
::Types::Vector<const Instance *, ::Types::LinearAlloc::Default<1, 0> > Manager::GetPlayersEmergencies(PlayerTypes eMember, EmergencyTypes eEmergency) const {
    EmergencyItemConstReferences result;
    for (const auto& entry : m_Emergencies) {
        if (!entry.bExpired && (int(eEmergency) == -1 || entry.GetType() == eEmergency) &&
            entry.ContainsPlayerID(eMember))
            result.push_back(&entry);
    }
    return result;
}

// Linux XP2 RVA 0x292edf0
::Types::Vector<const Instance *, ::Types::LinearAlloc::Default<1, 0> > Manager::GetPlayersCompletedEmergencies(PlayerTypes eMember, EmergencyTypes eEmergency) const {
    EmergencyItemConstReferences result;
    for (const auto& entry : m_Emergencies) {
        if (entry.GetType() == eEmergency) {
            if (entry.ContainsPlayerID(eMember) && entry.bComplete) result.push_back(&entry);
        }
    }
    return result;
}

// Linux XP2 RVA 0x292efa0
void Manager::GetCurrentEmergencies(Manager::EmergencyItemConstReferences & arrayToFill) const {
    arrayToFill.clear();
    for (const auto& entry : m_Emergencies) {
        if (entry.bComplete && (entry.iEndingTurn != GetParent()->GetCurrentGameTurn() - 1 ||
                                entry.iEndingTurn == entry.iStartingTurn)) continue;
        if (entry.iEndingTurn != -1) arrayToFill.push_back(&entry);
    }
}

// Linux XP2 RVA 0x292f080
void Manager::GetPendingEmergencies(Manager::EmergencyItemConstReferences & arrayToFill) const {
    arrayToFill.clear();
    for (const auto& entry : m_Emergencies) {
        if (entry.bComplete && (entry.iEndingTurn != GetParent()->GetCurrentGameTurn() - 1 ||
                                entry.iEndingTurn == entry.iStartingTurn)) continue;
        if (entry.iEndingTurn == -1) arrayToFill.push_back(&entry);
    }
}

// Linux XP2 RVA 0x292e7e0
bool Instance::IsGoalCompleted() const {
    for (bool success : m_Success) if (!success) return false;
    return true;
}

// Linux XP2 RVA 0x292eca0
bool Instance::ContainsPlayerID(PlayerTypes playerID) const {
    if (playerID == eTarget) return true;
    for (auto member : m_Members) if (member == playerID) return true;
    return false;
}

// Linux XP2 RVA 0x292c470
void Manager::DoTurn() {
    if (!Context::Globals::GetContext()->GetCapabilities()->HasCapability(0x370521e0)) return;

    int currentTurn = GetParent()->GetCurrentGameTurn();
    const auto & kEmergencyDefinitions = Definitions::GetEmergencyAllianceDefinitions();
    const auto & kEmergencyDefinitionsXP2 = Definitions::GetEmergencyAlliance_XP2Definitions();
    auto * pLog = Context::Globals::GetLogging()->GetLogFile(0x1303a953);

    EmergencyItemReferences aEmergencies;
    aEmergencies.reserve(m_Emergencies.size());
    for (auto & kEmergency : m_Emergencies) aEmergencies.push_back(&kEmergency);
    m_EmergencySignals.clear();

    for (auto itEmergency = aEmergencies.begin(); itEmergency != aEmergencies.end(); ++itEmergency) {
        auto & kEmergency = **itEmergency;
        if (kEmergency.bExpired) continue;

        const auto * pEmergencyDef = kEmergencyDefinitions.At(static_cast<uint>(kEmergency.eEmergencyType));
        if (!pEmergencyDef) continue;
        const auto * pEmergencyDefXP2 = kEmergencyDefinitionsXP2.Find(pEmergencyDef->GetEmergencyTypeHash());

        if (kEmergency.iEndingTurn == -1) {
            if (!pEmergencyDefXP2 || !pEmergencyDefXP2->IsNoCongress()) continue;
            kEmergency.iEndingTurn = kEmergency.iStartingTurn + 1 +
                Rules::Economic::Get().AdjustForGameSpeed(
                    pEmergencyDef->GetDuration(), static_cast<GameSpeed_ScalingTypes>(0xafc894aa));
        }

        if (currentTurn == kEmergency.iStartingTurn + 1 && !kEmergency.bComplete) {
            if (kEmergency.m_Members.size()) {
                const FailureTypes eFailureReason = ConfirmEmergency(&kEmergency, false);
                if (eFailureReason == NO_FAILURE) {
                    ApplyEmergency(&kEmergency);
                    if (pLog && pLog->IsEnabled())
                        pLog->Message("%d, %s, STARTED, N/A, %d", GetParent()->GetCurrentGameTurn(),
                            pEmergencyDef->GetEmergencyType(), kEmergency.eTarget);
                    continue;
                }

                Data::TypedVariantVectorMap kDummyValues;
                Localization::String kMessage =
                    Localization::Lookup("LOC_NOTIFICATION_EMERGENCY_AVERTED_MESSAGE");
                Localization::String kSummary;
                switch (eFailureReason) {
                case CITY_ORIGINAL_OWNER:
                    kSummary = Localization::Lookup("LOC_NOTIFICATION_EMERGENCY_AVERTED_CITY_RETURNED_ORIGINAL");
                    kSummary << pEmergencyDef->GetName();
                    kSummary << Context::Globals::GetPlayer(kEmergency.eTarget).GetName();
                    kSummary << kEmergency.GetStringData(0).c_str();
                    break;
                case CITY_PREVIOUS_OWNER:
                    kSummary = Localization::Lookup("LOC_NOTIFICATION_EMERGENCY_AVERTED_CITY_RETURNED_PREVIOUS");
                    kSummary << pEmergencyDef->GetName();
                    kSummary << Context::Globals::GetPlayer(kEmergency.eTarget).GetName();
                    kSummary << kEmergency.GetStringData(0).c_str();
                    break;
                case CITY_GIFTED:
                    kSummary = Localization::Lookup("LOC_NOTIFICATION_EMERGENCY_AVERTED_CITY_GIFTED");
                    kSummary << pEmergencyDef->GetName();
                    kSummary << Context::Globals::GetPlayer(kEmergency.eTarget).GetName();
                    kSummary << kEmergency.GetStringData(0).c_str();
                    break;
                case CITY_DESTROYED:
                    kSummary = Localization::Lookup("LOC_NOTIFICATION_EMERGENCY_AVERTED_CITY_DESTROYED");
                    kSummary << pEmergencyDef->GetName();
                    kSummary << Context::Globals::GetPlayer(kEmergency.eTarget).GetName();
                    kSummary << kEmergency.GetStringData(0).c_str();
                    break;
                case TARGET_DEFEATED:
                    kSummary = Localization::Lookup("LOC_NOTIFICATION_EMERGENCY_AVERTED_TARGET_DEFEATED");
                    kSummary << pEmergencyDef->GetName();
                    kSummary << Context::Globals::GetPlayer(kEmergency.eTarget).GetName();
                    break;
                default:
                    break;
                }

                for (const PlayerTypes playerId : kEmergency.m_Members) {
                    if (!Player::Manager::GetInstance().GetValidPlayer(playerId) || !Player::Manager::GetInstance().GetValidPlayer(playerId)->IsHuman()) continue;
                    Reporting::Notification::Send(playerId, 0x8c168dfc,
                        kMessage, kSummary,
                        Reporting::Value(0xf06a2af2, static_cast<int>(kEmergency.eTarget)),
                        Reporting::Value(0x876d1a64, static_cast<int>(kEmergency.eEmergencyType)));
                }
                kEmergency.bComplete = true;
                kEmergency.iEndingTurn = kEmergency.iStartingTurn;
                if (pLog && pLog->IsEnabled())
                    pLog->Message("%d, %s, EMERGENCY AVERTED, N/A, %d", GetParent()->GetCurrentGameTurn(),
                        pEmergencyDef->GetEmergencyType(), kEmergency.eTarget);
            } else {
                kEmergency.bComplete = true;
                kEmergency.iEndingTurn = kEmergency.iStartingTurn;
                if (pLog && pLog->IsEnabled())
                    pLog->Message("%d, %s, NO ONE JOINED EMERGENCY, N/A, %d", GetParent()->GetCurrentGameTurn(),
                        pEmergencyDef->GetEmergencyType(), kEmergency.eTarget);
            }
            continue;
        }

        if (currentTurn >= kEmergency.iEndingTurn + pEmergencyDef->GetLockoutTime()) {
            kEmergency.bExpired = true;
            continue;
        }
        if (kEmergency.bComplete) continue;

        if (kEmergency.eTarget != static_cast<PlayerTypes>(-1) &&
                !Context::Globals::GetPlayerManager().IsAlive(kEmergency.eTarget)) {
            if (pLog && pLog->IsEnabled())
                pLog->Message("%d, %s, FINISHED BY TARGET DEATH, N/A, %d", GetParent()->GetCurrentGameTurn(),
                    pEmergencyDef->GetEmergencyType(), kEmergency.eTarget);
            for (uint i = 0; i < kEmergency.m_Success.size(); ++i) kEmergency.m_Success[i] = true;
            RemoveEmergency(&kEmergency, true);
            continue;
        }

        if (!kEmergency.GetNumMembers()) {
            if (pLog && pLog->IsEnabled())
                pLog->Message("%d, %s, FINISHED BY ALL MEMBERS DEAD, N/A, %d", GetParent()->GetCurrentGameTurn(),
                    pEmergencyDef->GetEmergencyType(), kEmergency.eTarget);
            RemoveEmergency(&kEmergency, false);
            continue;
        }

        if (kEmergency.bForceTargetWin) {
            if (pLog && pLog->IsEnabled())
                pLog->Message("%d, %s, FINISHED BY FORCED TARGET WIN, N/A, %d", GetParent()->GetCurrentGameTurn(),
                    pEmergencyDef->GetEmergencyType(), kEmergency.eTarget);
            RemoveEmergency(&kEmergency, false);
            continue;
        }

        uint i = 0;
        for (auto pCityPlot = kEmergency.GetData(Instance::CITY_ID);
             pCityPlot != kEmergency.GetDataEnd(); ++pCityPlot, ++i) {
            const auto* pTargetCity = City::CManager::GetCityAt(*pCityPlot);
            if (!pTargetCity || (pTargetCity->GetOwner() != kEmergency.GetTarget() &&
                    pEmergencyDef->GetGoalTriggerHash() != 0x7088855a &&
                    pEmergencyDef->GetGoalTriggerHash() != 0xda9861cd))
                kEmergency.m_Success[i] = true;
        }

        if (kEmergency.IsGoalCompleted()) {
            if (pLog && pLog->IsEnabled())
                pLog->Message("%d, %s, FINISHED BY GOAL, N/A, %d", GetParent()->GetCurrentGameTurn(),
                    pEmergencyDef->GetEmergencyType(), kEmergency.eTarget);
            RemoveEmergency(&kEmergency, true);
        } else if (currentTurn == kEmergency.iEndingTurn && !kEmergency.bComplete) {
            if (pEmergencyDefXP2 && !pEmergencyDefXP2->IsHostile()) {
                if (pLog && pLog->IsEnabled())
                    pLog->Message("%d, %s, SCORED ENDED, N/A, %d", GetParent()->GetCurrentGameTurn(),
                        pEmergencyDef->GetEmergencyType(), kEmergency.eTarget);
                for (uint i = 0; i < kEmergency.m_Success.size(); ++i) kEmergency.m_Success[i] = true;
                RemoveEmergency(&kEmergency, true);
            } else {
                if (pLog && pLog->IsEnabled())
                    pLog->Message("%d, %s, TIMED OUT, N/A, %d", GetParent()->GetCurrentGameTurn(),
                        pEmergencyDef->GetEmergencyType(), kEmergency.eTarget);
                RemoveEmergency(&kEmergency, false);
            }
        }
    }
}

// Linux XP2 RVA 0x292d280
void Manager::ApplyEmergency(Instance * pEmergency) {
    if (!pEmergency) return;
    FillEmergency(pEmergency);
    ApplyBuffs(pEmergency);
    const auto * const & pDefinition = Definitions::GetEmergencyAllianceDefinitions().At(
        static_cast<uint>(pEmergency->eEmergencyType));
    if (!pDefinition) return;

    if (pDefinition->IsRemovesWarState()) ApplyPeace(pEmergency);
    if (pDefinition->IsWarOnTarget()) ApplyWar(pEmergency);
    if (pDefinition->IsKillFriendship()) ApplyNotDeclaredFriends(pEmergency);
    if (pDefinition->IsOpenBorders()) ApplyOpenBorders(pEmergency);
    if (pDefinition->IsShareVis()) ApplySharedVis(pEmergency);
    TargetNeedsToLookAtEmergency(pEmergency);

    for (auto * pPlayer : Player::Manager::GetInstance().GetAliveMajors()) {
        if (!pPlayer->IsHuman()) continue;
        if (pPlayer->GetID() == pEmergency->GetTarget()) continue;
        const auto * const & pXP2Definition = Definitions::GetEmergencyAlliance_XP2Definitions().Find(
            pDefinition->GetEmergencyTypeHash());
        if (!pXP2Definition || pXP2Definition->IsHostile()) {
            if (pPlayer->GetDiplomacy().HasMet(pEmergency->GetTarget())) {
                Localization::String kMessage;
                Localization::String kSummary;
                kMessage = Localization::Lookup("LOC_NOTIFICATION_EMERGENCY_DECLARED_MESSAGE");
                kSummary = Localization::Lookup("LOC_NOTIFICATION_EMERGENCY_DECLARED_SUMMARY");
                kSummary << Player::Manager::GetInstance().GetValidPlayer(pEmergency->GetTarget())->GetName();
                Reporting::Notification::Send(pPlayer->GetID(), 0xb5dc4ce3,
                    kMessage, kSummary,
                    Reporting::Value(0xf06a2af2, static_cast<int>(pEmergency->GetTarget())),
                    Reporting::Value(0x876d1a64, static_cast<int>(pEmergency->GetType())));
            } else {
                Data::TypedVariantVectorMap kDummyValues;
                Localization::String kMessage;
                Localization::String kSummary;
                kMessage = Localization::Lookup("LOC_NOTIFICATION_EMERGENCY_DECLARED_MESSAGE");
                kSummary = Localization::Lookup("LOC_NOTIFICATION_EMERGENCY_DECLARED_UNKNOWN_TARGET_SUMMARY");
                Reporting::Notification::Send(pPlayer->GetID(), 0xb5dc4ce3,
                    kMessage, kSummary,
                    Reporting::Value(0xf06a2af2, static_cast<int>(pEmergency->GetTarget())),
                    Reporting::Value(0x876d1a64, static_cast<int>(pEmergency->GetType())));
            }
        } else if (pPlayer->GetDiplomacy().HasMet(pEmergency->GetTarget())) {
            Localization::String kMessage;
            Localization::String kSummary;
            kMessage = Localization::Lookup("LOC_NOTIFICATION_SCORED_COMPETITION_BEGUN_MESSAGE");
            kSummary = Localization::Lookup("LOC_NOTIFICATION_REQUEST_FOR_AID_BEGUN_SUMMARY");
            kSummary << Player::Manager::GetInstance().GetValidPlayer(pEmergency->GetTarget())->GetName();
            Reporting::Notification::Send(pPlayer->GetID(), 0xf230ce09,
                kMessage, kSummary,
                Reporting::Value(0xf06a2af2, static_cast<int>(pEmergency->GetTarget())),
                Reporting::Value(0x876d1a64, static_cast<int>(pEmergency->GetType())));
        } else {
            Localization::String kMessage;
            Localization::String kSummary;
            kMessage = Localization::Lookup("LOC_NOTIFICATION_SCORED_COMPETITION_BEGUN_MESSAGE");
            kSummary = Localization::Lookup("LOC_NOTIFICATION_SCORED_COMPETITION_BEGUN_SUMMARY");
            kSummary << pDefinition->GetName();
            Reporting::Notification::Send(pPlayer->GetID(), 0x486ae980,
                kMessage, kSummary,
                Reporting::Value(0xf06a2af2, static_cast<int>(pEmergency->GetTarget())),
                Reporting::Value(0x876d1a64, static_cast<int>(pEmergency->GetType())));
        }
    }

    EditParent()->GetSignals().OnEmergencyStarted.Dispatch(
        pEmergency->eTarget, pEmergency->eEmergencyType, pEmergency->iStartingTurn);
    for (const auto eMember : pEmergency->m_Members) {
        auto * pMember = Player::Manager::GetInstance().EditValidPlayer(eMember);
        // Every member must be a valid player. Only the human signal is guarded in XP2.
        if (pMember && pMember->IsHuman()) {
            m_EmergencySignals.push_front(static_cast<const EmergencySignal&>(EmergencySignal(eMember, pEmergency,
                static_cast<Events::EventTypes>(0x5a1081ff))));
        }
        pMember->EditStats().ChangeEmergenciesJoined(1);
    }
    const auto * pTarget = Player::Manager::GetInstance().GetValidPlayer(pEmergency->eTarget);
    if (pTarget && pTarget->IsHuman()) {
        m_EmergencySignals.push_front(static_cast<const EmergencySignal&>(EmergencySignal(pEmergency->eTarget, pEmergency,
            static_cast<Events::EventTypes>(0x5a1081ff))));
    }
}

// Linux XP2 RVA 0x292db40
void Manager::RemoveEmergency(Instance * pEmergency, bool bSuccess) {
    if (!pEmergency) return;
    RemoveBuffs(pEmergency);
    ApplyRewards(pEmergency, bSuccess);
    const auto * const & pDefinition = Definitions::GetEmergencyAllianceDefinitions().At(
        static_cast<uint>(pEmergency->eEmergencyType));
    if (!pDefinition) return;

    if (pDefinition->IsOpenBorders()) RemoveOpenBorders(pEmergency);
    if (pDefinition->IsShareVis()) RemoveSharedVis(pEmergency);
    MembersNeedToLookAtEmergency(pEmergency);
    TargetNeedsToLookAtEmergency(pEmergency);

    for (auto * pPlayer : Player::Manager::GetInstance().GetAliveMajors()) {
        if (!pPlayer->IsHuman()) continue;
        const auto * pEmergencyDefXP2 = Definitions::GetEmergencyAlliance_XP2Definitions().Find(
            pDefinition->GetEmergencyTypeHash());
        if (pEmergencyDefXP2 && !pEmergencyDefXP2->IsHostile()) {
            Localization::String kMessage;
            Localization::String kSummary;
            kMessage = Localization::Lookup("LOC_NOTIFICATION_SCORED_COMPETITION_OVER_MESSAGE");
            kSummary = Localization::Lookup("LOC_NOTIFICATION_SCORED_COMPETITION_OVER_SUMMARY");
            kSummary << pDefinition->GetName();
            Reporting::Notification::Send(pPlayer->GetID(), 0x61a7540c,
                kMessage, kSummary,
                Reporting::Value(0xf06a2af2, static_cast<int>(pEmergency->GetTarget())),
                Reporting::Value(0x876d1a64, static_cast<int>(pEmergency->GetType())));
        } else {
            if (pPlayer->GetID() != pEmergency->GetTarget()) {
                const bool bHasMetTarget = pPlayer->GetDiplomacy().HasMet(pEmergency->GetTarget());
                if (bSuccess) {
                    if (bHasMetTarget) {
                        Data::TypedVariantVectorMap kDummyValues;
                        Localization::String kMessage;
                        Localization::String kSummary;
                        kMessage = Localization::Lookup("LOC_NOTIFICATION_EMERGENCY_SUCCEEDED_MESSAGE");
                        kSummary = Localization::Lookup("LOC_NOTIFICATION_EMERGENCY_SUCCEEDED_SUMMARY");
                        kSummary << Player::Manager::GetInstance().GetValidPlayer(pEmergency->GetTarget())->GetName();
                        Reporting::Notification::Send(pPlayer->GetID(), 0x2ddcd4d1,
                            kMessage, kSummary,
                            Reporting::Value(0xf06a2af2, static_cast<int>(pEmergency->GetTarget())),
                            Reporting::Value(0x876d1a64, static_cast<int>(pEmergency->GetType())));
                    } else {
                        Data::TypedVariantVectorMap kDummyValues;
                        Localization::String kMessage;
                        Localization::String kSummary;
                        kMessage = Localization::Lookup("LOC_NOTIFICATION_EMERGENCY_SUCCEEDED_MESSAGE");
                        kSummary = Localization::Lookup("LOC_NOTIFICATION_EMERGENCY_SUCCEEDED_UNKNOWN_TARGET_SUMMARY");
                        Reporting::Notification::Send(pPlayer->GetID(), 0x2ddcd4d1,
                            kMessage, kSummary,
                            Reporting::Value(0xf06a2af2, static_cast<int>(pEmergency->GetTarget())),
                            Reporting::Value(0x876d1a64, static_cast<int>(pEmergency->GetType())));
                    }
                } else if (bHasMetTarget) {
                    Data::TypedVariantVectorMap kDummyValues;
                    Localization::String kMessage;
                    Localization::String kSummary;
                    kMessage = Localization::Lookup("LOC_NOTIFICATION_EMERGENCY_FAILED_MESSAGE");
                    kSummary = Localization::Lookup("LOC_NOTIFICATION_EMERGENCY_FAILED_SUMMARY");
                    kSummary << Player::Manager::GetInstance().GetValidPlayer(pEmergency->GetTarget())->GetName();
                    Reporting::Notification::Send(pPlayer->GetID(), 0x72845674,
                        kMessage, kSummary,
                        Reporting::Value(0xf06a2af2, static_cast<int>(pEmergency->GetTarget())),
                        Reporting::Value(0x876d1a64, static_cast<int>(pEmergency->GetType())));
                } else {
                    Data::TypedVariantVectorMap kDummyValues;
                    Localization::String kMessage;
                    Localization::String kSummary;
                    kMessage = Localization::Lookup("LOC_NOTIFICATION_EMERGENCY_FAILED_MESSAGE");
                    kSummary = Localization::Lookup("LOC_NOTIFICATION_EMERGENCY_FAILED_UNKNOWN_TARGET_SUMMARY");
                    Reporting::Notification::Send(pPlayer->GetID(), 0x72845674,
                        kMessage, kSummary,
                        Reporting::Value(0xf06a2af2, static_cast<int>(pEmergency->GetTarget())),
                        Reporting::Value(0x876d1a64, static_cast<int>(pEmergency->GetType())));
                }
            } else {
                if (!bSuccess) {
                    Data::TypedVariantVectorMap kDummyValues;
                    Localization::String kMessage;
                    Localization::String kSummary;
                    kMessage = Localization::Lookup("LOC_NOTIFICATION_EMERGENCY_FAILED_MESSAGE");
                    kSummary = Localization::Lookup("LOC_NOTIFICATION_EMERGENCY_FAILED_TARGET_SUMMARY");
                    Reporting::Notification::Send(pPlayer->GetID(), 0x9568b110,
                        kMessage, kSummary,
                        Reporting::Value(0xf06a2af2, static_cast<int>(pEmergency->GetTarget())),
                        Reporting::Value(0x876d1a64, static_cast<int>(pEmergency->GetType())));
                } else {
                    Data::TypedVariantVectorMap kDummyValues;
                    Localization::String kMessage;
                    Localization::String kSummary;
                    kMessage = Localization::Lookup("LOC_NOTIFICATION_EMERGENCY_SUCCEEDED_MESSAGE");
                    kSummary = Localization::Lookup("LOC_NOTIFICATION_EMERGENCY_SUCCEEDED_TARGET_SUMMARY");
                    Reporting::Notification::Send(pPlayer->GetID(), 0x488e63f4,
                        kMessage, kSummary,
                        Reporting::Value(0xf06a2af2, static_cast<int>(pEmergency->GetTarget())),
                        Reporting::Value(0x876d1a64, static_cast<int>(pEmergency->GetType())));
                }
            }
        }
    }

    pEmergency->bComplete = true;
    pEmergency->iEndingTurn = GetParent()->GetCurrentGameTurn() - 1;
    EditParent()->GetSignals().OnEmergencyEnded.Dispatch(
        pEmergency->eTarget, pEmergency->eEmergencyType, pEmergency->iStartingTurn);
    for (const auto eMember : pEmergency->m_Members) {
        const auto * pMember = Player::Manager::GetInstance().GetValidPlayer(eMember);
        if (pMember && pMember->IsHuman()) {
            m_EmergencySignals.push_front(static_cast<const EmergencySignal&>(EmergencySignal(eMember, pEmergency,
                static_cast<Events::EventTypes>(0x697de853))));
        }
    }
    const auto * pTarget = Player::Manager::GetInstance().GetValidPlayer(pEmergency->eTarget);
    if (pTarget && pTarget->IsHuman()) {
        m_EmergencySignals.push_front(static_cast<const EmergencySignal&>(EmergencySignal(pEmergency->eTarget, pEmergency,
            static_cast<Events::EventTypes>(0xe0e14d36))));
    }
}

// Linux XP2 RVA 0x292fe20
void Manager::ApplyPeace(GameCore::Emergency::Instance * pInstance) {
    if (!pInstance) return;
    const auto& relations = Game::DiplomaticRelations::Get();
    for (auto a = pInstance->GetMemberPlayers(); a != pInstance->GetMemberPlayersEnd(); ++a) {
        auto& player = Player::Manager::GetInstance().GetPlayer(*a);
        for (auto b = a + 1; b != pInstance->GetMemberPlayersEnd(); ++b)
            if (relations.IsAtWar(*a, *b)) player.EditDiplomacy().MakePeaceWith(*b, true);
    }
}

// Linux XP2 RVA 0x2930050
void Manager::ApplyNotDeclaredFriends(GameCore::Emergency::Instance * pInstance) {
    if (!pInstance) return;
    const auto& relations = Game::DiplomaticRelations::Get();
    for (auto it = pInstance->GetMemberPlayers(); it != pInstance->GetMemberPlayersEnd(); ++it) {
        if (relations.HasDeclaredFriendship(*it, pInstance->GetTarget()))
            Context::Globals::EditPlayer(*it).EditDiplomacy().SetHasDeclaredFriendship(pInstance->GetTarget(), false);
    }
}

// Linux XP2 RVA 0x29300e0
void Manager::ApplyOpenBorders(GameCore::Emergency::Instance * pInstance) {
    if (!pInstance) return;
    for (auto a = pInstance->GetMemberPlayers(); a != pInstance->GetMemberPlayersEnd(); ++a) {
        for (auto b = pInstance->GetMemberPlayersEnd(); b != pInstance->GetMemberPlayers(); --b) {
            if (b == pInstance->GetMemberPlayersEnd()) continue;
            if (a == b) break;
            Context::Globals::EditPlayer(*a).EditDiplomacy().SetHasOpenBordersFrom(*b, true);
            Context::Globals::EditPlayer(*b).EditDiplomacy().SetHasOpenBordersFrom(*a, true);
        }
    }
}

// Linux XP2 RVA 0x2930760
void Manager::RemoveOpenBorders(GameCore::Emergency::Instance * pInstance) {
    if (!pInstance) return;
    for (auto a = pInstance->GetMemberPlayers(); a != pInstance->GetMemberPlayersEnd(); ++a) {
        for (auto b = pInstance->GetMemberPlayersEnd(); b != pInstance->GetMemberPlayers(); --b) {
            if (b == pInstance->GetMemberPlayersEnd()) continue;
            if (a == b) break;
            Context::Globals::EditPlayer(*a).EditDiplomacy().SetHasOpenBordersFrom(*b, false);
            Context::Globals::EditPlayer(*b).EditDiplomacy().SetHasOpenBordersFrom(*a, false);
        }
    }
}

// Linux XP2 RVA 0x2930190
void Manager::ApplySharedVis(GameCore::Emergency::Instance * pInstance) {
    if (!pInstance) return;
    for (auto a = pInstance->GetMemberPlayers(); a != pInstance->GetMemberPlayersEnd(); ++a) {
        for (auto b = pInstance->GetMemberPlayersEnd(); b != pInstance->GetMemberPlayers(); --b) {
            if (b == pInstance->GetMemberPlayersEnd()) continue;
            if (a == b) break;
            Map::Player::Visibility::Manager::GetInstance().AddOutgoingVisibility(*a, *b);
            Map::Player::Visibility::Manager::GetInstance().AddOutgoingVisibility(*b, *a);
        }
    }
}

// Linux XP2 RVA 0x2930810
void Manager::RemoveSharedVis(GameCore::Emergency::Instance * pInstance) {
    if (!pInstance) return;
    for (auto a = pInstance->GetMemberPlayers(); a != pInstance->GetMemberPlayersEnd(); ++a) {
        for (auto b = pInstance->GetMemberPlayersEnd(); b != pInstance->GetMemberPlayers(); --b) {
            if (b == pInstance->GetMemberPlayersEnd()) continue;
            if (a == b) break;
            Map::Player::Visibility::Manager::GetInstance().RemoveOutgoingVisibility(*a, *b);
            Map::Player::Visibility::Manager::GetInstance().RemoveOutgoingVisibility(*b, *a);
        }
    }
}

// Linux XP2 RVA 0x2930220
void Manager::TargetNeedsToLookAtEmergency(GameCore::Emergency::Instance * pEmergency) {
    if (!pEmergency) return;
    if (pEmergency->m_InviteesLooked.size() != pEmergency->m_Members.size() + 1)
        pEmergency->m_InviteesLooked.resize(pEmergency->m_Members.size() + 1);
    pEmergency->SetPlayerExamined(pEmergency->eTarget, false);
}

// Linux XP2 RVA 0x29308a0
void Manager::MembersNeedToLookAtEmergency(GameCore::Emergency::Instance * pEmergency) {
    if (!pEmergency) return;
    if (pEmergency->m_InviteesLooked.size() != pEmergency->m_Members.size() + 1)
        pEmergency->m_InviteesLooked.resize(pEmergency->m_Members.size() + 1);
    for (auto member : pEmergency->m_Members) pEmergency->SetPlayerExamined(member, false);
}

// Linux XP2 RVA 0x292a3d0
void Manager::RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc) {
    ms_uiComponentIndex = Game::GetInstance().RegisterComponent(pszComponentID, kFunc);
    ms_uiComponentID = Utilities::MakeHash(pszComponentID);
}

// Linux XP2 RVA 0x292a450
Manager * Manager::CreateComponent() {
    return new (Platform::GetMemBlockType(),
        C6_SRC_XP2_COMMON("Emergency_Manager.cpp"),
        220, 51, 0) Manager();
}

// Linux XP2 RVA 0x292a4c0
Manager::Manager() {
    const char * header = "Game Turn, Emergency Type, Action, Player, Target";
    Context::Globals::GetLogging()->SetLogFileName(
        GAME_EMERGENCY_LOGGING, L"Game_Emergencies.csv", 0, header);
    Context::Globals::GetLogging()->SetTypeEnabled(GAME_EMERGENCY_LOGGING, true);
}

// Linux XP2 RVA 0x292f160
bool Manager::GetNextEmergencyThatNeedsPlayerAttention(
        PlayerTypes currentPlayer, PlayerTypes & eTarget, EmergencyTypes & eEmergencyType) const {
    for (auto it = m_Emergencies.begin(); it != m_Emergencies.end(); ++it) {
        if (it->bComplete || it->HasPlayerExamined(currentPlayer)) continue;
        eTarget = it->eTarget;
        eEmergencyType = it->eEmergencyType;
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2930e40
void Manager::ApplyFunctionToMatchingEmergencies(
        const GameCore::Definition::EmergencyAllianceReference & kEmergencyDef,
        std::function<void (Instance *)> FUNC) {
    GetParent()->GetCurrentGameTurn();
    for (auto & emergency : m_Emergencies) {
        if (emergency.m_Success.size() <= 0 || static_cast<uint>(emergency.eEmergencyType) != kEmergencyDef->GetCollectionIndex() ||
            emergency.bComplete || emergency.iEndingTurn == -1) continue;
        FUNC(&emergency);
    }
}

// Linux XP2 RVA 0x2931de0
void Manager::ChangePlayerScore(PlayerTypes ePlayer, PlayerTypes eTarget, EmergencyTypes eEmergency, int amount) {
    for (auto & emergency : m_Emergencies) {
        if (emergency.bComplete || emergency.iEndingTurn == -1 ||
            emergency.eEmergencyType != static_cast<EmergencyTypes>(Types::GetIndex(eEmergency)) ||
            !emergency.ContainsPlayerID(ePlayer) || emergency.eTarget == ePlayer || emergency.eTarget != eTarget) continue;
        emergency.m_PlayerScores[static_cast<size_t>(ePlayer)] += amount;
    }
}

// Linux XP2 RVA 0x2931ee0
void Manager::ChangePlayerScore(PlayerTypes ePlayer, EmergencyTypes eEmergency, int amount) {
    for (auto & emergency : m_Emergencies) {
        if (emergency.bComplete) continue;
        if (emergency.iEndingTurn == -1 ||
            emergency.eEmergencyType != static_cast<EmergencyTypes>(Types::GetIndex(eEmergency)) ||
            !emergency.ContainsPlayerID(ePlayer)) continue;
        if (emergency.eTarget == ePlayer) continue;
        emergency.m_PlayerScores[static_cast<size_t>(ePlayer)] += amount;
    }
}

// Linux XP2 RVA 0x2930920
void Manager::RejectEmergency(PlayerTypes eRejectee, PlayerTypes eTarget, EmergencyTypes eEmergencyType) {
    auto * pEmergency = EditEmergency(eTarget, eEmergencyType);
    if (!pEmergency || !pEmergency->ContainsPlayerID(eRejectee)) return;
    for (auto it = pEmergency->m_Members.get_iterator(0); it != pEmergency->m_Members.end(); ++it) {
        const PlayerTypes member = *it;
        if (member != eRejectee) continue;
        PlayerGlancedAtEmergency(member, pEmergency);
        pEmergency->m_Members.erase(it);
        EditParent()->GetSignals().OnEmergencyRejected.Dispatch(
            pEmergency->eTarget, pEmergency->eEmergencyType, pEmergency->iStartingTurn);
        return;
    }
}

// Linux XP2 RVA 0x292c000
void Manager::Uninitialize() {
    if (!m_pkParent) {
        m_handles.clear();
        return;
    }
    if (!Context::Globals::GetContext()->GetCapabilities()->HasCapability(0x370521e0)) return;
    const auto & kEmergencyDefinitions = Definitions::GetEmergencyAllianceDefinitions();
    for (uint i = 0; i < m_handles.size(); i += 2) {
        const auto * kEmergency = kEmergencyDefinitions.At(i >> 1);
        switch (kEmergency->GetTriggerHash()) {
        case 0x4822d7a8: case 0x48ed2676: case 0x6134199e: case 0x61a4d669:
        case 0x7088855a: case 0x63e0b202: case 0xb8f3b387: case 0xf4a7407b:
        case 0x193aa34e: case 0x9a428a94: case 0xa4fb4f0f:
            m_handles[i].Unsubscribe();
            break;
        }
        switch (kEmergency->GetGoalTriggerHash()) {
        case 0x61a4d669: case 0xbbceab76: case 0xda9861cd: case 0x7088855a:
            m_handles[i + 1].Unsubscribe();
            break;
        }
    }
    m_handles.clear();
    DetachScoreListeners();
    m_OnPlayerDestroyed.Unsubscribe();
    m_OnPlayerTurnStart.Unsubscribe();
}

// Linux XP2 RVA 0x292a6a0
void Manager::Initialize(GameCore::Game::IInstance * pkParent) {
    m_pkParent = pkParent;
    if (!m_pkParent) return;
    if (!Context::Globals::GetContext()->GetCapabilities()->HasCapability(0x370521e0)) return;

    const auto & kEmergencyDefinitions = Definitions::GetEmergencyAllianceDefinitions();
    m_handles.resize(kEmergencyDefinitions.GetCount() * 2);
    for (uint i = 0; i < m_handles.size(); i += 2) {
        const auto * kEmergency = kEmergencyDefinitions.At(i >> 1);
        switch (kEmergency->GetTriggerHash()) {
        case 0x61a4d669:
            m_handles[i] = EditParent()->GetSignals().OnCityConquered.Subscribe(
                [kEmergency, this](PlayerTypes previousOwner, const City::Instance * city) {
                    CheckMilitaryAllianceStart(previousOwner, city->GetOwner(), city, kEmergency);
                });
            break;
        case 0xa4fb4f0f:
            m_handles[i] = EditParent()->GetSignals().OnCityBuilt.Subscribe(
                [kEmergency, this](const City::Instance * city, bool) {
                    CheckSettlementAllianceStart(city, false, kEmergency);
                });
            break;
        case 0x193aa34e:
            m_handles[i] = EditParent()->GetSignals().OnLastCityOccupied.Subscribe(
                [kEmergency, this](PlayerTypes previousOwner, const City::Instance * city) {
                    CheckCityStateStart(previousOwner, city, kEmergency);
                });
            break;
        case 0x7088855a:
            m_handles[i] = EditParent()->GetSignals().OnCityChangesReligion.Subscribe(
                [kEmergency, this](City::Instance * city, ReligionTypes oldReligion, ReligionTypes newReligion) {
                    CheckReligiousStart(city, oldReligion, newReligion, kEmergency);
                });
            break;
        case 0x48ed2676:
            m_handles[i] = EditParent()->GetSignals().OnSpyDetected.Subscribe(
                [kEmergency, this](const Player::Instance * target, const Player::Instance * defender) {
                    CheckSpyingStart(target, defender, kEmergency);
                });
            break;
        case 0xf4a7407b:
            m_handles[i] = EditParent()->GetSignals().OnNuclearWeaponDetonated.Subscribe(
                [kEmergency, this](const Player::Instance * target, const PlotCoord & plot, WMDTypes) {
                    CheckNuclearStart(target, plot, kEmergency);
                });
            break;
        case 0x6134199e:
            m_handles[i] = EditParent()->GetSignals().OnWarDeclared.Subscribe(
                [kEmergency, this](Player::Instance * attacker, Player::Instance * defender, WarTypes war, bool) {
                    CheckBackstabStart(attacker, defender, kEmergency, war);
                });
            break;
        case 0x63e0b202:
            m_handles[i] = EditParent()->GetSignals().OnPlayerHitByRandomEvent.Subscribe(
                [kEmergency, this](RandomEventTypes, PlayerTypes player, uint tiles, uint population, uint units) {
                    CheckAidRequestStart(player, tiles, population, units, kEmergency);
                });
            break;
        case 0xb8f3b387:
            m_handles[i] = EditParent()->GetSignals().OnWorldCongressNormalStageThisPhase.Subscribe(
                [kEmergency, this](GameCore::Congress::Manager &) { CheckInjectionStart(kEmergency); });
            break;
        case 0x4822d7a8:
            m_handles[i] = EditParent()->GetSignals().OnWarDeclared.Subscribe(
                [kEmergency, this](Player::Instance * attacker, Player::Instance * defender, WarTypes war, bool) {
                    CheckMilitaryAidStart(attacker, defender, kEmergency, war);
                });
            break;
        case 0x9a428a94:
            m_handles[i] = EditParent()->GetSignals().OnGameTurnStarted.Subscribe(
                [kEmergency, this](uint) { CheckInjectionStart(kEmergency); });
            break;
        }

        switch (kEmergency->GetGoalTriggerHash()) {
        case 0x61a4d669:
            m_handles[i + 1] = EditParent()->GetSignals().OnCityConquered.Subscribe(
                [kEmergency, this](PlayerTypes previousOwner, const City::Instance * city) {
                    CheckMilitaryAllianceGoal(previousOwner, city, kEmergency);
                });
            break;
        case 0xbbceab76:
            m_handles[i + 1] = EditParent()->GetSignals().OnCityLiberated.Subscribe(
                [kEmergency, this](PlayerTypes, const City::Instance * city) {
                    CheckCityStateGoal(city, kEmergency);
                });
            break;
        case 0x7088855a:
            m_handles[i + 1] = EditParent()->GetSignals().OnCityChangesReligion.Subscribe(
                [kEmergency, this](City::Instance * city, ReligionTypes oldReligion, ReligionTypes newReligion) {
                    CheckReligiousGoal(city, oldReligion, newReligion, kEmergency);
                });
            break;
        case 0xda9861cd:
            m_handles[i + 1] = EditParent()->GetSignals().OnGameTurnStarted.Subscribe(
                [kEmergency, this](uint turn) { CheckNewReligiousGoal(kEmergency, turn); });
            break;
        }
    }

    AttachScoreListeners();
    m_OnPlayerDestroyed = EditParent()->GetSignals().OnPlayerDestroyed.Subscribe(
        [this](Player::Instance * player) { OnPlayerDestroyed(player); });
    m_OnPlayerTurnStart = EditParent()->GetSignals().OnPlayerTurnStarted.Subscribe(
        [this](Player::Instance * player) { OnPlayerTurnStarted(player); });
    m_Emergencies.clear();
    m_tempEmergencies.clear();
    m_EmergencySignals.clear();
}

// Linux XP2 RVA 0x292b4b0
void Manager::AttachScoreListeners() {
    const auto & kEmergencyScoreSourceDefinitions = Definitions::GetEmergencyScoreSourceDefinitions();
    for (auto pDef : kEmergencyScoreSourceDefinitions) {
        if (pDef->GetFromProject()) {
            m_scoreHandles.push_back(EditParent()->GetSignals().OnProjectAdvancedInCity.Subscribe(
                [pDef, this](City::Instance * city, ProjectTypes project) {
                    ScoreOnProjectComplete(city, project, pDef);
                }));
        }
        if (pDef->IsMilitaryInEnemyTerritory()) {
            m_scoreHandles.push_back(EditParent()->GetSignals().OnGameTurnStarted.Subscribe(
                [pDef, this](uint) { ScoreOnMilitaryInEnemyTerritory(pDef); }));
        }
        if (pDef->IsReligiousUnitsInEnemyTerritory()) {
            m_scoreHandles.push_back(EditParent()->GetSignals().OnGameTurnStarted.Subscribe(
                [pDef, this](uint) { ScoreOnReligionInEnemyTerritory(pDef); }));
        }
        if (pDef->IsFromGold()) {
            m_scoreHandles.push_back(EditParent()->GetSignals().OnDealEnacted.Subscribe(
                [pDef, this](PlayerTypes sender, PlayerTypes target, const Diplomacy::Deal::Instance & deal) {
                    ScoreOnGoldPerTurn(sender, target, deal, pDef);
                }));
            m_scoreHandles.push_back(EditParent()->GetSignals().OnDealEnacted.Subscribe(
                [pDef, this](PlayerTypes sender, PlayerTypes target, const Diplomacy::Deal::Instance & deal) {
                    ScoreOnGoldFromDeal(sender, target, deal, pDef);
                }));
            m_scoreHandles.push_back(EditParent()->GetSignals().OnDealItemReneged.Subscribe(
                [pDef, this](PlayerTypes sender, PlayerTypes target, const Diplomacy::Deal::Item::Instance & item) {
                    ScoreOnGoldPerTurnReneged(sender, target, item, pDef);
                }));
        }
        if (pDef->IsKilledEnemyUnit()) {
            m_scoreHandles.push_back(EditParent()->GetSignals().OnCombatOccurred.Subscribe(
                [pDef, this](const Combat::Results & result) { ScoreOnKilledEnemy(result, pDef); }));
        }
        if (pDef->IsAttackedEnemyCity()) {
            m_scoreHandles.push_back(EditParent()->GetSignals().OnCombatOccurred.Subscribe(
                [pDef, this](const Combat::Results & result) { ScoreOnAttackedEnemyCity(result, pDef); }));
        }
        if (pDef->IsReligionAttackedEnemy()) {
            m_scoreHandles.push_back(EditParent()->GetSignals().OnCombatOccurred.Subscribe(
                [pDef, this](const Combat::Results & result) { ScoreOnReligionAttack(result, pDef); }));
        }
        if (pDef->IsFromFavor()) {
            m_scoreHandles.push_back(EditParent()->GetSignals().OnGameTurnStarted.Subscribe(
                [pDef, this](uint) { ScoreOnFavorPerTurn(pDef); }));
        }
        if (pDef->IsFromCO2Footprint()) {
            m_scoreHandles.push_back(EditParent()->GetSignals().OnGameTurnStarted.Subscribe(
                [pDef, this](uint) { ScoreOnCO2PerTurn(pDef); }));
        }
        if (pDef->GetFromGreatPerson()) {
            m_scoreHandles.push_back(EditParent()->GetSignals().OnGreatPersonPointsChanged.Subscribe(
                [pDef, this](Player::Instance * player, GreatPersonClassTypes greatPerson,
                             FixedPointT<8>, FixedPointT<8> change) {
                    ScoreOnGreatPersonPoints(player, greatPerson, change.AsInt(), pDef);
                }));
        }
        if (pDef->GetFromBuilding()) {
            m_scoreHandles.push_back(EditParent()->GetSignals().OnGameTurnStarted.Subscribe(
                [pDef, this](uint) { ScoreFromBuilding(pDef); }));
        }
        if (pDef->GetFromDistrict()) {
            m_scoreHandles.push_back(EditParent()->GetSignals().OnGameTurnStarted.Subscribe(
                [pDef, this](uint) { ScoreFromDistrict(pDef); }));
        }
        if (pDef->IsReligiousInEnemyTerritory()) {
            m_scoreHandles.push_back(EditParent()->GetSignals().OnGameTurnStarted.Subscribe(
                [pDef, this](uint) { ScoreOnReligionInEnemyTerritory(pDef); }));
        }
        if (pDef->IsFromAtWar()) {
            m_scoreHandles.push_back(EditParent()->GetSignals().OnGameTurnStarted.Subscribe(
                [pDef, this](uint) { ScoreOnAtWarPerTurn(pDef); }));
        }
        if (pDef->IsFromBadCO2Footprint()) {
            m_scoreHandles.push_back(EditParent()->GetSignals().OnGameTurnStarted.Subscribe(
                [pDef, this](uint) { ScoreOnBadCO2PerTurn(pDef); }));
        }
        if (pDef->IsFromSacrificedUnitStrength()) {
            m_scoreHandles.push_back(EditParent()->GetSignals().OnUnitSacrificed.Subscribe(
                [pDef, this](const Unit::Instance * unit, const Unit::Instance *) {
                    ScoreOnSacrificedUnit(unit, pDef);
                }));
        }
    }
}

// Linux XP2 RVA 0x292fcb0
void Manager::ApplyBuffs(Instance * pEmergency) {
    if (!pEmergency || pEmergency->eEmergencyType == static_cast<EmergencyTypes>(-1)) return;
    const auto * pEmergencyDefinition = Definitions::GetEmergencyAllianceDefinitions().At(
        static_cast<uint>(pEmergency->eEmergencyType));
    if (!pEmergencyDefinition || pEmergencyDefinition->GetEffects().GetCount() == 0) return;

    auto & modifierSystem = EditParent()->GetGameEffects()->GetModifierSystem();
    const auto emergencyObject = GameEffects::MakeObject(GameEffects::MakeEmergencyReference(
        pEmergency->eTarget, static_cast<EmergencyTypes>(pEmergencyDefinition->GetCollectionIndex()),
        pEmergency->iStartingTurn));
    for (const auto * pBuff : pEmergencyDefinition->GetEffects())
        modifierSystem.AttachModifier(emergencyObject, pBuff->GetModifierID(), true);
}

// Linux XP2 RVA 0x2930290
void Manager::RemoveBuffs(Instance * pEmergency) {
    if (!pEmergency || pEmergency->eEmergencyType == static_cast<EmergencyTypes>(-1)) return;
    const auto * pEmergencyDefinition = Definitions::GetEmergencyAllianceDefinitions().At(
        static_cast<uint>(pEmergency->eEmergencyType));
    if (!pEmergencyDefinition || pEmergencyDefinition->GetEffects().GetCount() == 0) return;

    auto & modifierSystem = EditParent()->GetGameEffects()->GetModifierSystem();
    const auto emergencyObject = GameEffects::MakeObject(GameEffects::MakeEmergencyReference(
        pEmergency->eTarget, static_cast<EmergencyTypes>(pEmergencyDefinition->GetCollectionIndex()),
        pEmergency->iStartingTurn));
    const auto modifiers = modifierSystem.GetModifiersOwnedBy(emergencyObject);
    for (auto modifier : modifiers) {
        const uint modifierHash = Utilities::MakeHash(modifier->GetDefinition()->GetId().c_str());
        for (const auto * pBuff : pEmergencyDefinition->GetEffects()) {
            if (pBuff->GetModifierIDHash() == modifierHash) {
                modifierSystem.ClearModifier(modifier);
                break;
            }
        }
    }
}

// Linux XP2 RVA 0x292fed0
void Manager::ApplyWar(Instance * pInstance) {
    if (!pInstance) return;
    const auto & relations = Game::DiplomaticRelations::Get();
    for (auto memberIt = pInstance->GetMemberPlayers(); memberIt != pInstance->GetMemberPlayersEnd(); ++memberIt) {
        const auto & memberID = *memberIt;
        auto & member = Player::Manager::GetInstance().GetPlayer(memberID);
        auto & targetPlayer = Player::Manager::GetInstance().GetPlayer(pInstance->GetTarget());
        if (relations.HasDeclaredFriendship(memberID, pInstance->GetTarget())) {
            member.EditDiplomacy().SetHasDeclaredFriendship(pInstance->GetTarget(), false);
            targetPlayer.EditDiplomacy().SetHasDeclaredFriendship(memberID, false);
        }
        if (relations.IsAllied(memberID, pInstance->GetTarget())) {
            member.EditDiplomacy().SetHasAllied(pInstance->GetTarget(), static_cast<AllianceTypes>(-1));
            targetPlayer.EditDiplomacy().SetHasAllied(memberID, static_cast<AllianceTypes>(-1));
        }
        if (!relations.IsAtWar(memberID, pInstance->GetTarget()))
            member.EditDiplomacy().DeclareWarOn(pInstance->GetTarget(), static_cast<WarTypes>(0x1f4de45), true, false, false);
    }
}

// Linux XP2 RVA 0x2930480
void Manager::ApplyRewards(Instance * pEmergency, bool bSuccess) {
    if (!pEmergency || pEmergency->eEmergencyType == static_cast<EmergencyTypes>(-1)) return;
    const auto* pEmergencyDefinition = Definitions::GetEmergencyAllianceDefinitions().At(
        static_cast<uint>(pEmergency->eEmergencyType));
    if (pEmergencyDefinition && pEmergencyDefinition->GetRewards().GetCount() != 0) {
        auto& modifierSystem = EditParent()->GetGameEffects()->GetModifierSystem();
        const auto emergencyObject = GameEffects::MakeObject(GameEffects::MakeEmergencyReference(
            pEmergency->eTarget, static_cast<EmergencyTypes>(pEmergencyDefinition->GetCollectionIndex()),
            pEmergency->iStartingTurn));
        for (const auto& pReward : pEmergencyDefinition->GetRewards()) {
            if ((pReward->IsOnSuccess() && bSuccess) || (!pReward->IsOnSuccess() && !bSuccess))
                modifierSystem.AttachModifier(emergencyObject, pReward->GetModifierID(), true);
        }
    }

    auto * log = Context::Globals::GetLogging()->GetLogFile(GAME_EMERGENCY_LOGGING);
    if (!log || !log->IsEnabled() || !bSuccess) return;
    const int currentTurn = Context::Globals::GetGame()->GetCurrentGameTurn();
    const char * emergencyType = pEmergencyDefinition ? pEmergencyDefinition->GetEmergencyType() : "";
    for (auto member = pEmergency->GetMemberPlayers(); member != pEmergency->GetMemberPlayersEnd(); ++member) {
        const char * tier = "NO SCORE";
        if (pEmergency->IsPlayerInFirstPlace(*member)) tier = "FIRST PLACE";
        else if (pEmergency->IsPlayerInTopScoreBracket(*member)) tier = "TOP RANK";
        else if (pEmergency->IsPlayerInBottomScoreBracket(*member)) tier = "BOTTOM RANK";
        log->Message("%d, %s, SCORING, %d, %s, %d", currentTurn, emergencyType,
            static_cast<int>(*member), tier, pEmergency->GetPlayerScore(*member));
    }
}

// Linux XP2 RVA 0x292d0d0
FailureTypes Manager::ConfirmEmergency(Instance * pEmergency, bool bOngoing) const {
    if (pEmergency) {
        const auto * definition = Definitions::GetEmergencyAllianceDefinitions().At(
            static_cast<uint>(pEmergency->eEmergencyType));
        if (!bOngoing) {
            switch (definition->GetTriggerHash()) {
            case 0x193aa34e:
                if (pEmergency->GetData(Instance::CITY_ID) != pEmergency->GetDataEnd()) {
                    const auto* data = pEmergency->GetData(Instance::CITY_ID);
                    const auto* city = City::CManager::GetCityAt(*data);
                    if (city && city->GetOwner() != pEmergency->eTarget) return CITY_GIFTED;
                }
                [[fallthrough]];
            case 0x61a4d669:
                if (pEmergency->GetData(Instance::CITY_ID) != pEmergency->GetDataEnd()) {
                    const auto* data = pEmergency->GetData(Instance::CITY_ID);
                    const auto* city = City::CManager::GetCityAt(*data);
                    if (city && city->GetOwner() == city->GetOriginalOwner()) return CITY_ORIGINAL_OWNER;
                    if (city && city->GetOwner() == city->GetOwnerBeforeOccupation()) return CITY_PREVIOUS_OWNER;
                }
                [[fallthrough]];
            case 0x7088855a:
                if (pEmergency->GetData(Instance::CITY_ID) != pEmergency->GetDataEnd()) {
                    const auto* data = pEmergency->GetData(Instance::CITY_ID);
                    if (!City::CManager::GetCityAt(*data)) return CITY_DESTROYED;
                }
                break;
            default:
                break;
            }
            return NO_FAILURE;
        } else {
            switch (definition->GetGoalTriggerHash()) {
            case 0x7088855a:
            case 0xda9861cd:
                if (pEmergency->GetData(Instance::CITY_ID) != pEmergency->GetDataEnd()) {
                    const auto* data = pEmergency->GetData(Instance::CITY_ID);
                    const auto* city = City::CManager::GetCityAt(*data);
                    if (!city) return CITY_DESTROYED;
                }
                break;
            default:
                break;
            }
        }
    }
    return NO_FAILURE;
}

// Linux XP2 RVA 0x292f2c0
void Manager::FillEmergency(Instance * pEmergency) {
    if (!pEmergency) return;
    const auto * definition = Definitions::GetEmergencyAllianceDefinitions().At(
        static_cast<uint>(pEmergency->eEmergencyType));
    switch (definition->GetTriggerHash()) {
    case 0xa4fb4f0f: case 0x61a4d669:
        if (pEmergency->GetData(Instance::CITY_ID) != pEmergency->GetDataEnd()) {
            const auto* data = pEmergency->GetData(Instance::CITY_ID);
            const auto* city = City::CManager::GetCityAt(*data);
            if (city && city->GetOwner() == pEmergency->GetTarget()) {
                pEmergency->m_Data.resize(1);
                pEmergency->m_Data[0] = *data;
                pEmergency->m_Success.resize(1);
                pEmergency->m_Success[0] = false;
                break;
            }
        }
        [[fallthrough]];
    case 0x6134199e: case 0xf4a7407b: {
        // XP2 requires a player target for this fallback and a plot for any capital.
        const auto* capital = Context::Globals::GetPlayer(pEmergency->eTarget).GetCities().GetCapitalCity();
        if (capital) {
            const uint index = capital->GetPlot()->GetIndex();
            pEmergency->m_Data.resize(1);
            pEmergency->m_Data[0] = index;
            pEmergency->m_Success.resize(1);
            pEmergency->m_Success[0] = false;
        } else {
            pEmergency->m_Data.resize(0);
            pEmergency->m_Success.resize(0);
        }
        pEmergency->m_DataType = Instance::CITY_ID;
        break;
    }
    case 0x193aa34e:
        if (pEmergency->GetData(Instance::CITY_ID) != pEmergency->GetDataEnd()) {
            const uint cityPlot = *pEmergency->GetData(Instance::CITY_ID);
            pEmergency->m_Data.resize(1);
            pEmergency->m_Data[0] = cityPlot;
            pEmergency->m_Success.resize(1);
            pEmergency->m_Success[0] = false;
            pEmergency->m_DataType = Instance::CITY_ID;
        }
        break;
    case 0x9a428a94: case 0xb8f3b387: case 0x48ed2676: case 0x5fe7d949:
    case 0x4822d7a8: case 0x63e0b202:
        pEmergency->m_Success.resize(1);
        pEmergency->m_Success[0] = false;
        break;
    case 0x7088855a:
        if (pEmergency->GetData(Instance::CITY_ID) != pEmergency->GetDataEnd()) {
            const uint plot = *pEmergency->GetData(Instance::CITY_ID);
            const int count = Rules::Economic::Get().AdjustForGameSpeed(
                definition->GetDuration(), static_cast<GameSpeed_ScalingTypes>(0xafc894aa)) / 2 + 1;
            pEmergency->m_Data.resize(count);
            pEmergency->m_Success.resize(count);
            for (int i = 0; i < count; ++i) {
                pEmergency->m_Data[i] = plot;
                pEmergency->m_Success[i] = false;
            }
        }
        break;
    }
}

// Linux XP2 RVA 0x292f5c0
void Manager::StartEmergency(PlayerTypes eTarget,
        const Definition::EmergencyAllianceReference & kEmergency,
        std::function<void (Instance *)> FUNC) {
    if (!Context::Globals::GetContext()->GetCapabilities()->HasCapability(0x370521e0) ||
            GetEmergency(eTarget, static_cast<EmergencyTypes>(kEmergency->GetCollectionIndex()))) return;
    auto* gameEffects = EditParent()->GetGameEffects();
    auto& requirementSystem = gameEffects->GetRequirementSystem();
    const char * targetRequirements = kEmergency->GetTargetRequirementSet();
    if (!targetRequirements || !targetRequirements[0]) return;

    Instance temporary;
    temporary.eTarget = eTarget;
    temporary.eEmergencyType = static_cast<EmergencyTypes>(kEmergency->GetCollectionIndex());
    FUNC(&temporary);
    m_tempEmergencies.push_back(temporary);

    const auto emergencyObject = GameEffects::MakeObject(GameEffects::MakeEmergencyReference(
        eTarget, static_cast<EmergencyTypes>(kEmergency->GetCollectionIndex()), -1));
    const auto* const& targetPlayer = Context::Globals::GetPlayerManager().GetValidPlayer(eTarget);
    const auto* xp2Definition = Definitions::GetEmergencyAlliance_XP2Definitions().Find(
        kEmergency->GetEmergencyTypeHash());
    if (targetPlayer && targetPlayer->IsMajor() && xp2Definition) {
        const auto requirementSet = requirementSystem.GetRequirementSet(
            emergencyObject, GameEffects::MakeObject(targetPlayer), targetRequirements);
        if (requirementSet && requirementSet->IsMet()) {
            ::Types::Vector<PlayerTypes, ::Types::LinearAlloc::Default<1, 0>> members;
            const char* memberRequirements = kEmergency->GetMemberRequirementSet();
            for (const auto& player : Context::Globals::GetPlayerManager().GetAliveMajors()) {
                // Targeted definitions must provide resolvable member requirements.
                const auto memberSet = requirementSystem.GetRequirementSet(
                    emergencyObject, GameEffects::MakeObject(player), memberRequirements);
                if (player->GetDiplomacy().HasMet(eTarget) && memberSet->IsMet()) {
                    if (player->GetTeam() == targetPlayer->GetTeam() && xp2Definition->IsHostile())
                        continue;
                    members.push_back(player->GetID());
                }
            }
            if (members.size() > 1) {
                const int currentTurn = GetParent()->GetCurrentGameTurn();
                Instance emergency;
                emergency.eTarget = eTarget;
                emergency.eEmergencyType = static_cast<EmergencyTypes>(kEmergency->GetCollectionIndex());
                emergency.m_Members = members;
                emergency.iStartingTurn = currentTurn;
                emergency.iEndingTurn = -1;
                emergency.bComplete = false;
                emergency.bExpired = false;
                emergency.bForceTargetWin = false;
                emergency.m_PlayerScores.resize(0x40, 0);
                FUNC(&emergency);
                m_Emergencies.push_back(emergency);
            }
        }
    } else if (eTarget == static_cast<PlayerTypes>(-1)) {
        const auto requirementSet = requirementSystem.GetRequirementSet(emergencyObject,
            GameEffects::MakeGameObject(static_cast<GameEffects::GameSubType>(0), 0), targetRequirements);
        if (requirementSet && requirementSet->IsMet()) {
            ::Types::Vector<PlayerTypes, ::Types::LinearAlloc::Default<1, 0>> members;
            // Global emergencies look up the member requirements but admit all living majors.
            [[maybe_unused]] const char* memberRequirements = kEmergency->GetMemberRequirementSet();
            for (const auto& player : Context::Globals::GetPlayerManager().GetAliveMajors())
                members.push_back(player->GetID());
            if (members.size() > 1) {
                const int currentTurn = GetParent()->GetCurrentGameTurn();
                Instance emergency;
                emergency.eTarget = eTarget;
                emergency.eEmergencyType = static_cast<EmergencyTypes>(kEmergency->GetCollectionIndex());
                emergency.m_Members = members;
                emergency.iStartingTurn = currentTurn;
                emergency.iEndingTurn = -1;
                emergency.bComplete = false;
                emergency.bExpired = false;
                emergency.bForceTargetWin = false;
                emergency.m_PlayerScores.resize(0x40, 0);
                FUNC(&emergency);
                m_Emergencies.push_back(emergency);
            }
        }
    }
    m_tempEmergencies.clear();
}

// Linux XP2 RVA 0x2933580
void Manager::ExpandEmergencyInvitees(Instance * pEmergency) {
    auto * pGameEffects = EditParent()->GetGameEffects();
    auto & requirementSystem = pGameEffects->GetRequirementSystem();
    const auto * kEmergency = Definitions::GetEmergencyAllianceDefinitions().Find(
        static_cast<uint>(pEmergency->GetType()));
    const auto * targetPlayer = Player::Manager::GetInstance().GetValidPlayer(pEmergency->GetTarget());
    if (kEmergency && targetPlayer) {
        const auto * kEmergencyXP2 = Definitions::GetEmergencyAlliance_XP2Definitions().Find(
            kEmergency->GetEmergencyTypeHash());
        if (kEmergencyXP2) {
            decltype(pEmergency->m_Members) memberPlayers;
            const char * szMemberRequirementSet = kEmergency->GetMemberRequirementSet();
            auto emergencyObject = GameEffects::MakeObject(GameEffects::MakeEmergencyReference(
                pEmergency->GetTarget(), static_cast<EmergencyTypes>(kEmergency->GetCollectionIndex()), -1));

            for (const auto & memberPlayer : Context::Globals::GetPlayerManager().GetAliveMajors()) {
                auto memberRequirementSet = requirementSystem.GetRequirementSet(
                    emergencyObject, GameEffects::MakeObject(memberPlayer), szMemberRequirementSet);
                if (memberPlayer->GetDiplomacy().HasMet(pEmergency->GetTarget()) && memberRequirementSet->IsMet()) {
                    if (memberPlayer->GetTeam() == targetPlayer->GetTeam() && kEmergencyXP2->IsHostile())
                        continue;
                    memberPlayers.push_back(memberPlayer->GetID());
                }
            }
            pEmergency->m_Members = memberPlayers;
        }
    }
}

// Linux XP2 RVA 0x2930f20
void Manager::CheckMilitaryAllianceStart(PlayerTypes ePreviousOwner, PlayerTypes eTarget,
        const City::Instance * city, const Definition::EmergencyAllianceReference & kEmergency) {
    if (!city || !city->GetPlot()) return;
    auto & playerManager = GetParent()->GetPlayerManager();
    if (!playerManager.IsMajor(ePreviousOwner)) return;
    EmergencyItemConstReferences current;
    GetPlayersEmergencies(current, eTarget);
    for (const auto * emergency : current) {
        if (emergency->eTarget == ePreviousOwner && emergency->eTarget != eTarget) return;
    }
    StartEmergency(eTarget, kEmergency, [city](Instance * emergency) {
        emergency->m_Data.resize(1);
        emergency->m_Data[0] = city->GetPlot()->GetIndex();
        emergency->m_DataType = static_cast<Instance::DataTypes>(0);
        emergency->m_sStringData.resize(1);
        emergency->m_sStringData[0] = city->GetName();
    });
}

// Linux XP2 RVA 0x29310f0
void Manager::CheckCityStateStart(PlayerTypes ePreviousOwner, const City::Instance * city,
        const Definition::EmergencyAllianceReference & kEmergency) {
    if (!city || !city->GetPlot() || !city->IsOriginalCapital()) return;
    if (city->GetOriginalOwner() != ePreviousOwner) return;
    if (!Context::Globals::GetPlayer(city->GetOriginalOwner()).IsMinor()) return;
    const PlayerTypes target = city->GetOwner();
    StartEmergency(target, kEmergency, [city](Instance * emergency) {
        emergency->m_Data.resize(1);
        emergency->m_Data[0] = city->GetPlot()->GetIndex();
        emergency->m_DataType = static_cast<Instance::DataTypes>(0);
        emergency->m_sStringData.resize(1);
        emergency->m_sStringData[0] = city->GetName();
    });
}

// Linux XP2 RVA 0x29311c0
void Manager::CheckReligiousStart(City::Instance * city, ReligionTypes, ReligionTypes rNew,
        const Definition::EmergencyAllianceReference & kEmergency) {
    if (!city || !city->GetPlot()) return;
    const auto& ownerPlayer = Context::Globals::GetPlayer(city->GetOwner());
    if (rNew == static_cast<ReligionTypes>(-1) ||
        city->GetReligion().GetLastRealReligion() == static_cast<ReligionTypes>(-1) ||
        ownerPlayer.GetReligion().GetHolyCity() != city ||
        ownerPlayer.GetReligion().GetReligionTypeCreated() != city->GetReligion().GetLastRealReligion() ||
        city->GetReligion().GetLastRealReligion() == rNew ||
        ownerPlayer.GetReligion().GetReligionTypeCreated() == rNew) return;
    PlayerTypes target = static_cast<PlayerTypes>(-1);
    for (const auto& player : Player::Manager::GetInstance().GetAliveMajors()) {
        if (player->GetReligion().GetReligionTypeCreated() != rNew) continue;
        if (player->GetID() != city->GetOwner()) target = player->GetID();
        break;
    }
    if (target != static_cast<PlayerTypes>(-1)) {
        auto datafunc = [city](Instance * emergency) {
            emergency->m_Data.resize(1);
            emergency->m_Data[0] = city->GetPlot()->GetIndex();
            emergency->m_DataType = static_cast<Instance::DataTypes>(0);
            emergency->m_sStringData.resize(2);
            emergency->m_sStringData[0] = city->GetName();
            const auto * religion = Context::Globals::GetPlayer(city->GetOwner())
                .GetReligion().GetReligionCreated();
            emergency->m_sStringData[1] = religion->GetName();
        };
        StartEmergency(target, kEmergency, datafunc);
    }
}

// Linux XP2 RVA 0x2931520
void Manager::CheckAidRequestStart(PlayerTypes eDamagedPlayer, uint numTiles, uint numPop, uint numUnits,
        const Definition::EmergencyAllianceReference & kEmergency) {
    if (!Player::Manager::HasInstance()) return;
    auto & playerManager = Player::Manager::GetInstance();
    if (!playerManager.IsMajor(eDamagedPlayer) || !playerManager.IsAlive(eDamagedPlayer)) return;
    const double damage = static_cast<double>(numTiles) * 0.5 + numPop + numUnits;
    if (damage < Context::Globals::GetParameters()->WORLD_CONGRESS_REQUEST_FOR_AID_DAMAGE_MIN()) return;
    StartEmergency(eDamagedPlayer, kEmergency, [eDamagedPlayer](Instance * emergency) {
        emergency->m_Data.resize(1);
        emergency->m_Data[0] = static_cast<uint>(eDamagedPlayer);
        emergency->m_DataType = static_cast<Instance::DataTypes>(1);
    });
}

// Linux XP2 RVA 0x2931630
void Manager::CheckMilitaryAidStart(Player::Instance * pTarget, Player::Instance * pDefender,
        const Definition::EmergencyAllianceReference & kEmergency, WarTypes) {
    if (!pTarget->IsMajor() || !pDefender->IsMajor()) return;
    if (pDefender->GetDiplomacy().GetGrievancesFromPlayer(pTarget->GetID()) < Context::Globals::GetParameters()->WORLD_CONGRESS_REQUEST_FOR_MILITARY_AID_GRIEVANCES_MIN()) return;
    const PlayerTypes target = pDefender->GetID();
    StartEmergency(target, kEmergency, [pDefender](Instance * emergency) {
        emergency->m_Data.resize(1);
        emergency->m_Data[0] = static_cast<uint>(pDefender->GetID());
        emergency->m_DataType = static_cast<Instance::DataTypes>(1);
    });
}

// Linux XP2 RVA 0x2931cb0
void Manager::OnPlayerDestroyed(Player::Instance * pDestroyedPlayer) {
    ::Types::Vector<Instance *, ::Types::LinearAlloc::Default<1, 0>> affected;
    const PlayerTypes player = pDestroyedPlayer->GetID();
    EditPlayersEmergencies(affected, player);
    for (auto * pEmergency : affected) {
        if (pEmergency->GetTarget() != player) {
            for (auto member = pEmergency->m_Members.get_iterator(0);
                 member != pEmergency->m_Members.end();) {
                if (*member == player) {
                    member = pEmergency->m_Members.erase(member);
                    EditParent()->GetSignals().OnEmergencyMemberKilled.Dispatch(
                        pEmergency->eTarget, pEmergency->eEmergencyType, pEmergency->iStartingTurn);
                } else {
                    ++member;
                }
            }
        }
    }
}

// Linux XP2 RVA 0x2931b70
void Manager::OnPlayerTurnStarted(Player::Instance * pPlayer) {
    if (!pPlayer || !pPlayer->IsHuman()) return;
    for (const auto & signal : m_EmergencySignals) {
        if (signal.ePlayer != pPlayer->GetID()) continue;
        if (signal.eEvent != static_cast<Events::EventTypes>(0x5a1081ff)) {
            Reporting::Event::Send(0x219c09b6,
                static_cast<int>(signal.eTarget), static_cast<int>(signal.eEmergency), signal.iStartingTurn);
        } else {
            Reporting::Event::Send(0x5a1081ff,
                static_cast<int>(signal.eTarget), static_cast<int>(signal.eEmergency), signal.iStartingTurn);
            Reporting::Event::Send(0x219c09b6,
                static_cast<int>(signal.eTarget), static_cast<int>(signal.eEmergency), signal.iStartingTurn);
        }
    }
}

// Linux XP2 RVA 0x29319a0
void Manager::GetLowestLoyaltyCities(
        ::Types::Vector<uint, ::Types::LinearAlloc::Default<1, 0>> & sortedCities,
        uint numCities, PlayerTypes ePlayer) const {
    const auto & rPlayer = GetParent()->GetPlayer(ePlayer);
    ::Types::Vector<const City::Instance *, ::Types::LinearAlloc::Default<1, 0>> pCities;
    pCities.reserve(rPlayer.GetCities().GetCount());
    for (const auto & rCity : rPlayer.GetCities()) pCities.push_back(&rCity);
    ASL::StdLib::Sort::sort(pCities.begin(), pCities.end(), [](const City::Instance * pCity1,
            const City::Instance * pCity2) {
        return pCity1->GetCulturalIdentity().GetLoyalty() == pCity2->GetCulturalIdentity().GetLoyalty()
            ? pCity1->GetPopulation() < pCity2->GetPopulation()
            : pCity1->GetCulturalIdentity().GetLoyalty() < pCity2->GetCulturalIdentity().GetLoyalty();
    });
    sortedCities.reserve(pCities.size() < numCities ? pCities.size() : numCities);
    for (uint i = 0; i < pCities.size() && i < numCities; ++i)
        sortedCities.push_back(pCities[i]->GetPlot()->GetIndex());
}

// Linux XP2 RVA 0x2933150
void Manager::ScoreOnGreatPersonPoints(Player::Instance * pPlayer, GreatPersonClassTypes eGreatPerson,
        int iAmount, const Definition::EmergencyScoreSourceReference & kScoreSource) {
    if (iAmount <= 0) return;
    const auto * greatPersonClass = Definitions::GetGreatPersonClassDefinitions().Find(
        static_cast<uint>(eGreatPerson));
    if (!greatPersonClass || !kScoreSource->GetFromGreatPerson() ||
            greatPersonClass->GetGreatPersonClassTypeHash() != kScoreSource->GetFromGreatPersonHash()) return;
    ChangePlayerScore(pPlayer->GetID(), static_cast<EmergencyTypes>(kScoreSource->GetEmergencyTypeHash()),
        iAmount * kScoreSource->GetScoreAmount());
}

// Linux XP2 RVA 0x2931fe0
void Manager::ScoreOnProjectComplete(City::Instance * pCity, ProjectTypes eProject,
        const Definition::EmergencyScoreSourceReference & kScoreSource) {
    const auto * const & pDef = Definitions::GetProjectDefinitions().Find(static_cast<uint>(eProject));
    if (!pDef || !kScoreSource->GetFromProject() ||
            pDef->GetProjectTypeHash() != kScoreSource->GetFromProjectHash()) return;
    ChangePlayerScore(pCity->GetOwner(),
        static_cast<EmergencyTypes>(kScoreSource->GetEmergencyTypeHash()), kScoreSource->GetScoreAmount());
    Reporting::Event::Send(0x6a1f04b8, static_cast<int>(pCity->GetOwner()),
        static_cast<int>(Types::GetIndex(static_cast<EmergencyTypes>(kScoreSource->GetEmergencyTypeHash()))));
}

// Linux XP2 RVA 0x2932290
void Manager::ScoreOnAttackedEnemyCity(const Combat::Results & kResults,
        const Definition::EmergencyScoreSourceReference & kScoreSource) {
    if (static_cast<uint>(kResults.GetVersusType()) != 0xc2f3d823) return;
    if (!kResults.GetDistrict(Combat::MEMBER_DEFENDER)->IsCityCenter()) return;
    ChangePlayerScore(kResults.GetUnit(Combat::MEMBER_ATTACKER)->GetOwner(), kResults.GetDistrict(Combat::MEMBER_DEFENDER)->GetOwner(), static_cast<EmergencyTypes>(kScoreSource->GetEmergencyTypeHash()),
        kScoreSource->GetScoreAmount());
}

// Linux XP2 RVA 0x2932330
void Manager::ScoreOnKilledEnemy(const Combat::Results & kResults,
        const Definition::EmergencyScoreSourceReference & kScoreSource) {
    auto * pDefender = kResults.GetUnit(Combat::MEMBER_DEFENDER);
    PlayerTypes attacker;
    if (kResults.GetUnit(Combat::MEMBER_ATTACKER))
        attacker = kResults.GetUnit(Combat::MEMBER_ATTACKER)->GetOwner();
    else
        attacker = kResults.GetDistrict(Combat::MEMBER_ATTACKER)->GetOwner();
    if (!kResults.GetUnit(Combat::MEMBER_DEFENDER) || !pDefender->IsDelayedDeath()) return;
    ChangePlayerScore(attacker, pDefender->GetOwner(),
        static_cast<EmergencyTypes>(kScoreSource->GetEmergencyTypeHash()), kScoreSource->GetScoreAmount());
}

// Linux XP2 RVA 0x29323f0
void Manager::ScoreOnReligionAttack(const Combat::Results & kResults,
        const Definition::EmergencyScoreSourceReference & kScoreSource) {
    if (static_cast<uint>(kResults.GetVersusType()) != 0x58e7998b) return;
    auto * attacker = kResults.GetUnit(Combat::MEMBER_ATTACKER);
    auto * defender = kResults.GetUnit(Combat::MEMBER_DEFENDER);
    if (!attacker || !defender) return;
    ChangePlayerScore(attacker->GetOwner(), defender->GetOwner(),
        static_cast<EmergencyTypes>(kScoreSource->GetEmergencyTypeHash()), kScoreSource->GetScoreAmount());
}

// Linux XP2 RVA 0x29320b0
void Manager::ScoreOnMilitaryInEnemyTerritory(
        const Definition::EmergencyScoreSourceReference & kScoreSource) {
    for (auto * pPlayer1 : Player::Manager::GetInstance().GetAliveMajors()) {
        for (auto * pPlayer2 : Player::Manager::GetInstance().GetAliveMajors()) {
            if (pPlayer1 == pPlayer2) continue;
            for (const auto & pUnit : pPlayer1->GetUnits()) {
                if (!pUnit.IsCombat()) continue;
                if (pUnit.IsDelayedDeath()) continue;
                const auto * map = Context::Globals::GetMap();
                const auto * pkPlot = map->GetPlot(pUnit.GetLocation());
                if (!pkPlot) continue;
                if (pkPlot->GetOwner() != pPlayer2->GetID()) continue;
                ChangePlayerScore(pPlayer1->GetID(), pPlayer2->GetID(),
                    static_cast<EmergencyTypes>(kScoreSource->GetEmergencyTypeHash()),
                    kScoreSource->GetScoreAmount());
                break;
            }
        }
    }
}

// Linux XP2 RVA 0x2932490
void Manager::ScoreOnReligionInEnemyTerritory(
        const Definition::EmergencyScoreSourceReference & kScoreSource) {
    for (auto * pPlayer1 : Player::Manager::GetInstance().GetAliveMajors()) {
        for (auto * pPlayer2 : Player::Manager::GetInstance().GetAliveMajors()) {
            if (pPlayer1 == pPlayer2) continue;
            for (const auto & pUnit : pPlayer1->GetUnits()) {
                if (pUnit.GetReligion().GetReligionType() == static_cast<ReligionTypes>(-1)) continue;
                if (pUnit.IsDelayedDeath()) continue;
                const auto * map = Context::Globals::GetMap();
                const auto * pkPlot = map->GetPlot(pUnit.GetLocation());
                for (auto & kEmergency : m_Emergencies) {
                    if (kEmergency.bComplete) continue;
                    if (kEmergency.iEndingTurn == -1) continue;
                    if (kEmergency.eEmergencyType != static_cast<EmergencyTypes>(Types::GetIndex(
                            static_cast<EmergencyTypes>(kScoreSource->GetEmergencyTypeHash())))) continue;
                    if (!kEmergency.ContainsPlayerID(pPlayer1->GetID())) continue;
                    if (kEmergency.eTarget == pPlayer1->GetID()) continue;
                    if (kEmergency.eTarget != pPlayer2->GetID()) continue;
                    const auto emergencyCities = kEmergency.GetData(Instance::CITY_ID);
                    if (emergencyCities == kEmergency.GetDataEnd()) continue;
                    const auto * pTargetCity = City::CManager::GetCityAt(*emergencyCities);
                    if (!pTargetCity) continue;
                    if (!(pkPlot->GetCityAttributes().GetOwningCity() == pTargetCity->GetComponentID())) continue;
                    kEmergency.m_PlayerScores[static_cast<size_t>(pPlayer1->GetID())] += kScoreSource->GetScoreAmount();
                }
            }
        }
    }
}

// Linux XP2 RVA 0x2932790
void Manager::ScoreOnGoldPerTurn(PlayerTypes eSender, PlayerTypes eTarget,
        const Diplomacy::Deal::Instance & pDeal,
        const Definition::EmergencyScoreSourceReference & kScoreSource) {
    if (!pDeal.IsGift()) return;
    for (const auto & dealItem : pDeal.GetItems()) {
        if (dealItem->GetType() != static_cast<uint>(Diplomacy::Deal::Item::Types::GOLD)) continue;
        if (dealItem->GetDuration() <= 0) continue;
        int turnsRemaining = 0;
        const auto emergencyType = static_cast<EmergencyTypes>(Types::GetIndex(
            static_cast<EmergencyTypes>(kScoreSource->GetEmergencyTypeHash())));
        for (auto & kEmergency : m_Emergencies) {
            if (kEmergency.bComplete) continue;
            if (kEmergency.iEndingTurn == -1) continue;
            if (kEmergency.eEmergencyType != emergencyType) continue;
            if (!kEmergency.ContainsPlayerID(eSender)) continue;
            if (eSender == kEmergency.eTarget) continue;
            if (kEmergency.eTarget != eTarget) continue;
            turnsRemaining = kEmergency.GetTurnsRemaining();
        }
        turnsRemaining = std::min(turnsRemaining, dealItem->GetDuration());
        const auto fromPlayer = dealItem->GetFromPlayer();
        const auto toPlayer = dealItem->GetToPlayer();
        const int amount = dealItem->GetAmount();
        ChangePlayerScore(fromPlayer, toPlayer, emergencyType,
            kScoreSource->GetScoreAmount() * turnsRemaining * amount);
    }
}

// Linux XP2 RVA 0x29329a0
void Manager::ScoreOnGoldPerTurnReneged(PlayerTypes eSender, PlayerTypes eTarget,
        const Diplomacy::Deal::Item::Instance & dealItem,
        const Definition::EmergencyScoreSourceReference & kScoreSource) {
    if (dealItem.GetFromPlayer() != eSender) return;
    if (dealItem.GetToPlayer() != eTarget) return;
    if (static_cast<uint>(Diplomacy::Deal::Item::Types::GOLD) != dealItem.GetType()) return;
    if (dealItem.GetDuration() <= 0) return;
    int turnsRemaining = 0;
    const auto emergencyType = static_cast<EmergencyTypes>(Types::GetIndex(
        static_cast<EmergencyTypes>(kScoreSource->GetEmergencyTypeHash())));
    for (auto & kEmergency : m_Emergencies) {
        if (kEmergency.bComplete) continue;
        if (kEmergency.iEndingTurn == -1) continue;
        if (kEmergency.eEmergencyType != emergencyType) continue;
        if (!kEmergency.ContainsPlayerID(eSender)) continue;
        if (kEmergency.eTarget == eSender) continue;
        if (kEmergency.eTarget != eTarget) continue;
        turnsRemaining = kEmergency.GetTurnsRemaining();
    }
    turnsRemaining = std::min(dealItem.GetDuration(), turnsRemaining);
    turnsRemaining = -turnsRemaining;
    ChangePlayerScore(eSender, eTarget, emergencyType,
        turnsRemaining * kScoreSource->GetScoreAmount() * dealItem.GetAmount());
}

// Linux XP2 RVA 0x2932b20
void Manager::ScoreOnGoldFromDeal(PlayerTypes, PlayerTypes,
        const Diplomacy::Deal::Instance & pDeal,
        const Definition::EmergencyScoreSourceReference & kScoreSource) {
    if (!pDeal.IsGift()) return;
    for (const auto & dealItem : pDeal.GetItems()) {
        if (dealItem->GetType() != static_cast<uint>(Diplomacy::Deal::Item::Types::GOLD)) continue;
        if (dealItem->GetDuration() != 0) continue;
        const auto fromPlayer = dealItem->GetFromPlayer();
        const auto toPlayer = dealItem->GetToPlayer();
        ChangePlayerScore(fromPlayer, toPlayer, static_cast<EmergencyTypes>(kScoreSource->GetEmergencyTypeHash()),
            dealItem->GetAmount() * kScoreSource->GetScoreAmount());
    }
}

// Linux XP2 RVA 0x2932c10
void Manager::ScoreOnFavorPerTurn(const Definition::EmergencyScoreSourceReference & kScoreSource) {
    for (auto * pkPlayer : Player::Manager::GetInstance().GetAliveMajors()) {
        if (pkPlayer->GetStats().GetNewFavor() > 0) {
            ChangePlayerScore(pkPlayer->GetID(), static_cast<EmergencyTypes>(kScoreSource->GetEmergencyTypeHash()), kScoreSource->GetScoreAmount() * pkPlayer->GetStats().GetNewFavor());
        }
    }
}

// Linux XP2 RVA 0x2932ce0
void Manager::ScoreOnCO2PerTurn(const Definition::EmergencyScoreSourceReference & kScoreSource) {
    for (auto* pkPlayer : Player::Manager::GetInstance().GetAliveMajors()) {
        int iDelta = Game::Climate::Manager::Get().GetPlayerThisTurnCO2(pkPlayer->GetID()) -
                     Game::Climate::Manager::Get().GetPlayerLastTurnCO2(pkPlayer->GetID());
        int iWorstScoreLastTurn = Game::Climate::Manager::Get().GetLastTurnWorstCO2();
        if (iDelta < iWorstScoreLastTurn) {
            ChangePlayerScore(pkPlayer->GetID(),
                static_cast<EmergencyTypes>(kScoreSource->GetEmergencyTypeHash()),
                kScoreSource->GetScoreAmount() * (iWorstScoreLastTurn - iDelta));
        }
    }
}

// Linux XP2 RVA 0x2932dd0
void Manager::ScoreOnBadCO2PerTurn(const Definition::EmergencyScoreSourceReference & kScoreSource) {
    for (auto * pkPlayer : Player::Manager::GetInstance().GetAliveMajors()) {
        int iDelta = Game::Climate::Manager::Get().GetPlayerThisTurnCO2(pkPlayer->GetID());
        iDelta -= Game::Climate::Manager::Get().GetPlayerLastTurnCO2(pkPlayer->GetID());
        iDelta -= Game::Climate::Manager::Get().GetLastTurnAverageCO2();
        if (iDelta <= 0) continue;
        const auto playerID = pkPlayer->GetID();
        const auto emergencyType = static_cast<EmergencyTypes>(kScoreSource->GetEmergencyTypeHash());
        const int scoreAmount = kScoreSource->GetScoreAmount();
        const float value = (static_cast<float>(scoreAmount) * 0.001f) * static_cast<float>(iDelta);
        ChangePlayerScore(playerID, emergencyType, static_cast<int>(value));
    }
}

// Linux XP2 RVA 0x2932ee0
void Manager::ScoreOnAtWarPerTurn(const Definition::EmergencyScoreSourceReference & kScoreSource) {
    for (auto * pPlayer1 : Player::Manager::GetInstance().GetAliveMajors()) {
        for (auto * pPlayer2 : Player::Manager::GetInstance().GetAliveMajors()) {
            if (pPlayer1 == pPlayer2) continue;
            if (!pPlayer1->GetDiplomacy().IsAtWarWith(pPlayer2->GetID())) continue;
            for (auto & kEmergency : m_Emergencies) {
                if (kEmergency.bComplete) continue;
                if (kEmergency.iEndingTurn == -1) continue;
                if (kEmergency.eEmergencyType != static_cast<EmergencyTypes>(Types::GetIndex(
                        static_cast<EmergencyTypes>(kScoreSource->GetEmergencyTypeHash())))) continue;
                if (!kEmergency.ContainsPlayerID(pPlayer1->GetID())) continue;
                if (kEmergency.eTarget == pPlayer1->GetID()) continue;
                if (kEmergency.eTarget != pPlayer2->GetID()) continue;
                kEmergency.m_PlayerScores[static_cast<size_t>(pPlayer1->GetID())] += kScoreSource->GetScoreAmount();
            }
        }
    }
}

// Linux XP2 RVA 0x29331f0
void Manager::ScoreFromBuilding(const Definition::EmergencyScoreSourceReference & kScoreSource) {
    for (auto * pPlayer : Player::Manager::GetInstance().GetAliveMajors()) {
        const uint32 buildingHash = kScoreSource->GetFromBuildingHash();
        const auto * pBuildingInfo = Definitions::GetBuildingDefinitions().Find(buildingHash);
        if (!pBuildingInfo) continue;
        int iNumBuildings = pPlayer->GetCities().GetNumBuildings(
            static_cast<BuildingTypes>(pBuildingInfo->GetCollectionIndex()));
        if (iNumBuildings == 0) {
            const auto & buildingReplaceDefs = Definitions::GetBuildingReplaceDefinitions();
            for (auto * const & itr : buildingReplaceDefs) {
                if (itr->GetBaseBuildingReference()->GetTypeHash() != buildingHash) continue;
                const uint32 uniqueBuildingHash = itr->GetCivUniqueBuildingTypeHash();
                const auto * pUniqueBuildingInfo = Definitions::GetBuildingDefinitions().Find(uniqueBuildingHash);
                if (!pUniqueBuildingInfo) continue;
                iNumBuildings += pPlayer->GetCities().GetNumBuildings(
                    static_cast<BuildingTypes>(pUniqueBuildingInfo->GetCollectionIndex()));
            }
        }
        if (iNumBuildings <= 0) continue;
        ChangePlayerScore(pPlayer->GetID(),
            static_cast<EmergencyTypes>(kScoreSource->GetEmergencyTypeHash()),
            iNumBuildings * kScoreSource->GetScoreAmount());
    }
}

// Linux XP2 RVA 0x29333a0
void Manager::ScoreFromDistrict(const Definition::EmergencyScoreSourceReference & kScoreSource) {
    for (auto * pPlayer : Player::Manager::GetInstance().GetAliveMajors()) {
        const uint32 districtHash = kScoreSource->GetFromDistrictHash();
        const auto * pDistrictInfo = Definitions::GetDistrictDefinitions().Find(districtHash);
        if (!pDistrictInfo) continue;
        int iNumDistricts = pPlayer->GetDistricts().GetNumDistrictsOfType(
            static_cast<DistrictTypes>(pDistrictInfo->GetCollectionIndex()), true, false);
        if (iNumDistricts == 0) {
            const auto & districtReplaceDefs = Definitions::GetDistrictReplaceDefinitions();
            for (auto * const & itr : districtReplaceDefs) {
                if (itr->GetBaseDistrictReference()->GetTypeHash() != districtHash) continue;
                const uint32 uniqueDistrictHash = itr->GetCivUniqueDistrictTypeHash();
                const auto * pUniqueDistrictInfo = Definitions::GetDistrictDefinitions().Find(uniqueDistrictHash);
                if (!pUniqueDistrictInfo) continue;
                iNumDistricts += pPlayer->GetDistricts().GetNumDistrictsOfType(
                    static_cast<DistrictTypes>(pUniqueDistrictInfo->GetCollectionIndex()), true, false);
            }
        }
        if (iNumDistricts <= 0) continue;
        ChangePlayerScore(pPlayer->GetID(),
            static_cast<EmergencyTypes>(kScoreSource->GetEmergencyTypeHash()),
            iNumDistricts * kScoreSource->GetScoreAmount());
    }
}

uint Manager::ms_uiComponentIndex = ~0u;

// Linux XP2 RVA 0x3c05370
uint Manager::ms_uiComponentID;

Manager::~Manager() = default;
}

#include <tuple>

template const GameCore::PlayerTypes* ::Types::Vector<GameCore::PlayerTypes, ::Types::LinearAlloc::Default<1, 0>>::end() const;

namespace GameCore::Emergency {

// Linux XP2 RVA 0x2930a00
::Types::Vector<PlayerTypes, ::Types::LinearAlloc::Default<1, 0> >::const_iterator Instance::GetMemberPlayers() const {
    return m_Members.begin();
}

// Linux XP2 RVA 0x292e7d0
uint Instance::GetNumMembers() const {
    return m_Members.size();
}

// Linux XP2 RVA 0x29338f0
bool Instance::IsActive() const {
    return !bComplete && !bExpired && iEndingTurn != -1;
}

// Linux XP2 RVA 0x2932980
int Instance::GetTurnsRemaining() const {
    return iEndingTurn - Context::Globals::GetGame()->GetCurrentGameTurn();
}

// Linux XP2 RVA 0x2930a10
bool Instance::IsPlayerInFirstPlace(PlayerTypes playerID) const {
    int score;
    int best;
    score = 0;
    best = 0;
    auto member = m_Members.begin();
    auto end = m_Members.end();
    for (; member != end; ++member) {
        if (*member == playerID) score = m_PlayerScores[static_cast<std::int64_t>(playerID)];
        if (m_PlayerScores[static_cast<std::int64_t>(*member)] > best) best = m_PlayerScores[static_cast<std::int64_t>(*member)];
    }
    return best == score && score > 0;
}

// Linux XP2 RVA 0x2930ad0
bool Instance::IsPlayerInTopScoreBracket(PlayerTypes playerID) const {
    ::Types::Vector<std::tuple<GameCore::PlayerTypes, int>, ::Types::LinearAlloc::Default<1, 0> > scores;
    scores.reserve(m_Members.size());
    for (const auto& playerIndex : m_Members) {
        if (m_PlayerScores[static_cast<std::int64_t>(playerIndex)] > 0) {
            scores.push_back(std::tuple<GameCore::PlayerTypes, int>(
                playerIndex, m_PlayerScores[static_cast<std::int64_t>(playerIndex)]));
        }
    }
    ASL::StdLib::Sort::sort(scores.begin(), scores.end(),
        // Linux XP2 RVA 0x29379b0
        [](std::tuple<GameCore::PlayerTypes, int> a,
           std::tuple<GameCore::PlayerTypes, int> b) {
            return std::get<1>(a) > std::get<1>(b);
        });

    for (unsigned i = 0; i < scores.size(); ++i) {
        if (std::get<0>(scores[i]) == playerID) return i <= scores.size() / 4;
    }
    return false;
}

// Linux XP2 RVA 0x2930c30
bool Instance::IsPlayerInBottomScoreBracket(PlayerTypes playerID) const {
    ::Types::Vector<std::tuple<GameCore::PlayerTypes, int>, ::Types::LinearAlloc::Default<1, 0> > scores;
    scores.reserve(m_Members.size());
    for (const auto& playerIndex : m_Members) {
        if (m_PlayerScores[static_cast<std::int64_t>(playerIndex)] > 0) {
            scores.push_back(std::tuple<GameCore::PlayerTypes, int>(
                playerIndex, m_PlayerScores[static_cast<std::int64_t>(playerIndex)]));
        }
    }
    ASL::StdLib::Sort::sort(scores.begin(), scores.end(),
        // Linux XP2 RVA 0x2938290
        [](std::tuple<GameCore::PlayerTypes, int> a,
           std::tuple<GameCore::PlayerTypes, int> b) {
            return std::get<1>(a) > std::get<1>(b);
        });

    for (unsigned i = 0; i < scores.size(); ++i) {
        if (std::get<0>(scores[i]) == playerID)
            return i > scores.size() / 4 && i <= scores.size() / 2;
    }
    return false;
}

// Linux XP2 RVA 0x2933880
int Instance::GetPlayerTier(PlayerTypes playerID) const {
    if (!ContainsPlayerID(playerID)) return -1;
    if (!m_PlayerScores[static_cast<std::int64_t>(playerID)]) return -1;
    if (IsPlayerInFirstPlace(playerID)) return 1;
    if (IsPlayerInTopScoreBracket(playerID)) return 2;
    return IsPlayerInBottomScoreBracket(playerID) ? 3 : 0;
}

// Linux XP2 RVA 0x292b2c0
Game::Instance * Manager::EditParent() {
    return static_cast<Game::Instance*>(m_pkParent);
}

// Linux XP2 RVA 0x292d0c0
const Game::Instance * Manager::GetParent() const {
    return static_cast<Game::Instance*>(m_pkParent);
}

// Linux XP2 RVA 0x292f240
bool Instance::HasPlayerExamined(PlayerTypes playerID) const {
    if (eTarget == playerID) return m_InviteesLooked[m_InviteesLooked.size() - 1];
    unsigned i = 0;
    for (auto member : m_Members) {
        if (member == playerID) return m_InviteesLooked[i];
        ++i;
    }
    return true;
}

// Linux XP2 RVA 0x29309e0
void Manager::PlayerGlancedAtEmergency(PlayerTypes playerID, Instance * pEmergency) {
    if (pEmergency) pEmergency->SetPlayerExamined(playerID, true);
}

// Linux XP2 RVA 0x2930da0
void Instance::SetPlayerExamined(PlayerTypes playerID, bool bNewValue) {
    if (m_InviteesLooked.size() != m_Members.size() + 1) return;
    if (eTarget == playerID) {
        m_InviteesLooked[m_InviteesLooked.size() - 1] = bNewValue;
        return;
    }
    unsigned i = 0;
    for (auto member : m_Members) {
        if (member == playerID) {
            m_InviteesLooked[i] = bNewValue;
            return;
        }
        ++i;
    }
}

// Linux XP2 RVA 0x2931060
void Manager::CheckSettlementAllianceStart(const City::Instance * city, bool,
        const Definition::EmergencyAllianceReference & kEmergency) {
    if (!city || !city->GetPlot()) return;
    StartEmergency(static_cast<PlayerTypes>(-1), kEmergency, [city](Instance * emergency) {
        emergency->m_Data.resize(1);
        emergency->m_Data[0] = city->GetPlot()->GetIndex();
        emergency->m_DataType = static_cast<Instance::DataTypes>(0);
    });
}

// Linux XP2 RVA 0x2931380
void Manager::CheckSpyingStart(const Player::Instance * pTarget, const Player::Instance * pDefender,
        const Definition::EmergencyAllianceReference & kEmergency) {
    if (!pTarget || !pDefender) return;
    const PlayerTypes target = pTarget->GetID();
    StartEmergency(target, kEmergency, [](Instance * emergency) {
        emergency->m_Data.resize(0);
        emergency->m_DataType = static_cast<Instance::DataTypes>(-1);
    });
}

// Linux XP2 RVA 0x2931400
void Manager::CheckNuclearStart(const Player::Instance * pTarget, const PlotCoord &,
        const Definition::EmergencyAllianceReference & kEmergency) {
    if (!pTarget) return;
    const PlayerTypes target = pTarget->GetID();
    StartEmergency(target, kEmergency, [](Instance * emergency) {
        emergency->m_Data.resize(0);
        emergency->m_DataType = static_cast<Instance::DataTypes>(-1);
    });
}

// Linux XP2 RVA 0x2931470
void Manager::CheckBackstabStart(Player::Instance * pTarget, Player::Instance * pDefender,
        const Definition::EmergencyAllianceReference & kEmergency, WarTypes eWar) {
    if (!pTarget) return;
    if (!pDefender) return;
    switch (eWar) {
    case static_cast<WarTypes>(0xfb189687):
    case static_cast<WarTypes>(0x1f4de45):
    case static_cast<WarTypes>(0x114b1c94):
        return;
    default:
        break;
    }
    const PlayerTypes target = pTarget->GetID();
    StartEmergency(target, kEmergency, [pDefender](Instance * emergency) {
        emergency->m_Data.resize(1);
        emergency->m_Data[0] = static_cast<uint>(pDefender->GetID());
        emergency->m_DataType = static_cast<Instance::DataTypes>(1);
        emergency->m_sStringData.resize(3);
        emergency->m_sStringData[0] = "";
        emergency->m_sStringData[1] = "";
        emergency->m_sStringData[2] = pDefender->GetName();
    });
}

// Linux XP2 RVA 0x2931710
void Manager::CheckInjectionStart(const Definition::EmergencyAllianceReference & kEmergency) {
    StartEmergency(static_cast<PlayerTypes>(-1), kEmergency, [](Instance * emergency) {
        emergency->m_Data.resize(0);
        emergency->m_DataType = static_cast<Instance::DataTypes>(-1);
    });
}

// Linux XP2 RVA 0x2931780
void Manager::CheckMilitaryAllianceGoal(PlayerTypes eTarget, const City::Instance * city,
        const Definition::EmergencyAllianceReference & kEmergency) {
    if (!city) return;
    ApplyFunctionToMatchingEmergencies(kEmergency, [eTarget, city](Instance * emergency) {
        if (emergency->eTarget != eTarget) return;
        uint i = 0;
        for (auto data = emergency->GetData(static_cast<Instance::DataTypes>(0));
                data != emergency->GetDataEnd(); ++data, ++i)
            if (city->GetPlot()->GetIndex() == *data) emergency->m_Success[i] = true;
    });
}

// Linux XP2 RVA 0x2931800
void Manager::CheckCityStateGoal(const City::Instance * city,
        const Definition::EmergencyAllianceReference & kEmergency) {
    if (!city) return;
    ApplyFunctionToMatchingEmergencies(kEmergency, [city](Instance * emergency) {
        uint i = 0;
        for (auto data = emergency->GetData(static_cast<Instance::DataTypes>(0));
                data != emergency->GetDataEnd(); ++data, ++i)
            if (city->GetPlot()->GetIndex() == *data) emergency->m_Success[i] = true;
    });
}

// Linux XP2 RVA 0x2931880
void Manager::CheckReligiousGoal(const City::Instance * city, ReligionTypes rOld, ReligionTypes rNew,
        const Definition::EmergencyAllianceReference & kEmergency) {
    if (!city) return;
    ApplyFunctionToMatchingEmergencies(kEmergency, [city, rOld, rNew, this](Instance * emergency) {
        const auto religion = GetParent()->GetPlayer(emergency->eTarget).GetReligion().GetReligionTypeCreated();
        if (rOld != religion) return;
        uint i = 0;
        for (auto data = emergency->GetData(static_cast<Instance::DataTypes>(0));
                data != emergency->GetDataEnd(); ++data, ++i)
            if (city->GetPlot()->GetIndex() == *data && rNew != religion)
                emergency->m_Success[i] = true;
    });
}

// Linux XP2 RVA 0x2931930
void Manager::CheckNewReligiousGoal(const Definition::EmergencyAllianceReference & kEmergency, uint iTurn) {
    ApplyFunctionToMatchingEmergencies(kEmergency, [this, iTurn](Instance * pEmergency) {
        const auto rTargetReligion = GetParent()->GetPlayer(pEmergency->eTarget)
            .GetReligion().GetReligionTypeCreated();
        if (static_cast<int>(iTurn) <= pEmergency->GetStartingTurn() + 1) return;
        uint i = 0;
        const uint * pCityPlotIndex = pEmergency->GetData(Instance::CITY_ID);
        for (; pCityPlotIndex != pEmergency->GetDataEnd(); ++pCityPlotIndex, ++i) {
            if (pEmergency->m_Success[i]) continue;
            const auto * pTargetCity = City::CManager::GetCityAt(*pCityPlotIndex);
            if (pTargetCity && pTargetCity->GetReligion().GetMajorityReligion() != rTargetReligion) {
                pEmergency->m_Success[i] = true;
            } else if (pEmergency->GetNumGoals() - i > pEmergency->GetTurnsRemaining()) {
                pEmergency->bForceTargetWin = true;
            }
            break;
        }
    });
}

// Linux XP2 RVA 0x29330f0
void Manager::ScoreOnSacrificedUnit(const Unit::Instance * pUnit,
        const Definition::EmergencyScoreSourceReference & kScoreSource) {
    ChangePlayerScore(pUnit->GetOwner(), static_cast<EmergencyTypes>(kScoreSource->GetEmergencyTypeHash()),
        pUnit->GetCombat(true) * kScoreSource->GetScoreAmount());
}

} // namespace GameCore::Emergency
