#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementBuild.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorLifetime.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Boost_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Boost.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BoostName.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidResource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernmentTier.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Reconstruction/inc/GameCore/Rules/Units/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Units.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Reconstruction/inc/GameCore/Rules/Districts/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementSet.h"
#include "Reconstruction/inc/GameEffects/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_RequirementSystem.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Reconstruction/src/Platform/Memory.hpp"

#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GameSpeed.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "CivTech/Libs/Telemetry/src/Telemetry.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Boost.parts/Boost.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementDefense.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidResource.parts/Improvement_ValidResource.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy.parts/Policy.inl"
#include "Reconstruction/src/GameCore/Definition/TechGoalPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/Resource.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/ResourceDistrictValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/TechnologyCosts.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/TechnologyReferences.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/Technology.inl"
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
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/ReligionData.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/ReligionCondemnFavor.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Signals.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/ImprovementInitializationParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.parts/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstanceIsPlot.inl"
#include "Reconstruction/src/GameCore/Map/PlotIndex.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstancePlotXY.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.parts/Instance.inl"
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
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/Culture.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/DiplomacyPlayerAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/Diplomacy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/GrievanceDecay.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/Districts.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/Religion.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.parts/EmergencyReference.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_RequirementLibrary.inl"
#include "Reconstruction/src/MSVC2012.inl"
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValueLoad.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValueShrinkToFit.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate2.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_BlockAllocator.parts/BlockAllocator.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/BufferVector.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/ConstHashTableForwardIterator.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashMap.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.parts/Member.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.parts/Results.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Map.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Boost.parts/Boost.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BoostName.parts/BoostName.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/Building.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/Civic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/District.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.parts/Era.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GameSpeed.parts/GameSpeed.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government.parts/Government.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernmentTier.parts/GovernmentTier.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/Improvement.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidResource.parts/Improvement_ValidResource.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy.parts/Policy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/Resource.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/Technology.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.auto.inl"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.parts/CivicNode.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.parts/GreatWork.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/ReligionData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Techs.parts/TechNode.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Techs.parts/Techs.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/ImprovementInitializationParameters.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.inl"
#include "Reconstruction/auto/GameCore/Map/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributes.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictUnlockCivic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictUnlockTech.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/Districts.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/FeatureUnlock.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/GreatWorkObjectTourismModifier.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/PolicyFavor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/ReligionBuildingYieldModifier.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/TourismIntoFavor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.parts/Treasury.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.parts/Units.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Units_Shared.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitReplace.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.parts/Vertex.auto.inl"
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
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementSet.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_MetaDataProvider.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_RequirementSystem.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TextProvider.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.auto.inl"
#include "Reconstruction/auto/GameCore/Types/Functions.inl"

#include <algorithm>
#include <cstring>
#include <tuple>

namespace Telemetry {
std::uint64_t GetSessionHash();
void PublishEvent(TagData&);
}

namespace GameCore::Boost {

// Linux XP2 RVA 0x283ea40
Manager& Manager::Edit() {
    return *static_cast<Manager*>(Game::GetInstance().EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x283ea60
void Manager::RegisterComponent(const char* pszComponentID, Game::CreateComponentFunc kFunc) {
    ms_uiComponentIndex = Game::GetInstance().RegisterComponent(pszComponentID, kFunc);
    ms_uiComponentID = Utilities::MakeHash(pszComponentID);
}

// Linux XP2 RVA 0x283eae0
Manager* Manager::CreateComponent() {
    return new (Platform::GetMemBlockType(),
        C6_SRC_XP2_COMMON("Boost_Manager.cpp"),
        73, 51, 0) Manager();
}

// Linux XP2 RVA 0x283eb90
void Manager::Initialize(Game::IInstance* pkParent) {
    if (!pkParent) return;
    m_pkParent = pkParent;

    Context::Globals::GetLogging()->SetLogFileName(0x9845bb05u, L"Game_Boosts.csv", 0,
                            "Game Turn, Player, Boosted System, Progress");
    Context::Globals::GetLogging()->SetTypeEnabled(0x9845bb05u, true);

    const auto& kBoostDefinitions = Definitions::GetBoostDefinitions();
    m_handles.reserve(2 * kBoostDefinitions.GetCount());
    auto& signals = EditParent().GetSignals();
    // Linux XP2 RVA 0x28417f0
    const auto add = [this](Message::Handle handle) {
        m_handles.push_back(std::move(handle));
    };

    for (const auto& boost : kBoostDefinitions) {
        if (!boost->GetBoostReference()) continue;
        const auto trigger = static_cast<TriggerType>(boost->GetBoostReference()->GetBoostValue());
        switch (trigger) {
        case TriggerType::BOOST_TRIGGER_REQUIERMENTSET: {
            auto* gameEffects = EditParent().GetGameEffects();
            auto& requirementSystem = gameEffects->GetRequirementSystem();
            const auto& players = Context::Globals::GetPlayerManager().EditAliveMajors();
            for (const auto& player : players) {
                const char* szRequirementSet = boost->GetRequirementSetId();
                if (!szRequirementSet || !*szRequirementSet) continue;
                auto requirement = requirementSystem.GetRequirementSet(
                    GameEffects::MakeObject(player), GameEffects::MakeObject(player), szRequirementSet);
                if (requirement) {
                    auto handle = requirement->GetOnStateChanged().Subscribe(
                        // Linux XP2 RVA 0x28452b0
                        [this, boost, requirement, player](
                            const GameEffects::IRequirementSet*, GameEffects::RequirementState,
                            GameEffects::RequirementState state) {
                            if (state == GameEffects::RequirementState::Met ||
                                state == GameEffects::RequirementState::AlwaysMet) {
                                TriggerBoost(boost, player);
                                RemoveRequirement(requirement);
                            }
                        });
                    m_RequirementSets.emplace_back(std::move(handle), std::move(requirement));
                }
            }
            break;
        }
        case TriggerType::BOOST_TRIGGER_AIRBASE_FOREIGN_CONTINENT:
            add(signals.OnImprovementConstructed.Subscribe(
                // Linux XP2 RVA 0x28453d0
                [boost, this](Map::Plot::Instance* plot,
                              const ImprovementInitializationParameters&) {
                    CheckAirbaseForeignContinent(plot, boost);
                }));
            add(signals.OnDistrictConstructed.Subscribe(
                // Linux XP2 RVA 0x28454c0
                [boost, this](const District::Instance* district, bool) {
                    CheckAirbaseForeignContinent(district->GetPlot(), boost);
                }));
            break;
        case TriggerType::BOOST_TRIGGER_ARTIFACT_EXTRACTED:
            add(signals.OnArtifactExtracted.Subscribe(
                // Linux XP2 RVA 0x28455c0
                [boost, this](Unit::Instance* unit, Map::Plot::Instance*, GreatWorkTypes) {
                    OnArtifactExtracted(unit, boost);
                }));
            break;
        case TriggerType::BOOST_TRIGGER_CITY_POPULATION:
            add(signals.OnCityPopulationChanged.Subscribe(
                // Linux XP2 RVA 0x28456b0
                [boost, this](const City::Instance* city, int change) {
                    OnCityPopulationChanged(city, change, boost);
                }));
            break;
        case TriggerType::BOOST_TRIGGER_CLEAR_CAMP:
            add(signals.OnImprovementDestroyedByUnit.Subscribe(
                // Linux XP2 RVA 0x28457a0
                [boost, this](ImprovementTypes camp, const Unit::Instance* unit) {
                    OnCampDestroyed(camp, unit, boost);
                }));
            break;
        case TriggerType::BOOST_TRIGGER_CONQUER_CITY:
            add(signals.OnCityConquered.Subscribe(
                // Linux XP2 RVA 0x2845890
                [boost, this](PlayerTypes, const City::Instance* city) {
                    TriggerFromPlayer(city->GetOwner(), boost);
                }));
            break;
        case TriggerType::BOOST_TRIGGER_CONSTRUCT_BUILDING:
            add(signals.OnBuildingConstructed.Subscribe(
                // Linux XP2 RVA 0x2845990
                [boost, this](const City::Instance* city, BuildingTypes building, int, bool) {
                    OnBuildingConstructed(city, building, boost);
                }));
            break;
        case TriggerType::BOOST_TRIGGER_CREATED_NATIONAL_PARK:
            add(signals.OnNationalParkConstructed.Subscribe(
                // Linux XP2 RVA 0x2845aa0
                [boost, this](PlayerTypes player, PlotCoord) {
                    TriggerFromPlayer(player, boost);
                }));
            break;
        case TriggerType::BOOST_TRIGGER_CREATE_PANTHEON:
            add(signals.OnPantheonFounded.Subscribe(
                // Linux XP2 RVA 0x2845b90
                [boost, this](PlayerTypes player, BeliefTypes) {
                    TriggerFromPlayer(player, boost);
                }));
            break;
        case TriggerType::BOOST_TRIGGER_CULTURVATE_CIVIC:
            add(signals.OnCivicCulturevated.Subscribe(
                // Linux XP2 RVA 0x2845c80
                [boost, this](Player::Instance* player, CivicTypes civic) {
                    OnCulturvatedCivic(player->GetID(), civic, boost);
                }));
            break;
        case TriggerType::BOOST_TRIGGER_DISCOVER_CONTINENT:
            add(signals.OnFindNewContinent.Subscribe(
                // Linux XP2 RVA 0x2845d90
                [boost, this](PlayerTypes player, ContinentTypes continent) {
                    OnContinentDiscovered(player, continent, boost);
                }));
            break;
        case TriggerType::BOOST_TRIGGER_DOW_CASUS_BELLI:
            add(signals.OnWarDeclared.Subscribe(
                // Linux XP2 RVA 0x2845e80
                [boost, this](const Player::Instance* initiator, const Player::Instance* target,
                              WarTypes war, bool accepted) {
                    OnDOW(initiator, target, war, boost);
                }));
            break;
        case TriggerType::BOOST_TRIGGER_EMPIRE_POPULATION:
            add(signals.OnCityPopulationChanged.Subscribe(
                // Linux XP2 RVA 0x2845f70
                [boost, this](const City::Instance* city, int change) {
                    OnCityPopulationChanged(city, change, boost);
                }));
            break;
        case TriggerType::BOOST_TRIGGER_ENCOUNTER_UNIT:
            add(signals.OnEncounterUnit.Subscribe(
                // Linux XP2 RVA 0x2846060
                [boost, this](PlayerTypes player, UnitTypes unit) {
                    OnEncounterUnit(player, unit, boost);
                }));
            break;
        case TriggerType::BOOST_TRIGGER_FIND_NATURAL_WONDER:
            add(signals.OnFindWonder.Subscribe(
                // Linux XP2 RVA 0x2846170
                [boost, this](PlayerTypes player, FeatureTypes, PlotCoord) {
                    TriggerFromPlayer(player, boost);
                }));
            break;
        case TriggerType::BOOST_TRIGGER_FOUND_RELIGION:
            add(signals.OnReligionFounded.Subscribe(
                // Linux XP2 RVA 0x2846260
                [boost, this](PlayerTypes player, ReligionTypes) {
                    TriggerFromPlayer(player, boost);
                }));
            break;
        case TriggerType::BOOST_TRIGGER_HAVE_AN_ALLIANCE:
            add(signals.OnAllianceDeclared.Subscribe(
                // Linux XP2 RVA 0x2846350
                [boost, this](const Player::Instance* first, const Player::Instance* second,
                              uint) {
                    OnAllianceDeclared(first, second, boost);
                }));
            break;
        case TriggerType::BOOST_TRIGGER_HAVE_BUILDING_MOUNTAIN:
            add(signals.OnBuildingConstructed.Subscribe(
                // Linux XP2 RVA 0x2846440
                [boost, this](const City::Instance* city, BuildingTypes building, int, bool) {
                    CheckBuildingMountain(city, building, boost);
                }));
            break;
        case TriggerType::BOOST_TRIGGER_HAVE_RESEARCH_AGREEMENT:
            add(signals.OnResearchAgreementEnded.Subscribe(
                // Linux XP2 RVA 0x2846530
                [boost, this](const Player::Instance* first, const Player::Instance* second) {
                    OnResearchAgreement(first, second, boost);
                }));
            break;
        case TriggerType::BOOST_TRIGGER_DISTRICT_APPEAL_LEVEL_MINIMUM_X:
            add(signals.OnDistrictConstructed.Subscribe(
                // Linux XP2 RVA 0x2846620
                [boost, this](const District::Instance* district, bool) {
                    CheckDistrictMinAppeal(district, boost);
                }));
            break;
        case TriggerType::BOOST_TRIGGER_HAVE_POLICY_TYPE:
            add(signals.OnPolicyEnacted.Subscribe(
                // Linux XP2 RVA 0x2846710
                [boost, this](Player::Instance* player, PolicyTypes policy) {
                    OnPolicyEnacted(player, policy, boost);
                }));
            break;
        case TriggerType::BOOST_TRIGGER_HAVE_WONDER_PAST_X_ERA:
            add(signals.OnBuildingConstructed.Subscribe(
                // Linux XP2 RVA 0x2846800
                [boost, this](const City::Instance* city, BuildingTypes building, int, bool) {
                    CheckWonderPastEra(city, building, boost);
                }));
            break;
        case TriggerType::BOOST_TRIGGER_HAVE_X_ARMIES:
            add(signals.OnUnitCreated.Subscribe(
                // Linux XP2 RVA 0x28468f0
                [boost, this](const Unit::Instance* unit, const City::Instance*) {
                    CheckNumArmies(unit, boost);
                }));
            add(signals.OnUnitArmyFormed.Subscribe(
                // Linux XP2 RVA 0x28469e0
                [boost, this](const Unit::Instance* unit) {
                    CheckNumArmies(unit, boost);
                }));
            break;
        case TriggerType::BOOST_TRIGGER_HAVE_X_BUILDINGS:
            add(signals.OnBuildingConstructed.Subscribe(
                // Linux XP2 RVA 0x2846ad0
                [boost, this](const City::Instance* city, BuildingTypes building, int, bool) {
                    CheckNumBuildings(city, building, boost);
                }));
            break;
        case TriggerType::BOOST_TRIGGER_HAVE_X_CITIES_FOLLOWING_YOUR_RELIGION:
            add(signals.OnCityChangesReligion.Subscribe(
                // Linux XP2 RVA 0x2846bc0
                [boost, this](City::Instance*, ReligionTypes, ReligionTypes religion) {
                    CheckNumCitiesFollowingYourReligion(religion, boost);
                }));
            break;
        case TriggerType::BOOST_TRIGGER_HAVE_X_CORPS:
            add(signals.OnUnitCreated.Subscribe(
                // Linux XP2 RVA 0x2846cb0
                [boost, this](const Unit::Instance* unit, const City::Instance*) {
                    CheckNumCorps(unit, boost);
                }));
            add(signals.OnUnitCorpsFormed.Subscribe(
                // Linux XP2 RVA 0x2846da0
                [boost, this](const Unit::Instance* unit) {
                    CheckNumCorps(unit, boost);
                }));
            break;
        case TriggerType::BOOST_TRIGGER_HAVE_X_DISTRICTS:
            add(signals.OnDistrictConstructed.Subscribe(
                // Linux XP2 RVA 0x2846e90
                [boost, this](const District::Instance* district, bool) {
                    CheckNumDistricts(district, boost);
                }));
            break;
        case TriggerType::BOOST_TRIGGER_HAVE_X_GOLD_HAVE_X_UNIT:
            add(signals.OnUnitCreated.Subscribe(
                // Linux XP2 RVA 0x2846f80
                [boost, this](const Unit::Instance* unit, const City::Instance*) {
                    CheckGoldAndUnit(unit->GetOwner(), boost);
                }));
            add(signals.OnPlayerTreasuryChanged.Subscribe(
                // Linux XP2 RVA 0x2847080
                [boost, this](PlayerTypes player, int) {
                    CheckGoldAndUnit(player, boost);
                }));
            break;
        case TriggerType::BOOST_TRIGGER_HAVE_X_IMPROVEMENTS:
            add(signals.OnImprovementConstructed.Subscribe(
                // Linux XP2 RVA 0x2847170
                [boost, this](Map::Plot::Instance* plot,
                              const ImprovementInitializationParameters& parameters) {
                    OnImprovementConstructed(plot, parameters.m_eType, boost);
                }));
            add(signals.OnPlotPurchased.Subscribe(
                // Linux XP2 RVA 0x2847260
                [boost, this](const Player::Instance&, City::Instance*, Map::Plot::Instance* plot) {
                    OnImprovementConstructed(plot, plot->GetImprovementType(), boost);
                }));
            add(signals.OnImprovementRepaired.Subscribe(
                // Linux XP2 RVA 0x2847370
                [boost, this](Map::Plot::Instance* plot, ImprovementTypes improvement) {
                    OnImprovementConstructed(plot, improvement, boost);
                }));
            break;
        case TriggerType::BOOST_TRIGGER_HAVE_X_GREAT_PEOPLE:
            add(signals.OnGreatPersonCreated.Subscribe(
                // Linux XP2 RVA 0x2847460
                [boost, this](Unit::Instance* unit, GreatPersonIndividualTypes,
                              YieldTypes, int) {
                    CheckGreatPersonCount(unit, boost);
                }));
            break;
        case TriggerType::BOOST_TRIGGER_HAVE_X_LAND_UNITS:
            add(signals.OnUnitCreated.Subscribe(
                // Linux XP2 RVA 0x2847550
                [boost, this](const Unit::Instance* unit, const City::Instance*) {
                    CheckNumLandUnits(unit, boost);
                }));
            break;
        case TriggerType::BOOST_TRIGGER_HAVE_X_POLICY_SLOTS:
            add(signals.OnGovernmentEnacted.Subscribe(
                // Linux XP2 RVA 0x2847640
                [boost, this](Player::Instance* player, GovernmentTypes) {
                    CheckNumPolicies(player, boost);
                }));
            add(signals.OnPolicyEnacted.Subscribe(
                // Linux XP2 RVA 0x2847730
                [boost, this](Player::Instance* player, PolicyTypes) {
                    CheckNumPolicies(player, boost);
                }));
            break;
        case TriggerType::BOOST_TRIGGER_HAVE_X_THEMED_BUILDINGS:
            add(signals.OnBuildingThemed.Subscribe(
                // Linux XP2 RVA 0x2847820
                [boost, this](const City::Instance* city, BuildingTypes building) {
                    CheckNumThemedBuildings(city, building, boost);
                }));
            break;
        case TriggerType::BOOST_TRIGGER_HAVE_X_UNIQUE_SPECIALTY_DISTRICTS:
            add(signals.OnDistrictConstructed.Subscribe(
                // Linux XP2 RVA 0x2847910
                [boost, this](const District::Instance* district, bool) {
                    CheckUniqueSpecialtyDistricts(district->GetOwner(), boost);
                }));
            break;
        case TriggerType::BOOST_TRIGGER_HAVE_X_WONDERS:
            add(signals.OnBuildingConstructed.Subscribe(
                // Linux XP2 RVA 0x2847a10
                [boost, this](const City::Instance* city, BuildingTypes building, int, bool) {
                    CheckNumWonders(city, building, boost);
                }));
            break;
        case TriggerType::BOOST_TRIGGER_IMPROVE_SPECIFIC_RESOURCE:
            add(signals.OnImprovementConstructed.Subscribe(
                // Linux XP2 RVA 0x2847b00
                [boost, this](Map::Plot::Instance* plot,
                              const ImprovementInitializationParameters& parameters) {
                    OnImprovementConstructed(plot, parameters.m_eType, boost);
                }));
            add(signals.OnPlayerResourcesPlotVisibilityChanged.Subscribe(
                // Linux XP2 RVA 0x2847bf0
                [boost, this](Player::Instance* player, ResourceTypes resource,
                              const Map::Plot::Instance* plot) {
                    PlayerResourceCheck(player, resource, plot, boost);
                }));
            break;
        case TriggerType::BOOST_TRIGGER_KILL_SPECIFIC_UNIT:
            add(signals.OnCombatOccurred.Subscribe(
                // Linux XP2 RVA 0x2847ce0
                [boost, this](const Combat::Results& results) {
                    CheckKillSpecificUnit(results, boost);
                }));
            break;
        case TriggerType::BOOST_TRIGGER_KILL_WITH:
            add(signals.OnCombatOccurred.Subscribe(
                // Linux XP2 RVA 0x2847dd0
                [boost, this](const Combat::Results& results) {
                    CheckKillWith(results, boost);
                }));
            break;
        case TriggerType::BOOST_TRIGGER_LAND_UNIT_LEVEL:
            add(signals.OnUnitPromotionEarned.Subscribe(
                // Linux XP2 RVA 0x2847ec0
                [boost, this](const Unit::Instance* unit, UnitPromotionTypes promotion) {
                    CheckUnitLevel(unit, promotion, boost);
                }));
            break;
        case TriggerType::BOOST_TRIGGER_MAINTAIN_X_TRADE_ROUTES:
            add(signals.OnTradeRouteStarted.Subscribe(
                // Linux XP2 RVA 0x2847fb0
                [boost, this](const Player::CityID& origin, const Player::CityID& destination) {
                    CheckNumTradeRoutes(origin, destination, boost);
                }));
            break;
        case TriggerType::BOOST_TRIGGER_MEET_CIV:
            add(signals.OnPlayersMet.Subscribe(
                // Linux XP2 RVA 0x28480a0
                [boost, this](Player::Instance* first, Player::Instance* second) {
                    OnCivsMet(first, second, boost);
                }));
            break;
        case TriggerType::BOOST_TRIGGER_MEET_X_CITY_STATES:
            add(signals.OnPlayersMet.Subscribe(
                // Linux XP2 RVA 0x2848190
                [boost, this](Player::Instance* first, Player::Instance* second) {
                    CheckNumCityStatesMet(first, second, boost);
                }));
            break;
        case TriggerType::BOOST_TRIGGER_MEET_X_PERCENT_CIVS_HAVE_DISTRICT:
            add(signals.OnPlayersMet.Subscribe(
                // Linux XP2 RVA 0x2848280
                [boost, this](Player::Instance* first, Player::Instance* second) {
                    CheckPercentCivsMetAndDistrict(first, second, boost);
                }));
            add(signals.OnDistrictConstructed.Subscribe(
                // Linux XP2 RVA 0x2848370
                [boost, this](const District::Instance* district, bool) {
                    CheckPercentCivsMetAndDistrict(
                        &Context::Globals::GetPlayer(district->GetOwner()), nullptr, boost);
                }));
            break;
        case TriggerType::BOOST_TRIGGER_NAVAL_UNIT_LEVEL:
            add(signals.OnUnitPromotionEarned.Subscribe(
                // Linux XP2 RVA 0x2848480
                [boost, this](const Unit::Instance* unit, UnitPromotionTypes promotion) {
                    CheckUnitLevel(unit, promotion, boost);
                }));
            break;
        case TriggerType::BOOST_TRIGGER_NONE_LATE_GAME_CRITICAL_TECH:
            break;
        case TriggerType::BOOST_TRIGGER_NUM_CITIES:
            add(signals.OnDistrictConstructed.Subscribe(
                // Linux XP2 RVA 0x2848570
                [boost, this](const District::Instance* district, bool) {
                    CheckNumCities(district, boost);
                }));
            break;
        case TriggerType::BOOST_TRIGGER_NUM_BARBS_KILLED:
            add(signals.OnCombatOccurred.Subscribe(
                // Linux XP2 RVA 0x2848660
                [boost, this](const Combat::Results& results) {
                    CheckNumBarbKills(results, boost);
                }));
            break;
        case TriggerType::BOOST_TRIGGER_NUM_IMPROVED_TILES:
            add(signals.OnImprovementConstructed.Subscribe(
                // Linux XP2 RVA 0x2848750
                [boost, this](Map::Plot::Instance* plot,
                              const ImprovementInitializationParameters& parameters) {
                    CheckNumImprovements(plot, parameters.m_eType, boost);
                }));
            break;
        case TriggerType::BOOST_TRIGGER_OWN_TWO_UNIT_TYPES:
            add(signals.OnUnitCreated.Subscribe(
                // Linux XP2 RVA 0x2848840
                [boost, this](const Unit::Instance* unit, const City::Instance*) {
                    CheckForTwoUnitTypes(unit, boost);
                }));
            break;
        case TriggerType::BOOST_TRIGGER_OWN_X_UNITS_OF_TYPE:
            add(signals.OnUnitCreated.Subscribe(
                // Linux XP2 RVA 0x2848930
                [boost, this](const Unit::Instance* unit, const City::Instance*) {
                    OnUnitCreated(unit, boost);
                }));
            break;
        case TriggerType::BOOST_TRIGGER_PILLAGE:
            add(signals.OnPillage.Subscribe(
                // Linux XP2 RVA 0x2848a20
                [boost, this](const Unit::Instance* unit, ImprovementTypes,
                              BuildingTypes, DistrictTypes, int) {
                    TriggerFromUnit(unit, boost);
                }));
            break;
        case TriggerType::BOOST_TRIGGER_RECEIVE_DOW:
            add(signals.OnWarDeclared.Subscribe(
                // Linux XP2 RVA 0x2848b10
                [boost, this](const Player::Instance* initiator, const Player::Instance* target,
                              WarTypes war, bool accepted) {
                    OnDOW(initiator, target, war, boost);
                }));
            break;
        case TriggerType::BOOST_TRIGGER_REPAIR:
            add(signals.OnImprovementRepaired.Subscribe(
                // Linux XP2 RVA 0x2848c00
                [boost, this](Map::Plot::Instance* plot, ImprovementTypes) {
                    TriggerFromPlot(plot, boost);
                }));
            break;
        case TriggerType::BOOST_TRIGGER_RESEARCH_TECH:
            add(signals.OnTechnologyResearched.Subscribe(
                // Linux XP2 RVA 0x2848cf0
                [boost, this](Player::Instance* player, TechTypes tech) {
                    OnResearchedTech(player->GetID(), tech, boost);
                }));
            break;
        case TriggerType::BOOST_TRIGGER_SETTLE_COAST:
            add(signals.OnCityBuilt.Subscribe(
                // Linux XP2 RVA 0x2848e00
                [boost, this](const City::Instance* city, bool copied) {
                    CheckCoastalCity(city, copied, boost);
                }));
            break;
        case TriggerType::BOOST_TRIGGER_SUZERAIN_X_CITY_STATES:
            add(signals.OnPlayerGaveInfluenceToken.Subscribe(
                // Linux XP2 RVA 0x2848ef0
                [boost, this](Player::Instance* sender, Player::Instance*, int,
                              PlayerTypes, bool) {
                    CheckNumCityStatesSuzerain(sender, boost);
                }));
            break;
        case TriggerType::BOOST_TRIGGER_TRAIN_UNIT:
            add(signals.OnUnitCreated.Subscribe(
                // Linux XP2 RVA 0x2848fe0
                [boost, this](const Unit::Instance* unit, const City::Instance*) {
                    OnUnitCreated(unit, boost);
                }));
            break;
        case TriggerType::BOOST_TRIGGER_HAVE_MAJORITY_RELIGION:
            add(signals.OnCityChangesReligion.Subscribe(
                // Linux XP2 RVA 0x28490d0
                [boost, this](City::Instance* city, ReligionTypes, ReligionTypes religion) {
                    OnHaveMajorityReligion(city, religion, boost);
                }));
            break;
        case TriggerType::BOOST_TRIGGER_GOLD_PROFIT:
            add(signals.OnPlayerTreasuryChanged.Subscribe(
                // Linux XP2 RVA 0x28491c0
                [boost, this](PlayerTypes player, int) {
                    CheckGoldProfit(player, boost);
                }));
            break;
        case TriggerType::BOOST_TRIGGER_TURN_NUMBER:
            add(signals.OnPlayerTurnStarted.Subscribe(
                // Linux XP2 RVA 0x28492b0
                [boost, this](const Player::Instance* player) {
                    CheckTurnNumber(player, boost);
                }));
            break;
        case TriggerType::BOOST_TRIGGER_REVEAL_X_OF_RESOURCE:
            add(signals.OnPlayerTurnStarted.Subscribe(
                // Linux XP2 RVA 0x28493a0
                [boost, this](const Player::Instance* player) {
                    CheckResourceRevealed(player, boost);
                }));
            break;
        case TriggerType::BOOST_TRIGGER_HAVE_UNIT_AND_IMPROVEMENT:
            add(signals.OnUnitCreated.Subscribe(
                // Linux XP2 RVA 0x2849490
                [boost, this](const Unit::Instance* unit, const City::Instance*) {
                    CheckUnitAndImprovement(unit->GetOwner(), boost);
                }));
            add(signals.OnImprovementConstructed.Subscribe(
                // Linux XP2 RVA 0x2849590
                [boost, this](Map::Plot::Instance* plot,
                              const ImprovementInitializationParameters&) {
                    CheckUnitAndImprovement(plot->GetOwner(), boost);
                }));
            break;
        case TriggerType::BOOST_TRIGGER_HAVE_ALLIANCE_LEVEL_X:
            add(signals.OnAllianceDeclared.Subscribe(
                // Linux XP2 RVA 0x2849690
                [boost, this](const Player::Instance* first, const Player::Instance* second,
                              AllianceTypes) {
                    HaveAllianceLevelNum(first->GetID(), second->GetID(), boost);
                }));
            add(signals.OnAllianceLeveled.Subscribe(
                // Linux XP2 RVA 0x28497b0
                [boost, this](Player::Instance& first, Player::Instance& second, int) {
                    HaveAllianceLevelNum(first.GetID(), second.GetID(), boost);
                }));
            break;
        case TriggerType::BOOST_TRIGGER_HAVE_GOVERNMENT_TIER:
            add(signals.OnGovernmentEnacted.Subscribe(
                // Linux XP2 RVA 0x28498d0
                [boost, this](Player::Instance* player, GovernmentTypes government) {
                    CheckGovernmentTier(player, government, boost);
                }));
            break;
        default:
            break;
        }
    }
}

// Linux XP2 RVA 0x2842120
void Manager::Uninitialize() {
    if (!Context::Globals::GetGame()) {
        m_handles.clear();
    } else {
        for (auto& entry : m_RequirementSets) {
            auto& handle = std::get<0>(entry);
            auto& requirement = std::get<1>(entry);
            if (requirement)
                requirement->GetOnStateChanged().Unsubscribe(handle);
        }
        m_RequirementSets.clear();
        for (auto& handle : m_handles) handle.Unsubscribe();
        m_handles.clear();
    }
}

// Linux XP2 RVA 0x2842200
void Manager::Reset() {
    Game::IInstance* pkParent = m_pkParent;
    Uninitialize();
    Initialize(pkParent);
}

// Linux XP2 RVA 0x2842230
void Manager::RemoveRequirement(const GameEffects::RequirementSetReference& requirement) {
    if (!m_RequirementSets.empty()) {
        auto& first = m_RequirementSets.front();
        auto& requirementSet = std::get<1>(first);
        if (requirementSet == requirement) {
            requirementSet->GetOnStateChanged().Unsubscribe(std::get<0>(first));
            requirementSet = GameEffects::RequirementSetReference();
        }
    }
    const auto end = std::remove_if(m_RequirementSets.begin(), m_RequirementSets.end(),
        // Linux XP2 RVA 0x28498f0
        [](const std::tuple<Message::Handle, GameEffects::RequirementSetReference>& entry) {
            return !std::get<1>(entry);
        });
    m_RequirementSets.erase(end, m_RequirementSets.end());
}

// Linux XP2 RVA 0x2842390
void Manager::PublishTelemetry(const GameCore::Player::Instance* player, const char* systemBoosted) {
    Telemetry::TagData event(4);
    event.SetTelemetryEventType("GameCore");
    event.SetTelemetryEventName("Game_Boost");
    event.Add("Session", Telemetry::GetSessionHash());
    auto* game = Context::Globals::GetGame();
    if (!game) return;

    event.Add("Turn", static_cast<std::int64_t>(game->GetCurrentGameTurn()));
    event.Add("PlayerID", static_cast<std::int64_t>(player->GetID()));
    event.Add("PlayerType", player->IsHuman() ? "Human" : "AI");
    const auto& config = player->GetConfiguration();
    if (config.GetCivilizationTypeName(false))
        event.Add("CivType", config.GetCivilizationTypeName(false));
    if (config.GetCivilizationLevelTypeName())
        event.Add("CivLevel", config.GetCivilizationLevelTypeName());
    event.Add("Handicap", static_cast<std::int64_t>(player->GetHandicap()));
    const auto speed = Types::GetIndex(Context::Globals::GetConfiguration()->GetGameSpeedType());
    const auto* gameSpeed = Definitions::GetGameSpeedDefinitions().At(static_cast<unsigned>(speed));
    event.Add("GameSpeed", gameSpeed->GetGameSpeedType());
    event.Add("Boost", systemBoosted);
    event.AddConfig("CurrentTurn", static_cast<std::int64_t>(game->GetCurrentGameTurn()));
    Telemetry::PublishEvent(event);
}

// Linux XP2 RVA 0x2842570
void Manager::TriggerBoost(const GameCore::Definition::BoostReference& kBoost,
                           GameCore::Player::Instance* pkPlayer) {
    auto* logging = Context::Globals::GetLogging()->GetLogFile(GAME_BOOSTS);
    const char* systemBoosted = nullptr;
    if (pkPlayer && (pkPlayer->IsScratch() || pkPlayer->IsBarbarian())) return;

    const auto* pkTechnology = kBoost->GetTechnologyReference();
    if (pkTechnology) {
        const auto eTechnology = static_cast<TechTypes>(pkTechnology->GetCollectionIndex());
        if (pkPlayer) {
            if (!pkPlayer->GetTechs().HasBoostBeenTriggered(eTechnology) &&
                !pkPlayer->GetTechs().HasTech(eTechnology)) {
                const bool bHasStarted = pkPlayer->GetTechs().GetResearchProgress(eTechnology) != FixedPointT<8>(0);
                pkPlayer->EditTechs().TriggerBoost(eTechnology, BOOST_SOURCE_TRIGGER);
                const bool bHasFinished = pkPlayer->GetTechs().HasTech(eTechnology);
                systemBoosted = pkTechnology->GetTechnologyType();
                if (logging) {
                    logging->Message("%d, %d, %s, %s", GetParent().GetCurrentGameTurn(),
                                     pkPlayer->GetID(), pkTechnology->GetTechnologyType(),
                                     bHasFinished ? "Completed" :
                                         (bHasStarted ? "In Progress" : "Unstarted"));
                }
            }
        }
    }

    const auto* pkCivic = kBoost->GetCivicReference();
    if (pkCivic) {
        const auto eCivic = static_cast<CivicTypes>(pkCivic->GetCollectionIndex());
        if (pkPlayer) {
            if (!pkPlayer->GetCulture().HasBoostBeenTriggered(eCivic) &&
                !pkPlayer->GetCulture().HasCivic(eCivic)) {
                const bool bHasStarted = pkPlayer->GetCulture().GetCulturalProgress(eCivic) != FixedPointT<8>(0);
                pkPlayer->EditCulture().TriggerBoost(eCivic, BOOST_SOURCE_TRIGGER);
                const bool bHasFinished = pkPlayer->GetCulture().HasCivic(eCivic);
                systemBoosted = pkCivic->GetCivicType();
                if (logging) {
                    logging->Message("%d, %d, %s, %s", GetParent().GetCurrentGameTurn(),
                                     pkPlayer->GetID(), pkCivic->GetCivicType(),
                                     bHasFinished ? "Completed" :
                                         (bHasStarted ? "In Progress" : "Unstarted"));
                }
            }
        }
    }
    if (systemBoosted) PublishTelemetry(pkPlayer, systemBoosted);
}

// Linux XP2 RVA 0x2842870
bool Manager::HasBoost(const GameCore::Definition::TechnologyReference& kTech) {
    const auto& boosts = kTech->GetBoostCollectionReference();
    for (const auto* boost : boosts) {
        if (boost) return true;
    }
    return false;
}

// Linux XP2 RVA 0x28428c0
bool Manager::HasBoost(const GameCore::Definition::CivicReference& kCivic) {
    const auto& boosts = kCivic->GetBoostCollectionRef();
    for (const auto* boost : boosts) {
        if (boost) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2842910
bool Manager::CanTriggerThisBoost(const GameCore::Definition::BoostReference& kBoost,
                                  const GameCore::Player::Instance* pkPlayer) {
    const auto& kTechDefinitions = Definitions::GetTechnologyDefinitions();
    const auto& kCivicDefinitions = Definitions::GetCivicDefinitions();
    const auto& kBoostDefinitions = Definitions::GetBoostDefinitions();
    const auto& kUnitDefinitions = Definitions::GetUnitDefinitions();
    const auto& kBuildingDefinitions = Definitions::GetBuildingDefinitions();
    const auto& kImprovementDefinitions = Definitions::GetImprovementDefinitions();
    const auto& kDistrictDefinitions = Definitions::GetDistrictDefinitions();
    (void)kTechDefinitions;
    (void)kCivicDefinitions;
    (void)kBoostDefinitions;
    (void)kUnitDefinitions;
    (void)kBuildingDefinitions;
    (void)kImprovementDefinitions;
    (void)kDistrictDefinitions;

    const GameCore::Definition::Unit* const& unit1 = kBoost->GetUnit1Reference();
    const GameCore::Definition::Unit* const& unit2 = kBoost->GetUnit2Reference();
    if (unit1) {
        if (unit1->GetPrereqTechReference() &&
            !pkPlayer->GetTechs().HasTech(static_cast<TechTypes>(
                unit1->GetPrereqTechReference()->GetCollectionIndex()))) return false;
        if (unit1->GetPrereqCivicReference() &&
            !pkPlayer->GetCulture().HasCivic(static_cast<CivicTypes>(
                unit1->GetPrereqCivicReference()->GetCollectionIndex()))) return false;
    }
    if (unit2) {
        if (unit2->GetPrereqTechReference() &&
            !pkPlayer->GetTechs().HasTech(static_cast<TechTypes>(
                unit2->GetPrereqTechReference()->GetCollectionIndex()))) return false;
        if (unit2->GetPrereqCivicReference() &&
            !pkPlayer->GetCulture().HasCivic(static_cast<CivicTypes>(
                unit2->GetPrereqCivicReference()->GetCollectionIndex()))) return false;
    }

    const GameCore::Definition::Building* const& building = kBoost->GetBuildingReference();
    if (building) {
        if (building->GetPrereqTechReference() &&
            !pkPlayer->GetTechs().HasTech(static_cast<TechTypes>(
                building->GetPrereqTechReference()->GetCollectionIndex()))) return false;
        if (building->GetPrereqCivicReference() &&
            !pkPlayer->GetCulture().HasCivic(static_cast<CivicTypes>(
                building->GetPrereqCivicReference()->GetCollectionIndex()))) return false;
    }

    const GameCore::Definition::Improvement* const& improvement = kBoost->GetImprovementReference();
    if (improvement) {
        if (improvement->GetPrereqTechReference() &&
            !pkPlayer->GetTechs().HasTech(static_cast<TechTypes>(
                improvement->GetPrereqTechReference()->GetCollectionIndex()))) return false;
        if (improvement->GetPrereqCivicReference() &&
            !pkPlayer->GetCulture().HasCivic(static_cast<CivicTypes>(
                improvement->GetPrereqCivicReference()->GetCollectionIndex()))) return false;
    }

    const GameCore::Definition::District* const& district = kBoost->GetDistrictReference();
    if (district) {
        if (district->GetPrereqTechReference() &&
            !pkPlayer->GetTechs().HasTech(static_cast<TechTypes>(
                district->GetPrereqTechReference()->GetCollectionIndex()))) return false;
        if (district->GetPrereqCivicReference() &&
            !pkPlayer->GetCulture().HasCivic(static_cast<CivicTypes>(
                district->GetPrereqCivicReference()->GetCollectionIndex()))) return false;
    }

    const auto* boostTech = kBoost->GetBoostingTechReference();
    if (boostTech) {
        if (pkPlayer->GetTechs().HasTech(static_cast<TechTypes>(boostTech->GetCollectionIndex()))) return false;
        const auto& gameTechs = Game::Techs::Get();
        for (const TechTypes prerequisite : gameTechs.GetTechPrerequisites(
                 static_cast<TechTypes>(boostTech->GetCollectionIndex()))) {
            if (!pkPlayer->GetTechs().HasTech(prerequisite)) return false;
        }
    } else if (kBoost->GetBoostReference()->GetBoostValue() == 33) {
        const int iNum = kBoost->GetNumItems();
        return pkPlayer->GetStats().GetNumUniqueDistrictsAvailable(true) >= iNum;
    }
    return true;
}

// Linux XP2 RVA 0x2842cd0
int Manager::GetBoostValue(const GameCore::Definition::BoostReference& kBoost) {
    FixedPointT<8> cost(0);
    if (kBoost->GetTechnologyReference()) {
        auto&& v_ = GameCore::Game::Techs::Get();
        cost = v_.GetTechCost(
            static_cast<TechTypes>(kBoost->GetTechnologyReference()->GetCollectionIndex()), false);
    }
    if (kBoost->GetCivicReference()) {
        auto&& v_ = GameCore::Game::Culture::Get();
        cost = v_.GetCivicCost(
            static_cast<CivicTypes>(kBoost->GetCivicReference()->GetCollectionIndex()), false);
    }
    const int iPercent = kBoost->GetBoost();
    return cost.ScaleByPercentage(FixedPointT<8>(iPercent), nullptr).AsInt();
}

// Linux XP2 RVA 0x2842da0
void Manager::CheckAirbaseForeignContinent(const GameCore::Map::Plot::Instance* plot,
                                           const GameCore::Definition::BoostReference& kBoost) {
    const auto districtType = plot->GetCityAttributes().GetDistrictType();
    if (districtType != DistrictTypes(-1)) {
        const auto& districts = Definitions::GetDistrictDefinitions();
        auto& player = Context::Globals::GetPlayer(plot->GetOwner());
        if (districts.At(static_cast<uint32_t>(districtType))->GetAirSlots() > 0 &&
            !districts.At(static_cast<uint32_t>(districtType))->IsCityCenter()) {
            if (player.GetCapitalContinent() != ContinentTypes(-1) &&
                player.GetCapitalContinent() != plot->GetContinentType())
                TriggerBoost(kBoost, &player);
        }
        return;
    }
    const auto improvementType = plot->GetImprovementType();
    const auto improvementOwner = plot->GetImprovementOwner();
    if (improvementType == ImprovementTypes(-1) || improvementOwner == PlayerTypes(-1)) return;
    const auto& improvements = Definitions::GetImprovementDefinitions();
    auto& player = Context::Globals::GetPlayer(improvementOwner);
    const auto* improvement = improvements.At(static_cast<uint32_t>(improvementType));
    if (improvement->GetAirSlots() > 0 && player.GetCapitalContinent() != plot->GetContinentType())
        TriggerBoost(kBoost, &player);
}

// Linux XP2 RVA 0x2842f40
void Manager::CheckForTwoUnitTypes(const GameCore::Unit::Instance* pkUnit,
                                   const GameCore::Definition::BoostReference& kBoost) {
    if (!kBoost->GetUnit1Reference() || !kBoost->GetUnit2Reference()) return;
    auto& player = Context::Globals::GetPlayer(pkUnit->GetOwner());
    player.GetUnits().GetBuildUnit(
        static_cast<UnitTypes>(kBoost->GetUnit1Reference()->GetCollectionIndex()));
    player.GetUnits().GetBuildUnit(
        static_cast<UnitTypes>(kBoost->GetUnit2Reference()->GetCollectionIndex()));
    const auto& kUnitDefinitions = Definitions::GetUnitDefinitions();
    (void)kUnitDefinitions;
    const int iNumUnit1 = player.GetUnits().GetNumUnitsOfType(
        static_cast<UnitTypes>(kBoost->GetUnit1Reference()->GetCollectionIndex()));
    const int iNumUnit2 = player.GetUnits().GetNumUnitsOfType(
        static_cast<UnitTypes>(kBoost->GetUnit2Reference()->GetCollectionIndex()));
    if (iNumUnit1 > 0 && iNumUnit2 > 0) TriggerBoost(kBoost, &player);
}

// Linux XP2 RVA 0x2843050
void Manager::CheckGoldAndUnit(PlayerTypes ePlayer, const GameCore::Definition::BoostReference& kBoost) {
    auto& player = Context::Globals::GetPlayer(ePlayer);
    const auto iNumItems = kBoost->GetNumItems();
    if (iNumItems >= player.GetTreasury().GetGoldBalance().AsInt()) return;
    auto& units = player.GetUnits();
    const auto unit = static_cast<UnitTypes>(kBoost->GetUnit1Reference()->GetCollectionIndex());
    const auto build = units.GetBuildUnit(unit);
    if (player.GetUnits().GetNumUnitsOfType(build) > 0) TriggerBoost(kBoost, &player);
}

// Linux XP2 RVA 0x28431c0
void Manager::CheckKillSpecificUnit(const GameCore::Combat::Results& results,
                                    const GameCore::Definition::BoostReference& kBoost) {
    if (!kBoost->GetUnit1Reference()) return;
    const auto* attacker = results.GetUnit(GameCore::Combat::MEMBER_ATTACKER);
    if (!attacker) return;
    auto& player = Context::Globals::GetPlayer(attacker->GetOwner());
    const auto* defender = results.GetUnit(GameCore::Combat::MEMBER_DEFENDER);
    if (!defender || !defender->IsDead()) return;
    if (Rules::Units::Get().AreSameOrReplacement(
            defender->GetType(), static_cast<UnitTypes>(kBoost->GetUnit1Reference()->GetCollectionIndex())))
        TriggerBoost(kBoost, &player);
}

// Linux XP2 RVA 0x2843280
void Manager::CheckKillWith(const GameCore::Combat::Results& results,
                            const GameCore::Definition::BoostReference& kBoost) {
    if (!kBoost->GetUnit1Reference()) return;
    const auto* attacker = results.GetUnit(GameCore::Combat::MEMBER_ATTACKER);
    if (attacker && Rules::Units::Get().AreSameOrReplacement(
                        attacker->GetType(), static_cast<UnitTypes>(kBoost->GetUnit1Reference()->GetCollectionIndex()))) {
        auto& player = Context::Globals::GetPlayer(attacker->GetOwner());
        const auto* defender = results.GetUnit(GameCore::Combat::MEMBER_DEFENDER);
        if (defender && defender->IsDead()) {
            TriggerBoost(kBoost, &player);
            return;
        }
        const auto* district = results.GetDistrict(GameCore::Combat::MEMBER_DEFENDER);
        if (district && district->HasMaxDamage()) {
            TriggerBoost(kBoost, &player);
            return;
        }
    }

    const auto* defender = results.GetUnit(GameCore::Combat::MEMBER_DEFENDER);
    if (defender && Rules::Units::Get().AreSameOrReplacement(
                        defender->GetType(), static_cast<UnitTypes>(kBoost->GetUnit1Reference()->GetCollectionIndex()))) {
        auto& player = Context::Globals::GetPlayer(defender->GetOwner());
        const auto* attacker = results.GetUnit(GameCore::Combat::MEMBER_ATTACKER);
        if (attacker && attacker->IsDead())
            TriggerBoost(kBoost, &player);
    }
}

// Linux XP2 RVA 0x28433f0
void Manager::CheckNumBarbKills(const GameCore::Combat::Results& results,
                                const GameCore::Definition::BoostReference& kBoost) {
    const auto* attacker = results.GetUnit(GameCore::Combat::MEMBER_ATTACKER);
    const auto* defender = results.GetUnit(GameCore::Combat::MEMBER_DEFENDER);
    if (attacker && attacker->IsDead() && attacker->IsBarbarian()) {
        if (defender) {
            auto& player = Context::Globals::EditPlayer(defender->GetOwner());
            player.EditStats().ChangeBarbariansKilled(1);
            if (player.GetStats().GetBarbariansKilled() >= kBoost->GetNumItems()) TriggerBoost(kBoost, &player);
        } else if (const auto* districtDefender =
                       results.GetDistrict(GameCore::Combat::MEMBER_DEFENDER)) {
            auto& player = Context::Globals::EditPlayer(districtDefender->GetOwner());
            player.EditStats().ChangeBarbariansKilled(1);
            if (player.GetStats().GetBarbariansKilled() >= kBoost->GetNumItems()) TriggerBoost(kBoost, &player);
        }
    }
    if (defender && defender->IsDead() && defender->IsBarbarian()) {
        if (attacker) {
            auto& player = Context::Globals::EditPlayer(attacker->GetOwner());
            player.EditStats().ChangeBarbariansKilled(1);
            if (player.GetStats().GetBarbariansKilled() >= kBoost->GetNumItems()) TriggerBoost(kBoost, &player);
        } else if (const auto* districtAttacker =
                       results.GetDistrict(GameCore::Combat::MEMBER_ATTACKER)) {
            auto& player = Context::Globals::EditPlayer(districtAttacker->GetOwner());
            player.EditStats().ChangeBarbariansKilled(1);
            if (player.GetStats().GetBarbariansKilled() >= kBoost->GetNumItems()) TriggerBoost(kBoost, &player);
        }
    }
}

// Linux XP2 RVA 0x2843570
void Manager::CheckNumBuildings(const GameCore::City::Instance* city, BuildingTypes building,
                                const GameCore::Definition::BoostReference& kBoost) {
    if (!kBoost->GetBuildingReference()) return;
    auto& player = Context::Globals::GetPlayer(city->GetOwner());
    auto& cities = player.GetCities();
    const auto needed = static_cast<BuildingTypes>(kBoost->GetBuildingReference()->GetCollectionIndex());
    const auto actual = cities.GetBuildBuilding(needed);
    if (actual != BuildingTypes(-1) && actual == building &&
        player.GetStats().GetNumBuildingsOfType(building) >= kBoost->GetNumItems()) TriggerBoost(kBoost, &player);
}

// Linux XP2 RVA 0x2843620
void Manager::CheckBuildingMountain(const GameCore::City::Instance* city, BuildingTypes building,
                                    const GameCore::Definition::BoostReference& kBoost) {
    if (!kBoost->GetBuildingReference()) return;
    auto& player = Context::Globals::GetPlayer(city->GetOwner());
    auto& cities = player.GetCities();
    const auto needed = static_cast<BuildingTypes>(kBoost->GetBuildingReference()->GetCollectionIndex());
    const auto actual = cities.GetBuildBuilding(needed);
    if (actual == BuildingTypes(-1) || actual != building) return;
    const auto districtInfo = kBoost->GetBuildingReference()->GetPrereqDistrictReference();
    const auto eDistrict = static_cast<DistrictTypes>(districtInfo->GetCollectionIndex());
    const auto district = player.GetDistricts().GetBuildDistrict(eDistrict);
    const auto& pDistricts = Definitions::GetDistrictDefinitions();
    (void)pDistricts;
    const auto* instance = city->GetDistricts().GetDistrict(district, false);
    if (!instance) return;
    const auto* map = Context::Globals::GetMap();
    for (int i = 0; i < 6; ++i) {
        const auto* adjacent = map->GetAdjacentPlot(instance->GetLocation(), static_cast<DirectionTypes>(i));
        if (adjacent && adjacent->IsMountain()) {
            TriggerBoost(kBoost, &player);
            return;
        }
    }
}

// Linux XP2 RVA 0x2843750
void Manager::CheckDistrictMinAppeal(const GameCore::District::Instance* district,
                                     const GameCore::Definition::BoostReference& kBoost) {
    if (!kBoost->GetDistrictReference()) return;
    auto& player = Context::Globals::GetPlayer(district->GetOwner());
    const auto actual = district->GetType();
    if (!Rules::Districts::Get().AreSameOrReplacement(static_cast<DistrictTypes>(kBoost->GetDistrictReference()->GetCollectionIndex()), actual)) return;
    if (district->GetPlot()->GetAppeal() >= kBoost->GetNumItems()) TriggerBoost(kBoost, &player);
}

// Linux XP2 RVA 0x2843880
void Manager::CheckNumDistricts(const GameCore::District::Instance* district,
                                const GameCore::Definition::BoostReference& kBoost) {
    if (!kBoost->GetDistrictReference()) return;
    auto& player = Context::Globals::GetPlayer(district->GetOwner());
    if (player.GetDistricts().GetBuildDistrict(
        static_cast<DistrictTypes>(kBoost->GetDistrictReference()->GetCollectionIndex())) != district->GetType()) return;
    if (player.GetStats().GetNumDistrictsOfType(district->GetType(), false, true, true) >=
        kBoost->GetNumItems())
        TriggerBoost(kBoost, &player);
}

// Linux XP2 RVA 0x2843940
void Manager::CheckNumImprovements(GameCore::Map::Plot::Instance* plot, ImprovementTypes,
                                   const GameCore::Definition::BoostReference& kBoost) {
    if (plot->GetOwner() == PlayerTypes(-1)) return;
    auto& player = Context::Globals::GetPlayer(plot->GetOwner());
    if (player.GetStats().GetNumImprovedTiles() >= kBoost->GetNumItems()) TriggerBoost(kBoost, &player);
}

// Linux XP2 RVA 0x2843a10
void Manager::CheckNumArmies(const GameCore::Unit::Instance* unit,
                             const GameCore::Definition::BoostReference& kBoost) {
    auto& player = Context::Globals::GetPlayer(unit->GetOwner());
    const int iNumArmies = player.GetStats().GetNumArmy() + player.GetStats().GetNumArmada();
    if (iNumArmies >= kBoost->GetNumItems()) TriggerBoost(kBoost, &player);
}

// Linux XP2 RVA 0x2843bb0
void Manager::CheckNumTradeRoutes(const Player::CityID& origin, const Player::CityID&,
                                  const GameCore::Definition::BoostReference& kBoost) {
    if (origin.GetOwner() == PlayerTypes(-1)) return;
    if (Trade::Manager::Get().CountOutgoingRoutes(origin.GetOwner()) >= kBoost->GetNumItems())
        TriggerBoost(kBoost, &Context::Globals::GetPlayer(origin.GetOwner()));
}

// Linux XP2 RVA 0x2843c90
void Manager::CheckWonderPastEra(const GameCore::City::Instance* city, BuildingTypes building,
                                 const GameCore::Definition::BoostReference& kBoost) {
    auto& player = Context::Globals::GetPlayer(city->GetOwner());
    int iMaxEra = 0;
    const auto* buildingInfo = Definitions::GetBuildingDefinitions().At(static_cast<uint32_t>(building));
    if (buildingInfo->GetPrereqCivicReference())
        iMaxEra = buildingInfo->GetPrereqCivicReference()->GetEraReference()->GetChronologyIndex();
    if (buildingInfo->GetPrereqTechReference()) {
        const int iTempMax = buildingInfo->GetPrereqTechReference()->GetEraReference()->GetChronologyIndex();
        if (iTempMax >= iMaxEra) iMaxEra = iTempMax;
    }
    if (iMaxEra >= kBoost->GetNumItems() && buildingInfo->IsIsWonder()) TriggerBoost(kBoost, &player);
}

// Linux XP2 RVA 0x2843d60
void Manager::CheckUnitLevel(const GameCore::Unit::Instance* unit, UnitPromotionTypes,
                             const GameCore::Definition::BoostReference& kBoost) {
    auto& player = Context::Globals::GetPlayer(unit->GetOwner());
    if (unit->GetExperience().GetLevel() < kBoost->GetNumItems()) return;
    if (unit->GetDomain() == DomainTypes(0) && kBoost->GetBoostReference()->GetBoostValue() == 24)
        TriggerBoost(kBoost, &player);
    else if (unit->GetDomain() == DomainTypes(2) && kBoost->GetBoostReference()->GetBoostValue() == 23)
        TriggerBoost(kBoost, &player);
}

// Linux XP2 RVA 0x2843e10
void Manager::CheckPercentCivsMetAndDistrict(GameCore::Player::Instance* first,
                                             GameCore::Player::Instance* second,
                                             const GameCore::Definition::BoostReference& kBoost) {
    const int iPercentRequired = kBoost->GetNumItems();
    const int iMajorsInGame = Player::Manager::GetInstance().GetAliveMajorsCount();
    if (!kBoost->GetDistrictReference()) return;
    GameCore::DistrictTypes eNeededDistrict = static_cast<DistrictTypes>(
        kBoost->GetDistrictReference()->GetCollectionIndex());
    if (iMajorsInGame <= 0) return;
    if (first->GetDiplomacy().GetNumMajorsMet() * 100 / iMajorsInGame >= iPercentRequired &&
        first->GetDistricts().GetNumDistrictsOfType(eNeededDistrict, true, false)) TriggerBoost(kBoost, first);
    if (second && second->GetDiplomacy().GetNumMajorsMet() * 100 / iMajorsInGame >= iPercentRequired &&
        second->GetDistricts().GetNumDistrictsOfType(eNeededDistrict, true, false)) TriggerBoost(kBoost, second);
}

// Linux XP2 RVA 0x2843f20
void Manager::CheckNumCityStatesMet(GameCore::Player::Instance* first, GameCore::Player::Instance* second,
                                    const GameCore::Definition::BoostReference& kBoost) {
    if (!second) return;
    if (first->GetDiplomacy().GetNumMinorsMet() >= kBoost->GetNumItems()) TriggerBoost(kBoost, first);
    if (second->GetDiplomacy().GetNumMinorsMet() >= kBoost->GetNumItems()) TriggerBoost(kBoost, second);
}

// Linux XP2 RVA 0x28440a0
void Manager::CheckNumCitiesFollowingYourReligion(ReligionTypes religion,
                                                  const GameCore::Definition::BoostReference& kBoost) {
    const int iNumRequired = kBoost->GetNumItems();
    const auto* pReligion = Game::Religion::Get().GetReligion(religion);
    if (!pReligion) return;
    auto& player = Context::Globals::GetPlayer(pReligion->m_eFounder);
    const int iUniqueNum = player.GetStats().GetNumCitiesFollowingReligion(true);
    if (iUniqueNum >= iNumRequired) TriggerBoost(kBoost, &player);
}

// Linux XP2 RVA 0x2844180
void Manager::CheckResourceRevealed(const GameCore::Player::Instance* player,
                                    const GameCore::Definition::BoostReference& kBoost) {
    auto& actualPlayer = Context::Globals::GetPlayer(player->GetID());
    const auto& visibilityManager = Map::GetInstance().GetPlayerVisibility();
    const auto& playerVisibility = visibilityManager.GetVisibility(player->GetID());
    const auto resource = static_cast<ResourceTypes>(kBoost->GetResourceReference()->GetCollectionIndex());
    const int required = kBoost->GetNumItems();
    const int width = Context::Globals::GetMap()->GetGridWidth();
    const int height = Context::Globals::GetMap()->GetGridHeight();
    int count = 0;
    for (int x = 0; x < width; ++x) {
        for (int y = 0; y < height; ++y) {
            const auto* plot = Context::Globals::GetMap()->GetPlot(x, y);
            if (playerVisibility.IsRevealed(x, y) &&
                visibilityManager.GetRevealedResourceType(player->GetID(), plot->GetIndex()) == resource &&
                ++count >= required) {
                TriggerBoost(kBoost, &actualPlayer);
                return;
            }
        }
    }
}

// Linux XP2 RVA 0x2844300
void Manager::CheckUnitAndImprovement(PlayerTypes ePlayer,
                                      const GameCore::Definition::BoostReference& kBoost) {
    if (!kBoost->GetUnit1Reference() || !kBoost->GetImprovementReference() || ePlayer == PlayerTypes(-1)) return;
    auto& player = Context::Globals::GetPlayer(ePlayer);
    auto&& r_ = player.GetUnits();
    const auto actualUnit = r_.GetBuildUnit(static_cast<UnitTypes>(
        kBoost->GetUnit1Reference()->GetCollectionIndex()));
    if (r_.GetNumUnitsOfType(actualUnit) <= 0) return;
    if (Context::Globals::GetMap()->GetGridWidth() <= 0) return;
    int x = 0;
    do {
        for (int y = 0; y < Context::Globals::GetMap()->GetGridHeight(); ++y) {
            const auto* plot = Context::Globals::GetMap()->GetPlot(x, y);
            if (plot->GetOwner() != ePlayer) continue;
            const auto improvement = plot->GetImprovementType();
            if (static_cast<ImprovementTypes>(kBoost->GetImprovementReference()->GetCollectionIndex()) != improvement)
                continue;
            if (!kBoost->GetResourceReference() ||
                kBoost->GetResourceReference()->GetCollectionIndex() == static_cast<uint32_t>(plot->GetResourceType()))
                TriggerBoost(kBoost, &player);
        }
        ++x;
    } while (x < Context::Globals::GetMap()->GetGridWidth());
}

// Linux XP2 RVA 0x28444b0
void Manager::OnBuildingConstructed(const GameCore::City::Instance* city, BuildingTypes building,
                                    const GameCore::Definition::BoostReference& kBoost) {
    if (!kBoost->GetBuildingReference()) return;
    auto& player = Context::Globals::GetPlayer(city->GetOwner());
    auto& cities = player.GetCities();
    const auto needed = static_cast<BuildingTypes>(kBoost->GetBuildingReference()->GetCollectionIndex());
    const auto actual = cities.GetBuildBuilding(needed);
    if (actual == BuildingTypes(-1) || actual != building) return;
    TriggerBoost(kBoost, &Context::Globals::GetPlayer(city->GetOwner()));
}

// Linux XP2 RVA 0x28445a0
void Manager::OnCityPopulationChanged(const GameCore::City::Instance* city, int,
                                      const GameCore::Definition::BoostReference& kBoost) {
    auto& player = Context::Globals::GetPlayer(city->GetOwner());
    int population = city->GetPopulation();
    if (kBoost->GetBoostReference()->GetBoostValue() == 29) population = player.GetStats().GetPopulation();
    if (population >= kBoost->GetNumItems()) TriggerBoost(kBoost, &player);
}

// Linux XP2 RVA 0x2844690
void Manager::OnDOW(const GameCore::Player::Instance* initiator, const GameCore::Player::Instance* target,
                    WarTypes war, const GameCore::Definition::BoostReference& kBoost) {
    if (kBoost->GetBoostReference()->GetBoostValue() == 53) {
        switch (war) {
        case WarTypes::DEFENSIVE_PACT:
        case WarTypes::EMERGENCY_WAR:
        case WarTypes::JOINT_WAR:
        case WarTypes::SURPRISE_WAR:
        case WarTypes::FORMAL_WAR:
            return;
        default:
            break;
        }
    } else if (kBoost->GetBoostReference()->GetBoostValue() == 27) {
        if (!initiator->IsMajor()) return;
        TriggerBoost(kBoost, &Context::Globals::GetPlayer(target->GetID()));
        return;
    } else return;
    TriggerBoost(kBoost, &Context::Globals::GetPlayer(initiator->GetID()));
}

// Linux XP2 RVA 0x2844750
void Manager::OnAllianceDeclared(const GameCore::Player::Instance* first,
                                 const GameCore::Player::Instance* second,
                                 const GameCore::Definition::BoostReference& kBoost) {
    auto& player1 = Context::Globals::GetPlayer(first->GetID());
    auto& player2 = Context::Globals::GetPlayer(second->GetID());
    if (!first->IsMajor() || !second->IsMajor()) return;
    TriggerBoost(kBoost, &player1);
    TriggerBoost(kBoost, &player2);
}

// Linux XP2 RVA 0x28447e0
void Manager::OnResearchAgreement(const GameCore::Player::Instance* first,
                                  const GameCore::Player::Instance* second,
                                  const GameCore::Definition::BoostReference& kBoost) {
    auto& player1 = Context::Globals::GetPlayer(first->GetID());
    auto& player2 = Context::Globals::GetPlayer(second->GetID());
    if (!first->IsMajor() || !second->IsMajor()) return;
    TriggerBoost(kBoost, &player1);
    TriggerBoost(kBoost, &player2);
}

// Linux XP2 RVA 0x2844870
void Manager::OnEncounterUnit(PlayerTypes ePlayer, UnitTypes eUnit,
                              const GameCore::Definition::BoostReference& kBoost) {
    if (!kBoost->GetUnit1Reference()) return;
    if (!Rules::Units::Get().AreSameOrReplacement(
            static_cast<UnitTypes>(kBoost->GetUnit1Reference()->GetCollectionIndex()), eUnit)) return;
    TriggerBoost(kBoost, &Context::Globals::GetPlayer(ePlayer));
}

// Linux XP2 RVA 0x28448f0
void Manager::OnImprovementConstructed(GameCore::Map::Plot::Instance* plot, ImprovementTypes improvement,
                                       const GameCore::Definition::BoostReference& kBoost) {
    if (!kBoost->GetImprovementReference() || plot->GetOwner() == PlayerTypes(-1)) return;
    auto& player = Context::Globals::GetPlayer(plot->GetOwner());
    const auto& visibility = Context::Globals::GetMap()->GetPlayerVisibility();
    const auto resource = visibility.GetRevealedResourceType(player.GetID(), plot->GetIndex());
    if (kBoost->GetImprovementReference()->GetCollectionIndex() != static_cast<uint32_t>(improvement)) return;
    if (player.GetStats().GetNumImprovementsOfType(improvement) < kBoost->GetNumItems()) return;
    if (kBoost->GetBoostReference()->GetBoostValue() == 21) {
        const bool requiresResource = kBoost->IsRequiresResource();
        if (!requiresResource || resource != ResourceTypes(-1)) {
            TriggerBoost(kBoost, &player);
            return;
        }
    }
    if (kBoost->GetBoostReference()->GetBoostValue() != 11) return;
    if (!kBoost->GetResourceReference()) return;
    if (kBoost->GetResourceReference()->GetCollectionIndex() != static_cast<uint32_t>(resource)) return;
    TriggerBoost(kBoost, &player);
}

// Linux XP2 RVA 0x2844a40
void Manager::PlayerResourceCheck(GameCore::Player::Instance* player, ResourceTypes resource,
                                  const GameCore::Map::Plot::Instance* plot,
                                  const GameCore::Definition::BoostReference& kBoost) {
    if (!kBoost->GetResourceReference() || !kBoost->GetImprovementReference() ||
        kBoost->GetBoostReference()->GetBoostValue() != 11 || plot->GetOwner() != player->GetID() ||
        static_cast<uint32_t>(resource) != kBoost->GetResourceReference()->GetCollectionIndex()) return;
    for (const auto* valid : kBoost->GetResourceReference()->GetImprovementCollection()) {
        const auto improvement = valid->GetImprovementReference()->GetCollectionIndex();
        if (static_cast<uint32_t>(plot->GetImprovementType()) == improvement &&
            !plot->IsImprovementPillaged()) TriggerBoost(kBoost, player);
    }
}

// Linux XP2 RVA 0x2844c20
void Manager::OnPolicyEnacted(GameCore::Player::Instance* player, PolicyTypes policy,
                              const GameCore::Definition::BoostReference& kBoost) {
    if (!player || policy == PolicyTypes(-1)) return;
    const auto* definition = Definitions::GetPolicyDefinitions().At(static_cast<uint32_t>(policy));
    const char* boostSlotType = kBoost->GetGovernmentSlotType();
    if (!definition || !boostSlotType) return;
    if (std::strcmp(boostSlotType, definition->GetGovernmentSlotType()) == 0) TriggerBoost(kBoost, player);
}

// Linux XP2 RVA 0x2844d50
void Manager::OnUnitCreated(const GameCore::Unit::Instance* unit,
                            const GameCore::Definition::BoostReference& kBoost) {
    if (!kBoost->GetUnit1Reference()) return;
    auto& units = Context::Globals::GetPlayer(unit->GetOwner()).GetUnits();
    const auto needed = static_cast<UnitTypes>(kBoost->GetUnit1Reference()->GetCollectionIndex());
    const auto actualUnit = units.GetBuildUnit(needed);
    if (!Rules::Units::Get().AreSameOrReplacement(
            static_cast<UnitTypes>(kBoost->GetUnit1Reference()->GetCollectionIndex()), unit->GetType())) return;
    if (Context::Globals::GetPlayer(unit->GetOwner()).GetUnits().GetNumUnitsOfType(actualUnit) < kBoost->GetNumItems()) return;
    TriggerBoost(kBoost, &Context::Globals::GetPlayer(unit->GetOwner()));
}

// Linux XP2 RVA 0x2844f00
void Manager::HaveAllianceLevelNum(PlayerTypes first, PlayerTypes second,
                                   const GameCore::Definition::BoostReference& kBoost) {
    if (first == PlayerTypes(-1) || second == PlayerTypes(-1)) return;
    auto& player1 = Context::Globals::EditPlayer(first);
    auto& player2 = Context::Globals::EditPlayer(second);
    const int iLevel = kBoost->GetNumItems();
    const auto& firstPlayerIDs = Player::Manager::GetInstance().GetAliveMajorIDs();
    for (const auto other : firstPlayerIDs) {
        if (player1.GetDiplomacy().GetAllianceLevelWithPlayer(other) >= iLevel &&
            player1.GetDiplomacy().HasAllied(other)) TriggerBoost(kBoost, &player1);
    }
    const auto& secondPlayerIDs = Player::Manager::GetInstance().GetAliveMajorIDs();
    for (const auto other : secondPlayerIDs) {
        if (player2.GetDiplomacy().GetAllianceLevelWithPlayer(other) >= iLevel &&
            player2.GetDiplomacy().HasAllied(other)) TriggerBoost(kBoost, &player2);
    }
}

// Linux XP2 RVA 0x2845060
void Manager::CheckGovernmentTier(GameCore::Player::Instance* player, GovernmentTypes government,
                                  const GameCore::Definition::BoostReference& kBoost) {
    if (!player) return;
    const auto* boostTier = kBoost->GetGovernmentTierReference();
    if (!boostTier || government == GovernmentTypes(-1)) return;
    const auto* governmentInfo = Definitions::GetGovernmentDefinitions().Find(static_cast<uint32_t>(government));
    if (!governmentInfo || !governmentInfo->GetTier()) return;
    const auto* tier = Definitions::GetGovernmentTierDefinitions().Find(governmentInfo->GetTier());
    if (tier && tier->GetTierTypeHash() == boostTier->GetTierTypeHash())
        TriggerBoost(kBoost, player);
}

// Linux XP2 RVA 0x3bffd9c
uint Manager::ms_uiComponentIndex = ~0u;

// Linux XP2 RVA 0x3c03ac8
uint Manager::ms_uiComponentID;

// Linux XP2 RVA 0x283ea20
const Manager& Manager::Get() {
    return *static_cast<const Manager*>(Game::GetInstance().GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x283eb70
const Game::Instance& Manager::GetParent() const {
    return *static_cast<const Game::Instance*>(m_pkParent);
}

// Linux XP2 RVA 0x283eb80
Game::Instance& Manager::EditParent() {
    return *static_cast<Game::Instance*>(m_pkParent);
}

// Linux XP2 RVA 0x2842ed0
void Manager::CheckCoastalCity(const GameCore::City::Instance* city, bool bCopiedCity,
                               const GameCore::Definition::BoostReference& kBoost) {
    if (bCopiedCity) return;
    auto& player = Context::Globals::GetPlayer(city->GetOwner());
    if (city->GetPlot()->IsCoastalLand(-1)) TriggerBoost(kBoost, &player);
}

// Linux XP2 RVA 0x2843100
void Manager::CheckGoldProfit(PlayerTypes ePlayer, const GameCore::Definition::BoostReference& kBoost) {
    auto& player = Context::Globals::GetPlayer(ePlayer);
    if (player.GetTreasury().GetLastIncome().AsInt() >= kBoost->GetNumItems()) TriggerBoost(kBoost, &player);
}

// Linux XP2 RVA 0x2843160
void Manager::CheckGreatPersonCount(const GameCore::Unit::Instance* pkUnit,
                                    const GameCore::Definition::BoostReference& kBoost) {
    auto& player = Context::Globals::GetPlayer(pkUnit->GetOwner());
    if (player.GetStats().GetNumGreatPeopleEarned() >= kBoost->GetNumItems()) TriggerBoost(kBoost, &player);
}

// Linux XP2 RVA 0x2843810
void Manager::CheckNumCities(const GameCore::District::Instance* district,
                             const GameCore::Definition::BoostReference& kBoost) {
    auto& player = Context::Globals::GetPlayer(district->GetOwner());
    if (static_cast<int>(player.GetCities().GetList().Size()) >= kBoost->GetNumItems())
        TriggerBoost(kBoost, &player);
}

// Linux XP2 RVA 0x28439b0
void Manager::CheckNumLandUnits(const GameCore::Unit::Instance* unit,
                                const GameCore::Definition::BoostReference& kBoost) {
    auto& player = Context::Globals::GetPlayer(unit->GetOwner());
    if (player.GetStats().GetNumLandUnits() >= kBoost->GetNumItems()) TriggerBoost(kBoost, &player);
}

// Linux XP2 RVA 0x2843a90
void Manager::CheckNumCorps(const GameCore::Unit::Instance* unit,
                            const GameCore::Definition::BoostReference& kBoost) {
    auto& player = Context::Globals::GetPlayer(unit->GetOwner());
    if (player.GetStats().GetNumCorps() >= kBoost->GetNumItems()) TriggerBoost(kBoost, &player);
}

// Linux XP2 RVA 0x2843af0
void Manager::CheckNumPolicies(GameCore::Player::Instance* player,
                               const GameCore::Definition::BoostReference& kBoost) {
    if (!player) return;
    if (player->GetCulture().GetNumPolicySlots() >= kBoost->GetNumItems()) TriggerBoost(kBoost, player);
}

// Linux XP2 RVA 0x2843b50
void Manager::CheckNumThemedBuildings(const GameCore::City::Instance* city, BuildingTypes,
                                      const GameCore::Definition::BoostReference& kBoost) {
    auto& player = Context::Globals::GetPlayer(city->GetOwner());
    if (player.GetStats().GetNumThemedBuildings() >= kBoost->GetNumItems()) TriggerBoost(kBoost, &player);
}

// Linux XP2 RVA 0x2843c30
void Manager::CheckNumWonders(const GameCore::City::Instance* city, BuildingTypes,
                              const GameCore::Definition::BoostReference& kBoost) {
    auto& player = Context::Globals::GetPlayer(city->GetOwner());
    if (player.GetStats().GetNumWonders() >= kBoost->GetNumItems()) TriggerBoost(kBoost, &player);
}

// Linux XP2 RVA 0x2843fb0
void Manager::CheckNumCityStatesSuzerain(GameCore::Player::Instance* player,
                                         const GameCore::Definition::BoostReference& kBoost) {
    if (player && player->GetInfluence().CountTributaries() >= kBoost->GetNumItems()) TriggerBoost(kBoost, player);
}

// Linux XP2 RVA 0x2844010
void Manager::CheckUniqueSpecialtyDistricts(PlayerTypes ePlayer,
                                            const GameCore::Definition::BoostReference& kBoost) {
    const int iNumRequired = kBoost->GetNumItems();
    auto& player = Context::Globals::GetPlayer(ePlayer);
    const int iUniqueNum = player.GetStats().GetNumUniqueDistrictsCompleted(true);
    if (iUniqueNum >= iNumRequired) TriggerBoost(kBoost, &player);
}

// Linux XP2 RVA 0x2844070
void Manager::CheckNationalPark(PlayerTypes ePlayer, PlotCoord,
                                const GameCore::Definition::BoostReference& kBoost) {
    TriggerBoost(kBoost, &Context::Globals::GetPlayer(ePlayer));
}

// Linux XP2 RVA 0x2844120
void Manager::CheckTurnNumber(const GameCore::Player::Instance* player,
                              const GameCore::Definition::BoostReference& kBoost) {
    const int iTurnRequired = kBoost->GetNumItems();
    const int iCurrentTurn = GetParent().GetCurrentGameTurn();
    if (iCurrentTurn >= iTurnRequired) TriggerBoost(kBoost, &Context::Globals::GetPlayer(player->GetID()));
}

// Linux XP2 RVA 0x2844540
void Manager::OnCampDestroyed(ImprovementTypes camp, const GameCore::Unit::Instance* unit,
                              const GameCore::Definition::BoostReference& kBoost) {
    const auto barbarianCamp = Context::Globals::GetMap()->GetImprovementBuilder().GetBarbarianCampImprovement();
    if (camp != barbarianCamp) return;
    TriggerBoost(kBoost, &Context::Globals::GetPlayer(unit->GetOwner()));
}

// Linux XP2 RVA 0x2844630
void Manager::OnCivsMet(GameCore::Player::Instance* first, GameCore::Player::Instance* second,
                        const GameCore::Definition::BoostReference& kBoost) {
    if (!first->IsMajor() || !second->IsMajor()) return;
    TriggerBoost(kBoost, first);
    TriggerBoost(kBoost, second);
}

// Linux XP2 RVA 0x2844b60
void Manager::OnResearchedTech(PlayerTypes player, TechTypes tech,
                               const GameCore::Definition::BoostReference& kBoost) {
    if (!kBoost->GetBoostingTechReference() || kBoost->GetBoostingTechReference()->GetCollectionIndex() != static_cast<uint32_t>(tech)) return;
    TriggerBoost(kBoost, &Context::Globals::GetPlayer(player));
}

// Linux XP2 RVA 0x2844bc0
void Manager::OnCulturvatedCivic(PlayerTypes player, CivicTypes civic,
                                 const GameCore::Definition::BoostReference& kBoost) {
    if (!kBoost->GetBoostingCivicReference() || kBoost->GetBoostingCivicReference()->GetCollectionIndex() != static_cast<uint32_t>(civic)) return;
    TriggerBoost(kBoost, &Context::Globals::GetPlayer(player));
}

// Linux XP2 RVA 0x2844ca0
void Manager::TriggerFromPlayer(PlayerTypes ePlayer, const GameCore::Definition::BoostReference& kBoost) {
    TriggerBoost(kBoost, &Context::Globals::GetPlayer(ePlayer));
}

// Linux XP2 RVA 0x2844cd0
void Manager::TriggerFromPlot(const GameCore::Map::Plot::Instance* plot,
                              const GameCore::Definition::BoostReference& kBoost) {
    if (plot->GetOwner() == PlayerTypes(-1)) return;
    TriggerBoost(kBoost, &Context::Globals::GetPlayer(plot->GetOwner()));
}

// Linux XP2 RVA 0x2844d20
void Manager::TriggerFromUnit(const GameCore::Unit::Instance* unit,
                              const GameCore::Definition::BoostReference& kBoost) {
    TriggerBoost(kBoost, &Context::Globals::GetPlayer(unit->GetOwner()));
}

// Linux XP2 RVA 0x2844e40
void Manager::OnArtifactExtracted(GameCore::Unit::Instance* unit,
                                  const GameCore::Definition::BoostReference& kBoost) {
    TriggerBoost(kBoost, &Context::Globals::GetPlayer(unit->GetOwner()));
}

// Linux XP2 RVA 0x2844e70
void Manager::OnHaveMajorityReligion(GameCore::City::Instance* city, ReligionTypes,
                                     const GameCore::Definition::BoostReference& kBoost) {
    auto& player = Context::Globals::GetPlayer(city->GetOwner());
    if (player.GetReligion().GetReligionInMajorityOfCities() != ReligionTypes(-1)) TriggerBoost(kBoost, &player);
}

// Linux XP2 RVA 0x2844ec0
void Manager::OnContinentDiscovered(PlayerTypes player, ContinentTypes,
                                    const GameCore::Definition::BoostReference& kBoost) {
    auto& current = Context::Globals::EditPlayer(player);
    if (current.HasFoundAnyNewContinent()) TriggerBoost(kBoost, &current);
}

} // namespace GameCore::Boost
