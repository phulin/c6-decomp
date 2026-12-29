#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Belief.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Difficulty.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernmentSlot.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkObjectType.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_MinorCivBonus.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/Enum.inl"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/BehaviorTreePriority.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.parts/CollectionIndexData.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernmentSlot.parts/GovernmentSlot.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.parts/Governor.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy.parts/Policy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/Project.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/ProjectDistrict.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/ProjectSpaceRace.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/ProjectTypeHash.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation.parts/UnitOperation.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionClass.parts/UnitPromotionClass.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.parts/Yield.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/InstanceLocation.inl"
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
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.parts/UnitContainer.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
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
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Belief.parts/Belief.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/Building.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/Civic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Difficulty.parts/Difficulty.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/District.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/Feature.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government.parts/Government.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernmentSlot.parts/GovernmentSlot.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.parts/Governor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.parts/GreatPersonClass.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkObjectType.parts/GreatWorkObjectType.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/Improvement.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy.parts/Policy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/Project.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/Resource.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/Technology.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation.parts/UnitOperation.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionClass.parts/UnitPromotionClass.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.parts/Yield.auto.inl"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/DistrictID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/OldPromiseData_Do_Not_Use.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/PromiseData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/UnitID.auto.inl"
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
#include "Reconstruction/auto/Serialization/Functions.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Reconstruction/inc/GameCore/AI/GameCollectionAnalysis.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierDefinition.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementSetDefinition.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ModifierSystem.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_RequirementSystem.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/BoostSupport.parts/BoostSupport.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.parts/GameEffectAnalysis.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.parts/GameRequirementAnalysis.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAiCongressSupport.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAiUnitEfficiency.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAiProjectModifiers.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAi.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Utilities_ListManagement.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/AiTypes.parts/TriggeredTreeInfo.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/CollectorDefault.inl"
#include "Civ6/Src/GameCore/Shared/Random.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_FactoryRepository.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_RequirementLibrary.inl"
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.inl"
#include "CivTech/Libs/Types/Types_BitField.parts/DynamicBitField.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.parts/CitySiteEvaluation.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/EspionageManager.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAi.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/MayhemTracker.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/ReligiousManager.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitProduction.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_DatabaseUtility.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierDefinition.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementSetDefinition.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_MetaDataProvider.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ModifierLibrary.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ModifierSystem.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_RequirementSystem.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TextProvider.inl"
#include "Reconstruction/auto/Platform/Job.inl"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.inl"

namespace Serialization {

// Linux XP2 RVA 0x20e3660
OStream& operator<<(OStream& stream, const GameCore::AI::GameModifierAnalysis& value) {
    const int version = 17;
    stream << version;
    WriteIndexToHash(stream, static_cast<unsigned int>(value.Belief),
                     GameCore::Definitions::GetBeliefDefinitions());
    WriteIndexToHash(stream, static_cast<unsigned int>(value.Building),
                     GameCore::Definitions::GetBuildingDefinitions());
    WriteIndexToHash(stream, static_cast<unsigned int>(value.Civic),
                     GameCore::Definitions::GetCivicDefinitions());
    WriteIndexToHash(stream, static_cast<unsigned int>(value.District),
                     GameCore::Definitions::GetDistrictDefinitions());
    WriteIndexToHash(stream, static_cast<unsigned int>(value.Feature),
                     GameCore::Definitions::GetFeatureDefinitions());
    WriteIndexToHash(stream, static_cast<unsigned int>(value.Handicap),
                     GameCore::Definitions::GetDifficultyDefinitions());
    WriteIndexToHash(stream, static_cast<unsigned int>(value.Improvement),
                     GameCore::Definitions::GetImprovementDefinitions());
    WriteIndexToHash(stream, static_cast<unsigned int>(value.MinorCivType),
                     GameCore::Definitions::GetMinorCivBonusDefinitions());
    WriteIndexToHash(stream, static_cast<unsigned int>(value.Technology),
                     GameCore::Definitions::GetTechnologyDefinitions());
    WriteIndexToHash(stream, static_cast<unsigned int>(value.Unit1),
                     GameCore::Definitions::GetUnitDefinitions());
    WriteIndexToHash(stream, static_cast<unsigned int>(value.Unit2),
                     GameCore::Definitions::GetUnitDefinitions());
    WriteIndexToHash(stream, static_cast<unsigned int>(value.Yield),
                     GameCore::Definitions::GetYieldDefinitions());
    WriteIndexToHash(stream, static_cast<unsigned int>(value.Resource),
                     GameCore::Definitions::GetResourceDefinitions());
    WriteIndexToHash(stream, static_cast<unsigned int>(value.GreatWorkObject),
                     GameCore::Definitions::GetGreatWorkObjectTypeDefinitions());
    WriteIndexToHash(stream, static_cast<unsigned int>(value.Policy),
                     GameCore::Definitions::GetPolicyDefinitions());
    WriteIndexToHash(stream, static_cast<unsigned int>(value.Governor),
                     GameCore::Definitions::GetGovernorDefinitions());
    WriteIndexToHash(stream, static_cast<unsigned int>(value.Government),
                     GameCore::Definitions::GetGovernmentDefinitions());
    WriteIndexToHash(stream, static_cast<unsigned int>(value.GovernmentSlot),
                     GameCore::Definitions::GetGovernmentSlotDefinitions());
    WriteIndexToHash(stream, static_cast<unsigned int>(value.Project),
                     GameCore::Definitions::GetProjectDefinitions());
    WriteIndexToHash(stream, static_cast<unsigned int>(value.GreatPersonClass),
                     GameCore::Definitions::GetGreatPersonClassDefinitions());
    WriteIndexToHash(stream, static_cast<unsigned int>(value.UnitOperation),
                     GameCore::Definitions::GetUnitOperationDefinitions());
    WriteIndexToHash(stream, static_cast<unsigned int>(value.UnitPromotionClass),
                     GameCore::Definitions::GetUnitPromotionClassDefinitions());
    EnumToStream(stream, value.Opponent);
    EnumToStream(stream, value.Religion);
    stream << value.Count;
    stream << value.CityId;
    stream << value.StartTurn;
    stream << value.TimeHorizon;
    stream << value.DiscountRate;
    stream << value.ExpectedBonusValue;
    stream << value.ExpectedTurnsToMeet;
    stream << value.AnalysisDepth;
    stream << value.UnitList;
    stream << value.BestImprovement;
    stream << value.CollectionIndex.FoundItem;
    stream << value.CollectionIndex.IteratorIndex;
    stream << (value.City != nullptr);
    if (value.City) {
        stream << value.City->GetComponentID();
    }
    stream << (value.DistrictInstance != nullptr);
    if (value.DistrictInstance) {
        stream << GameCore::Player::ComponentID(value.DistrictInstance->GetComponentID());
    }
    stream << (value.Player != nullptr);
    if (value.Player) {
        stream << value.Player->GetID();
    }
    stream << (value.Plot != nullptr);
    if (value.Plot) {
        stream << value.Plot->GetIndex();
    }
    stream << (value.Unit != nullptr);
    if (value.Unit) {
        stream << value.Unit->GetComponentID();
    }
    return stream;
}

// Linux XP2 RVA 0x20e3a50
IStream& operator>>(IStream& stream, GameCore::AI::GameModifierAnalysis& value) {
    int version;
    stream >> version;
    value.Belief = static_cast<GameCore::BeliefTypes>(
        ReadHashToIndex(stream, GameCore::Definitions::GetBeliefDefinitions()));
    value.Building = static_cast<GameCore::BuildingTypes>(
        ReadHashToIndex(stream, GameCore::Definitions::GetBuildingDefinitions()));
    value.Civic = static_cast<GameCore::CivicTypes>(
        ReadHashToIndex(stream, GameCore::Definitions::GetCivicDefinitions()));
    value.District = static_cast<GameCore::DistrictTypes>(
        ReadHashToIndex(stream, GameCore::Definitions::GetDistrictDefinitions()));
    value.Feature = static_cast<GameCore::FeatureTypes>(
        ReadHashToIndexVersioned(stream, GameCore::Definitions::GetFeatureDefinitions(), version, 14, -1));
    value.Handicap = static_cast<GameCore::HandicapTypes>(
        ReadHashToIndexVersioned(stream, GameCore::Definitions::GetDifficultyDefinitions(), version, 3, -1));
    value.Improvement = static_cast<GameCore::ImprovementTypes>(
        ReadHashToIndex(stream, GameCore::Definitions::GetImprovementDefinitions()));
    value.MinorCivType = static_cast<GameCore::MinorCivBonusTypes>(
        ReadHashToIndexVersioned(stream, GameCore::Definitions::GetMinorCivBonusDefinitions(), version, 13, -1));
    value.Technology = static_cast<GameCore::TechTypes>(
        ReadHashToIndex(stream, GameCore::Definitions::GetTechnologyDefinitions()));
    value.Unit1 = static_cast<GameCore::UnitTypes>(
        ReadHashToIndex(stream, GameCore::Definitions::GetUnitDefinitions()));
    value.Unit2 = static_cast<GameCore::UnitTypes>(
        ReadHashToIndex(stream, GameCore::Definitions::GetUnitDefinitions()));
    value.Yield = static_cast<GameCore::YieldTypes>(
        ReadHashToIndex(stream, GameCore::Definitions::GetYieldDefinitions()));
    value.Resource = static_cast<GameCore::ResourceTypes>(
        ReadHashToIndexVersioned(stream, GameCore::Definitions::GetResourceDefinitions(), version, 6, -1));
    value.GreatWorkObject = static_cast<GameCore::GreatWorkObjectTypes>(
        ReadHashToIndexVersioned(stream, GameCore::Definitions::GetGreatWorkObjectTypeDefinitions(), version, 7, -1));
    if (version != 9) {
        value.Policy = static_cast<GameCore::PolicyTypes>(
            ReadHashToIndexVersioned(stream, GameCore::Definitions::GetPolicyDefinitions(), version, 8, -1));
    }
    value.Governor = static_cast<GameCore::GovernorTypes>(
        ReadHashToIndexVersioned(stream, GameCore::Definitions::GetGovernorDefinitions(), version, 17, -1));
    value.Government = static_cast<GameCore::GovernmentTypes>(
        ReadHashToIndexVersioned(stream, GameCore::Definitions::GetGovernmentDefinitions(), version, 9, -1));
    value.GovernmentSlot = static_cast<GameCore::GovernmentSlotTypes>(
        ReadHashToIndexVersioned(stream, GameCore::Definitions::GetGovernmentSlotDefinitions(), version, 9, -1));
    value.Project = static_cast<GameCore::ProjectTypes>(
        ReadHashToIndexVersioned(stream, GameCore::Definitions::GetProjectDefinitions(), version, 11, -1));
    value.GreatPersonClass = static_cast<GameCore::GreatPersonClassTypes>(
        ReadHashToIndexVersioned(stream, GameCore::Definitions::GetGreatPersonClassDefinitions(), version, 12, -1));
    value.UnitOperation = static_cast<GameCore::UnitOperationTypes>(
        ReadHashToIndexVersioned(stream, GameCore::Definitions::GetUnitOperationDefinitions(), version, 15, -1));
    value.UnitPromotionClass = static_cast<GameCore::UnitPromotionClassTypes>(
        ReadHashToIndexVersioned(stream, GameCore::Definitions::GetUnitPromotionClassDefinitions(), version, 16, -1));
    EnumFromStream(stream, value.Opponent);
    EnumFromStream(stream, value.Religion);
    stream >> value.Count;
    ReadVersioned(stream, value.CityId, version, 2, GameCore::Player::ComponentID());
    stream >> value.StartTurn;
    stream >> value.TimeHorizon;
    stream >> value.DiscountRate;
    stream >> value.ExpectedBonusValue;
    stream >> value.ExpectedTurnsToMeet;
    ReadVersioned(stream, value.AnalysisDepth, version, 5, 0);
    stream >> value.UnitList;
    ReadVersioned(stream, value.BestImprovement, version, 4, false);
    stream >> value.CollectionIndex.FoundItem;
    stream >> value.CollectionIndex.IteratorIndex;
    bool present;
    stream >> present;
    if (present) {
        GameCore::Player::ComponentID city;
        stream >> city;
        if (GameCore::Player::Manager::GetInstance().IsValid(city.GetOwner()) &&
            GameCore::Player::Manager::GetInstance().GetPlayer(city.GetOwner()).IsInitialized()) {
            value.City = GameCore::City::CManager::GetCity(city);
        }
    }
    stream >> present;
    if (present) {
        GameCore::Player::ComponentID district;
        stream >> district;
        value.DistrictInstance = GameCore::City::CManager::GetDistrict(district);
    }
    stream >> present;
    if (present) {
        GameCore::PlayerTypes player;
        stream >> player;
        value.Player = &GameCore::Context::Globals::GetPlayer(player);
    }
    stream >> present;
    if (present) {
        int index;
        stream >> index;
        value.Plot = GameCore::Context::Globals::GetMap()->GetPlot(index);
    }
    stream >> present;
    if (present) {
        GameCore::Player::ComponentID unit;
        stream >> unit;
        value.Unit = GameCore::Unit::CManager::GetUnit(unit);
    }
    return stream;
}

} // namespace Serialization

namespace GameCore::AI {

// Linux XP2 RVA 0x20e7cc0
GameModifierAnalysis::GameModifierAnalysis()
    : Belief(static_cast<GameCore::BeliefTypes>(-1)),
      Building(static_cast<GameCore::BuildingTypes>(-1)),
      Count(0),
      CityId(),
      Civic(static_cast<GameCore::CivicTypes>(-1)),
      District(static_cast<GameCore::DistrictTypes>(-1)),
      Feature(static_cast<GameCore::FeatureTypes>(-1)),
      Governor(static_cast<GameCore::GovernorTypes>(-1)),
      Government(static_cast<GameCore::GovernmentTypes>(-1)),
      GovernmentSlot(static_cast<GameCore::GovernmentSlotTypes>(-1)),
      GreatWorkObject(static_cast<GameCore::GreatWorkObjectTypes>(-1)),
      Handicap(static_cast<GameCore::HandicapTypes>(-1)),
      Improvement(static_cast<GameCore::ImprovementTypes>(-1)),
      MinorCivType(static_cast<GameCore::MinorCivBonusTypes>(-1)),
      Opponent(static_cast<GameCore::PlayerTypes>(-1)),
      Policy(static_cast<GameCore::PolicyTypes>(-1)),
      Religion(static_cast<GameCore::ReligionTypes>(-1)),
      Resource(static_cast<GameCore::ResourceTypes>(-1)),
      Technology(static_cast<GameCore::TechTypes>(-1)),
      UnitOperation(static_cast<GameCore::UnitOperationTypes>(-1)),
      UnitPromotionClass(static_cast<GameCore::UnitPromotionClassTypes>(-1)),
      Unit1(static_cast<GameCore::UnitTypes>(-1)),
      Unit2(static_cast<GameCore::UnitTypes>(-1)),
      Yield(static_cast<GameCore::YieldTypes>(-1)),
      Project(static_cast<GameCore::ProjectTypes>(-1)),
      GreatPersonClass(static_cast<GameCore::GreatPersonClassTypes>(-1)),
      City(nullptr),
      DistrictInstance(nullptr),
      Player(nullptr),
      Plot(nullptr),
      Unit(nullptr),
      UnitList(),
      BestImprovement(false),
      StartTurn(0),
      TimeHorizon(1),
      DiscountRate(0.0f),
      ExpectedBonusValue(0),
      ExpectedTurnsToMeet(0),
      AnalysisDepth(0),
      CollectionIndex() {}

} // namespace GameCore::AI

// Linux XP2 RVA 0x20e4050
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::GameModifierAnalysis & readFrom) {
    saveTo.reserve(saveTo.size() + 32);
    saveTo.append_sprintf("Modifier Analysis");
    return saveTo;
}

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementDefinition.h"
#include "Reconstruction/src/MSVC2012.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.parts/ArgumentDefinition.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementDefinition.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.parts/GameRequirementSetAnalyzer.auto.inl"

namespace GameCore::AI {

// Linux XP2 RVA 0x20e4080
GameRequirementSetAnalyzer::GameRequirementSetAnalyzer(
    GameEffects::RequirementSetDefinitionReference& definition,
    std::MSVC2012::unordered_map<
        unsigned int, GameCore::AI::GameRequirementAnalysis*,
        std::MSVC2012::hash<unsigned int>, std::equal_to<unsigned int>,
        std::allocator<std::pair<const unsigned int,
                                 GameCore::AI::GameRequirementAnalysis*>>>& analyzers)
    : m_setType(TestType::ALL) {
    static const unsigned int testAll = Utilities::MakeHash("REQUIREMENTSET_TEST_ALL");
    static const unsigned int testAny = Utilities::MakeHash("REQUIREMENTSET_TEST_ANY");
    static const unsigned int testNone = Utilities::MakeHash("REQUIREMENTSET_TEST_NONE");

    const auto& requirementSystem = Context::Globals::GetGame()->GetGameEffects()->GetRequirementSystem();
    const auto testId = definition->GetTypeId();
    static_cast<void>(testAll);
    m_setType = testId == testAny ? TestType::ANY
                                  : testId == testNone ? TestType::NONE : TestType::ALL;

    m_requirements.reserve(
        static_cast<unsigned int>(definition->GetRequirements().size()));
    for (const auto& req : definition->GetRequirements()) {
        const auto& requirementDef = requirementSystem.GetRequirementDefinition(req);
        if (requirementDef) {
            unsigned int requirementType = requirementDef->GetTypeId();
            auto reqFcn = analyzers._Mybase::find(requirementType);
            if (reqFcn != analyzers.end()) {
                const auto& newArgs = requirementDef->GetArguments();
                GameEffects::Arguments args;
                args.reserve(newArgs.size());
                for (const auto& arg : newArgs) {
                    args[arg.Name] = arg.Value;
                }

                auto& singleRequirement = m_requirements.emplace_back();
                singleRequirement.Requirement = reqFcn->second;
                singleRequirement.Data = reqFcn->second->InitializeData(args, newArgs);
                singleRequirement.InvertResult = requirementDef->IsInverse();
            }
        }
    }
}

// Linux XP2 RVA 0x20e4590
bool GameRequirementSetAnalyzer::MeetsRequirements(GameModifierAnalysis& analysis,
                                                    AiMapChanges& changes) const {
    bool retValue = m_setType != TestType::ANY;
    for (const auto& requirement : m_requirements) {
        const bool invertResult = requirement.InvertResult;
        bool meetsRequirement = requirement.Requirement->MeetsRequirement(
            analysis, requirement.Data, changes);
        if (invertResult) meetsRequirement = !meetsRequirement;
        if (!meetsRequirement) {
            if (m_setType == TestType::ALL) return false;
        } else {
            if (m_setType == TestType::ANY) return true;
            if (m_setType == TestType::NONE) return false;
        }
    }
    return retValue;
}

// Linux XP2 RVA 0x20e44c0
GameRequirementSetAnalyzer::GameRequirementSetAnalyzer(
    GameCore::AI::GameRequirementSetAnalyzer&& rhs)
    : m_setType(TestType::ALL) {
    *this = std::move(rhs);
}

// Linux XP2 RVA 0x20e4530
GameRequirementSetAnalyzer::~GameRequirementSetAnalyzer() {
    for (auto& info : m_requirements) {
        delete info.Data;
        info.Data = nullptr;
    }
}

// Linux XP2 RVA 0x20eb0a0
GameRequirementSetAnalyzer::RequirementInfo::RequirementInfo()
    : Requirement(nullptr), Data(nullptr), InvertResult(false) {}

// Linux XP2 RVA 0x20e7d60
bool GameEffectAnalyzer::InitializeModifierAnalysis(
    const GameEffects::ModifierDefinitionReference& mod,
    GameCore::AI::ModifierAnalyzer& analyzer) {
    auto* game = GameCore::Context::Globals::GetGame();
    GameEffects::CollectionTypeId collectionTypeId{};
    GameEffects::EffectTypeId effectTypeId{};
    if (game->GetGameEffects()) {
        const auto& modifierSystem = game->GetGameEffects()->GetModifierSystem();
        if (modifierSystem.GetDynamicModifierDetails(
                mod->GetTypeId(), collectionTypeId, effectTypeId)) {
            const auto& requirementSystem = game->GetGameEffects()->GetRequirementSystem();
            using EffectAnalyzers = decltype(m_effectAnalyzers);
            auto& effectAnalyzers = static_cast<EffectAnalyzers::_Mybase&>(m_effectAnalyzers);
            const auto effectFcn = effectAnalyzers.find(effectTypeId);
            const auto effectEnd = effectAnalyzers.end();
            analyzer.EffectAnalyzer = effectFcn != effectEnd ? effectFcn->second : nullptr;

            using CollectionAnalyzers = decltype(m_collectionAnalyzers);
            auto& collectionAnalyzers =
                static_cast<CollectionAnalyzers::_Mybase&>(m_collectionAnalyzers);
            const auto collectionFcn = collectionAnalyzers.find(collectionTypeId);
            const auto collectionEnd = collectionAnalyzers.end();
            analyzer.CollectionAnalyzer = collectionFcn != collectionEnd
                ? collectionFcn->second : nullptr;

            auto subjectRequirementSet =
                requirementSystem.GetRequirementSetDefinition(mod->GetSubjectRequirementSetId());
            if (subjectRequirementSet) {
                auto requirementSetHash =
                    GameCore::Utilities::MakeHash(subjectRequirementSet->GetId().c_str());
                analyzer.SubjectRequirementHash = requirementSetHash;
                using RequirementSetAnalyzers = decltype(m_requirementSetAnalyzers);
                auto& requirementSetAnalyzers =
                    static_cast<RequirementSetAnalyzers::_Mybase&>(m_requirementSetAnalyzers);
                const auto reqSetFcn = requirementSetAnalyzers.find(requirementSetHash);
                if (reqSetFcn == requirementSetAnalyzers.end()) {
                    requirementSetAnalyzers.emplace(
                        requirementSetHash,
                        GameCore::AI::GameRequirementSetAnalyzer(
                            subjectRequirementSet, m_requirementAnalyzers));
                }
            }

            analyzer.ModifierId = mod->GetId();
            if (analyzer.EffectAnalyzer && analyzer.CollectionAnalyzer) {
                analyzer.EffectAnalyzerData =
                    analyzer.EffectAnalyzer->InitializeData(mod->GetArguments());
                if (analyzer.EffectAnalyzerData) return true;
            }
        }
    }
    return false;
}

// Linux XP2 RVA 0x20e7f70
bool GameEffectAnalyzer::AnalyzeModifier(
    GameCore::AI::GameModifierAnalysis& analysis,
    const GameCore::AI::ModifierAnalyzer& analyzer,
    GameCore::AI::AiMapChanges& changes) {
    if (analysis.AnalysisDepth++ >= 3) return false;
    bool successfulAnalysis = false;
    if (analyzer.EffectAnalyzer && analyzer.CollectionAnalyzer) {
        analysis.ExpectedBonusValue = 0;
        analysis.ExpectedTurnsToMeet = 0;
        analyzer.CollectionAnalyzer->Reset(analysis);

        using RequirementSetAnalyzers = decltype(m_requirementSetAnalyzers);
        const auto& reqSetAnalyzers = static_cast<const RequirementSetAnalyzers::_Mybase&>(
            GameCore::Context::Globals::GetGame()->GetGlobalAi().GetEffectAnalyzer()
                .m_requirementSetAnalyzers);
        int collectionCount = 0;
        const int MAX_SUBJECTS_FOR_EFFECT = 50;
        while (analyzer.CollectionAnalyzer->GetNext(analysis) &&
               collectionCount++ <= MAX_SUBJECTS_FOR_EFFECT) {
            const auto reqSetAnalyzer = reqSetAnalyzers.find(analyzer.SubjectRequirementHash);
            const bool hasFoundMatch = reqSetAnalyzer != reqSetAnalyzers.end();
            if (!hasFoundMatch || reqSetAnalyzer->second.MeetsRequirements(analysis, changes)) {
                analyzer.EffectAnalyzer->Analyze(analysis, analyzer.EffectAnalyzerData, changes);
                successfulAnalysis = true;
            }
        }

        if (!successfulAnalysis) {
            analyzer.EffectAnalyzer->AnalyzeDefault(analysis, analyzer.EffectAnalyzerData);
        }
        analyzer.CollectionAnalyzer->ClearCollection(analysis);
        successfulAnalysis = true;
    }
    --analysis.AnalysisDepth;
    return successfulAnalysis;

}

} // namespace GameCore::AI

#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/GameCollectionAnalyzers.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.h"

namespace GameCore::AI {

AllCapitalCitiesAnalyzer AI_AllCapitalCities;
AllCapitalDistrictsAnalyzer AI_AllCapitalDistricts;
AllCitiesAnalyzer AI_AllCities;
AllPlayersAnalyzer AI_AllPlayers;
AllUnitsAnalyzer AI_AllUnits;
AllianceCitiesAnalyzer AI_AllianceCities;
AllianceCombatsAnalyzer AI_AllianceCombats;
AlliancePlayersAnalyzer AI_AlliancePlayers;
AllianceTrainedUnitsAnalyzer AI_AllianceTrainedUnits;
AllianceTradeRoutesAnalyzer AI_AllianceTradeRoutes;
AllianceUnitsAnalyzer AI_AllianceUnits;
CityDistrictsAnalyzer AI_CityDistricts;
CityPlotYieldAnalyzer AI_CityPlots;
CityTrainedUnitsAnalyzer AI_CityTrainedUnits;
MajorMinorPlayersAnalyzer AI_MajorMinorPlayers;
MajorPlayersAnalyzer AI_MajorPlayers;
MinorPlayersAnalyzer AI_MinorPlayers;
OwnerAnalyzer AI_Owner;
PlayerCapitalCityAnalyzer AI_PlayerCapitalCity;
PlayerCapitalDistrictsAnalyzer AI_PlayerCapitalDistricts;
PlayerCitiesAnalyzer AI_PlayerCities;
PlayerDistrictsAnalyzer AI_PlayerDistricts;
PlayerPlotYieldsAnalyzer AI_PlayerPlotYields;
PlayerUnitsAnalyzer AI_PlayerUnits;
SinglePlotYieldsAnalyzer AI_SinglePlotYields;
UnitCombatAnalyzer AI_UnitCombat;
UnitNearestCityAnalyzer AI_UnitNearestCity;

AddReligiousBuildingEffect AI_AddReligiousBuilding;
AddReligiousBuildingMultEffect AI_AddReligiousBuildingMult;
AddReligiousUnitEffect AI_AddReligiousUnit;
AdjustBarbarianCombatEffect AI_CombatAdjustment;
AdjustBuildingHousingEffect AI_BuildingHousing;
AdjustBuildingProductionEffect AI_BuildingProduction;
AdjustBuildingYieldEffect AI_BuildingYieldChange;
AdjustBuildingYieldModifier AI_BuildingYieldModifier;
AdjustBuildingYieldForDistrictEffect AI_BuildingYieldForDistrictModifier;
AdjustCityAirDefenseEffect AI_CityAirDefense;
AdjustCityAmenetiesEffect AI_CityAmeneties;
AdjustCityAmenetiesGovEffect AI_CityAmenetiesGov;
AdjustCityAttacksEffect AI_CityAttacks;
AdjustCityCombatBonusEffect AI_CityCombatBonus;
AdjustCityCorpsArmyProductionEffect AI_CityCorpsArmyProduction;
AdjustCityBorderEffect AI_BorderGrowth;
AdjustCityEntertainmentEffect AI_AdjustCityEntertainment;
AdjustCityExtraAccumulationEffect AI_AdjustCityExtraAccumulation;
AdjustCityExtraAmenityForLuxuryDiversityEffect AI_AdjustCityExtraAmenityForLuxuryDiversity;
AdjustCityFreePowerEffect AI_CityFreePower;
AdjustCityGreatPersonEffect AI_CityGreatPersonPoints;
AdjustCityDistrictYieldEffect AI_CityDistrictYield;
AdjustCityPopulationYieldEffect AI_CityPopulationYield;
AdjustCityPopulationGoldEffect AI_CityPopulationGold;
AdjustCityYieldPerTerrainClassEffect AI_CityYieldPerTerrianClass;
AdjustCivicBoostEffect AI_CivicBoost;
AdjustTechBoostEffect AI_TechBoost;
AdjustCityEraTagUnitProductionEffect AI_UnitTagEraProduction;
AdjustCityGrowthEffect AI_CityGrowth;
AdjustCityIgnoreStrategicsEffect AI_IgnoreStrategics;
AdjustCityInnerDefenseEffect AI_InnerDefenses;
AdjustCityOuterDefenseEffect AI_OuterDefenses;
AdjustCityPopulationEffect AI_CityPopulation;
AdjustCityProductionBuilding AI_CityProductionBuilding;
AdjustCityProductionDistrict AI_CityProductionDistrict;
AdjustCityProductionUnit AI_CityProductionUnit;
AdjustCityPropertyEffect AI_CityProperty;
AdjustCityRangeStrikeEffect AI_CityRangeStrike;
AdjustCityReligiousPressureEffect AI_CityReligiousPressure;
AdjustCitySiegeProtectionEffect AI_CitySiegeProtection;
AdjustCitySpyDefenseEffect AI_CitySpyDefense;
AdjustCityTourismEffect AI_CityTourism;
AdjustCityTourismImprovementsEffect AI_CityTourismImprovement;
AdjustCityTourismInEraEffect AI_CityTourismInEra;
AdjustCityTourismPerFeatureEffect AI_CityTourismPerFeature;
AdjustCityTradeYieldPerDestLuxuryInternational AI_CityTradeYieldPerDestLuxuryInternational;
AdjustCityTradeYieldPerDestStrategicInternational AI_CityTradeYieldPerDestStrategicInternational;
AdjustCityUnitProductionEffect AI_CityUnitProduction;
AdjustCityUnitDomainProductionEffect AI_CityUnitDomainProduction;
AdjustCityYieldEffect AI_CityYieldChange;
AdjustCityYieldModifierEffect AI_CityYieldModifier;
AdjustDiplomacyEffect AI_Diplomacy;
AdjustBanCityProductionEffect AI_BanCityProduction;
AdjustBanResourceEffect AI_BanResource;
AdjustBlockUnitEntryEffect AI_PlayerBlockUnitEntry;
AdjustDistrictCreationEffect AI_DistrictCreationBonus;
AdjustDiplomaticBuildingFavorPerTurnEffect AI_PlayerBuildingFavor;
AdjustDiplomaticFavorEffect AI_PlayerFavor;
AdjustDiplomaticFavorPerTurnEffect AI_FavorPerTurn;
AdjustDiplomaticPointsEffect AI_DiplomaticPoints;
AdjustDistrictAmenityEffect AI_DistrictAmenity;
AdjustDistrictFeaturesEffect AI_DistrictFeatures;
AdjustDistrictGreatPersonEffect AI_DistrictGreatPersonPoints;
AdjustDistrictHousingEffect AI_DistrictHousing;
AdjustDistrictProductionEffect AI_DistrictProduction;
AdjustDistrictPropertyEffect AI_DistrictProperty;
AdjustDistrictYieldAppealEffect AI_DistrictYieldAppealChange;
AdjustDistrictBaseYieldEffect AI_DistrictBaseYieldChange;
AdjustDistrictYieldChangeEffect AI_DistrictYieldChange;
AdjustDistrictYieldModifierEffect AI_DistrictYieldModifier;
AdjustDuplicateFirstInfluenceTokenEffect AI_DuplicateFirstInfluenceToken;
AdjustDuplicateInfluenceTokenRivalEffect AI_DuplicateInfluenceTokenWhenRivalGovernment;
AdjustGreatPersonPatronageEffect AI_GreatPersonPatronage;
AdjustPlayerBuffUnitProductionYieldEffect AI_PlayerBuffUnitProductionYield;
AdjustEraScoreCivicBoostEffect AI_EraScorePerCivicBoost;
AdjustEraScoreTechBoostEffect AI_EraScorePerTechBoost;
AdjustPlayerResourceStockpileCapEffect AI_PlayerResourceStockpileCap;
AdjustPlayerValidBuildingEffect AI_PlayerValidBuilding;
AdjustExtraUnitEffect AI_ExtraUnits;
AdjustFullAccessStrategicEffect AI_FullAccessOneStrategic;
AdjustFaithDispersalEffect AI_FaithDispersal;
AdjustGamePropertyEffect AI_GameProperty;
AdjustGovernmentSlotsEffect AI_GovtSlot;
AdjustGovernorPointsEffect AI_GovernorPoints;
AdjustGrievanceGenerationEffect AI_GrievanceGeneration;
AdjustGreatPersonBonusEffect AI_GreatPersonBonus;
AdjustGreatPersonPtsEffect AI_GreatPeoplePts;
AdjustGreatPersonPtsPercentEffect AI_GreatPeoplePtsPercent;
AdjustGovernmentSlotsAllPlayersEffect AI_GovernmentSlots;
AdjustImprovementAmenityEffect AI_ImprovementAmenity;
AdjustHappinessEffect AI_Happiness;
AdjustHealingFromDispersalEffect AI_HealingFromDispersal;
AdjustNoCapResourceEffect AI_NoCapResource;
AdjustIgnoreZocEffect AI_UnitIgnoreZoc;
AdjustParadropEffect AI_UnitParadrop;
AdjustImprovementPropertyEffect AI_ImprovementProperty;
AdjustImprovementHousingEffect AI_ImprovementHousing;
AdjustInfluencePointsPerTurnEffect AI_InfluencePointsPerTurn;
AdjustNoGreatPersonPtsEffect AI_NoGreatPeoplePts;
AdjustMoveAndAttackEffect AI_UnitMoveAndAttack;
AdjustNumberStolenTechsEffect AI_StealTechBoosts;
AdjustOpenBordersInfluenceEffect AI_OpenBordersFromInfluence;
AdjustPillageImprovementModEffect AI_PlayerPillageImprovement;
AdjustPlayerDistrictPilliageModEffect AI_PillageDistrict;
AdjustUnitNoForeignSpreadEffect AI_UnitNoForeignSpread;
AdjustPlayerPropertyEffect AI_PlayerProperty;
AdjustPlayerReligiousTourismEffect AI_PlayerFullReligiousTourism;
AdjustPlayerTradeRouteFavorEffect AI_TradeRouteFavor;
AdjustPlayerTradeRoutePlunderFavorEffect AI_TradeRoutePlunderFavor;
AdjustPlayerTradeRouteDomesticEffect AI_TradeRouteYieldForDomestic;
AdjustPlayerTradeRouteForeignEffect AI_TradeRouteYieldForInternational;
AdjustPlayerWarWearinessModEffect AI_WarWeariness;
AdjustAllianceEnvoysEffect AI_AllianceEnvoys;
AdjustAlliancePlayerStrengthEffect AI_AlliancePlayerStrength;
AdjustAllianceResearchAgreementEffect AI_AllianceResearch;
AdjustAllianceScienceEffect AI_AllianceScience;
AdjustAllianceTourismEffect AI_AllianceTourism;
AdjustAllianceYieldFromReligionEffect AI_AllianceYieldFromReligion;
AdjustPlayerYieldEffect AI_PlayerYieldChange;
AdjustPlayerYieldPerToken AI_PlayerYieldChangePerInfluenceToken;
AdjustPlayerYieldPerGreatPersonEffect AI_PlayerYieldChangePerGreatPerson;
AdjustPlayerYieldPerTributaryEffect AI_PlayerYieldChangePerTributary;
AdjustPlayerYieldPerTributaryModEffect AI_PlayerYieldModifierPerTributary;
AdjustPlotYieldEffect AI_AdjustPlotYield;
AdjustProjectProductionEffect AI_AdjustProjectProduction;
AdjustResourcePowerGovernorEffect AI_AdjustResourcePowerGovernor;
AdjustPolicyAmenityEffect AI_PolicyAmenity;
AdjustPolicyHousingEffect AI_PolicyHousing;
AdjustPurchasePlotEffect AI_PurchasePlot;
AdjustResourceAccumulationEffect AI_PlayerResourceAccumulation;
AdjustScienceVictoryPointsEffect AI_PlayerScienceVp;
AdjustRiverDistrictEffect AI_DistrictsOnRivers;
AdjustRiverWonderEffect AI_WondersOnRivers;
AdjustSeeThroughEffect AI_UnitSeeThrough;
AdjustSpaceRaceProductionEffect AI_SpaceRaceProduction;
AdjustSpyBonusEffect AI_PlayerSpyBonus;
AdjustTradeRouteCapacityEffect AI_TradeRouteCapacity;
AdjustTradeRouteImmunityEffect AI_TradeRouteImmunity;
AdjustTradeRouteDestinationAllyEffect AI_PlayerTradeRouteDestinationYieldForAllyRoute;
AdjustTradeRouteOriginAllyEffect AI_PlayerTradeRouteOriginYieldForAllyRoute;
AdjustCitySpyYieldEffect AI_AdjustCitySpyYield;
AdjustTradeRouteTourismEffect AI_TradeRouteTourism;
AdjustTradeRouteYieldEffect AI_TradeRouteYield;
AdjustTradeRouteYieldOtherEffect AI_TradeRouteYieldForOthers;
AdjustUnitAttackWallEffect AI_UnitWallAttack;
AdjustUnitAttackWallWholeGamePromotionClassEffect AI_UnitAttackWallWholeGamePromotionClass;
AdjustUnitBypassWallEffect AI_UnitBypassWall;
AdjustUnitCannotAttackEffect AI_UnitCannotAttack;
AdjustUnitChargesEffect AI_UnitCharges;
AdjustUnitExtraMovesEffect AI_UnitExtraMoves;
AdjustUnitLoyaltyDamageEffect AI_UnitLoyaltyDamage;
AdjustUnitExtraMovesEffect AI_UnitFriendlyTerritoryMovement;
AdjustUnitGrantExperienceEffect AI_UnitGrantExperience;
AdjustUnitMaintenanceDiscount AI_UnitMaintenanceDiscount;
AdjustUnitProductionEffect AI_UnitProduction;
AdjustUnitPurchaseCostEffect AI_UnitPurchaseCost;
AdjustUnitPropertyEffect AI_UnitProperty;
AdjustUnitRockBandTourismBomValuePeaceEffect AI_UnitRockBandTourismBomValuePeace;
AdjustUnitSeaMovesEffect AI_UnitSeaMoves;
AdjustUnitSightEffect AI_UnitSight;
AdjustUnitSpyOperationTimeEffect AI_UnitSpyOperationTime;
AdjustUnitStrengthReductionEffect AI_UnitStrengthReductionForDamage;
AdjustUnitMovement AI_UnitMovement;
AdjustUnitTerrainEffect AI_UnitIgnoreTerrain;
AdjustUnitUpgradeDiscountEffect AI_UnitUpgradeDiscount;
AdjustUnitXpEffect AI_UnitXp;
AdjustWmdCountEffect AI_WmdCount;
AdjustWonderFeaturesEffect AI_WonderFeatures;
AssignCityPropertyEffect AI_GrantCityProperty;
AssignDistrictPropertyEffect AI_GrantDistrictProperty;
AssignGamePropertyEffect AI_GrantGameProperty;
AssignPlayerPropertyEffect AI_GrantPlayerProperty;
AssignUnitPropertyEffect AI_GrantUnitProperty;
GrantHeroEffect AI_GrantHero;
RecommissionReactorEffect AI_RecommissionReactor;
DisableGrievanceDecayEffect AI_DisableGrievanceDecay;
CityDistrictProductionEffect AI_CityDistrictProduction;
AttachModifierEffect AI_AttachModifier;
EnableUnitFaithPurchaseEffect AI_EnableUnitFaithPurchase;
ExploreMapEffect AI_ExploreMap;
FeatureAdjacencyEffect AI_FeatureAdjacency;
GovernorCopyLuxuriesEffect AI_GovCopyLuxuries;
GovernorCopyStrategicsEffect AI_GovCopyStrategics;
GovernorGrantEnvoysEffect AI_GovGrantEnvoys;
GovernorIncreaseEnvoysEffect AI_GovIncreaseEnvoys;
GrantAbilityEffect AI_GrantAbility;
GrantAllTechBoostByEra AI_GrantAllTechBoost;
GrantBuildingEffect AI_GrantBuilding;
GrantInfluenceWonderEffect AI_GrantInfluenceWonder;
GrantCityYieldEffect AI_GrantCityYield;
GrantCombatAdjacencyEffect AI_GrantCombatAdjacency;
GrantFaithFromFeature AI_GrantFaithFromFeature;
GrantFaithFromHarvest AI_GrantFaithFromHarvest;
GrantGreatPersonEffect AI_GrantGreatPerson;
GrantFreeResourceExtractionEffect AI_GrantFreeResourceExtraction;
GrantFreeResourceVisibilityEffect AI_GrantFreeResourceVisibility;
GrantInfluenceTokenEffect AI_GrantInfluenceToken;
GrantRandomCivicBoostEffect AI_GrantCivicBoost;
GrantRandomTechBoostEffect AI_GrantTechBoost;
GrantSpyEffect AI_GrantSpy;
GrantUnitEffect AI_GrantUnit;
GrantYieldEffect AI_GrantYield;
GrantYieldFromYieldRateEffect AI_GrantYieldFromYieldRate;
PlayerTourismEffect AI_PlayerTourism;
PlayerUnitStrengthEffect AI_UnitCombatStrength;
PlayerSuzerainFavorMultiplierEffect AI_PlayerSuzerainFavorMultiplier;
PlayerTokenForTradeRouteEffect AI_PlayerTokenForTradeRoute;
MountainTunnelEffect AI_MountainTunnel;
TerrainAdjacencyEffect AI_TerrainAdjacency;

AlwaysMetRequirement AI_AlwaysMet;
IsMetRequirement AI_IsMet;
IsNotMetRequirement AI_IsNotMet;
NeverMetRequirement AI_NeverMet;
SetIsMetRequirement AI_SetMet;
CityHasBuildingRequirement AI_CityHasBuilding;
CityHasDistrictRequirement AI_CityHasDistrict;
CityHasDistrictsRequirement AI_CityHasDistricts;
CityHasGarrisonRequirement AI_CityHasGarrison;
CityHasGovernorRequirement AI_CityHasGovernor;
CityHasGoodDistrictRequirement AI_CityHasGoodDistrict;
CityHasPopulationRequirement AI_CityHasPopulation;
CityHasPantheonRequirement AI_CityHasPantheon;
CityHasReligionRequirement AI_CityHasReligion;
CityIsOwnerCapitalContinentRequirement AI_CityIsOwnerCapitalContinent;
CombatTypeMatchesRequirement AI_CombatType;
DeclaredFriendRequirement AI_DeclaredFriend;
HadFriendlyMeetingRequirement AI_FriendlyMeeting;
HasDelegationRequirement AI_Delegation;
DistrictMatchesRequirement AI_DistrictMatches;
HasDenouncedRequirement AI_Denounced;
NearCultureBorderRequirement AI_NearBorder;
OpponentIsBarbarianRequirement AI_OpponentIsBarbarian;
OpponentIsDistrictRequirement AI_OpponentIsDistrict;
OpponentIsFortifiedRequirement AI_OpponentIsFortified;
OpponentPromotionClassRequirement AI_OpponentPromotionClass;
OpponentUnitTypeRequirement AI_OpponentUnit;
OpponentUnitDomainRequirement AI_OpponentDomain;
PlayerAttackingRequirement AI_PlayerAttacking;
PlayerAtPeaceRequirement AI_PlayerAtPeace;
PlayerIsBarbarianRequirement AI_PlayerIsBarbarian;
PlayerIsMinorCivRequirement AI_PlayerIsMinorCiv;
PlayerIsReligionFounderRequirement AI_PlayerFoundedReligion;
PlotAdjacentToDistrictRequirement AI_AdjacentDistrict;
PlotAdjacentToCoastRequirement AI_AdjacentToCoast;
PlotAdjacentToLakeRequirement AI_AdjacentToLake;
PlotAdjacentToFeatureRequirement AI_AdjacentFeature;
PlotAdjacentToImprovementRequirement AI_AdjacentImprovement;
PlotAdjacentToOwnerRequirement AI_AdjacentOwner;
PlotAdjacentToWonderRequirement AI_AdjacentWonder;
PlotAdjacentToResourceRequirement AI_AdjacentResource;
PlotAdjacentToRiverRequirement AI_AdjacentRiver;
PlotDistrictTagRequirement AI_PlotDistrictTag;
PlotDistrictTypeRequirement AI_PlotDistrictType;
PlotFeatureRequirement AI_PlotFeature;
PlayerGaveInfluenceRequirement AI_PlayerGaveInfluence;
PlayerGaveMostInfluenceRequirement AI_PlayerGaveMostInfluence;
PlayerInGoldenAgeRequirement AI_PlayerInGoldenAge;
PlayerHasPantheonRequirement AI_PlayerHasPantheon;
PlotHasDistrict AI_PlotDistrictExists;
PlotHasImprovement AI_PlotImprovementExists;
PlotImprovementTagRequirement AI_PlotImprovementTag;
PlotImprovementTypeRequirement AI_PlotImprovementType;
PlotAppealBetween AI_PlotAppealBetween;
PlotIsCoastRequirement AI_PlotIsCoast;
PlotIsHillsRequirement AI_PlotIsHills;
PlotResourceClassRequirement AI_PlotResourceClass;
PlotImprovedResourceClassRequirement AI_PlotImprovedResourceClass;
PlotResourceTagRequirement AI_PlotResourceTag;
PlotResourceTypeRequirement AI_PlotResourceType;
PlotResourceVisibleRequirement AI_PlotResourceVisible;
PlotTerrainMatchRequirement AI_PlotTerrainMatch;
AllianceTradeRouteRequirement AI_AllianceTradeRoute;
UnitPromotionClassMatchesRequirement AI_UnitPromotionClass;
UnitTagRequirement AI_UnitTag;
UnitTypeRequirement AI_UnitType;

// Linux XP2 RVA 0x20e4650
GameEffectAnalyzer::GameEffectAnalyzer() {
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_ALL_DISTRICTS_PRODUCTION")] = &AI_CityDistrictProduction;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ATTACH_MODIFIER")] = &AI_AttachModifier;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ATTACH_MODIFIER_TO_PLAYERTYPE")] = &AI_AttachModifier;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADD_RELIGIOUS_BUILDING")] = &AI_AddReligiousBuilding;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADD_RELIGIOUS_BUILDING_MULTIPLIER")] = &AI_AddReligiousBuildingMult;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADD_RELIGIOUS_UNIT")] = &AI_AddReligiousUnit;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_BUILDING_HOUSING")] = &AI_BuildingHousing;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_BUILDING_PRODUCTION")] = &AI_BuildingProduction;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_BUILDING_YIELD_CHANGE")] = &AI_BuildingYieldChange;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_BUILDING_YIELD_MODIFIER")] = &AI_BuildingYieldModifier;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_BUILDING_YIELD_MODIFIERS_FOR_DISTRICT")] = &AI_BuildingYieldForDistrictModifier;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_CITY_AIR_DEFENSE_BONUS")] = &AI_CityAirDefense;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_CITY_ALL_MILITARY_UNITS_PRODUCTION")] = &AI_CityUnitProduction;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_UNIT_DOMAIN_PRODUCTION")] = &AI_CityUnitDomainProduction;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_CITY_AMENITIES_FROM_RELIGION")] = &AI_CityAmeneties;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_CITY_AMENITIES_FROM_GOVERNORS")] = &AI_CityAmenetiesGov;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_CITY_ATTACKS_PER_TURN")] = &AI_CityAttacks;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_CITY_COMBAT_BONUS")] = &AI_CityCombatBonus;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_CITY_CORPS_ARMY_PRODUCTION")] = &AI_CityCorpsArmyProduction;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_CITY_CULTURE_BORDER_EXPANSION")] = &AI_BorderGrowth;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_CITY_ENTERTAINMENT")] = &AI_AdjustCityEntertainment;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_CITY_EXTRA_ACCUMULATION")] = &AI_AdjustCityExtraAccumulation;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_CITY_EXTRA_AMENITY_FOR_LUXURY_DIVERSITY")] = &AI_AdjustCityExtraAmenityForLuxuryDiversity;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_CITY_FREE_POWER")] = &AI_CityFreePower;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_CITY_GREAT_PERSON_POINTS_MODIFIER")] = &AI_CityGreatPersonPoints;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_CITY_GOLD_FROM_CITIZENS")] = &AI_CityPopulationGold;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_CITY_GROWTH")] = &AI_CityGrowth;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_CITY_IGNORE_STRATEGIC_RESOURCE_REQUIREMENTS")] = &AI_IgnoreStrategics;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_CITY_INNER_DEFENSE")] = &AI_InnerDefenses;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_CITY_OUTER_DEFENSE")] = &AI_OuterDefenses;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_CITY_POPULATION")] = &AI_CityPopulation;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_CITY_PRODUCTION_BUILDING")] = &AI_CityProductionBuilding;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_CITY_PRODUCTION_DISTRICT")] = &AI_CityProductionDistrict;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_CITY_PRODUCTION_UNIT")] = &AI_CityProductionUnit;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_CITY_PROPERTY")] = &AI_CityProperty;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_CITY_RANGED_STRIKE")] = &AI_CityRangeStrike;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_CITY_RELIGION_PRESSURE")] = &AI_CityReligiousPressure;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_CITY_SIEGE_PROTECTION")] = &AI_CitySiegeProtection;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_CITY_SPY_BONUS")] = &AI_CitySpyDefense;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_CITY_TOURISM")] = &AI_CityTourism;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_CITY_IMPROVEMENT_TOURISM")] = &AI_CityTourismImprovement;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_CITY_TOURISM_LATE_ERAS")] = &AI_CityTourismInEra;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_CITY_TOURISM_PER_FEATURE")] = &AI_CityTourismPerFeature;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_CITY_TRADE_ROUTE_YIELD_PER_DESTINATION_LUXURY_RESOURCE_FOR_INTERNATIONAL")] = &AI_CityTradeYieldPerDestLuxuryInternational;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_CITY_TRADE_ROUTE_YIELD_PER_DESTINATION_STRATEGIC_RESOURCE_FOR_INTERNATIONAL")] = &AI_CityTradeYieldPerDestStrategicInternational;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_CITY_YIELD_CHANGE")] = &AI_CityYieldChange;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_CITY_YIELD_MODIFIER")] = &AI_CityYieldModifier;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_CITY_YIELD_PER_DISTRICT")] = &AI_CityDistrictYield;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_CITY_YIELD_PER_POPULATION")] = &AI_CityPopulationYield;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_CITY_YIELD_PER_TERRAIN_CLASS_CITIES_IMPROVEMENT")] = &AI_CityYieldPerTerrianClass;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_CIVIC_BOOST")] = &AI_CivicBoost;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_TECHNOLOGY_BOOST")] = &AI_TechBoost;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_DIPLOMATIC_SCORE")] = &AI_Diplomacy;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_DISTRICT_AMENITY")] = &AI_DistrictAmenity;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_DISTRICT_GREAT_PERSON_POINTS")] = &AI_DistrictGreatPersonPoints;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_DISTRICT_HOUSING")] = &AI_DistrictHousing;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_DISTRICT_PRODUCTION")] = &AI_DistrictProduction;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_DISTRICT_PROPERTY")] = &AI_DistrictProperty;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_DISTRICT_YIELD_BASED_ON_APPEAL")] = &AI_DistrictYieldAppealChange;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_DISTRICT_BASE_YIELD_CHANGE")] = &AI_DistrictBaseYieldChange;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_DISTRICT_YIELD_CHANGE")] = &AI_DistrictYieldChange;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_DISTRICT_YIELD_MODIFIER")] = &AI_DistrictYieldModifier;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_DUPLICATE_FIRST_INFLUENCE_TOKEN")] = &AI_DuplicateFirstInfluenceToken;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_DUPLICATE_INFLUENCE_TOKEN_WHEN_RIVAL_GOVERNMENT")] = &AI_DuplicateInfluenceTokenWhenRivalGovernment;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_GREAT_PERSON_PATRONAGE_DISCOUNT_PERCENT")] = &AI_GreatPersonPatronage;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_PLAYER_BUFF_UNIT_PRODUCTION_YIELD")] = &AI_PlayerBuffUnitProductionYield;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_PLAYER_ERA_SCORE_PER_CIVIC_BOOST")] = &AI_EraScorePerCivicBoost;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_PLAYER_ERA_SCORE_PER_TECH_BOOST")] = &AI_EraScorePerTechBoost;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_PLAYER_RESOURCE_STOCKPILE_CAP")] = &AI_PlayerResourceStockpileCap;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_PLAYER_VALID_BUILDING")] = &AI_PlayerValidBuilding;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_EXTRA_UNIT_COPY")] = &AI_ExtraUnits;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_FLAT_BONUS")] = &AI_GreatPersonBonus;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_FULL_ACCESS_ONE_STRATEGIC")] = &AI_FullAccessOneStrategic;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_GAME_PROPERTY")] = &AI_GameProperty;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_GREAT_PERSON_POINTS")] = &AI_GreatPeoplePts;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_GREAT_PERSON_POINTS_PERCENT")] = &AI_GreatPeoplePtsPercent;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_GOVERNMENT_SLOTS")] = &AI_GovernmentSlots;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_IMPROVEMENT_AMENITY")] = &AI_ImprovementAmenity;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_IMPROVEMENT_PROPERTY")] = &AI_ImprovementProperty;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_IMPROVEMENT_HOUSING")] = &AI_ImprovementHousing;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_INFLUENCE_POINTS_PER_TURN")] = &AI_InfluencePointsPerTurn;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_NO_GREAT_PERSON_POINTS")] = &AI_NoGreatPeoplePts;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_PLAYER_ALWAYS_FULL_RELIGIOUS_TOURISM")] = &AI_PlayerFullReligiousTourism;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_PLAYER_ANYONE_PLUNDER_TO_FAVOR")] = &AI_TradeRoutePlunderFavor;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_PLAYER_ANYONE_TRADE_TO_FAVOR")] = &AI_TradeRouteFavor;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_PLAYER_BAN_CITY_PRODUCTION")] = &AI_BanCityProduction;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_PLAYER_BAN_RESOURCE")] = &AI_BanResource;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_PLAYER_BLOCK_UNIT_ENTRY")] = &AI_PlayerBlockUnitEntry;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_PLAYER_BUILDING_FAVOR")] = &AI_PlayerBuildingFavor;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_PLAYER_DISTRICT_CREATE_YIELD")] = &AI_DistrictCreationBonus;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_PLAYER_DIPLOMATIC_VICTORY_POINTS")] = &AI_DiplomaticPoints;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADD_PLAYER_FAVOR")] = &AI_PlayerFavor;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_PLAYER_EXTRA_FAVOR_PER_TURN")] = &AI_FavorPerTurn;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_PLAYER_FAITH_FROM_DISPERSAL")] = &AI_FaithDispersal;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_PLAYER_GOVERNMENT_SLOT_TYPE")] = &AI_GovtSlot;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_PLAYER_GOVERNOR_POINTS")] = &AI_GovernorPoints;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_PLAYER_GRIEVANCE_GENERATION")] = &AI_GrievanceGeneration;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_PLAYER_HAPPINESS")] = &AI_Happiness;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_PLAYER_HEALING_FROM_DISPERSAL")] = &AI_HealingFromDispersal;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_PLAYER_NO_CAP_RESOURCE")] = &AI_NoCapResource;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_PLAYER_OPEN_BORDERS_FROM_INFLUENCE")] = &AI_OpenBordersFromInfluence;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_PLAYER_PROPERTY")] = &AI_PlayerProperty;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_PLAYER_RESOURCE_ACCUMULATION_MODIFIER")] = &AI_PlayerResourceAccumulation;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_PLAYER_SCIENCE_VICTORY_POINTS_PER_TURN")] = &AI_PlayerScienceVp;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_PLAYER_SPY_BONUS")] = &AI_PlayerSpyBonus;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_PLAYER_STEAL_TECH_BOOSTS")] = &AI_StealTechBoosts;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_PLAYER_STRENGTH_MODIFIER")] = &AI_UnitCombatStrength;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_PLAYER_TARGET_CITY_SPY_YIELD_PERCENT")] = &AI_AdjustCitySpyYield;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_PLAYER_SUZERAIN_FAVOR_MULTIPLIER")] = &AI_PlayerSuzerainFavorMultiplier;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_PLAYER_TOKEN_ON_TRADE_ROUTE_STARTED")] = &AI_PlayerTokenForTradeRoute;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_PLAYER_TRADE_ROUTE_TOURISM_MODIFIER")] = &AI_TradeRouteTourism;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_PLAYER_TRADE_ROUTE_DESTINATION_YIELD_FOR_ALLY_ROUTE")] = &AI_PlayerTradeRouteDestinationYieldForAllyRoute;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_PLAYER_TRADE_ROUTE_ORIGIN_YIELD_FOR_ALLY_ROUTE")] = &AI_PlayerTradeRouteOriginYieldForAllyRoute;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_PLAYER_TOURISM")] = &AI_PlayerTourism;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_PLAYER_YIELD_CHANGE")] = &AI_PlayerYieldChange;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_PLAYER_YIELD_CHANGE_PER_GREAT_PERSON_CLASS_ON_RESOURCE")] = &AI_PlayerYieldChangePerGreatPerson;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_PLAYER_YIELD_CHANGE_PER_TRIBUTARY")] = &AI_PlayerYieldChangePerTributary;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_PLAYER_YIELD_CHANGE_PER_USED_INFLUENCE_TOKEN")] = &AI_PlayerYieldChangePerInfluenceToken;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_PLAYER_YIELD_MODIFIER_PER_TRIBUTARY")] = &AI_PlayerYieldModifierPerTributary;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_PLOT_PURCHASE_COST")] = &AI_PurchasePlot;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_PLOT_YIELD")] = &AI_AdjustPlotYield;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_PROJECT_PRODUCTION")] = &AI_AdjustProjectProduction;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_RESOURCE_POWER_PROVIDED_GOVERNOR")] = &AI_AdjustResourcePowerGovernor;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_UNIT_PILLAGE_DISTRICT_MODIFIER")] = &AI_PillageDistrict;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_UNIT_NO_FOREIGN_SPREAD")] = &AI_UnitNoForeignSpread;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_POLICY_AMENITY")] = &AI_PolicyAmenity;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_POLICY_HOUSING")] = &AI_PolicyHousing;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_RIVER_DISTRICT_PRODUCTION")] = &AI_DistrictsOnRivers;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_RIVER_WONDER_PRODUCTION")] = &AI_WondersOnRivers;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_SPACE_RACE_PROJECTS_PRODUCTION")] = &AI_SpaceRaceProduction;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_TRADE_ROUTE_CAPACITY")] = &AI_TradeRouteCapacity;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_UNIT_TRADE_ROUTE_PLUNDER_IMMUNITY")] = &AI_TradeRouteImmunity;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_TRADE_ROUTE_YIELD")] = &AI_TradeRouteYield;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_TRADE_ROUTE_YIELD_CHANGE")] = &AI_TradeRouteYield;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_TRADE_ROUTE_YIELD_FOR_DOMESTIC")] = &AI_TradeRouteYieldForDomestic;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_TRADE_ROUTE_YIELD_FOR_INTERNATIONAL")] = &AI_TradeRouteYieldForInternational;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_TRADE_ROUTE_YIELD_TO_OTHERS")] = &AI_TradeRouteYieldForOthers;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_UNIT_BARBARIAN_COMBAT")] = &AI_CombatAdjustment;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_UNIT_EXPERIENCE_MODIFIER")] = &AI_UnitXp;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_UNIT_BUILD_CHARGES")] = &AI_UnitCharges;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_UNIT_BYPASS_WALLS")] = &AI_UnitBypassWall;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_UNIT_CANNOT_ATTACK")] = &AI_UnitCannotAttack;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_UNIT_CLEAR_TERRAIN_START_MOVEMENT")] = &AI_UnitExtraMoves;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_UNIT_DIRECT_LOYALTY_DAMAGE")] = &AI_UnitLoyaltyDamage;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_UNIT_ENABLE_WALL_ATTACK")] = &AI_UnitWallAttack;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_UNIT_ENABLE_WALL_ATTACK_WHOLE_GAME_PROMOTION_CLASS")] = &AI_UnitAttackWallWholeGamePromotionClass;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_UNIT_FRIENDLY_TERRITORY_START_MOVEMENT")] = &AI_UnitFriendlyTerritoryMovement;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_UNIT_GRANT_EXPERIENCE")] = &AI_UnitGrantExperience;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_UNIT_IGNORE_TERRAIN_COST")] = &AI_UnitIgnoreTerrain;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_UNIT_MOVEMENT")] = &AI_UnitMovement;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_PLAYER_UNIT_UPGRADE_DISCOUNT_PERCENT")] = &AI_UnitUpgradeDiscount;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_UNIT_PILLAGE_IMPROVEMENT_MODIFIER")] = &AI_PlayerPillageImprovement;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_UNIT_SEE_THROUGH_FEATURES")] = &AI_UnitSeeThrough;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_UNIT_SPY_OPERATION_TIME")] = &AI_UnitSpyOperationTime;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_UNIT_STRENGTH_REDUCTION_FOR_DAMAGE_MODIFIER")] = &AI_UnitStrengthReductionForDamage;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_UNIT_TAG_ERA_PRODUCTION")] = &AI_UnitTagEraProduction;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_UNIT_IGNORE_ZOC")] = &AI_UnitIgnoreZoc;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_UNIT_MAINTENANCE_DISCOUNT")] = &AI_UnitMaintenanceDiscount;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_UNIT_MOVE_AND_ATTACK")] = &AI_UnitMoveAndAttack;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_UNIT_PARADROP_ABILITY")] = &AI_UnitParadrop;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_UNIT_PRODUCTION")] = &AI_UnitProduction;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_ALL_UNITS_PURCHASE_COST")] = &AI_UnitPurchaseCost;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_UNIT_PROPERTY")] = &AI_UnitProperty;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_UNIT_ROCK_BAND_TOURISM_BOMB_VALUE_PEACE")] = &AI_UnitRockBandTourismBomValuePeace;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_UNIT_SEA_MOVEMENT")] = &AI_UnitSeaMoves;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_UNIT_SIGHT")] = &AI_UnitSight;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_PLAYER_WMD_COUNT")] = &AI_WmdCount;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_VALID_FEATURES_DISTRICTS")] = &AI_DistrictFeatures;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_VALID_FEATURES_WONDERS")] = &AI_WonderFeatures;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_WAR_WEARINESS")] = &AI_WarWeariness;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ALLIANCE_ENVOY_POINTS_FROM_ALLY_TRIBUTARIES")] = &AI_AllianceEnvoys;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ADJUST_ALLIANCE_PLAYER_STRENGTH_MODIFIER")] = &AI_AlliancePlayerStrength;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ALLIANCE_RESEARCH_AGREEMENT")] = &AI_AllianceResearch;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ALLIANCE_SCIENCE_SHARING")] = &AI_AllianceScience;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ALLIANCE_TOURISM_SHARING")] = &AI_AllianceTourism;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ALLIANCE_YIELD_INCOME_FROM_ALLY_RELIGION")] = &AI_AllianceYieldFromReligion;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ASSIGN_CITY_PROPERTY")] = &AI_GrantCityProperty;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ASSIGN_DISTRICT_PROPERTY")] = &AI_GrantDistrictProperty;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ASSIGN_GAME_PROPERTY")] = &AI_GrantGameProperty;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ASSIGN_PLAYER_PROPERTY")] = &AI_GrantPlayerProperty;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ASSIGN_UNIT_PROPERTY")] = &AI_GrantUnitProperty;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_CITY_GRANT_HERO")] = &AI_GrantHero;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_CITY_RECOMMISSION_REACTOR")] = &AI_RecommissionReactor;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_DISABLE_PLAYER_GRIEVANCE_DECAY")] = &AI_DisableGrievanceDecay;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_ENABLE_UNIT_FAITH_PURCHASE")] = &AI_EnableUnitFaithPurchase;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_EXPLORE_ENTIRE_MAP")] = &AI_ExploreMap;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_FEATURE_ADJACENCY")] = &AI_FeatureAdjacency;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_GOVERNOR_ADJUST_CITY_COPY_LUXURIES_FOR_IMPORT")] = &AI_GovCopyLuxuries;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_GOVERNOR_ADJUST_CITY_COPY_STRATEGICS_FOR_IMPORT")] = &AI_GovCopyStrategics;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_GOVERNOR_ADJUST_CITY_TOKENS_GRANTED")] = &AI_GovGrantEnvoys;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_GOVERNOR_ADJUST_CITY_TOKENS_GRANTED_MODIFIER")] = &AI_GovIncreaseEnvoys;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_GRANT_ABILITY")] = &AI_GrantAbility;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_GRANT_ALL_TECHNOLOGY_BOOST_BY_ERA")] = &AI_GrantAllTechBoost;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_GRANT_BUILDING_IN_CITY")] = &AI_GrantBuilding;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_GRANT_CITY_OWNER_INFLUENCE_TOKEN_WONDER")] = &AI_GrantInfluenceWonder;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_GRANT_CITY_YIELD_PERCENT_UNIT_CREATED_COST")] = &AI_GrantCityYield;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_GRANT_COMBAT_ADJACENCY")] = &AI_GrantCombatAdjacency;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_GRANT_GREAT_PERSON_CLASS_IN_CITY")] = &AI_GrantGreatPerson;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_GRANT_FREE_RESOURCE_EXTRACTED")] = &AI_GrantFreeResourceExtraction;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_GRANT_FREE_RESOURCE_VISIBILITY")] = &AI_GrantFreeResourceVisibility;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_GRANT_INFLUENCE_TOKEN")] = &AI_GrantInfluenceToken;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_GRANT_PLAYER_FAITH_FROM_HARVEST")] = &AI_GrantFaithFromHarvest;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_GRANT_PLAYER_FAITH_FROM_REMOVE_FEATURE")] = &AI_GrantFaithFromFeature;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_GRANT_RANDOM_TECHNOLOGY_BOOST_BY_ERA")] = &AI_GrantTechBoost;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_GRANT_RANDOM_CIVIC_BOOST_BY_ERA")] = &AI_GrantCivicBoost;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_GRANT_SPY")] = &AI_GrantSpy;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_GRANT_UNIT_IN_CITY")] = &AI_GrantUnit;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_GRANT_YIELD")] = &AI_GrantYield;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_GRANT_YIELD_BASED_ON_CURRENT_YIELD_RATE")] = &AI_GrantYieldFromYieldRate;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_MOUNTAIN_PORTAL")] = &AI_MountainTunnel;
    m_effectAnalyzers[Utilities::MakeHash("EFFECT_TERRAIN_ADJACENCY")] = &AI_TerrainAdjacency;
    m_collectionAnalyzers[Utilities::MakeHash("COLLECTION_ALL_CAPITAL_CITIES")] = &AI_AllCapitalCities;
    m_collectionAnalyzers[Utilities::MakeHash("COLLECTION_ALL_CAPITAL_DISTRICTS")] = &AI_AllCapitalDistricts;
    m_collectionAnalyzers[Utilities::MakeHash("COLLECTION_ALL_CITIES")] = &AI_AllCities;
    m_collectionAnalyzers[Utilities::MakeHash("COLLECTION_ALL_PLAYERS")] = &AI_AllPlayers;
    m_collectionAnalyzers[Utilities::MakeHash("COLLECTION_ALL_UNITS")] = &AI_AllUnits;
    m_collectionAnalyzers[Utilities::MakeHash("COLLECTION_ALLIANCE_CITIES")] = &AI_AllianceCities;
    m_collectionAnalyzers[Utilities::MakeHash("COLLECTION_ALLIANCE_COMBATS")] = &AI_AllianceCombats;
    m_collectionAnalyzers[Utilities::MakeHash("COLLECTION_ALLIANCE_PLAYERS")] = &AI_AlliancePlayers;
    m_collectionAnalyzers[Utilities::MakeHash("COLLECTION_ALLIANCE_TRAINED_UNITS")] = &AI_AllianceTrainedUnits;
    m_collectionAnalyzers[Utilities::MakeHash("COLLECTION_ALLIANCE_TRADEROUTES")] = &AI_AllianceTradeRoutes;
    m_collectionAnalyzers[Utilities::MakeHash("COLLECTION_ALLIANCE_UNITS")] = &AI_AllianceUnits;
    m_collectionAnalyzers[Utilities::MakeHash("COLLECTION_CITY_DISTRICTS")] = &AI_CityDistricts;
    m_collectionAnalyzers[Utilities::MakeHash("COLLECTION_CITY_PLOT_YIELDS")] = &AI_CityPlots;
    m_collectionAnalyzers[Utilities::MakeHash("COLLECTION_CITY_TRAINED_UNITS")] = &AI_CityTrainedUnits;
    m_collectionAnalyzers[Utilities::MakeHash("COLLECTION_MAJOR_MINOR_PLAYERS")] = &AI_MajorMinorPlayers;
    m_collectionAnalyzers[Utilities::MakeHash("COLLECTION_MAJOR_PLAYERS")] = &AI_MajorPlayers;
    m_collectionAnalyzers[Utilities::MakeHash("COLLECTION_MINOR_PLAYERS")] = &AI_MinorPlayers;
    m_collectionAnalyzers[Utilities::MakeHash("COLLECTION_OWNER")] = &AI_Owner;
    m_collectionAnalyzers[Utilities::MakeHash("COLLECTION_PLAYER_CAPITAL_CITY")] = &AI_PlayerCapitalCity;
    m_collectionAnalyzers[Utilities::MakeHash("COLLECTION_PLAYER_CAPITAL_DISTRICTS")] = &AI_PlayerCapitalDistricts;
    m_collectionAnalyzers[Utilities::MakeHash("COLLECTION_PLAYER_CITIES")] = &AI_PlayerCities;
    m_collectionAnalyzers[Utilities::MakeHash("COLLECTION_PLAYER_DISTRICTS")] = &AI_PlayerDistricts;
    m_collectionAnalyzers[Utilities::MakeHash("COLLECTION_PLAYER_PLOT_YIELDS")] = &AI_PlayerPlotYields;
    m_collectionAnalyzers[Utilities::MakeHash("COLLECTION_PLAYER_UNITS")] = &AI_PlayerUnits;
    m_collectionAnalyzers[Utilities::MakeHash("COLLECTION_SINGLE_PLOT_YIELDS")] = &AI_SinglePlotYields;
    m_collectionAnalyzers[Utilities::MakeHash("COLLECTION_UNIT_COMBAT")] = &AI_UnitCombat;
    m_collectionAnalyzers[Utilities::MakeHash("COLLECTION_UNIT_NEAREST_CITY")] = &AI_UnitNearestCity;
    m_requirementAnalyzers[Utilities::MakeHash("REQUIREMENT_ALWAYS_MET")] = &AI_AlwaysMet;
    m_requirementAnalyzers[Utilities::MakeHash("REQUIREMENT_NEVER_MET")] = &AI_NeverMet;
    m_requirementAnalyzers[Utilities::MakeHash("REQUIREMENT_MET")] = &AI_IsMet;
    m_requirementAnalyzers[Utilities::MakeHash("REQUIREMENT_NOT_MET")] = &AI_IsNotMet;
    m_requirementAnalyzers[Utilities::MakeHash("REQUIREMENTSET_IS_MET")] = &AI_SetMet;
    m_requirementAnalyzers[Utilities::MakeHash("REQUIREMENT_CITY_FOLLOWS_PANTHEON")] = &AI_CityHasPantheon;
    m_requirementAnalyzers[Utilities::MakeHash("REQUIREMENT_CITY_FOLLOWS_RELIGION")] = &AI_CityHasReligion;
    m_requirementAnalyzers[Utilities::MakeHash("REQUIREMENT_CITY_HAS_BUILDING")] = &AI_CityHasBuilding;
    m_requirementAnalyzers[Utilities::MakeHash("REQUIREMENT_CITY_HAS_DISTRICT")] = &AI_CityHasDistrict;
    m_requirementAnalyzers[Utilities::MakeHash("REQUIREMENT_CITY_HAS_X_SPECIALTY_DISTRICTS")] = &AI_CityHasDistricts;
    m_requirementAnalyzers[Utilities::MakeHash("REQUIREMENT_CITY_HAS_GARRISON_UNIT")] = &AI_CityHasGarrison;
    m_requirementAnalyzers[Utilities::MakeHash("REQUIREMENT_CITY_HAS_GOVERNOR")] = &AI_CityHasGovernor;
    m_requirementAnalyzers[Utilities::MakeHash("REQUIREMENT_CITY_HAS_HIGH_ADJACENCY_DISTRICT")] = &AI_CityHasGoodDistrict;
    m_requirementAnalyzers[Utilities::MakeHash("REQUIREMENT_CITY_HAS_X_POPULATION")] = &AI_CityHasPopulation;
    m_requirementAnalyzers[Utilities::MakeHash("REQUIREMENT_CITY_IS_OWNER_CAPITAL_CONTINENT")] = &AI_CityIsOwnerCapitalContinent;
    m_requirementAnalyzers[Utilities::MakeHash("REQUIREMENT_COMBAT_TYPE_MATCHES")] = &AI_CombatType;
    m_requirementAnalyzers[Utilities::MakeHash("REQUIREMENT_DECLARED_FRIEND")] = &AI_DeclaredFriend;
    m_requirementAnalyzers[Utilities::MakeHash("REQUIREMENT_DELEGATION")] = &AI_Delegation;
    m_requirementAnalyzers[Utilities::MakeHash("REQUIREMENT_DISTRICT_TYPE_MATCHES")] = &AI_DistrictMatches;
    m_requirementAnalyzers[Utilities::MakeHash("REQUIREMENT_DENOUNCED")] = &AI_Denounced;
    m_requirementAnalyzers[Utilities::MakeHash("REQUIREMENT_HAD_FRIENDLY_MEETING")] = &AI_FriendlyMeeting;
    m_requirementAnalyzers[Utilities::MakeHash("REQUIREMENT_NEAR_CULTURE_BORDER")] = &AI_NearBorder;
    m_requirementAnalyzers[Utilities::MakeHash("REQUIREMENT_OPPONENT_IS_BARBARIAN")] = &AI_OpponentIsBarbarian;
    m_requirementAnalyzers[Utilities::MakeHash("REQUIREMENT_OPPONENT_IS_DISTRICT")] = &AI_OpponentIsDistrict;
    m_requirementAnalyzers[Utilities::MakeHash("REQUIREMENT_OPPONENT_IS_FORTIFIED")] = &AI_OpponentIsFortified;
    m_requirementAnalyzers[Utilities::MakeHash("REQUIREMENT_OPPONENT_UNIT_PROMOTION_CLASS_MATCHES")] = &AI_OpponentPromotionClass;
    m_requirementAnalyzers[Utilities::MakeHash("REQUIREMENT_OPPONENT_UNIT_TYPE_MATCHES")] = &AI_OpponentUnit;
    m_requirementAnalyzers[Utilities::MakeHash("REQUIREMENT_OPPONENT_UNIT_DOMAIN_MATCHES")] = &AI_OpponentDomain;
    m_requirementAnalyzers[Utilities::MakeHash("REQUIREMENT_PLAYER_IS_ATTACKING")] = &AI_PlayerAttacking;
    m_requirementAnalyzers[Utilities::MakeHash("REQUIREMENT_PLAYER_IS_AT_PEACE")] = &AI_PlayerAtPeace;
    m_requirementAnalyzers[Utilities::MakeHash("REQUIREMENT_PLAYER_IS_BARBARIAN")] = &AI_PlayerIsBarbarian;
    m_requirementAnalyzers[Utilities::MakeHash("REQUIREMENT_PLAYER_IS_MINOR")] = &AI_PlayerIsMinorCiv;
    m_requirementAnalyzers[Utilities::MakeHash("REQUIREMENT_PLAYER_IS_RELIGION_FOUNDER")] = &AI_PlayerFoundedReligion;
    m_requirementAnalyzers[Utilities::MakeHash("REQUIREMENT_PLAYER_HAS_GIVEN_INFLUENCE_TOKENS")] = &AI_PlayerGaveInfluence;
    m_requirementAnalyzers[Utilities::MakeHash("REQUIREMENT_PLAYER_HAS_GIVEN_MOST_INFLUENCE_TOKENS")] = &AI_PlayerGaveMostInfluence;
    m_requirementAnalyzers[Utilities::MakeHash("REQUIREMENT_PLAYER_HAS_GOLDEN_AGE")] = &AI_PlayerInGoldenAge;
    m_requirementAnalyzers[Utilities::MakeHash("REQUIREMENT_PLAYER_HAS_PANTHEON")] = &AI_PlayerHasPantheon;
    m_requirementAnalyzers[Utilities::MakeHash("REQUIREMENT_PLOT_ADJACENT_DISTRICT_TYPE_MATCHES")] = &AI_AdjacentDistrict;
    m_requirementAnalyzers[Utilities::MakeHash("REQUIREMENT_PLOT_ADJACENT_TO_COAST")] = &AI_AdjacentToCoast;
    m_requirementAnalyzers[Utilities::MakeHash("REQUIREMENT_PLOT_ADJACENT_TO_LAKE")] = &AI_AdjacentToLake;
    m_requirementAnalyzers[Utilities::MakeHash("REQUIREMENT_PLOT_ADJACENT_FEATURE_TYPE_MATCHES")] = &AI_AdjacentFeature;
    m_requirementAnalyzers[Utilities::MakeHash("REQUIREMENT_PLOT_ADJACENT_IMPROVEMENT_TYPE_MATCHES")] = &AI_AdjacentImprovement;
    m_requirementAnalyzers[Utilities::MakeHash("REQUIREMENT_PLOT_ADJACENT_RESOURCE_CLASS_TYPE_MATCHES")] = &AI_AdjacentResource;
    m_requirementAnalyzers[Utilities::MakeHash("REQUIREMENT_PLOT_ADJACENT_TO_OWNER")] = &AI_AdjacentOwner;
    m_requirementAnalyzers[Utilities::MakeHash("REQUIREMENT_PLOT_ADJACENT_TO_WONDER")] = &AI_AdjacentWonder;
    m_requirementAnalyzers[Utilities::MakeHash("REQUIREMENT_PLOT_ADJACENT_TO_RIVER")] = &AI_AdjacentRiver;
    m_requirementAnalyzers[Utilities::MakeHash("REQUIREMENT_PLOT_DISTRICT_TAG_MATCHES")] = &AI_PlotDistrictTag;
    m_requirementAnalyzers[Utilities::MakeHash("REQUIREMENT_PLOT_DISTRICT_TYPE_MATCHES")] = &AI_PlotDistrictType;
    m_requirementAnalyzers[Utilities::MakeHash("REQUIREMENT_PLOT_FEATURE_TYPE_MATCHES")] = &AI_PlotFeature;
    m_requirementAnalyzers[Utilities::MakeHash("REQUIREMENT_PLOT_HAS_ANY_DISTRICT")] = &AI_PlotDistrictExists;
    m_requirementAnalyzers[Utilities::MakeHash("REQUIREMENT_PLOT_HAS_ANY_IMPROVEMENT")] = &AI_PlotImprovementExists;
    m_requirementAnalyzers[Utilities::MakeHash("REQUIREMENT_PLOT_IMPROVEMENT_TAG_MATCHES")] = &AI_PlotImprovementTag;
    m_requirementAnalyzers[Utilities::MakeHash("REQUIREMENT_PLOT_IMPROVEMENT_TYPE_MATCHES")] = &AI_PlotImprovementType;
    m_requirementAnalyzers[Utilities::MakeHash("REQUIREMENT_PLOT_IS_APPEAL_BETWEEN")] = &AI_PlotAppealBetween;
    m_requirementAnalyzers[Utilities::MakeHash("REQUIREMENT_PLOT_IS_COAST")] = &AI_PlotIsCoast;
    m_requirementAnalyzers[Utilities::MakeHash("REQUIREMENT_PLOT_IS_HILLS")] = &AI_PlotIsHills;
    m_requirementAnalyzers[Utilities::MakeHash("REQUIREMENT_PLOT_RESOURCE_CLASS_TYPE_MATCHES")] = &AI_PlotResourceClass;
    m_requirementAnalyzers[Utilities::MakeHash("REQUIREMENT_PLOT_IMPROVED_RESOURCE_CLASS_TYPE_MATCHES")] = &AI_PlotImprovedResourceClass;
    m_requirementAnalyzers[Utilities::MakeHash("REQUIREMENT_PLOT_RESOURCE_TAG_MATCHES")] = &AI_PlotResourceTag;
    m_requirementAnalyzers[Utilities::MakeHash("REQUIREMENT_PLOT_RESOURCE_TYPE_MATCHES")] = &AI_PlotResourceType;
    m_requirementAnalyzers[Utilities::MakeHash("REQUIREMENT_PLOT_RESOURCE_VISIBLE")] = &AI_PlotResourceVisible;
    m_requirementAnalyzers[Utilities::MakeHash("REQUIREMENT_PLOT_TERRAIN_TYPE_MATCHES")] = &AI_PlotTerrainMatch;
    m_requirementAnalyzers[Utilities::MakeHash("REQUIREMENT_TRADE_ROUTE_BETWEEN_ALLIANCE_PARTNERS")] = &AI_AllianceTradeRoute;
    m_requirementAnalyzers[Utilities::MakeHash("REQUIREMENT_UNIT_PROMOTION_CLASS_MATCHES")] = &AI_UnitPromotionClass;
    m_requirementAnalyzers[Utilities::MakeHash("REQUIREMENT_UNIT_TAG_MATCHES")] = &AI_UnitTag;
    m_requirementAnalyzers[Utilities::MakeHash("REQUIREMENT_UNIT_TYPE_MATCHES")] = &AI_UnitType;
}

// Linux XP2 RVA 0x20e7c20
GameEffectAnalyzer::~GameEffectAnalyzer() {
    m_effectAnalyzers.clear();
    m_collectionAnalyzers.clear();
}

} // namespace GameCore::AI

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.auto.inl"

namespace GameCore::AI {

// Linux XP2 RVA 0x20e7c90
ModifierAnalyzer::~ModifierAnalyzer() {
    delete EffectAnalyzerData;
    EffectAnalyzerData = nullptr;
}

// Linux XP2 RVA 0x20e7c70
ModifierAnalyzer::ModifierAnalyzer()
    : EffectAnalyzer(nullptr), CollectionAnalyzer(nullptr), SubjectRequirementHash(0),
      ModifierId(), EffectAnalyzerData(nullptr) {}

} // namespace GameCore::AI
