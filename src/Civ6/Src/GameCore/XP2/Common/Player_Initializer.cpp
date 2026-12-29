#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitTypeHash.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Initializer.h"

#include <cmath>

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BonusMinorStartingUnit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Difficulty.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_MajorStartingUnit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartEra.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartEra_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartingBoostedCivic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartingBoostedTechnology.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartingBuilding.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartingCivic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartingGovernment.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.parts/UnitContainer.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Reconstruction/inc/GameCore/Rules/Units/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Units.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Unit_CManager.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "CivTech/Libs/Types/Types_Vector.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/CivicCosts.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/Civic.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/CivicReferences.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitAiInfoCollection.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Signals.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstanceIsPlot.inl"
#include "Reconstruction/src/GameCore/Map/PlotIndex.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstancePlotXY.inl"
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
#include "Civ6/Src/GameCore/Shared/Signals.parts/CollectorDefault.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.parts/Treasury.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.parts/TreasuryUnitMaintenance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.parts/Units.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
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
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValueLoad.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValueShrinkToFit.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate2.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_BlockAllocator.parts/BlockAllocator.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/BufferVector.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/ConstHashTableForwardIterator.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Map.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/Building.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/Civic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Difficulty.parts/Difficulty.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/District.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.parts/Era.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government.parts/Government.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartEra.parts/StartEra.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartingCivic.parts/StartingCivic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/Technology.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.auto.inl"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/LayeredPlotCoord.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/BeliefYield.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/BuildingFavor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/CultureBombTrigger.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictAndBuildingsCreateUnitWithAbilityByClass.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictCreateUnit.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictCreateYield.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictUnlockCivic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictUnlockTech.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/Districts.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/FeatureUnlock.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/GreatWorkObjectTourismModifier.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/PolicyFavor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/ReligionBuildingYieldModifier.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/TourismIntoFavor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.parts/Treasury.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/UnitID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.parts/Units.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Units_Shared.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitReplace.h"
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
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.auto.inl"

namespace GameCore::Player {

// Linux XP2 RVA 0x2b2b000
void Initializer::InitializeStartingState(GameCore::Player::Instance * pkInstance,
    GameCore::Configuration::Game::Instance & kConfig) {
    GameCore::EraTypes eEraType = pkInstance->GetEra();
    if (eEraType == static_cast<GameCore::EraTypes>(-1)) return;

    GameCore::Definition::EraReference eraRef =
        GameCore::Definitions::GetEraDefinitions().Find(static_cast<uint>(eEraType));
    GameCore::Definition::StartEraReference eraStartRef =
        GameCore::Definitions::GetStartEraDefinitions().Find(static_cast<uint>(eEraType));
    GameCore::Definition::StartEra_XP2Reference eraStartRefXP2 =
        GameCore::Definitions::GetStartEra_XP2Definitions().Find(eraStartRef->GetTypeHash());
    GameCore::PlotCoord kStartPlot = pkInstance->GetStartingValues().GetLocation();

    pkInstance->EditTreasury().ChangeGoldBalance(FixedPointT<8u>(
        GameCore::Rules::Economic::Get().AdjustForGameSpeed(eraStartRef->GetGold())));
    pkInstance->EditReligion().ChangeFaithBalance(FixedPointT<8u>(
        GameCore::Rules::Economic::Get().AdjustForGameSpeed(eraStartRef->GetFaith())));

    int iIndex = eraRef->GetChronologyIndex();
    BoostCivics(kConfig, pkInstance);
    BoostTechs(kConfig, pkInstance);
    if (iIndex > 1) {
        pkInstance->EditTechs().SetAllTechsByPreviousEra(eEraType);
        pkInstance->EditCulture().SetAllCivicsByPreviousEra(eEraType);
    }

    bool bHasUnitOrCity = true;
    if (pkInstance->GetUnits().GetCount() == 0) {
        bHasUnitOrCity = pkInstance->GetCities().GetCount() != 0;
    }

    if (pkInstance->IsMajor()) {
        if (!bHasUnitOrCity) {
            bool bFirstUnit = true;
            const GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::MajorStartingUnit> & pMajorStartingUnits =
                eraRef->GetMajorStartingUnitCollection();
            for (const GameCore::Definition::MajorStartingUnit * const & startUnit : pMajorStartingUnits) {
                if (!startUnit) continue;
                if (pkInstance->IsHuman() && startUnit->IsAiOnly()) continue;
                const GameCore::Definition::Unit * const pStartUnitRef = startUnit->GetUnitReference();
                if (!pStartUnitRef) continue;

                const GameCore::UnitTypes eUnit =
                    static_cast<GameCore::UnitTypes>(pStartUnitRef->GetCollectionIndex());
                int iQuantity = startUnit->GetQuantity();
                if (startUnit->GetDifficultyReference()) {
                    if (static_cast<uint>(pkInstance->GetHandicap()) <
                        startUnit->GetDifficultyReference()->GetCollectionIndex()) continue;
                    iQuantity += static_cast<int>(std::floor(
                        (static_cast<uint>(pkInstance->GetHandicap()) -
                            startUnit->GetDifficultyReference()->GetCollectionIndex()) *
                        startUnit->GetDifficultyDelta()));
                }

                if (startUnit->IsOnDistrictCreated()) {
                    GameCore::DistrictTypes foundDistrict =
                        static_cast<GameCore::DistrictTypes>(startUnit->GetDistrictHash());
                    pkInstance->EditUnits().ChangeAddOnDistrictFounding(
                        static_cast<uint>(foundDistrict), pStartUnitRef->GetUnitTypeHash(), iQuantity);
                    continue;
                }
                if (iQuantity <= 0) continue;

                for (int iI = 0; iI < iQuantity; ++iI) {
                    const GameCore::Player::Instance & kPlayer =
                        GameCore::Context::Globals::GetPlayer(pkInstance->GetID());
                    static_cast<void>(kPlayer);
                    GameCore::Unit::Instance * pUnit;
                    if (GameCore::Rules::Units::Get().GetAvailableUpgrade(pStartUnitRef, pkInstance) !=
                        static_cast<GameCore::UnitTypes>(-1)) {
                        GameCore::UnitTypes eNewUnit =
                            GameCore::Rules::Units::Get().GetAvailableUpgrade(pStartUnitRef, pkInstance);
                        pUnit = GameCore::Unit::Manager::Edit().InitUnit(
                            pkInstance, pkInstance->GetUnits().GetBuildUnit(eNewUnit), kStartPlot);
                    } else {
                        pUnit = GameCore::Unit::Manager::Edit().InitUnit(
                            pkInstance, pkInstance->GetUnits().GetBuildUnit(eUnit), kStartPlot);
                    }
                    if (!pUnit) continue;

                    if (bFirstUnit) {
                        bFirstUnit = false;
                        continue;
                    }

                    bool bOverstacked = startUnit->IsNotStartTile();
                    if (!bOverstacked && !startUnit->GetUnitReference()->IsMakeTradeRoute()) {
                        const GameCore::Map::ComponentIDFixedVector & plotUnits =
                            GameCore::Context::Globals::GetMap()->GetUnits().GetUnits(
                                kStartPlot, pUnit->GetLocationLayer());
                        for (const GameCore::Player::ComponentID & plotUnitId : plotUnits) {
                            if (plotUnitId.GetOwner() != pkInstance->GetID()) {
                                bOverstacked = true;
                                break;
                            }
                            if (plotUnitId != pUnit->GetComponentID() &&
                                GameCore::Unit::Placement::AreUnitsOfSameType(
                                    pUnit, GameCore::Unit::CManager::GetUnit(plotUnitId), false)) {
                                bOverstacked = true;
                                break;
                            }
                        }
                    }
                    if (bOverstacked) {
                        GameCore::PlotCoord kNewCoord;
                        auto eResult = GameCore::Unit::Placement::IsValidLocation(
                            pUnit, kStartPlot, 0x20, &kNewCoord, 2, {});
                        if (eResult == 2) GameCore::Unit::Placement::Set(pUnit, kNewCoord, 0, 0);
                    }
                    GameCore::Context::Globals::GetGame()->GetSignals().OnUnitInitialized.Dispatch(pUnit, nullptr);
                }
            }
        }

        pkInstance->EditStats().UpdateMaxMeleeStrengthTrained(eraStartRef->GetStartingMeleeStrengthMajor());
        pkInstance->EditStats().UpdateMaxRangedStrengthTrained(eraStartRef->GetStartingRangedStrengthMajor());
        if (eraStartRefXP2) {
            pkInstance->EditStats().ChangeDiplomaticVictoryPointsBasedOnTooltip(
                "LOC_DVP_TOOLTIP_OTHER_SOURCES", eraStartRefXP2->GetDiploVP());
        }
    } else {
        if (!bHasUnitOrCity) {
            const uint unitHash = GameCore::Utilities::MakeHash("UNIT_SETTLER");
            const GameCore::Definition::Unit * const pUnitInfo =
                GameCore::Definitions::GetUnitDefinitions().Find(unitHash);
            if (pUnitInfo) {
                GameCore::Unit::Instance * pkSettler =
                    GameCore::Unit::Manager::Edit().InitUnit(pkInstance, "UNIT_SETTLER", kStartPlot);
                if (pkSettler) {
                    GameCore::Context::Globals::GetGame()->GetSignals().OnUnitInitialized.Dispatch(pkSettler, nullptr);
                }

                const GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BonusMinorStartingUnit> & pMinorStartingUnits =
                    eraRef->GetBonusMinorStartingUnitCollection();
                for (const GameCore::Definition::BonusMinorStartingUnit * bonusUnitRef : pMinorStartingUnits) {
                    if (!bonusUnitRef) continue;
                    const GameCore::Definition::Unit * unitRef = bonusUnitRef->GetUnitReference();
                    if (!unitRef) continue;
                    const GameCore::UnitTypes eUnit =
                        static_cast<GameCore::UnitTypes>(unitRef->GetCollectionIndex());
                    int iQuantity = bonusUnitRef->GetQuantity();
                    if (bonusUnitRef->GetDifficultyReference()) {
                        if (static_cast<uint>(pkInstance->GetHandicap()) <
                            bonusUnitRef->GetDifficultyReference()->GetCollectionIndex()) continue;
                        iQuantity += static_cast<int>(std::floor(
                            (static_cast<uint>(pkInstance->GetHandicap()) -
                                bonusUnitRef->GetDifficultyReference()->GetCollectionIndex()) *
                            bonusUnitRef->GetDifficultyDelta()));
                    }

                    if (bonusUnitRef->IsOnDistrictCreated()) {
                        GameCore::DistrictTypes foundDistrict =
                            static_cast<GameCore::DistrictTypes>(bonusUnitRef->GetDistrictHash());
                        pkInstance->EditUnits().ChangeAddOnDistrictFounding(
                            static_cast<uint>(foundDistrict), unitRef->GetUnitTypeHash(), iQuantity);
                        continue;
                    }
                    if (iQuantity <= 0) continue;

                    for (int iI = 0; iI < iQuantity; ++iI) {
                        GameCore::Unit::Instance * pUnit = GameCore::Unit::Manager::Edit().InitUnit(
                            pkInstance, pkInstance->GetUnits().GetBuildUnit(eUnit), kStartPlot);
                        GameCore::PlotCoord kNewCoord;
                        auto eResult = GameCore::Unit::Placement::IsValidLocation(
                            pUnit, kStartPlot, 0x20, &kNewCoord, 1, {});
                        if (eResult == 2) GameCore::Unit::Placement::Set(pUnit, kNewCoord, 0, 0);
                        GameCore::Context::Globals::GetGame()->GetSignals().OnUnitInitialized.Dispatch(pUnit, nullptr);
                    }
                }
            }
        }

        pkInstance->EditStats().UpdateMaxMeleeStrengthTrained(eraStartRef->GetStartingMeleeStrengthMinor());
        pkInstance->EditStats().UpdateMaxRangedStrengthTrained(eraStartRef->GetStartingRangedStrengthMinor());
    }

    const GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingGovernment> & pStartingGovernment =
        eraRef->GetStartingGovernmentCollection();
    for (const GameCore::Definition::StartingGovernment * it : pStartingGovernment) {
        const GameCore::Definition::Government * govRef = it->GetGovernmentReference();
        if (!govRef) continue;
        const GameCore::GovernmentTypes eGovernment =
            static_cast<GameCore::GovernmentTypes>(govRef->GetCollectionIndex());
        if (eGovernment == static_cast<GameCore::GovernmentTypes>(-1) || it->IsChange()) continue;
        pkInstance->EditCulture().SetCurrentGovernment(eGovernment);
    }

    const GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingCivic> & pStartingCivic =
        eraRef->GetStartingCivicCollection();
    for (const GameCore::Definition::StartingCivic * it : pStartingCivic) {
        const GameCore::Definition::Civic * civicRef = it->GetCivicReference();
        if (!civicRef) continue;
        const GameCore::CivicTypes eCivic = static_cast<GameCore::CivicTypes>(civicRef->GetCollectionIndex());
        if (eCivic == static_cast<GameCore::CivicTypes>(-1)) continue;
        pkInstance->EditCulture().SetProgressingCivic(eCivic, {});
    }
}

// Linux XP2 RVA 0x2b2bae0
void Initializer::BoostCivics(const GameCore::Configuration::Game::Instance & kConfig,
    GameCore::Player::Instance * kPlayer) {
    const GameCore::EraTypes eEra = GameCore::Types::GetIndex(kConfig.GetStartEra());
    const GameCore::Definition::EraReference eraRef =
        GameCore::Definitions::GetEraDefinitions().Find(static_cast<uint>(eEra));
    if (!eraRef) return;
    const GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBoostedCivic> & pBoostedCivics =
        eraRef->GetStartingCivicBoostedCollection();
    for (const GameCore::Definition::StartingBoostedCivic * it : pBoostedCivics) {
        const GameCore::Definition::Civic * civicRef = it->GetCivicReference();
        if (civicRef) {
            const GameCore::CivicTypes eCivic = static_cast<GameCore::CivicTypes>(civicRef->GetCollectionIndex());
            kPlayer->EditCulture().TriggerBoost(eCivic, GameCore::NO_BOOST_SOURCE);
        }
    }
}

// Linux XP2 RVA 0x2b2bb90
void Initializer::BoostTechs(const GameCore::Configuration::Game::Instance & kConfig,
    GameCore::Player::Instance * kPlayer) {
    const GameCore::EraTypes eEra = GameCore::Types::GetIndex(kConfig.GetStartEra());
    const GameCore::Definition::EraReference eraRef =
        GameCore::Definitions::GetEraDefinitions().Find(static_cast<uint>(eEra));
    if (!eraRef) return;
    const GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBoostedTechnology> & pBoostedTechs =
        eraRef->GetStartingTechnologyBoostedCollection();
    for (const GameCore::Definition::StartingBoostedTechnology * it : pBoostedTechs) {
        const GameCore::Definition::Technology * techRef = it->GetTechnologyReference();
        if (techRef) {
            const GameCore::TechTypes eTech = static_cast<GameCore::TechTypes>(techRef->GetCollectionIndex());
            kPlayer->EditTechs().TriggerBoost(eTech, GameCore::NO_BOOST_SOURCE);
        }
    }
}

// Linux XP2 RVA 0x2b2bc40
bool Initializer::ObsoleteWonders(const GameCore::Configuration::Game::Instance & kConfig,
    GameCore::Player::Instance * kPlayer, GameCore::BuildingTypes eBuilding) {
    const GameCore::EraTypes eEra = GameCore::Types::GetIndex(kConfig.GetStartEra());
    const GameCore::Definition::EraReference eraRef =
        GameCore::Definitions::GetEraDefinitions().Find(static_cast<uint>(eEra));
    if (eraRef) {
        const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> & pBuildings =
            GameCore::Definitions::GetBuildingDefinitions();
        const GameCore::Definition::Building * const buidingDef =
            GameCore::Definitions::GetBuildingDefinitions().Find(static_cast<uint>(eBuilding));
        if (!buidingDef) return false;
        const uint eraHash = GameCore::Utilities::MakeHash(buidingDef->GetObsoleteEra());
        const GameCore::Definition::EraReference buildingEraRef =
            GameCore::Definitions::GetEraDefinitions().Find(eraHash);
        if (buildingEraRef && eraRef->GetChronologyIndex() >= buildingEraRef->GetChronologyIndex())
            return true;
    }
    return false;
}

// Linux XP2 RVA 0x2b2bcd0
int Initializer::GetStartingCapitalPopulation(const GameCore::Configuration::Game::Instance & kConfig) {
    const GameCore::EraTypes eEra = GameCore::Types::GetIndex(kConfig.GetStartEra());
    const GameCore::Definition::StartEraReference startEraRef =
        GameCore::Definitions::GetStartEraDefinitions().Find(static_cast<uint>(eEra));
    return startEraRef ? startEraRef->GetStartingPopulationCapital() : 1;
}

// Linux XP2 RVA 0x2b2bd10
int Initializer::GetStartingOtherPopulation(const GameCore::Configuration::Game::Instance & kConfig) {
    const GameCore::EraTypes eEra = GameCore::Types::GetIndex(kConfig.GetStartEra());
    const GameCore::Definition::StartEraReference startEraRef =
        GameCore::Definitions::GetStartEraDefinitions().Find(static_cast<uint>(eEra));
    return startEraRef ? startEraRef->GetStartingPopulationOtherCities() : 1;
}

// Linux XP2 RVA 0x2b2bd50
int Initializer::GetStartingCapitalHousing(const GameCore::Configuration::Game::Instance & kConfig) {
    const GameCore::EraTypes eEra = GameCore::Types::GetIndex(kConfig.GetStartEra());
    const GameCore::Definition::StartEraReference startEraRef =
        GameCore::Definitions::GetStartEraDefinitions().Find(static_cast<uint>(eEra));
    return startEraRef ? startEraRef->GetStartingHousingCapital() : 1;
}

// Linux XP2 RVA 0x2b2bd90
int Initializer::GetStartingOtherHousing(const GameCore::Configuration::Game::Instance & kConfig) {
    const GameCore::EraTypes eEra = GameCore::Types::GetIndex(kConfig.GetStartEra());
    const GameCore::Definition::StartEraReference startEraRef =
        GameCore::Definitions::GetStartEraDefinitions().Find(static_cast<uint>(eEra));
    return startEraRef ? startEraRef->GetStartingHousingOtherCities() : 1;
}

// Linux XP2 RVA 0x2b2bdd0
int Initializer::GetStartingCapitalAmenities(const GameCore::Configuration::Game::Instance & kConfig) {
    const GameCore::EraTypes eEra = GameCore::Types::GetIndex(kConfig.GetStartEra());
    const GameCore::Definition::StartEraReference startEraRef =
        GameCore::Definitions::GetStartEraDefinitions().Find(static_cast<uint>(eEra));
    return startEraRef ? startEraRef->GetStartingAmenitiesCapital() : 0;
}

// Linux XP2 RVA 0x2b2be00
int Initializer::GetStartingOtherAmenities(const GameCore::Configuration::Game::Instance & kConfig) {
    const GameCore::EraTypes eEra = GameCore::Types::GetIndex(kConfig.GetStartEra());
    const GameCore::Definition::StartEraReference startEraRef =
        GameCore::Definitions::GetStartEraDefinitions().Find(static_cast<uint>(eEra));
    return startEraRef ? startEraRef->GetStartingAmenitiesOtherCities() : 0;
}

// Linux XP2 RVA 0x2b2be30
int Initializer::GetNumTiles(const GameCore::Configuration::Game::Instance & kConfig) {
    const GameCore::EraTypes eEra = GameCore::Types::GetIndex(kConfig.GetStartEra());
    const GameCore::Definition::StartEraReference startEraRef =
        GameCore::Definitions::GetStartEraDefinitions().Find(static_cast<uint>(eEra));
    return startEraRef ? startEraRef->GetTiles() : 0;
}

// Linux XP2 RVA 0x2b2be60
bool Initializer::GetIgnoreGoodyHutTurn(const GameCore::Configuration::Game::Instance & kConfig) {
    const GameCore::EraTypes eEra = GameCore::Types::GetIndex(kConfig.GetStartEra());
    const GameCore::Definition::StartEraReference startEraRef =
        GameCore::Definitions::GetStartEraDefinitions().Find(static_cast<uint>(eEra));
    if (startEraRef) return startEraRef->IsIgnoreGoodyHutTurn();
    return false;
}

// Linux XP2 RVA 0x2b2be90
int Initializer::GetGrowthRate(const GameCore::Configuration::Game::Instance & kConfig) {
    const GameCore::EraTypes eEra = GameCore::Types::GetIndex(kConfig.GetStartEra());
    const GameCore::Definition::StartEraReference startEraRef =
        GameCore::Definitions::GetStartEraDefinitions().Find(static_cast<uint>(eEra));
    return startEraRef ? startEraRef->GetGrowthRate() : 1;
}

// Linux XP2 RVA 0x2b2bed0
int Initializer::GetProductionRate(const GameCore::Configuration::Game::Instance & kConfig) {
    const GameCore::EraTypes eEra = GameCore::Types::GetIndex(kConfig.GetStartEra());
    const GameCore::Definition::StartEraReference startEraRef =
        GameCore::Definitions::GetStartEraDefinitions().Find(static_cast<uint>(eEra));
    return startEraRef ? startEraRef->GetProductionRate() : 1;
}

// Linux XP2 RVA 0x2b2bf10
int Initializer::GetDistrictProductionRate(const GameCore::Configuration::Game::Instance & kConfig) {
    const GameCore::EraTypes eEra = GameCore::Types::GetIndex(kConfig.GetStartEra());
    const GameCore::Definition::StartEraReference startEraRef =
        GameCore::Definitions::GetStartEraDefinitions().Find(static_cast<uint>(eEra));
    return startEraRef ? startEraRef->GetDistrictProductionRate() : 1;
}

// Linux XP2 RVA 0x2b2bf50
bool Initializer::GetStartingGovernmentNotification(const GameCore::Configuration::Game::Instance & kConfig,
    const GameCore::Player::Instance & kPlayer) {
    const GameCore::EraTypes eEra = kConfig.GetStartEra();
    const int iIndex = static_cast<int>(GameCore::Types::GetIndex(eEra));
    const GameCore::Definition::EraReference eraRef = GameCore::Definitions::GetEraDefinitions().Find(iIndex);
    const GameCore::Definition::StartEraReference eraStartRef =
        GameCore::Definitions::GetStartEraDefinitions().Find(iIndex);
    if (!eraStartRef || !eraRef) return false;
    const int iCurrentTurn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
    if (iCurrentTurn - GameCore::Context::Globals::GetGame()->GetGameStartTurn() > 1) return false;
    if (!kPlayer.IsHuman()) return false;
    const GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingGovernment> & pStartingGovernment =
        eraRef->GetStartingGovernmentCollection();
    for (const GameCore::Definition::StartingGovernment * it : pStartingGovernment) {
        if (it->IsChange()) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2b2c010
void Initializer::StartingBuildings(const GameCore::Configuration::Game::Instance & kConfig,
    GameCore::Player::Instance & kPlayer, const GameCore::PlotCoord & kLocation,
    GameCore::City::Instance * pCity, GameCore::DistrictTypes eDistrict) {
    const GameCore::EraTypes eEra = GameCore::Types::GetIndex(kConfig.GetStartEra());
    const GameCore::Definition::EraReference eraRef =
        GameCore::Definitions::GetEraDefinitions().Find(static_cast<uint>(eEra));
    if (!eraRef) return;
    const int iIndex = eraRef->GetChronologyIndex();
    if (iIndex < 1) return;
    const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> & newEraRef =
        GameCore::Definitions::GetEraDefinitions();
    for (GameCore::Definition::Era * era : newEraRef) {
        if (era->GetChronologyIndex() > iIndex) continue;
        const GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBuilding> & pStartingBuildings =
            era->GetStartingBuildingCollection();
        for (const GameCore::Definition::StartingBuilding * it : pStartingBuildings) {
            if (!it->GetBuildingReference()) continue;
            if (!it->GetDistrictReference()) continue;
            const GameCore::BuildingTypes eBuilding =
                static_cast<GameCore::BuildingTypes>(it->GetBuildingReference()->GetCollectionIndex());
            const GameCore::BuildingTypes buildBuilding = kPlayer.GetCities().GetBuildBuilding(eBuilding);
            const GameCore::DistrictTypes eStartingDistrict =
                static_cast<GameCore::DistrictTypes>(it->GetDistrictReference()->GetCollectionIndex());
            if (kPlayer.GetDistricts().GetBuildDistrict(eStartingDistrict) != eDistrict) continue;
            if (it->GetDifficultyReference() &&
                static_cast<uint>(kPlayer.GetHandicap()) < it->GetDifficultyReference()->GetCollectionIndex()) continue;
            if (it->IsMinorOnly() && !kPlayer.IsMinor()) continue;
            if (!pCity->EditBuildQueue().CanConstruct(buildBuilding, false, GameCore::PlotCoord(), nullptr,
                false, false, false, false, false)) continue;
            pCity->EditBuildQueue().CreateBuilding(buildBuilding, kLocation, 100, false, false);
        }
    }
}

} // namespace GameCore::Player
