#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Shared/Base/BarbarianClans_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitMeleeStrength.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitReplace.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitUpgrade.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Core/Common/Map_CityPlots.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Resource_Manager.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"

#include <algorithm>
#include <functional>

#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Reconstruction/inc/GameCore/Rules/Appeal/Functions.hpp"
#include "Reconstruction/inc/GameCore/Rules/Buildings/Functions.hpp"
#include "Reconstruction/inc/GameCore/Rules/Cities/Functions.hpp"
#include "Reconstruction/inc/GameCore/Rules/Civics/Functions.hpp"
#include "Reconstruction/inc/GameCore/Rules/Civilizations/Functions.hpp"
#include "Reconstruction/inc/GameCore/Rules/Combat/Functions.hpp"
#include "Reconstruction/inc/GameCore/Rules/Diplomacy/Functions.hpp"
#include "Reconstruction/inc/GameCore/Rules/Districts/Functions.hpp"
#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "Reconstruction/inc/GameCore/Rules/Era/Functions.hpp"
#include "Reconstruction/inc/GameCore/Rules/Espionage/Functions.hpp"
#include "Reconstruction/inc/GameCore/Rules/Governments/Functions.hpp"
#include "Reconstruction/inc/GameCore/Rules/Improvements/Functions.hpp"
#include "Reconstruction/inc/GameCore/Rules/Movement/Functions.hpp"
#include "Reconstruction/inc/GameCore/Rules/Placement/Functions.hpp"
#include "Reconstruction/inc/GameCore/Rules/Players/Functions.hpp"
#include "Reconstruction/inc/GameCore/Rules/Religions/Functions.hpp"
#include "Reconstruction/inc/GameCore/Rules/Techs/Functions.hpp"
#include "Reconstruction/inc/GameCore/Rules/Units/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Movement.h"
#include "Reconstruction/inc/GameCore/Rules/Yields/Functions.hpp"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Units.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Factory.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Analysis/Analysis_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Boost_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Archaeology.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GarrisonParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GossipManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GreatPeople.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_HeroesManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_NameManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Civ6/Src/GameCore/Shared/XP1/Game_SecretSocietyManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Summary.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Route_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/Shared/Base/ObjectPairingManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Bonuses.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Component.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/Quests_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Improvement.h"
#include "Civ6/Src/GameCore/Core/Common/Rules_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Yield.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Upgrade_Manager.h"
#include "Civ6/Src/GameCore/XP2/Target/Target_Context_Instance.h"
#include "Civ6/Src/GameCore/XP2/Target/Target_Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Target/Target_Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Target/Target_Notification_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_CombatProposals.h"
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
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/BehaviorTreePriority.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.parts/Blackboard.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.parts/RegionEvaluator.inl"
#include "Civ6/Src/GameCore/XP2/Common/Analysis/Analysis_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.parts/Manager.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/World_Congress_Resolutions.parts/Resolution.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Configuration.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EditGame.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/CivicCosts.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/Civic.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/CivicReferences.inl"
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
#include "Reconstruction/src/GameCore/Definition/GrievanceEra.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.parts/EraReferences.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.parts/Era.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/Improvement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementTerritory.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementBuild.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementDefense.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementTypeHash.inl"
#include "Reconstruction/src/GameCore/Definition/TechGoalPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/Resource.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/ResourceDistrictValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/TechnologyCosts.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/TechnologyReferences.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/Technology.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitCombatRange.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitSettlement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitEvangelize.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitMaintenance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitPseudoYield.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitProductionTraits.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitAiInfoCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_XP2.parts/Unit_XP2Resources.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_XP2.parts/Unit_XP2Disasters.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Game_GossipManager.parts/TurnVisibility.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_HeroesManager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.parts/PossibleEvent.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/ReligionData.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/ReligionCondemnFavor.inl"
#include "Civ6/Src/GameCore/Shared/GameSummary_NewRepository.parts/Repository.inl"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.parts/InstanceEstablished.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.parts/Volcano.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstanceIsPlot.inl"
#include "Reconstruction/src/GameCore/Map/PlotIndex.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstancePlotXY.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.parts/Instance.inl"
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
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/Core/Common/Route_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_SparseAttributeTable.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Sparse_Plot_Vector.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.parts/UnitContainer.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/CollectorDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.parts/OneOffID.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/ReligionAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceResources.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/ScoringAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceCultureAI.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceScratch.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/AliveIDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerTeams.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerLocalPlayer.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerMinorIDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.parts/ResourcesAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.parts/Treasury.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.parts/TreasuryUnitMaintenance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.parts/Units.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/Shared/Base/Quests_Manager.parts/ManagerAccess.inl"
#include "Civ6/Src/GameCore/Shared/Base/Quests_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/Shared/Random.inl"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Placement.parts/ExpelOptions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Placement.parts/Functions.inl"
#include "Civ6/Src/GameCore/Shared/GameSummary_Repository.parts/GameSummaryRepository.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.parts/EmergencyReference.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_CombatProposals.parts/CaptureCombat.inl"
#include "CivTech/Libs/FileSystem/Common/Path_Buffer.inl"
#include "CivTech/Libs/Platform/Common/Platform_Atomics.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/OStream.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "CivTech/Libs/String/Common/String_Palette.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_BlockAllocator.parts/BlockAllocator.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/BufferVector.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/ConstHashTableForwardIterator.inl"
#include "CivTech/Libs/Types/Types_List.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.h"
#include "CivTech/Libs/Serialization/Common/StreamOperators/Stream_TypesContainers.h"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Governors.parts/GovernorAnalysis.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Governors.parts/GovernorAnalyzer.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Governors.parts/GovernorPromotionAnalysis.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.parts/CampLocation.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/BarbarianClans_Manager.parts/ClansManager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/BarbarianClans_Manager.parts/UniqueUnitClaimData.auto.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorLifetime.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Boost.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BoostName.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidResource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernmentTier.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementSet.h"
#include "Reconstruction/inc/GameEffects/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_RequirementSystem.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GameSpeed.h"
#include "CivTech/Libs/Telemetry/src/Telemetry.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/Civic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/District.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.parts/Era.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/Improvement.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/Resource.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/Technology.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitReplace.parts/UnitReplace.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitUpgrade.parts/UnitUpgrade.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_XP2.parts/Unit_XP2.auto.inl"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.parts/DroughtID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Archaeology.parts/ArchaeologicalRecord.auto.inl"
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
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.parts/PlayerIndustry.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.parts/NuclearReactors.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParameters.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Gossip.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_NameManager.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/MakeDelegate.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GossipManager.parts/RegistrationEntry.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GossipManager.parts/TurnVisibility.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.parts/RandomEvents.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/ReligionData.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP1/Game_SecretSocietyManager.parts/SecretSociety.auto.inl"
#include "Reconstruction/inc/c6elems.hpp"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Core/Common/Game_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotionCondition.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_SecretSociety.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.inl"
#include "Civ6/Src/GameCore/Shared/Reporting_Value.h"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Stats.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Summary.inl"
#include "Civ6/Src/GameCore/Shared/GameSummary_NewRepository.parts/InternedString.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.parts/Eruption.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.parts/Ice.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Resource_Manager.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.parts/IRiverDataModel.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedRiver.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "Civ6/Src/GameCore/Core/Common/Route_Instance.parts/Portal_Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/BeliefYield.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/BuildingFavor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/CasusBelliData.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/FeatureUnlock.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/GreatWorkObjectTourismModifier.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/PolicyFavor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/ReligionBuildingYieldModifier.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.parts/Resources.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/TourismIntoFavor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.parts/Treasury.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.parts/Units.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Improvement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Placement.parts/ExpelOptions.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Units_Shared.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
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
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_CombatProposals.parts/ProposedCombat.auto.inl"
#include "Reconstruction/auto/Platform/Job.inl"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Units.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributes.auto.inl"

namespace GameCore::Rules::Units {

// Linux XP2 RVA 0x2bf3fb0
bool Instance::IsKindOf(uint type) const {
    if (type == 0 || type == 0xe11b4906) return true;
    return false;
}

// Linux XP2 RVA 0x2bf3fd0
bool Instance::IsFinalKindOf(uint type) const { return type == 0xe11b4906; }

static Instance* ms_pkInstance = nullptr;

// Linux XP2 RVA 0x2bf3f20
IInstance* Create() {
    if (!ms_pkInstance) {
        ms_pkInstance = new (Platform::GetMemBlockType(),
            C6_SRC_XP2_COMMON("Rules_Units.cpp"),
            53, 51, 0) Instance;
    }
    return ms_pkInstance;
}

// Linux XP2 RVA 0x2bf3fa0
Instance& Get() { return *ms_pkInstance; }

// Linux XP2 RVA 0x2bf4010
void Instance::Read(::Serialization::IStream& stream) { stream >> m_uiLastReadVersion; }

// Linux XP2 RVA 0x2bf4030
void Instance::Initialize() { m_uiLastReadVersion = 0; }

// Linux XP2 RVA 0x2bf4050
void Instance::Uninitialize() {
    delete ms_pkInstance;
    ms_pkInstance = nullptr;
}

// Linux XP2 RVA 0x2bf4100
static GameCore::UnitTypes GetNextUpgrade(
    const GameCore::Definition::UnitReference& pkUnit,
    const GameCore::Player::Instance* pkPlayer) {
    auto kUpgrade = pkUnit->GetUpgradeUnitCollection().begin();
    GameCore::UnitTypes eUpgrade = static_cast<GameCore::UnitTypes>(-1);
    for (; kUpgrade != pkUnit->GetUpgradeUnitCollection().end(); ++kUpgrade) {
        const auto* pkUpgradeUnit = (*kUpgrade)->GetUpgradeUnitReference();
        if (!pkUpgradeUnit) continue;
        const GameCore::UnitTypes eUpgradeUnit =
            static_cast<GameCore::UnitTypes>(pkUpgradeUnit->GetCollectionIndex());
        eUpgrade = pkPlayer->GetUnits().GetBuildUnit(eUpgradeUnit);
        if (eUpgrade == static_cast<GameCore::UnitTypes>(-1)) eUpgrade = eUpgradeUnit;
        break;
    }
    return eUpgrade;
}

// Linux XP2 RVA 0x2bf52e0
static GameCore::UnitTypes GetNextUpgrade(
    GameCore::UnitTypes eUnit, const GameCore::Player::Instance* pkPlayer) {
    if (eUnit == static_cast<GameCore::UnitTypes>(-1))
        return static_cast<GameCore::UnitTypes>(-1);
    const GameCore::Definition::Unit* pkUnit =
        GameCore::Definitions::GetUnitDefinitions().At(static_cast<uint>(eUnit));
    return GetNextUpgrade(pkUnit, pkPlayer);
}

// Linux XP2 RVA 0x2bf4200
static bool CheckForUnitUpgradeCycle(
    const GameCore::Definition::UnitReference& pkUnit,
    const GameCore::Player::Instance* pkPlayer) {
    GameCore::UnitTypes eSlow = GetNextUpgrade(pkUnit, pkPlayer);
    GameCore::UnitTypes eFast = GetNextUpgrade(eSlow, pkPlayer);
    while (eSlow != static_cast<GameCore::UnitTypes>(-1) &&
           eFast != static_cast<GameCore::UnitTypes>(-1)) {
        if (eFast == eSlow) return true;
        eSlow = GetNextUpgrade(eSlow, pkPlayer);
        eFast = GetNextUpgrade(GetNextUpgrade(eFast, pkPlayer), pkPlayer);
    }
    return false;
}

// Linux XP2 RVA 0x2bf4080
GameCore::UnitTypes Instance::GetAvailableUpgrade(
    const GameCore::Definition::UnitReference& pkUnit,
    const GameCore::Player::Instance* pkPlayer) {
    GameCore::UnitTypes eUpgradeUnit = GetNextUpgrade(pkUnit, pkPlayer);
    if (eUpgradeUnit != static_cast<GameCore::UnitTypes>(-1)) {
        const GameCore::Definition::UnitReference& pUpgradeUnit =
            GameCore::Definitions::GetUnitDefinitions().At(static_cast<uint>(eUpgradeUnit));
        if (HasPrerequisites(pUpgradeUnit, pkPlayer)) {
            if (!CheckForUnitUpgradeCycle(pUpgradeUnit, pkPlayer)) {
                const GameCore::UnitTypes eNextUpgrade =
                    GetAvailableUpgrade(pUpgradeUnit, pkPlayer);
                if (eNextUpgrade != static_cast<GameCore::UnitTypes>(-1))
                    eUpgradeUnit = eNextUpgrade;
            }
            return eUpgradeUnit;
        }
    }
    return static_cast<GameCore::UnitTypes>(-1);
}

// Linux XP2 RVA 0x2bf4190
bool Instance::HasPrerequisites(const GameCore::Definition::UnitReference& pkUnit,
                                const GameCore::Player::Instance* pkPlayer) {
    const auto* pkTechnology = pkUnit->GetPrereqTechReference();
    if (pkTechnology) {
        const GameCore::TechTypes eTechnology =
            static_cast<GameCore::TechTypes>(pkTechnology->GetCollectionIndex());
        if (!pkPlayer->GetTechs().HasTech(eTechnology)) return false;
    }

    const auto* pkCivic = pkUnit->GetPrereqCivicReference();
    if (pkCivic) {
        const GameCore::CivicTypes eCivic =
            static_cast<GameCore::CivicTypes>(pkCivic->GetCollectionIndex());
        if (!pkPlayer->GetCulture().HasCivic(eCivic)) return false;
    }
    return true;
}

// Linux XP2 RVA 0x2bf4260
int Instance::GetUpgradeCost(GameCore::UnitTypes eCurrentUnit, GameCore::UnitTypes eUpgradeUnit,
                             const GameCore::Player::Instance* pkPlayer, int iDiscount,
                             GameCore::MilitaryFormationTypes eMilitaryFormation,
                             const GameCore::Unit::Instance* pkReferenceUnit) {
    if (pkPlayer->IsBarbarian()) return 0;
    if (eUpgradeUnit == static_cast<GameCore::UnitTypes>(-1)) return 0;

    GameCore::FixedPoint xUpgradeCost(
        GameCore::Context::Globals::GetParameters()->UPGRADE_BASE_COST());
    xUpgradeCost = GameCore::Rules::Economic::Get().AdjustForGameSpeed(xUpgradeCost);

    int iProductionCostCurrentUnit = pkPlayer->GetUnits().GetCost(eCurrentUnit);
    int iProductionCostUpgradeUnit = pkPlayer->GetUnits().GetCost(eUpgradeUnit);
    int iNetProduction = (iProductionCostUpgradeUnit - iProductionCostCurrentUnit) *
        GameCore::Context::Globals::GetParameters()->UPGRADE_NET_PRODUCTION_PERCENT_COST();
    if (iNetProduction >= -99)
        iNetProduction /= 100;
    else
        iNetProduction = 0;
    const int iGoldEquivalent = iNetProduction *
        GameCore::Context::Globals::GetParameters()->GOLD_EQUIVALENT_OTHER_YIELDS();
    xUpgradeCost += GameCore::FixedPoint(iGoldEquivalent);
    xUpgradeCost -= GameCore::FixedPoint(iDiscount);

    if (eMilitaryFormation == static_cast<GameCore::MilitaryFormationTypes>(1)) {
        xUpgradeCost *= GameCore::FixedPoint(2);
    } else if (eMilitaryFormation == static_cast<GameCore::MilitaryFormationTypes>(2)) {
        xUpgradeCost *= GameCore::FixedPoint(3);
    }

    int iUnitUpgradeDiscountPercent =
        pkPlayer->GetTreasury().GetUnitUpgradeDiscountPercent();
    xUpgradeCost -= xUpgradeCost * GameCore::FixedPoint(
        static_cast<float>(iUnitUpgradeDiscountPercent) / 100.0f);

    int iMin = GameCore::Context::Globals::GetParameters()->UPGRADE_MINIMUM_COST();
    if (xUpgradeCost < GameCore::FixedPoint(iMin))
        xUpgradeCost = GameCore::Rules::Economic::Get().AdjustForGameSpeed(iMin);

    if (pkReferenceUnit && pkReferenceUnit->IsLevied()) {
        int iLeviedUnitUpgradeDiscountPercent =
            pkPlayer->GetTreasury().GetLeviedUnitUpgradeDiscountPercent();
        xUpgradeCost -= xUpgradeCost * GameCore::FixedPoint(
            static_cast<float>(iLeviedUnitUpgradeDiscountPercent) / 100.0f);

        int iMin =
            GameCore::Context::Globals::GetParameters()->UPGRADE_MINIMUM_COST_LEVY();
        if (xUpgradeCost < GameCore::FixedPoint(iMin))
            xUpgradeCost = GameCore::Rules::Economic::Get().AdjustForGameSpeed(iMin);
    }

    int iDivisor = GameCore::Context::Globals::GetParameters()->PURCHASE_DIVISOR();
    int iCostAsInt = xUpgradeCost.AsInt();
    return iCostAsInt - iCostAsInt % iDivisor;
}

// Linux XP2 RVA 0x2bf4560
bool Instance::IsUnitObsolete(GameCore::UnitTypes eUnit,
                              const GameCore::Player::Instance& kPlayer) {
    const auto* pkUnit = GameCore::Definitions::GetUnitDefinitions().At(static_cast<uint>(eUnit));

    const auto* pkMandatoryTechnology = pkUnit->GetMandatoryObsoleteTechReference();
    if (pkMandatoryTechnology) {
        const GameCore::TechTypes eTechnology =
            static_cast<GameCore::TechTypes>(pkMandatoryTechnology->GetCollectionIndex());
        if (kPlayer.GetTechs().HasTech(eTechnology) == true) return true;
    }

    const auto* pkMandatoryCivic = pkUnit->GetMandatoryObsoleteCivicReference();
    if (pkMandatoryCivic) {
        const GameCore::CivicTypes eCivic =
            static_cast<GameCore::CivicTypes>(pkMandatoryCivic->GetCollectionIndex());
        if (kPlayer.GetCulture().HasCivic(eCivic) == true) return true;
    }

    const auto* pkObsoleteTechnology = pkUnit->GetObsoleteTechReference();
    if (pkObsoleteTechnology) {
        const GameCore::TechTypes eTechnology =
            static_cast<GameCore::TechTypes>(pkObsoleteTechnology->GetCollectionIndex());
        if (kPlayer.GetTechs().HasTech(eTechnology) == true) return true;
    }

    const auto* pkObsoleteCivic = pkUnit->GetObsoleteCivicReference();
    if (pkObsoleteCivic) {
        const GameCore::CivicTypes eCivic =
            static_cast<GameCore::CivicTypes>(pkObsoleteCivic->GetCollectionIndex());
        if (kPlayer.GetCulture().HasCivic(eCivic) == true) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2bf4650
GameCore::UnitTypes Instance::HasAvailableReplacementForUnit(
    GameCore::UnitTypes eUnit, const GameCore::Player::Instance& kPlayer) {
    const auto* pkUnit = GameCore::Definitions::GetUnitDefinitions().At(static_cast<uint>(eUnit));
    const auto& kReplacements = pkUnit->GetReplacedByCollection();
    if (kReplacements.GetCount() != 0) {
        auto kReplacement = kReplacements.begin();
        const auto kEnd = kReplacements.end();
        for (; kReplacement != kEnd; ++kReplacement) {
            const auto* pkReplacement = *kReplacement;
            if (!pkReplacement) continue;
            const auto* pkReplacementUnit = pkReplacement->GetReplacementUnitReference();
            const GameCore::UnitTypes eReplacement =
                static_cast<GameCore::UnitTypes>(pkReplacementUnit->GetCollectionIndex());
            const auto* pkReplacementDefinition =
                GameCore::Definitions::GetUnitDefinitions().At(static_cast<uint>(eReplacement));
            const bool bCanEverTrain = kPlayer.GetUnits().CanEverTrain(eReplacement);
            if (!pkReplacementDefinition || !bCanEverTrain) continue;

            const auto* pkTechnology = pkReplacementDefinition->GetPrereqTechReference();
            if (pkTechnology) {
                const GameCore::TechTypes eTechnology =
                    static_cast<GameCore::TechTypes>(pkTechnology->GetCollectionIndex());
                if (!kPlayer.GetTechs().HasTech(eTechnology))
                    return static_cast<GameCore::UnitTypes>(-1);
            }
            const auto* pkCivic = pkReplacementDefinition->GetPrereqCivicReference();
            if (pkCivic) {
                const GameCore::CivicTypes eCivic =
                    static_cast<GameCore::CivicTypes>(pkCivic->GetCollectionIndex());
                if (!kPlayer.GetCulture().HasCivic(eCivic))
                    return static_cast<GameCore::UnitTypes>(-1);
            }
            return static_cast<GameCore::UnitTypes>(
                pkReplacementDefinition->GetCollectionIndex());
        }
        return static_cast<GameCore::UnitTypes>(-1);
    }
    return static_cast<GameCore::UnitTypes>(-1);
}

// Linux XP2 RVA 0x2bf4770
bool Instance::CanFormMilitaryFormation(
    GameCore::PlayerTypes ePlayer, GameCore::DomainTypes eDomain,
    GameCore::MilitaryFormationTypes eMilitaryFormation,
    const GameCore::Unit::Instance* pkUnit) {
    if (eDomain != GameCore::DomainTypes::DOMAIN_LAND && eDomain != GameCore::DomainTypes::DOMAIN_SEA) {
        return false;
    } else {
        const GameCore::Player::Instance& kPlayer = GameCore::Context::Globals::GetPlayer(ePlayer);
        const bool bLand = eDomain == GameCore::DomainTypes::DOMAIN_LAND;
        auto eUnlockCivic = static_cast<GameCore::CivicTypes>(-1);
        auto eUnlockTech = static_cast<GameCore::TechTypes>(-1);
        if (eMilitaryFormation == GameCore::MilitaryFormationTypes::CORPS_MILITARY_FORMATION) {
            eUnlockCivic = kPlayer.GetUnits().GetCorpsArmyUnlockCivic(bLand, true);
            eUnlockTech = kPlayer.GetUnits().GetCorpsArmyUnlockTech(bLand, true);
        } else if (eMilitaryFormation == GameCore::MilitaryFormationTypes::ARMY_MILITARY_FORMATION) {
            eUnlockCivic = kPlayer.GetUnits().GetCorpsArmyUnlockCivic(bLand, false);
            eUnlockTech = kPlayer.GetUnits().GetCorpsArmyUnlockTech(bLand, false);
        }
        if (eUnlockCivic != static_cast<GameCore::CivicTypes>(-1) && !kPlayer.GetCulture().HasCivic(eUnlockCivic))
            return false;
        if (eUnlockTech != static_cast<GameCore::TechTypes>(-1) && !kPlayer.GetTechs().HasTech(eUnlockTech))
            return false;

        if (pkUnit != nullptr) {
            if (!pkUnit->IsCombat()) return false;
            if (pkUnit->GetAirSlots() > 0) return false;
            if (pkUnit->GetDomain() == GameCore::DomainTypes::DOMAIN_AIR) return false;

            const auto pkUnitDefinition =
                GameCore::Definitions::GetUnitDefinitions().At(static_cast<uint>(pkUnit->GetType()));
            if (pkUnitDefinition != nullptr) {
                const auto pkXP2Definition = GameCore::Definitions::GetUnit_XP2Definitions().Find(
                    pkUnitDefinition->GetTypeHash());
                if (pkXP2Definition != nullptr) {
                    if (!pkXP2Definition->IsCanFormMilitaryFormation()) return false;
                }
            }

            if (eMilitaryFormation == GameCore::MilitaryFormationTypes::CORPS_MILITARY_FORMATION) {
                if (pkUnit->GetMilitaryFormation() == GameCore::MilitaryFormationTypes::CORPS_MILITARY_FORMATION ||
                    pkUnit->GetMilitaryFormation() == GameCore::MilitaryFormationTypes::ARMY_MILITARY_FORMATION)
                    return false;
            } else if (eMilitaryFormation == GameCore::MilitaryFormationTypes::ARMY_MILITARY_FORMATION) {
                if (pkUnit->GetMilitaryFormation() == GameCore::MilitaryFormationTypes::ARMY_MILITARY_FORMATION)
                    return false;
            }

            const auto* pkDefinition = GameCore::Definitions::GetUnitDefinitions().Find(
                static_cast<uint>(pkUnit->GetType()));
            if (pkDefinition && pkDefinition->IsUseMaxMeleeTrainedStrength()) return false;
            if (!pkUnit->CanMove()) return false;
            if (pkUnit->IsLevied()) return false;
        }
    }
    return true;
}

// Linux XP2 RVA 0x2bf4940
void Instance::ViewUnit(GameCore::PlayerTypes eViewer,
                        const GameCore::Unit::Instance* pkUnit) {
    GameCore::Player::Manager& kPlayers = GameCore::Player::Manager::GetInstance();
    if (!kPlayers.IsValid(eViewer)) return;

    GameCore::Player::Instance& kPlayer = kPlayers.GetPlayer(eViewer);
    const GameCore::UnitTypes eUnit = pkUnit->GetType();
    if (kPlayer.HasEncountered(eUnit)) return;
    kPlayer.SetHasEncountered(eUnit, true);
    GameCore::Game::GetInstance().GetSignals().OnEncounterUnit.Dispatch(eViewer, eUnit);
}

// Linux XP2 RVA 0x2bf49d0
void Instance::ViewUnit(GameCore::PlayerTypes eViewer,
                        const GameCore::Unit::Instance* pkUnit,
                        int iRevealedFromPlotIndex, bool bFirstRevealOfPlotForViewer) {
    ViewUnit(eViewer, pkUnit);

    GameCore::Player::Instance& kViewer = GameCore::Context::Globals::GetPlayer(eViewer);
    if (pkUnit->GetOwner() == eViewer || !kViewer.IsBarbarian()) return;

    const GameCore::Barbarian::ClansManager& kClans =
        GameCore::Barbarian::Manager::Get().GetClansManager();
    if (!kClans.IsActive()) return;

    const auto* pkPlot = GameCore::Context::Globals::GetMap()->GetPlot(iRevealedFromPlotIndex);
    if (!pkPlot) return;
    GameCore::Barbarian::Manager::Edit().EditClansManager().OnViewForeignUnit(pkUnit, pkPlot);
}

// Linux XP2 RVA 0x2bf4a70
void Instance::UnitMoved(const GameCore::Unit::Instance* pkUnit,
                         const GameCore::PlotCoord kPrevLocation) {
    const GameCore::PlotCoord kLocation = pkUnit->GetLocation();
    if (!kLocation.IsValid()) return;

    const auto& kAlive = GameCore::Player::Manager::GetInstance().GetAlive();
    for (const auto* pkPlayer : kAlive) {
        if (pkPlayer->GetID() == pkUnit->GetOwner()) continue;
        if (GameCore::Context::Globals::GetPlayerVisibility(pkPlayer->GetID()).IsVisible(kLocation))
            ViewUnit(pkPlayer->GetID(), pkUnit);

        if (!pkPlayer->IsBarbarian()) continue;
        const GameCore::Barbarian::Manager& kBarbarians = GameCore::Barbarian::Manager::Get();
        if (!kBarbarians.GetClansManager().IsActive()) continue;

        const GameCore::Map::Instance& kMap = *GameCore::Context::Globals::GetMap();
        kMap.IterateNeighbors(pkUnit->GetLocation(), 1,
            [&kBarbarians, &pkUnit](const GameCore::Map::Plot::Instance* pkPlot) {
                if (kBarbarians.IsPlotBarbarianCamp(pkPlot))
                    GameCore::Barbarian::Manager::Edit().EditClansManager().OnForeignUnitMovedNearCamp(
                        pkUnit, pkPlot);
            });
    }
}

// Linux XP2 RVA 0x2bf4c10
void Instance::HealUnit(GameCore::Unit::Instance* pkUnit) {
    if (!pkUnit) return;

    const GameCore::Player::Instance& kUnitOwner =
        GameCore::Context::Globals::GetPlayer(pkUnit->GetOwner());
    GameCore::TerritoryTypes eTerritory = GameCore::Rules::Movement::Get().GetDiplomaticTerritory(
        pkUnit->GetOwner(), pkUnit->GetPlot());

    if (!pkUnit->IsEligibleToHeal()) return;
    if (pkUnit->IsDelayedDeath()) return;
    if (!pkUnit->GetPlot()) return;

    bool bCanHeal = true;
    GameCore::Definition::UnitReference pUnitInfo = pkUnit->GetDefinition();
    static_cast<void>(pUnitInfo);
    const auto* pkResource =
        pkUnit->GetDefinition()->GetStrategicResourceReference();
    if (pkResource) {
        GameCore::ResourceTypes strategicType =
            static_cast<GameCore::ResourceTypes>(pkResource->GetCollectionIndex());
        const GameCore::Player::Resources& kPlayerResources = kUnitOwner.GetResources();
        if (!GameCore::Map::Resource::Manager::CanAccessResourceForUnitHealing(kUnitOwner, strategicType)) {
            bCanHeal = kPlayerResources.GetResourceAmount(
                strategicType, static_cast<GameCore::ResourceOwnershipTypes>(0), true) > 0;
        }
    }

    if (eTerritory == static_cast<GameCore::TerritoryTypes>(3) &&
        kUnitOwner.GetUnits().IsNoForeignHeal())
        bCanHeal = false;
    else if (eTerritory == static_cast<GameCore::TerritoryTypes>(2) &&
        kUnitOwner.GetUnits().IsNoNeutralHeal())
        bCanHeal = false;
    if (!bCanHeal) return;

    int iHealRate = 0;
    if (pkUnit->GetDomain() == static_cast<GameCore::DomainTypes>(0)) {
        if (eTerritory == static_cast<GameCore::TerritoryTypes>(1)) {
            iHealRate = GameCore::Context::Globals::GetParameters()->COMBAT_HEAL_NAVAL_FRIENDLY() +
                pkUnit->GetHealthModifiers().GetExtraFriendlyHeal();
        } else if (eTerritory == static_cast<GameCore::TerritoryTypes>(3)) {
            iHealRate = GameCore::Context::Globals::GetParameters()->COMBAT_HEAL_NAVAL_ENEMY() +
                pkUnit->GetHealthModifiers().GetExtraEnemyHeal();
        } else if (eTerritory == static_cast<GameCore::TerritoryTypes>(2)) {
            iHealRate = GameCore::Context::Globals::GetParameters()->COMBAT_HEAL_NAVAL_NEUTRAL() +
                pkUnit->GetHealthModifiers().GetExtraNeutralHeal();
        }
    } else {
        const auto* pPlot = pkUnit->GetPlot();
        if (!pPlot) return;

        if (pkUnit->GetReligion().GetReligiousStrength() > 0) {
            int iDistrictHealRate = kUnitOwner.GetDistricts().GetReligionHealRate(pPlot);
            int iImprovementHealRate = 0;
            if (pPlot->GetOwner() == pkUnit->GetOwner() &&
                pPlot->GetImprovementType() != static_cast<GameCore::ImprovementTypes>(-1) &&
                !pPlot->IsImprovementPillaged()) {
                const auto* const pImprovementInfo = GameCore::Definitions::GetImprovementDefinitions().At(
                    static_cast<uint>(pPlot->GetImprovementType()));
                if (pImprovementInfo && pImprovementInfo->GetReligiousUnitHealRate() > 0)
                    iImprovementHealRate = pImprovementInfo->GetReligiousUnitHealRate();
            }
            iHealRate = iDistrictHealRate > iImprovementHealRate ? iDistrictHealRate : iImprovementHealRate;

            if (eTerritory == static_cast<GameCore::TerritoryTypes>(1)) {
                iHealRate += pkUnit->GetHealthReligionModifiers().GetExtraFriendlyHealReligion();
            } else if (eTerritory == static_cast<GameCore::TerritoryTypes>(3)) {
                iHealRate += pkUnit->GetHealthReligionModifiers().GetExtraEnemyHealReligion();
            } else if (eTerritory == static_cast<GameCore::TerritoryTypes>(2)) {
                iHealRate += pkUnit->GetHealthReligionModifiers().GetExtraNeutralHealReligion();
            }

            if (pPlot->GetOwner() == pkUnit->GetOwner()) {
                const auto* pkCity = GameCore::Context::Globals::GetMap()->GetCityPlots()
                                         .GetPurchasedByCity(pPlot->GetLocation());
                if (pkCity) iHealRate += pkCity->GetReligion().GetExtraReligiousHeal();
            }
        } else {
            if (eTerritory == static_cast<GameCore::TerritoryTypes>(1)) {
                const auto* plot = pkUnit->GetPlot();
                iHealRate = plot->IsCity()
                    ? GameCore::Context::Globals::GetParameters()->COMBAT_HEAL_CITY_GARRISON()
                    : GameCore::Context::Globals::GetParameters()->COMBAT_HEAL_LAND_FRIENDLY();
                iHealRate += pkUnit->GetHealthModifiers().GetExtraFriendlyHeal();
            } else if (eTerritory == static_cast<GameCore::TerritoryTypes>(3)) {
                if (!pkUnit->IsEmbarked()) {
                    iHealRate = GameCore::Context::Globals::GetParameters()->COMBAT_HEAL_LAND_ENEMY() +
                        pkUnit->GetHealthModifiers().GetExtraEnemyHeal();
                }
            } else if (eTerritory == static_cast<GameCore::TerritoryTypes>(2)) {
                if (!pkUnit->IsEmbarked()) {
                    iHealRate = GameCore::Context::Globals::GetParameters()->COMBAT_HEAL_LAND_NEUTRAL() +
                        pkUnit->GetHealthModifiers().GetExtraNeutralHeal();
                }
            }

            if (pPlot->GetOwner() == pkUnit->GetOwner()) {
                const auto* pkCity = GameCore::Context::Globals::GetMap()->GetCityPlots()
                                         .GetPurchasedByCity(pPlot->GetLocation());
                if (pkCity) {
                    const auto& kGovernorManager = GameCore::Player::Governors::Get(
                        GameCore::Context::Globals::GetPlayer(pkCity->GetOwner()));
                    const auto* pkGovernor = kGovernorManager.GetAssignedGovernor(pkCity);
                    if (pkGovernor && pkGovernor->IsEstablished())
                        iHealRate += pkGovernor->GetExtraHeal();
                }
            }
        }
    }

    if (iHealRate <= 0) return;
    int preHealDamage = pkUnit->GetDamage();
    pkUnit->ChangeDamage(-iHealRate);
    int postHealDamage = pkUnit->GetDamage();
    int damageHealed = preHealDamage - postHealDamage;
    GameCore::Context::Globals::GetGame()->GetSignals().UnitHealed.Dispatch(
        pkUnit, iHealRate, damageHealed);
}

// Linux XP2 RVA 0x2bf50f0
GameCore::UnitTypes Instance::GetUpgradeUnitTypeForGoodyHut(
    const GameCore::Unit::Instance* pkUnit) {
    if (!pkUnit || pkUnit->GetCombat(false) <= 0 || pkUnit->IsBarbarian())
        return static_cast<GameCore::UnitTypes>(-1);

    const auto* pkUnitDefinition = pkUnit->GetDefinition();
    if (pkUnitDefinition) {
        for (const GameCore::Definition::UnitUpgrade* it :
             pkUnitDefinition->GetUpgradeUnitCollection()) {
            const GameCore::Definition::UnitReference& pkUpgradeUnit =
                it->GetUpgradeUnitReference();
            GameCore::UnitTypes eUpgradeUnit =
                static_cast<GameCore::UnitTypes>(pkUpgradeUnit->GetCollectionIndex());

            const GameCore::Player::Instance* pkPlayer =
                &GameCore::Context::Globals::GetPlayer(pkUnit->GetOwner());
            const auto* pkCurrentPlayerEra = GameCore::Definitions::GetEraDefinitions().At(
                static_cast<uint>(pkPlayer->GetEra()));
            const auto* pkUpgradeDefinition =
                GameCore::Definitions::GetUnitDefinitions().At(static_cast<uint>(eUpgradeUnit));
            const auto& kEras = GameCore::Definitions::GetEraDefinitions();
            int iUpgradeUnitEra = 0;

            if (const auto* pkTechnologyReference =
                    pkUpgradeDefinition->GetPrereqTechReference()) {
                const auto& pkRequiredTech = *pkTechnologyReference;
                const GameCore::TechTypes eTech =
                    static_cast<GameCore::TechTypes>(pkRequiredTech.GetCollectionIndex());
                const auto* prereqTech = GameCore::Definitions::GetTechnologyDefinitions().At(
                    static_cast<uint>(eTech));
                const uint eraHash = GameCore::Utilities::MakeHash(prereqTech->GetEraType());
                const auto* pkEra = kEras.Find(eraHash);
                const int iChronologyIndex = pkEra->GetChronologyIndex();
                iUpgradeUnitEra = iChronologyIndex;
            }
            if (const auto* pkCivicReference =
                    pkUpgradeDefinition->GetPrereqCivicReference()) {
                const auto& pkRequiredCivic = *pkCivicReference;
                const GameCore::CivicTypes eCivic =
                    static_cast<GameCore::CivicTypes>(pkRequiredCivic.GetCollectionIndex());
                const auto* prereqCivic = GameCore::Definitions::GetCivicDefinitions().At(
                    static_cast<uint>(eCivic));
                const uint eraHash = GameCore::Utilities::MakeHash(prereqCivic->GetEraType());
                const auto* pkEra = kEras.Find(eraHash);
                const int iChronologyIndex = pkEra->GetChronologyIndex();
                iUpgradeUnitEra = iChronologyIndex;
            }

            if (eUpgradeUnit != static_cast<GameCore::UnitTypes>(-1)) {
                iUpgradeUnitEra -= pkCurrentPlayerEra->GetChronologyIndex();
                if (iUpgradeUnitEra < 2) return eUpgradeUnit;
            }
        }
        return static_cast<GameCore::UnitTypes>(-1);
    }
    return static_cast<GameCore::UnitTypes>(-1);
}

// Linux XP2 RVA 0x2bf52d0
bool Instance::CanUpgradeUnitWithGoodyHut(const GameCore::Unit::Instance* pkUnit) {
    return GetUpgradeUnitTypeForGoodyHut(pkUnit) != static_cast<GameCore::UnitTypes>(-1);
}

// Linux XP2 RVA 0x2bf3fe0
Instance::Instance() : m_uiLastReadVersion(0) {}

} // namespace GameCore::Rules::Units

// Linux XP2 RVA 0x2bf4020
void GameCore::Rules::Units::Instance::Write(::Serialization::OStream &) {}

// Linux XP2 RVA 0x2bf4040
void GameCore::Rules::Units::Instance::InitializePostLoad() {
}
