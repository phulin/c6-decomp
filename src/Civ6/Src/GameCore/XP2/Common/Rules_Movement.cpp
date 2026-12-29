#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/RiverAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementBuild.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Reconstruction/inc/GameCore/Rules/Movement/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Movement.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Route.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Movement.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Route_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Improvements.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/Shared/Base/ObjectPairingManager.h"
#include "Civ6/Src/GameCore/Core/Common/Rules_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Placement.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/FeatureRemovalTech.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/FeatureHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/Feature.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/Improvement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementTerritory.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementDefense.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Route.parts/Route.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.parts/Terrain.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.parts/Instance.inl"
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
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/FeatureAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/LandmassAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/ImprovementOwner.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/TerrainAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/UnitCount.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/RouteType.inl"
#include "Civ6/Src/GameCore/Core/Common/Route_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_SparseAttributeTable.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.parts/UnitContainer.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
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
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Placement.parts/ExpelOptions.inl"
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
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/OStream.inl"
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
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/District.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/Feature.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/Improvement.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Route.parts/Route.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.parts/Terrain.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.auto.inl"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Movement.parts/Values.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParameters.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/LayeredPlotCoord.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.inl"
#include "Reconstruction/auto/GameCore/Map/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.parts/Direction.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributes.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.inl"
#include "Civ6/Src/GameCore/Core/Common/Route_Instance.parts/Portal_Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/BeliefYield.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/CasusBelliData.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/Diplomacy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.parts/DiplomacyBlackboard.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictAndBuildingsCreateUnitWithAbilityByClass.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictCreateUnit.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictCreateYield.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/DistrictID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictUnlockCivic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictUnlockTech.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/Districts.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Improvements.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/ReligionBuildingYieldModifier.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/UnitID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.parts/Units.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Placement.parts/ExpelOptions.auto.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Rules_Movement.inl"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Movement_Shared.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.parts/Coordinates.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.parts/Hexspace_Functions.inl"

#include <algorithm>
#include <functional>

namespace GameCore::Rules::Movement {

// Linux XP2 RVA 0x2bece70
bool Instance::IsKindOf(uint type) const {
    if (type == 0 || type == 0xcd11f644) return true;
    return false;
}

// Linux XP2 RVA 0x2bece90
bool Instance::IsFinalKindOf(uint type) const {
    return type == 0xcd11f644;
}

// Linux XP2 RVA 0x2becf40
bool Instance::IsInEnemyZOC(GameCore::PlayerTypes player, GameCore::DomainTypes domain,
        GameCore::ReligionTypes religion, GameCore::LayeredPlotCoord location,
        const GameCore::Map::Plot::Instance* final_destination, bool will_be_stacked) {
    const auto& visibility = GameCore::Context::Globals::GetPlayerVisibility(player);
    const auto& map = GameCore::Map::GetInstance();
    const auto& units = map.GetUnits();
    auto& requesting_player = GameCore::Player::Manager::GetInstance().GetPlayer(player);
    const auto& diplomacy = requesting_player.GetDiplomacy();
    const auto layer = location.GetLayerID();
    bool found_improvement = false;
    // Linux XP2 RVA 0x2beebe0
    auto check_improvement = [&found_improvement, player, location, &diplomacy](
            const GameCore::Map::Plot::Instance* plot) {
        if (found_improvement || plot->GetImprovementType() == GameCore::ImprovementTypes(-1) ||
            plot->GetImprovementOwner() == GameCore::PlayerTypes(-1) || plot->IsImprovementPillaged() ||
            !diplomacy.IsAtWarWith(plot->GetImprovementOwner())) return;
        const auto* definition = GameCore::Definitions::GetImprovementDefinitions().Find(
            static_cast<uint32_t>(plot->GetImprovementType()));
        if (!definition) return;
        if (plot->GetLocation() == static_cast<const GameCore::PlotCoord&>(location)) {
            const auto* property = definition->FindProperty(0x7d27db83u);
            if (property && int(*property) > 0) found_improvement = true;
        } else {
            const auto* property = definition->FindProperty(0x8634aa0fu);
            if (property && int(*property) > 0) found_improvement = true;
        }
    };
    map.IterateNeighbors(location, 1, check_improvement);
    if (found_improvement) return true;
    bool found = false;
    for (int direction = 0; direction < 6; ++direction) {
        const auto* adjacent = map.GetAdjacentPlot(location, GameCore::DirectionTypes(direction));
        if (!adjacent) continue;
        const auto& attributes = adjacent->GetCityAttributes();
        const auto* district = GameCore::City::CManager::GetDistrict(attributes.GetDistrict());
        if (district && district->IsDefensible() && diplomacy.IsAtWarWith(adjacent->GetOwner())) {
            found = true;
            if (adjacent == final_destination && !will_be_stacked) return false;
            continue;
        }
        if (adjacent->IsRiverCrossing(GameCore::Map::Hexspace::Direction::TurnAround(direction)) &&
            !adjacent->IsCity()) continue;
        const auto& occupants = units.GetUnitsByIndex(adjacent->GetX(), adjacent->GetY(), units.GetLayerIDIndex(location.hLayerID));
        for (auto it = occupants.begin(); it != occupants.end(); ++it) {
            if (it->GetOwner() == player) continue;
            if (layer != 3 && !diplomacy.IsAtWarWith(it->GetOwner())) continue;
            const auto* unit = GameCore::Unit::CManager::GetUnit(*it);
            if (!unit || unit->IsDead() || unit->IsDelayedDeath() || unit->GetDomain() != domain) continue;
            const bool exertsZOC = layer == 3 ? unit->GetReligion().GetReligionType() != religion : unit->ExertsZOC();
            if (exertsZOC) {
                if (visibility.IsVisible(unit)) {
                    if (adjacent == final_destination && !will_be_stacked) return false;
                    found = true;
                }
            }
        }
    }
    return found;
}

// Linux XP2 RVA 0x2bed340
bool Instance::IsInEnemyZOC(GameCore::PlayerTypes player, GameCore::DomainTypes domain,
        GameCore::ReligionTypes religion, GameCore::LayeredPlotCoord location,
        GameCore::PlotCoord final_destination, bool will_be_stacked) {
    const auto* map = GameCore::Context::Globals::GetMap();
    const auto* destination = map->GetPlot(final_destination.x, final_destination.y);
    return IsInEnemyZOC(player, domain, religion, location, destination, will_be_stacked);
}

// Linux XP2 RVA 0x2bed3b0
bool Instance::IsRiverCrossing(const GameCore::Map::Plot::Instance* from,
        const GameCore::Map::Plot::Instance* to) {
    if (!from || !to || from->IsWater() || to->IsWater() || from->IsCity() || to->IsCity()) return false;
    auto* map = GameCore::Context::Globals::GetMap();
    if (!map) return false;
    const auto source = from->GetLocation();
    const auto destination = to->GetLocation();
    return from->IsRiverCrossing(map->GetDirectionToPlot(source, destination));
}

// Linux XP2 RVA 0x2bed460
bool Instance::IsBridgeBetweenPlots(const GameCore::Map::Plot::Instance* from,
        const GameCore::Map::Plot::Instance* to) {
    if (from && to) {
        if (!IsRiverCrossing(from, to)) return false;
        const bool fromSupportsBridge = from->IsRoute() && from->IsRouteBridged() && !from->IsRoutePillaged();
        const bool toSupportsBridge = to->IsRoute() && to->IsRouteBridged() && !to->IsRoutePillaged();
        return fromSupportsBridge && toSupportsBridge;
    }
    return false;
}

// Linux XP2 RVA 0x2bed4f0
GameCore::TerritoryTypes Instance::GetDiplomaticTerritory(GameCore::PlayerTypes player,
        const GameCore::Map::Plot::Instance* plot) {
    int territory = -1;
    if (player != GameCore::PlayerTypes(-1) && plot) {
        if (plot->GetOwner() == GameCore::PlayerTypes(-1)) {
            territory = 2;
        } else if (plot->GetOwner() == player) {
            territory = 1;
        } else {
            auto& requesting_player = GameCore::Context::Globals::GetPlayer(player);
            auto& owner_player = GameCore::Context::Globals::GetPlayer(plot->GetOwner());
            if (player == owner_player.GetInfluence().GetSuzerain()) {
                territory = 1;
            } else {
                territory = requesting_player.GetDiplomacy().HasAllied(plot->GetOwner()) ? 1 : 3;
            }
        }
    }
    return GameCore::TerritoryTypes(territory);
}

// Linux XP2 RVA 0x2bed5a0
void Instance::ToPlotCity(GameCore::Formation::MovementCost::Values& values) {
    if (values.pkToPlot && values.pkToPlot->IsCity()) {
        values.UpdateSoftMaximumCost(GameCore::FixedPoint(
            GameCore::Context::Globals::GetParameters()->CITY_MOVEMENT_COST()));
    }
}

// Linux XP2 RVA 0x2bed5f0
void Instance::ToPlotTerrain(GameCore::Formation::MovementCost::Values& values) {
    if (!values.pkToPlot) return;
    const auto* terrain = GameCore::Definitions::GetTerrainDefinitions().At(
        static_cast<uint32_t>(values.pkToPlot->GetTerrainType()));
    if (!terrain) return;
    if (values.pFormation->GetIgnoreCost(GameCore::TerrainTypes(terrain->GetCollectionIndex()))) {
        values.ChangeRegularCost(GameCore::FixedPoint(1));
    } else {
        values.ChangeRegularCost(GameCore::FixedPoint(terrain->GetMovementCost()));
    }
}

// Linux XP2 RVA 0x2bed680
void Instance::ToPlotFeature(GameCore::Formation::MovementCost::Values& values) {
    if (!values.pkToPlot) return;
    const auto* feature = GameCore::Definitions::GetFeatureDefinitions().At(
        static_cast<uint32_t>(values.pkToPlot->GetFeatureType()));
    if (!feature || values.pFormation->GetIgnoreCost(GameCore::FeatureTypes(feature->GetCollectionIndex()))) return;
    values.ChangeRegularCost(GameCore::FixedPoint(feature->GetMovementChange()));
}

// Linux XP2 RVA 0x2bed700
void Instance::ToPlotImprovement(GameCore::Formation::MovementCost::Values& values) {
    if (!values.pkToPlot) return;
    const auto* improvement = GameCore::Definitions::GetImprovementDefinitions().At(
        static_cast<uint32_t>(values.pkToPlot->GetImprovementType()));
    if (!improvement) return;
    values.ChangeRegularCost(GameCore::FixedPoint(improvement->GetMovementChange()));
}

// Linux XP2 RVA 0x2bed760
void Instance::AlongRoute(GameCore::Formation::MovementCost::Values& values) {
    if (!values.pkToPlot || !values.pkFromPlot) return;
    const bool bToRoute = values.pkToPlot->IsRoute() && !values.pkToPlot->IsRoutePillaged();
    const bool bFromRoute = values.pkFromPlot->IsRoute() && !values.pkFromPlot->IsRoutePillaged();
    if (!bToRoute || !bFromRoute) return;
    if (IsRiverCrossing(values.pkFromPlot, values.pkToPlot) &&
        !IsBridgeBetweenPlots(values.pkFromPlot, values.pkToPlot)) return;
    const auto* to_route = GameCore::Definitions::GetRouteDefinitions().At(
        static_cast<uint32_t>(values.pkToPlot->GetRouteType()));
    const auto* from_route = GameCore::Definitions::GetRouteDefinitions().At(
        static_cast<uint32_t>(values.pkFromPlot->GetRouteType()));
    if (!to_route || !from_route) return;
    const float to_cost = to_route->GetMovementCost();
    const float from_cost = from_route->GetMovementCost();
    const auto* route = to_cost > from_cost ? to_route : from_route;
    const auto movement_cost = GameCore::FixedPoint(route->GetMovementCost());
    values.UpdateSoftMaximumCost(movement_cost);
}

// Linux XP2 RVA 0x2bed890
void Instance::CrossingRiver(GameCore::Formation::MovementCost::Values& values) {
    if (!values.pkToPlot || !values.pkFromPlot || !IsRiverCrossing(values.pkFromPlot, values.pkToPlot) ||
        values.pFormation->GetIgnoreRivers()) return;
    values.ChangeRegularCost(GameCore::FixedPoint(
        GameCore::Context::Globals::GetParameters()->MOVEMENT_RIVER_COST()));
}

// Linux XP2 RVA 0x2bed8f0
void Instance::CrossingPortal(GameCore::Formation::MovementCost::Values& values) {
    if (!values.pkToPlot || !values.pkFromPlot) return;
    const auto& map = GameCore::Map::GetInstance();
    if (GameCore::Map::IsAdjacentPlotCoord(values.pkToPlot->GetLocation(), values.pkFromPlot->GetLocation(),
            map.GetGridWidth(), map.GetGridHeight(),
            map.IsWrapX(), map.IsWrapY())) return;
    const auto* portal = GameCore::Map::Route::Manager::Get().GetPortalAtPlot(values.pkFromPlot);
    if (!portal || !portal->HasExitAt(values.pkToPlot->GetLocation())) return;
    values.ChangeRegularCost(GameCore::FixedPoint(
        GameCore::Context::Globals::GetParameters()->MOVEMENT_PORTAL_COST()));
}

// Linux XP2 RVA 0x2bed9f0
void Instance::Embarking(GameCore::Formation::MovementCost::Values& values) {
    if (!values.pkToPlot || !values.pkFromPlot) return;
    if (!values.pFormation) return;
    if (!values.pFormation->CanEmbark()) return;
    bool destination_is_water = values.pkToPlot->IsWater();
    if (!destination_is_water) return;
    if (values.pkToPlot->HasCityAttributes()) {
        destination_is_water &= !values.pkToPlot->GetCityAttributes().IsDomainValid(values.pFormation->GetDomain());
    }
    if (!destination_is_water) return;
    if (values.pkFromPlot->IsWater()) return;
    bool free_embark = false;
    const auto from_type = values.pkFromPlot->GetCityAttributes().GetDistrictType();
    const auto to_type = values.pkToPlot->GetCityAttributes().GetDistrictType();
    if (from_type != GameCore::DistrictTypes(-1) && values.pkFromPlot->GetCityAttributes().IsDistrictComplete()) {
        free_embark = GameCore::Definitions::GetDistrictDefinitions().At(
            static_cast<uint32_t>(from_type))->IsFreeEmbark();
    }
    if (to_type != GameCore::DistrictTypes(-1) && values.pkFromPlot->GetCityAttributes().IsDistrictComplete()) {
        free_embark = GameCore::Definitions::GetDistrictDefinitions().At(
            static_cast<uint32_t>(to_type))->IsFreeEmbark();
    }
    if (!free_embark) free_embark = values.pFormation->GetIgnoreShores();
    if (!free_embark) {
        values.ChangeRegularCost(GameCore::FixedPoint(
            GameCore::Context::Globals::GetParameters()->MOVEMENT_EMBARK_COST()));
    }
    if (values.xBaseMoves < values.xMovesRemaining) {
        values.ChangeToPlotExitCost(values.xMovesRemaining - values.xBaseMoves);
    }
}

// Linux XP2 RVA 0x2bedbb0
void Instance::Disembarking(GameCore::Formation::MovementCost::Values& values) {
    if (!values.pkToPlot || !values.pkFromPlot) return;
    if (!values.pFormation) return;
    if (!values.pFormation->CanEmbark()) return;
    bool bFromPlotIsWater = values.pkFromPlot->IsWater();
    if (bFromPlotIsWater) {
        if (values.pkFromPlot->HasCityAttributes() &&
            values.pkFromPlot->GetCityAttributes().IsDomainValid(values.pFormation->GetDomain())) {
            bFromPlotIsWater = false;
        }
    }
    const bool bDisembarking = !values.pkToPlot->IsWater() && bFromPlotIsWater;
    if (bDisembarking) {
        const auto from_type = values.pkFromPlot->GetCityAttributes().GetDistrictType();
        const auto to_type = values.pkToPlot->GetCityAttributes().GetDistrictType();
        bool free_embark = false;
        if (from_type != GameCore::DistrictTypes(-1) && values.pkFromPlot->GetCityAttributes().IsDistrictComplete()) {
            free_embark = GameCore::Definitions::GetDistrictDefinitions().At(
                static_cast<uint32_t>(from_type))->IsFreeEmbark();
        }
        if (to_type != GameCore::DistrictTypes(-1) && values.pkFromPlot->GetCityAttributes().IsDistrictComplete()) {
            free_embark = GameCore::Definitions::GetDistrictDefinitions().At(
                static_cast<uint32_t>(to_type))->IsFreeEmbark();
        }
        if (!free_embark) free_embark = values.pFormation->GetIgnoreShores();
        if (!free_embark) {
            values.ChangeRegularCost(GameCore::FixedPoint(
                GameCore::Context::Globals::GetParameters()->MOVEMENT_EMBARK_COST()));
        }
        if (values.xBaseMoves < values.xMovesRemaining) {
            values.ChangeToPlotExitCost(values.xMovesRemaining - values.xBaseMoves);
        }
    }
}

// Linux XP2 RVA 0x2bedd70
bool Instance::CanEmbarkTo(const GameCore::Formation::Instance* formation,
        const GameCore::Map::Plot::Instance* from, const GameCore::Map::Plot::Instance* to,
        bool override_embarked_check) {
    if (formation->IsEmbarked() && !override_embarked_check) return false;
    if (!to->IsWater()) return false;
    if (!formation->CanEmbark()) return false;
    if (!from->IsAdjacentToShallowWater()) return false;
    GameCore::DirectionTypes direction = GameCore::Context::Globals::GetMap()->GetDirectionToPlot(
        from->GetLocation(), to->GetLocation());
    bool is_cliff_crossing = from->IsCliffCrossing(direction);
    if (is_cliff_crossing && !from->IsCity() &&
        !to->IsCity() && !formation->GetIgnoreCliffs()) return false;
    return GameCore::Unit::Placement::IsValidLocation(formation, to->GetLocation(), 1, nullptr,
        0x7fffffff, std::function<bool(const GameCore::Map::Plot::Instance*, const GameCore::Unit::Instance*,
            const GameCore::Definition::Unit*)>{}) == 1;
}

// Linux XP2 RVA 0x2bedeb0
bool Instance::CanDisembarkTo(const GameCore::Formation::Instance* formation,
        const GameCore::Map::Plot::Instance* from, const GameCore::Map::Plot::Instance* to,
        bool override_embarked_check, bool break_mixed_formation) {
    if (!formation->CanEmbark()) return false;
    if ((!formation->IsEmbarked() && !override_embarked_check) ||
        !from->IsWater()) return false;
    if (!from->IsAdjacentToLand()) return false;
    GameCore::DirectionTypes direction = GameCore::Context::Globals::GetMap()->GetDirectionToPlot(
        from->GetLocation(), to->GetLocation());
    bool is_cliff_crossing = from->IsCliffCrossing(direction);
    if (is_cliff_crossing && !from->IsCity() &&
        !to->IsCity() && !formation->GetIgnoreCliffs()) return false;
    return GameCore::Unit::Placement::IsValidLocation(formation, to->GetLocation(),
        (break_mixed_formation ? 128u : 0u) | 1u, nullptr, 0x7fffffff,
        std::function<bool(const GameCore::Map::Plot::Instance*, const GameCore::Unit::Instance*,
            const GameCore::Definition::Unit*)>{}) == 1;
}

// Linux XP2 RVA 0x2bee850
bool Instance::IsOccupiedByEnemy(GameCore::PlayerTypes player, int plot_id, bool major_only) {
    auto& owner = GameCore::Context::Globals::GetPlayer(player);
    const auto* map = GameCore::Context::Globals::GetMap();
    const auto* plot = map->GetPlot(plot_id);
    if (plot) {
        const auto& list = map->GetUnits().GetUnits(plot->GetLocation(), uint(0));
        for (auto it = list.begin(); it != list.end(); ++it) {
            const auto* unit = GameCore::Unit::CManager::GetUnit(*it);
            if (!unit || unit->IsDelayedDeath() || !unit->IsCombat()) continue;
            if (!owner.IsAtWarWith(unit->GetOwner())) continue;
            if (major_only && !owner.IsMajor()) continue;
            return true;
        }
        return false;
    }
    return false;
}

// Linux XP2 RVA 0x2bee230
bool Instance::GetReBaseLocations(const GameCore::Unit::Instance* unit,
        const GameCore::Map::Plot::Instance* current_base,
        eastl::vector<unsigned int, eastl::allocator>& target_plots) {
    if (!unit) return false;
    if (!current_base) return false;
    auto& player = GameCore::Context::Globals::GetPlayer(unit->GetOwner());
    auto& pairing = GameCore::ObjectPairing::Manager::GetInstance();
    const auto* map = GameCore::Context::Globals::GetMap();
    const auto& current_location = current_base->GetLocation();
    const auto& visibility = GameCore::Context::Globals::GetPlayerVisibility(unit->GetOwner());
    const auto range = unit->GetMaxMoves() * 2;
    const auto& districts = player.GetDistricts().GetList();
    for (auto it = districts.Begin(); it != districts.End(); it++) {
        if (!it->IsComplete() || it->IsPillaged() ||
            it->IsMarkedForDelete() || it->GetCity()->IsDelayedDeath()) continue;
        if (IsOccupiedByEnemy(it->GetOwner(), current_base->GetIndex(), true)) continue;
        if (!(it->GetComponentID() == pairing.GetParent(unit->GetComponentID())) &&
            it->GetAirSlots() <= pairing.GetNumChildren(it->GetComponentID())) continue;
        const auto distance = map->GetPlotDistance(it->GetLocation(), current_location);
        if (distance > range) continue;
        const auto& district_location = it->GetLocation();
        if (district_location == unit->GetLocation()) {
            if (unit->GetActivityType() == GameCore::UnitActivityTypes(0x5ff1bbdf)) {
                target_plots.push_back(it->GetPlot()->GetIndex());
            }
        } else {
            target_plots.push_back(it->GetPlot()->GetIndex());
        }
    }

    const auto& units = player.GetUnits().GetList();
    for (auto it = units.Begin(); it != units.End(); it++) {
        if (!(it->GetComponentID() == pairing.GetParent(unit->GetComponentID())) &&
            it->GetAirSlots() <= pairing.GetNumChildren(it->GetComponentID())) continue;
        if (map->GetPlotDistance(it->GetLocation(), current_location) > range) continue;
        if (it->GetLocation() == unit->GetLocation()) {
            if (unit->GetActivityType() == GameCore::UnitActivityTypes(0x5ff1bbdf)) {
                target_plots.push_back(it->GetPlot()->GetIndex());
            }
        } else {
            target_plots.push_back(it->GetPlot()->GetIndex());
        }
    }

    // Linux XP2 RVA 0x2beedb0
    auto visit = [unit, &target_plots, map, range, &current_location, &player, &pairing, &visibility](
            const GameCore::Map::Plot::Instance* plot) {
        if (!visibility.IsVisible(plot->GetLocation())) return;
        if (map->GetPlotDistance(current_location, plot->GetLocation()) > range) return;
        if (plot->GetImprovementType() == GameCore::ImprovementTypes(-1)) return;
        if (plot->GetImprovementOwner() != unit->GetOwner() || plot->IsImprovementPillaged()) return;
        if (player.GetImprovements().IsOccupiedByEnemy(static_cast<int>(plot->GetImprovementType()))) return;
        const auto& definition = GameCore::Definitions::GetImprovementDefinitions().At(
            static_cast<uint32_t>(plot->GetImprovementType()));
        const auto air_slots = definition->GetAirSlots();
        if (air_slots <= 0) return;
        const auto id = plot->GetImprovementID();
        if (!(id == pairing.GetParent(unit->GetComponentID())) &&
            air_slots <= pairing.GetNumChildren(id)) return;
        if (plot->GetLocation() == unit->GetLocation()) {
            if (unit->GetActivityType() == GameCore::UnitActivityTypes(0x5ff1bbdf))
                target_plots.push_back(plot->GetIndex());
        } else {
            target_plots.push_back(plot->GetIndex());
        }
    };
    map->IterateNeighbors(current_location, range, visit);
    return target_plots.size() != 0;
}

// Linux XP2 RVA 0x2bedff0
GameCore::PlotCoord Instance::GetBestRetreatLocation(const GameCore::Unit::Instance* unit,
        GameCore::Player::CityID offlimits_city) {
    GameCore::PlotCoord best;
    best.SetInvalid();
    const auto* map = GameCore::Context::Globals::GetMap();
    if (unit) {
        if (!map) return best;
        const auto& player = GameCore::Context::Globals::GetPlayer(unit->GetOwner());
        const auto& districts = player.GetDistricts().GetList();
        int distance = 0x7fffffff;
        for (const auto& district : districts) {
            const auto* plot = district.GetPlot();
            GameCore::Player::CityID city(district.GetOwner(), district.GetCityID());
            if (plot && plot->GetOwner() == unit->GetOwner() ||
                !(plot->GetLocation() != unit->GetLocation()) ||
                !(city != offlimits_city)) {
                if (unit->GetDomain() != GameCore::DomainTypes(0) && !plot->IsCity()) continue;
                GameCore::PlotCoord location = plot->GetLocation();
                if (GameCore::Unit::Placement::IsValidLocation(unit, location, 0, nullptr,
                        0x7fffffff, std::function<bool(const GameCore::Map::Plot::Instance*, const GameCore::Unit::Instance*,
                            const GameCore::Definition::Unit*)>{}) != 1) continue;
                int candidate = map->GetPlotDistance(unit->GetLocation(), location);
                if (candidate < distance) {
                    best = location;
                    distance = candidate;
                }
            }
        }
        return best;
    }
    return best;
}

// Linux XP2 RVA 0x2bee9c0
bool Instance::CanDropOnLocation(const GameCore::Unit::Instance* unit, const GameCore::PlotCoord location) {
    if (!location.IsValid()) return false;
    auto* map = GameCore::Context::Globals::GetMap();
    const auto& list = map->GetUnits().GetUnits(location, unit->GetLocationLayer());
    auto it = list.begin();
    if (it != list.end()) {
        const auto* other = GameCore::Unit::CManager::GetUnit(*it);
        unsigned int count = 0;
        if (other) {
            if (other->GetOwner() == unit->GetOwner()) {
                count = GameCore::Unit::Placement::AreUnitsOfSameType(unit, other, false);
            } else {
                const auto* definition = other->GetDefinition();
                if (definition && !definition->IsMakeTradeRoute() && !definition->IsSpy()) return false;
            }
        }
        return count < GameCore::Context::Globals::GetParameters()->PLOT_UNIT_LIMIT();
    }
    return true;
}

static Instance* ms_pkInstance = nullptr;

// Linux XP2 RVA 0x2becde0
IInstance* Create() {
    if (!ms_pkInstance) {
        ms_pkInstance = new (Platform::GetMemBlockType(),
            C6_SRC_XP2_COMMON("Rules_Movement.cpp"),
            48, 51, 0) Instance;
    }
    return ms_pkInstance;
}

// Linux XP2 RVA 0x2bece60
Instance& Get() { return *ms_pkInstance; }

// Linux XP2 RVA 0x2beced0
void Instance::Read(::Serialization::IStream& stream) { stream >> m_uiLastReadVersion; }

// Linux XP2 RVA 0x2becef0
void Instance::Initialize() { m_uiLastReadVersion = 0; }

// Linux XP2 RVA 0x2becf10
void Instance::Uninitialize() {
    delete ms_pkInstance;
    ms_pkInstance = nullptr;
}

// Linux XP2 RVA 0x2becea0
Instance::Instance() : m_uiLastReadVersion(0) {}

} // namespace GameCore::Rules::Movement

// Linux XP2 RVA 0x2becee0
void GameCore::Rules::Movement::Instance::Write(::Serialization::OStream &) {}

// Linux XP2 RVA 0x2becf00
void GameCore::Rules::Movement::Instance::InitializePostLoad() {
}
