#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Movement.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Formation_MovementPathFinder.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.parts/ScratchPointers.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Movement.parts/UnitPathCacheData.hpp"
#include "Civ6/Src/GameCore/Core/Common/Route_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Formations.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_MoveTo.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.inl"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature_UnitMovement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Feature_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/InfluenceMap.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitPlanning_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/BarbarianClans_Manager.h"
#include "Reconstruction/inc/GameCore/LocalOptions/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Reconstruction/inc/GameCore/Rules/Movement/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Movement.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CManager.h"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/MakeDelegate.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate4.inl"
#include "Civ6/Src/GameCore/Shared/Base/ObjectPairingManager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/FormationsAccess.inl"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitPlanning_Manager.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.parts/RegionEvaluator.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.parts/Manager.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Formation_Movement.parts/MovementAccess.inl"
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
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/RiverAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/ImprovementOwner.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/TerrainAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/UnitCount.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/RouteType.inl"
#include "Civ6/Src/GameCore/Core/Common/Route_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_SparseAttributeTable.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.parts/UnitContainer.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.parts/Coordinates.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_NodeVector.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.parts/Units.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/Shared/Random.inl"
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
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.parts/BaseHandler.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/Request.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/ReligionInitiation.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/PlunderFaith.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/ReligionHealCharges.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/SightModifiers.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/AI/InfluenceMap.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitPlanning_Manager.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitPlanning_Manager.parts/PlotsOnly.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.parts/CampLocation.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/BarbarianClans_Manager.parts/ClansManager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/BarbarianClans_Manager.parts/UniqueUnitClaimData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Manager.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/District.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/Feature.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature_UnitMovement.parts/Feature_UnitMovement.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.auto.inl"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Movement.parts/Movement.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Movement.parts/Values.auto.inl"

inline GameCore::PlayerTypes GameCore::Formation::UnitPathCacheData::GetOwner() const { return m_ePlayerID; }
inline bool GameCore::Formation::UnitPathCacheData::IncludesNavalUnit() const { return m_bIncludesNavalUnit; }
inline bool GameCore::Formation::UnitPathCacheData::IncludesLandUnit() const { return m_bIncludesLandUnit; }
inline bool GameCore::Formation::UnitPathCacheData::IncludesAirUnit() const { return m_bIncludesAirUnit; }
inline bool GameCore::Formation::UnitPathCacheData::IncludesHoverUnit() const { return m_bIncludesHoverUnit; }
inline int GameCore::Formation::UnitPathCacheData::GetMaxMoves() const { return m_iMaxMoves; }
inline bool GameCore::Formation::UnitPathCacheData::IsEmbarked() const { return m_bIsEmbarked; }
inline bool GameCore::Formation::UnitPathCacheData::IsHuman() const { return m_bIsHuman; }
inline bool GameCore::Formation::UnitPathCacheData::IsAutomated() const { return m_bIsAutomated; }
inline bool GameCore::Formation::UnitPathCacheData::CanAttack() const { return m_bCanAttack; }
inline bool GameCore::Formation::UnitPathCacheData::IgnoresZOC() const { return m_bIgnoresZOC; }
inline GameCore::ReligionTypes GameCore::Formation::UnitPathCacheData::GetReligion() const { return m_eReligion; }
inline int GameCore::Formation::UnitPathCacheData::GetBarbarianTribeIndex() const { return m_iBarbarianTribeIndex; }
inline GameCore::DomainTypes GameCore::Formation::UnitPathCacheData::GetDomainType() const { return m_eDomainType; }
inline int GameCore::Formation::UnitPathCacheData::GetLastMovementTurns() const { return m_iLastMovementTurns; }
inline const GameCore::Map::Plot::Instance * GameCore::Formation::UnitPathCacheData::GetFinalDestination() { return m_pkFinalDestination; }
inline GameCore::FixedPoint GameCore::Formation::UnitPathCacheData::GetLastMovementRemaining() const {
    return m_xLastMovementRemaining;
}
inline GameCore::FixedPoint GameCore::Formation::UnitPathCacheData::GetLastMovementExitCost() const {
    return m_xLastMovementExitCost;
}
inline const GameCore::Map::Player::Visibility::Instance &
GameCore::Formation::UnitPathCacheData::GetPlayerVisibility() const {
    return *m_pkPlayerVisibility;
}
inline GameCore::FixedPoint GameCore::Formation::UnitPathCacheData::GetStartingMovementRemaining() const {
    return m_xStartingMovementRemaining;
}
inline int GameCore::Formation::UnitPathCacheData::GetBaseMoves(GameCore::DomainTypes eDomain) const {
    return m_aBaseMoves[static_cast<int>(eDomain)];
}
inline GameCore::FixedPoint GameCore::Formation::UnitPathCacheData::GetLastMovementCost() const {
    return m_xLastMovementCost;
}

#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParameters.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/LayeredPlotCoord.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.inl"
#include "Civ6/Src/GameCore/Core/Common/Feature_Instance.inl"
#include "Reconstruction/auto/GameCore/Map/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributes.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.inl"
#include "Civ6/Src/GameCore/Core/Common/Route_Instance.parts/Portal_Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.parts/PackedCoord.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.parts/ResultNode.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_TwoLayer.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.parts/WorkingNode.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.parts/WorkingNodeCacheData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/BeliefYield.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/CasusBelliData.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/Diplomacy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.parts/DiplomacyBlackboard.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/DistrictID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Formations.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/ReligionBuildingYieldModifier.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/UnitID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.parts/Units.auto.inl"
#include "Reconstruction/auto/GameCore/Reporting/Notification/Functions.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Location0.auto.inl"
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
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.parts/BaseHandler.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/Node.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/Operation.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/PreOperationState.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/Request.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/SightModifiers.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.inl"
#include "Reconstruction/auto/Platform/Job.inl"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.inl"
#include <functional>

namespace GameCore::Formation {

// Linux XP2 RVA 0x29455b0
static uint MoveOptionsToPlacementValidateOptions(uint flags) {
    uint result = 0;
    if (flags & 4u) result |= 8u;
    if (flags & 16u) result |= 1u;
    if (flags & 32u) result |= 2u;
    if (flags & 0x2000u) result |= 128u;
    return result;
}

// Linux XP2 RVA 0x2948e60
static void AddPathMetaData(GameCore::Pathfinder::ResultNodeArray & path,
                            const GameCore::Formation::Instance * formation) {
    if (!path.size()) return;
    const auto * map = Context::Globals::GetMap();
    const auto & visibility = Context::Globals::GetPlayerVisibility(formation->GetOwner());
    uint remaining = path.size();
    if (!remaining) return;
    uint nodeIndex = remaining - 1;
    for (; remaining > 0; --remaining, --nodeIndex) {
        auto & node = path[nodeIndex];
        if (!map->IsPlot(node.m_iX, node.m_iY)) continue;
        if (visibility.IsVisible(node.GetLocation())) continue;
        node.SetFlag(1);
        if (remaining + 1 < path.size()) path[remaining].SetFlag(2);
        if (map->IsPlot(path[0].GetLocation()) &&
            !visibility.IsVisible(path[0].GetLocation())) path[0].SetFlag(1);
        break;
    }
}
// Linux XP2 RVA 0x2948b90
bool Movement::GeneratePath(GameCore::Pathfinder::ResultNodeArray * output,
                            const Formation::Instance * formation,
                            const PlotCoord & destination, uint modifiers,
                            bool reuse, int * pathTurns) {
    auto * finder = static_cast<MovementPathFinder *>(ms_kInstance.AcquirePathFinder());
    finder->m_pkPathFormation = formation;
    finder->m_uiModifiers = modifiers;
    if (!formation->m_bHasMoved.get()) finder->m_uiModifiers |= 0x100;
    if (formation->GetDomain() == static_cast<DomainTypes>(0) &&
        formation->GetUnitCount() > 1 &&
        (formation->IncludesUnitOfDomain(static_cast<DomainTypes>(2)) ||
         formation->IncludesUnitOfDomain(static_cast<DomainTypes>(4)))) {
        finder->m_uiModifiers |= 0x2000;
    }
    const bool found = finder->GeneratePathTo(formation, destination.x, destination.y,
                                               static_cast<int>(finder->m_uiModifiers), reuse);
    if (output) {
        GameCore::Pathfinder::Instance::CopyPath(finder->GetLastNode(), *output);
        AddPathMetaData(*output, formation);
        if (pathTurns) {
            *pathTurns = 0x7fffffff;
            if (found && output->size()) *pathTurns = output->front().m_iData2;
        }
    } else if (pathTurns) {
        *pathTurns = 0x7fffffff;
        if (found) {
            *pathTurns = GameCore::Pathfinder::Instance::GetPathTurns(finder->GetLastNode());
        }
    }
    finder->ReleaseLock();
    return found;
}

// Linux XP2 RVA 0x2948d20
bool Movement::GeneratePath(Formation::Instance * formation, const PlotCoord & destination,
                            uint modifiers, bool reuse, int * pathTurns) {
    auto * finder = static_cast<MovementPathFinder *>(ms_kInstance.AcquirePathFinder());
    finder->m_pkPathFormation = formation;
    finder->m_uiModifiers = modifiers;
    if (!formation->m_bHasMoved.get()) finder->m_uiModifiers |= 0x100;
    if (formation->GetDomain() == static_cast<DomainTypes>(0) &&
        formation->GetUnitCount() > 1 &&
        (formation->IncludesUnitOfDomain(static_cast<DomainTypes>(2)) ||
         formation->IncludesUnitOfDomain(static_cast<DomainTypes>(4)))) {
        finder->m_uiModifiers |= 0x2000;
    }
    const bool found = finder->GeneratePathTo(formation, destination.x, destination.y,
                                               static_cast<int>(finder->m_uiModifiers), reuse);
    CopyAssignment(formation->m_kLastPathCacheLocation, destination);
    auto & output = formation->m_kLastPath.edit();
    GameCore::Pathfinder::Instance::CopyPath(finder->GetLastNode(), output);
    AddPathMetaData(output, formation);
    if (pathTurns) {
        *pathTurns = 0x7fffffff;
        if (found && output.size()) *pathTurns = output.front().m_iData2;
    }
    finder->ReleaseLock();
    return found;
}

Movement Movement::ms_kInstance;

// Linux XP2 RVA 0x2946400
int Movement::PathDest(int x, int y, const void *, GameCore::Pathfinder::Instance * finder) {
#ifdef _MSC_VER
    return x == finder->GetDestX() && y == finder->GetDestY();
#else
    if (finder->GetDestX() == x) {
        if (finder->GetDestY() == y) return 1;
    }
    return 0;
#endif
}

// Linux XP2 RVA 0x29482c0
int Movement::TestMoveTo(Formation::Instance * formation, const PlotCoord location,
                         uint modifiers) {
    if (formation->GetLocation() == location) return 0;
    auto * map = Context::Globals::GetMap();
    if (!map->IsPlot(location)) return 0;
    if (formation->IncludesUnitOfDomain(static_cast<DomainTypes>(1))) {
        if (Unit::Placement::IsValidLocation(formation, location, 1, nullptr,
                0x7fffffff, {}) == 1) {
            formation->ClearPathCache();
            return 1;
        }
        return 0;
    }
    if (!(modifiers & 0x10)) {
        if (Context::Globals::GetPlayerVisibility(formation->GetOwner()).IsVisible(location)) {
            if (!Unit::Placement::IsValidLocation(formation, location, 0, nullptr,
                    0x7fffffff, {})) {
                formation->ClearPathCache();
                return 0;
            }
        }
    }
    if (!UpdatePathCache(formation, location, modifiers)) return 0;
    const auto & path = formation->m_kLastPath.get();
    if (path.size()) return path.front().m_iData2;
    return 0;
}

// Linux XP2 RVA 0x2948a30
int Movement::TestMoveTo(GameCore::Pathfinder::ResultNodeArray * outputPathList,
                         const Formation::Instance * formation, const PlotCoord location,
                         uint modifiers) {
    if (formation->GetLocation() == location) return 0;
    if (!Context::Globals::GetMap()->IsPlot(location)) return 0;
    if (formation->IncludesUnitOfDomain(static_cast<DomainTypes>(1))) {
        return Unit::Placement::IsValidLocation(formation, location, 1, nullptr,
            0x7fffffff, {}) == 1;
    }
    if (!(modifiers & 0x10) && Context::Globals::GetPlayerVisibility(formation->GetOwner()).IsVisible(location)) {
        if (!Unit::Placement::IsValidLocation(formation, location, 0, nullptr,
                0x7fffffff, {})) return 0;
    }
    int turns = 0x7fffffff;
    if (!GeneratePath(outputPathList, formation, location, modifiers, false, &turns)) return 0;
    return turns;
}

// Linux XP2 RVA 0x2948ce0
int Movement::TestMoveTo(const Formation::Instance * formation, const PlotCoord location,
                         uint modifiers) {
    return TestMoveTo(static_cast<GameCore::Pathfinder::ResultNodeArray *>(nullptr),
                      formation, location, modifiers);
}

// Linux XP2 RVA 0x2947680
int Movement::MoveTo(Formation::Instance * formation, const PlotCoord destination, uint modifiers) {
    int result = 0;
    if (!TestMoveTo(formation, destination, modifiers)) return result;
    auto * map = Context::Globals::GetMap();
    const auto * target = map->GetPlot(destination);
    const auto * fromPlot = map->GetPlot(formation->GetLocation());
    const bool air = formation->IncludesUnitOfDomain(static_cast<DomainTypes>(1));
    const auto * first = target;
    if (!air) first = formation->GetPathFirstPlot();
    if (!first) return result;
    auto & path = formation->m_kLastPath.edit();
    bool requeue = false;
    uint pathSize = path.size();
    if (0 < pathSize) {
        if (!air && pathSize > 1) {
            if (path[pathSize - 2].GetTurns() > 1) return -1;
        }
        const auto & nextNode = path.front();
        if (nextNode.GetTurns() == 1 && !(modifiers & 0x10)) {
            if (Unit::Placement::IsValidLocation(formation, destination, 0, nullptr, 0x7fffffff, {}) != 1) {
                const auto * defender = Combat::Manager::GetBestDefender(
                    destination, static_cast<PlayerTypes>(-1), formation->GetOwner(), nullptr, 0x101);
                if (!defender && !Combat::Manager::IsEnemyCity(destination, formation->GetOwner()) &&
                    Unit::Placement::IsValidLocation(formation, destination, 1, nullptr, 0x7fffffff, {}) == 1)
                    modifiers |= 0x10;
            }
        }
        const uint placementOptions = (modifiers >> 4) & 1;
        if (Unit::Placement::IsValidLocation(formation, first->GetLocation(), placementOptions,
                                              nullptr, 0x7fffffff, {}) != 1) {
            if (formation->GetMovesRemaining() > GameCore::FixedPoint(0) &&
                formation->IncludesUnitOfDomain(static_cast<DomainTypes>(0)) && !first->IsWater() &&
                Unit::Placement::IsValidLocation(formation, first->GetLocation(), placementOptions | 0x80,
                                                  nullptr, 0x7fffffff, {}) == 1) {
                Unit::InstanceArray units;
                formation->GetUnits(&units);
                for (auto * const & unit : units) {
                    if (unit->GetDomain() == static_cast<DomainTypes>(0)) {
                        formation->RemoveUnit(unit->GetID());
                        auto & player = Context::Globals::EditPlayer(unit->GetOwner());
                        [[maybe_unused]] auto * splitFormation = player.EditFormations().Create(unit->GetID());
                        Unit::Placement::Set(unit, unit->GetLocation(), 1, 0);
                        if (!requeue && unit->GetOperationQueue().GetSize()) requeue = true;
                    }
                }
            }
        }
    }

    GameCore::FixedPoint cost;
    if (formation->CanAttack()) {
        cost = MovementCostNoZOC(formation, fromPlot, first, target,
            formation->GetBaseMoves(static_cast<DomainTypes>(first->IsWater() ? 0 : -1)),
            GameCore::FixedPoint(formation->GetMaxMoves()), formation->GetMovesRemaining(), modifiers);
    } else {
        cost = MovementCost(formation, fromPlot, first, target,
            formation->GetBaseMoves(static_cast<DomainTypes>(first->IsWater() ? 0 : -1)),
            GameCore::FixedPoint(formation->GetMaxMoves()), formation->GetMovesRemaining(), modifiers);
    }
    if (!formation->HasMoved() || cost <= formation->GetMovesRemaining()) {
        const bool endMove = first == target;
        uint validateOptions = MoveOptionsToPlacementValidateOptions(modifiers);
        if (!endMove) validateOptions |= 8;
        const uint placed = Unit::Placement::Set(formation, first->GetLocation(), 3, validateOptions);
        if (placed == 1) {
            if (formation->CanCapture()) {
                const auto & unitsAtPlot = map->GetUnits().GetUnits(first->GetLocation(), formation->GetLocationLayer());
                auto & unitManager = Unit::Manager::Edit();
                for (int i = static_cast<int>(unitsAtPlot.size() - 1); i >= 0; --i) {
                    auto * unit = unitManager.EditUnit(unitsAtPlot[i]);
                    if (unit && !unit->IsDelayedDeath() && !unit->IsCombat() && !unit->GetDefinition()->IsSpy() ||
                        !Context::Globals::GetPlayer(formation->GetOwner()).IsAtWarWith(unit->GetOwner())) {
                        if (!formation->EditCombatUnit() || static_cast<int>(Combat::Manager::TryCaptureUnit(
                                unit, formation->EditCombatUnit(), unit->GetLocation(), static_cast<UnitTypes>(-1), false,
                                Player::CityID())) != 0) continue;
                        unitManager.Kill(unit, true, formation->GetOwner());
                        Localization::String message;
                        message = Localization::Lookup("LOC_NOTIFICATION_UNIT_DIED");
                        Localization::String summary;
                        summary = Localization::Lookup("LOC_COMBAT_YOUR_UNIT_DIED_DEFENDING");
                        summary << Unit::CManager::GetOwnerCivilizationAdjective(unit)
                                << Unit::CManager::GetTypeName(unit);
                        summary << Unit::CManager::GetOwnerCivilizationAdjective(formation->EditCombatUnit())
                                << Unit::CManager::GetTypeName(formation->EditCombatUnit()) << 0;
                        Reporting::Notification::Send(
                            unit->GetOwner(), 0x3f11d594, destination,
                            message, summary);
                        if (unit->GetReligion().GetReligiousStrength() > 0) {
                            auto & player = Context::Globals::EditPlayer(formation->GetOwner());
                            player.EditReligion().ApplyReligiousCombatImpact(
                                static_cast<ReligionTypes>(-1), unit->GetReligion().GetReligionType(),
                                formation->GetLocation(), formation->GetOwner(), true);
                        }
                    }
                }
            }
            formation->ChangeMovesRemaining(-cost);
            const bool moveComplete = endMove || cost > formation->GetMovesRemaining();
            MoveChildren(formation, fromPlot->GetLocation(), first->GetLocation(), moveComplete);
            formation->UpdateAttributes();
            formation->SetHasMoved(true);
            const bool inZOC = IsInZOC(formation);
            if (inZOC != formation->m_bHasMovedIntoZOC.get()) {
                formation->SetHasMovedIntoZOC(inZOC);
            }
            if (requeue) {
                Unit::InstanceArray units;
                formation->GetUnits(&units);
                for (auto * const & unit : units) {
                    auto request = Unit::Operations::MoveTo::MakeRequest(
                        destination.x, destination.y, static_cast<int>(modifiers));
                    Unit::Operations::Manager::Edit().Add(
                        unit, request, static_cast<Unit::Operations::InsertMode>(0));
                    break;
                }
            }
            if (moveComplete) Unit::Placement::CompleteMovement(formation);
        }
        pathSize = path.size();
        if (!pathSize) return 1;
        const auto & goal = path[0];
        if (placed == 1) {
            result = goal.m_iData2;
            if (pathSize >= 3) path.pop_back();
            else formation->ClearPathCache();
        } else {
            formation->ClearPathCache();
        }
        return result;
    } else {
        Unit::Placement::CompleteMovement(formation);
        result = -1;
        if (requeue) {
            Unit::InstanceArray units;
            formation->GetUnits(&units);
            for (auto * const & unit : units) {
                auto request = Unit::Operations::MoveTo::MakeRequest(
                    destination.x, destination.y, static_cast<int>(modifiers));
                Unit::Operations::Manager::Edit().Add(
                    unit, request, static_cast<Unit::Operations::InsertMode>(0));
                break;
            }
        }
        return result;
    }
}

// Linux XP2 RVA 0x2948820
bool Movement::UpdatePathCache(Formation::Instance * formation, const PlotCoord & destination,
                               uint modifiers) {
    bool generated = false;
    const auto * pkMap = Context::Globals::GetMap();
    const auto & kLastPath = formation->m_kLastPath.get();
    if (formation->IsEvaluatingOperation()) {
        if (kLastPath.size() >= 2) {
            const Map::Plot::Instance * pkPathDest;
            if (kLastPath[0].GetFlag(1) &&
                (pkPathDest = pkMap->GetPlot(kLastPath[0].m_iX, kLastPath[0].m_iY)) &&
                Context::Globals::GetPlayerVisibility(formation->GetOwner()).IsVisible(
                    static_cast<uint>(pkPathDest->GetIndex()))) {
                if (!(generated = GeneratePath(formation, pkPathDest->GetLocation(), modifiers, false, nullptr)) &&
                    destination != pkPathDest->GetLocation())
                    generated = GeneratePath(formation, destination, modifiers, false, nullptr);
            } else if (kLastPath[kLastPath.size() - 2].GetFlag(1)) {
                const auto * pkPathNode = kLastPath.GetTurnDest(1);
                if (pkPathNode) {
                    const PlotCoord kTurnLocation = pkPathNode->GetLocation();
                    const auto * pkTurnDest = pkMap->GetPlot(kTurnLocation);
                    if (pkTurnDest) {
                        generated = GeneratePath(formation, kTurnLocation, modifiers, false, nullptr) ||
                            (destination != kTurnLocation &&
                             GeneratePath(formation, destination, modifiers, false, nullptr));
                    }
                } else {
                    generated = GeneratePath(formation, destination, modifiers, false, nullptr);
                }
            } else {
                generated = true;
            }
        } else if (formation->m_kLastPathCacheLocation.get() != destination) {
            generated = GeneratePath(formation, destination, modifiers, false, nullptr);
        }
    } else {
        generated = GeneratePath(formation, destination, modifiers, false, nullptr);
    }
    return generated;
}

// Linux XP2 RVA 0x29485a0
bool Movement::MoveChildren(Formation::Instance * formation, const PlotCoord,
                            const PlotCoord & destination, bool moveComplete) {
    bool bChildMoved = false;
    auto & kPlayer = Context::Globals::GetPlayer(formation->GetOwner());
    const auto * pkMap = Context::Globals::GetMap();
    for (uint uiIndex = 0; uiIndex < formation->GetUnitCount(); ++uiIndex) {
        auto * pkParentUnit = kPlayer.GetUnits().Find(formation->GetUnitID(uiIndex));
        if (pkParentUnit) {
            const ObjectPairing::IDArray kChildArray =
                ObjectPairing::Manager::GetInstance().GetChildren(pkParentUnit->GetComponentID());
            auto it = kChildArray.begin();
            while (it != kChildArray.end()) {
                if (it->GetType() == GameCore::Player::ComponentID::UNIT) {
                    const auto & pkPlayer = Context::Globals::GetPlayer(pkParentUnit->GetOwner());
                    const auto & pkPlayerUnits = pkPlayer.GetUnits();
                    auto * pkChildUnit = pkPlayerUnits.Find(it->GetID());
                    if (pkChildUnit) {
                        if (pkChildUnit->GetActivityType() ==
                            static_cast<GameCore::UnitActivityTypes>(0x5ff1bbdf)) {
                            const int iRange = pkChildUnit->GetMaxMoves();
                            if (pkMap->GetPlotDistance(pkChildUnit->GetLocation(), destination) > iRange) {
                                Unit::Manager::Edit().ReBaseUnit(pkChildUnit, pkChildUnit->GetLocation(),
                                                                 pkParentUnit->GetLocation(), true);
                            }
                        } else {
                            Unit::Placement::Set(pkChildUnit, destination, 0xa, 0);
                        }
                        bChildMoved = true;
                        if (moveComplete) Unit::Placement::CompleteMovement(pkChildUnit);
                    }
                }
                ++it;
            }
        }
    }
    return bChildMoved;
}

// Linux XP2 RVA 0x2946440
int Movement::PathDestValid(int x, int y, const void * pointer, GameCore::Pathfinder::Instance * finder) {
    auto * pkCacheData = static_cast<UnitPathCacheData *>(finder->GetScratchBuffer());
    auto * movementFinder = static_cast<MovementPathFinder *>(finder);
    const auto * pkFormation = static_cast<const Formation::Instance *>(pointer);
    if (pkFormation) {
        if ((movementFinder->m_uiModifiers & 0x4000) &&
            !pkCacheData->GetPlayerVisibility().IsVisible(x, y)) return 1;
        if (Unit::Placement::IsValidLocation(
            pkFormation, PlotCoord(x, y), MoveOptionsToPlacementValidateOptions(finder->GetInfo()),
            nullptr, 0x7fffffff, {}) != 1) return 0;
    }
    return 1;
}

// Linux XP2 RVA 0x2947510
int Movement::PathNodeExtraChildrenCount(GameCore::Pathfinder::WorkingNode * node,
                                         GameCore::Pathfinder::Instance * finder) {
    if (static_cast<UnitPathCacheData *>(finder->GetScratchBuffer())->IncludesNavalUnit()) return 0;
    const auto * portal = Map::Route::Manager::Get().GetPortalAtPlot(node->m_iX, node->m_iY);
    return portal ? static_cast<int>(portal->GetExitCount()) : 0;
}

// Linux XP2 RVA 0x2947550
int Movement::PathNodeGetExtraChildren(GameCore::Pathfinder::WorkingNode * node, int index,
                                       int & x, int & y, GameCore::Pathfinder::Instance *) {
    const auto * portal = Map::Route::Manager::Get().GetPortalAtPlot(node->m_iX, node->m_iY);
    if (!portal || index >= static_cast<int>(portal->GetExitCount())) return 0;
    const auto location = portal->GetExitPlotLocation(index);
    x = location.x;
    y = location.y;
    return 1;
}

// Linux XP2 RVA 0x2945c40
int Movement::PathAdd(GameCore::Pathfinder::WorkingNode * parent,
                      GameCore::Pathfinder::WorkingNode * node, int data,
                      const void * pointer, GameCore::Pathfinder::Instance * finder) {
    if (data != 5) {
        CalculateMovementPoints(parent, node, pointer, finder);
        auto * cache = static_cast<UnitPathCacheData *>(finder->GetScratchBuffer());
        node->m_xData1 = cache->GetLastMovementRemaining();
        node->m_iData2 = cache->GetLastMovementTurns();
        node->m_xExitCost = cache->GetLastMovementExitCost();
    }
    return 1;
}

// Linux XP2 RVA 0x29455e0
int Movement::PathNodeAdd(GameCore::Pathfinder::WorkingNode *,
                          GameCore::Pathfinder::WorkingNode * node, int data,
                          const void *, GameCore::Pathfinder::Instance * finder) {
    if (static_cast<uint>(data) > 1 || !(node->m_xData1 > GameCore::FixedPoint(0))) return 1;
    if (finder->IsPathDest(node->m_iX, node->m_iY)) return 1;
    if ((finder->GetInfo() & 4) &&
        !m_pkParent->GetPlotUnchecked(node->m_iX, node->m_iY)->IsMountain() &&
        !m_pkParent->GetPlotUnchecked(node->m_iX, node->m_iY)->IsCanyon()) return 1;
    auto * partial = static_cast<GameCore::Pathfinder::TwoLayer *>(finder)->GetPartialMoveNode(
        node->m_iX, node->m_iY);
    partial->m_xData1 = 0;
    partial->m_iData2 = node->m_iData2;
    partial->m_iHeuristicCost = node->m_iHeuristicCost;
    partial->m_xKnownCost = node->m_xKnownCost.AddClamped(
        node->m_xData1 * GameCore::FixedPoint(1000), nullptr);
    partial->m_xTotalCost = node->m_xTotalCost;
    partial->m_xExitCost = node->m_xExitCost;
    partial->m_iX = node->m_iX;
    partial->m_iY = node->m_iY;
    partial->m_pParent = node->m_pParent;
    partial->m_eListType = static_cast<GameCore::Pathfinder::ListType>(0);
    partial->m_kCostCacheData = node->m_kCostCacheData;
    finder->AddToOpen(partial);
    return 1;
}

// Linux XP2 RVA 0x2946a80
int Movement::PathValid(GameCore::Pathfinder::WorkingNode * parent,
                        GameCore::Pathfinder::WorkingNode * node, int data,
                        const void * pointer, GameCore::Pathfinder::Instance * finder) {
    PathNodeInitializeCache(parent, node, data, pointer, finder);
    const PlotCoord location(node->m_iX, node->m_iY);
    const auto * to = m_pkParent->GetPlotUnchecked(location);
    const auto * formation = static_cast<const Formation::Instance *>(pointer);
    const PlotCoord formationLocation = formation->GetLocation();
    auto & cache = *static_cast<UnitPathCacheData *>(finder->GetScratchBuffer());
    const PlayerTypes owner = cache.GetOwner();
    CalculateMovementPoints(parent, node, pointer, finder);
    if (!parent) return 1;
    const auto & child = node->m_kCostCacheData;
    if (location == formationLocation) return 0;
    if (child.bBlockEntry) return 0;
    const PlotCoord fromLocation(parent->m_iX, parent->m_iY);
    const auto * from = m_pkParent->GetPlotUnchecked(fromLocation);
    const bool automated = cache.IsAutomated();
    const DomainTypes domain = cache.GetDomainType();
    const bool canAttack = cache.CanAttack();
    const bool human = cache.IsHuman();
    const int info = finder->GetInfo();
    const int unrestricted = info & 4;
    const PlayerTypes territory = from->GetOwner();
    const int ignoreAfterMove = info & 0x1000;
    const int destinationX = finder->GetDestX();
    const int destinationY = finder->GetDestY();
    const auto & previous = parent->m_kCostCacheData;
    const uint limit = cache.m_uiUnitPlotLimit;
    bool obstruction = false;
    auto * current = node;
    int x = current->m_iX;
    int y = current->m_iY;
    int nextTurn = -1;
    bool first = true;
    int turn = cache.GetLastMovementTurns();
    while (current) {
        const auto & stop = current->m_kCostCacheData;
        const bool destination = x == destinationX && y == destinationY;
        if (nextTurn != -1 || destination) {
            if (turn != nextTurn || obstruction) {
                if (stop.bPlotVisibleToTeam) {
                    if (!stop.bContainsVisibleEnemyCity || !canAttack) {
                        if (stop.GetNumFriendlyUnitsOfType() >= limit &&
                            !unrestricted && (!ignoreAfterMove || turn < 2)) {
                            if (destination) finder->SetAbort(true);
                            return 0;
                        }
                    }
                    if (stop.bIsMountain && !unrestricted && (!human || automated))
                        return 0;
                    if (stop.bIsMountain && !stop.bCanEndTurnOnTerrain)
                        return 0;
                    if (stop.bIsCanyon && !unrestricted && (!human || automated))
                        return 0;
                    if (stop.bIsCanyon && !stop.bCanEndTurnOnTerrain)
                        return 0;
                    if ((info & 0x80) && stop.bIsWater) return 0;
                }
                if (stop.bContainsVisibleOtherFriendlyTeamCity && !unrestricted) {
                    return 0;
                }
            }
        }
        if (stop.bContainsVisibleEnemyCity)
            obstruction = true;
        else if (stop.bContainsVisibleEnemy && stop.bContainsVisibleEnemyDefender)
            obstruction = true;
        else
            obstruction = false;
        if (current == node && first) {
            first = false;
            current = parent;
        } else {
            current = current->m_pParent;
        }
        if (current) {
            x = current->m_iX;
            y = current->m_iY;
            nextTurn = turn;
            turn = current->m_iData2;
        }
    }
    if (cache.IncludesLandUnit()) {
        if (child.bIsRevealedToTeam) {
            if (!previous.bIsWater && child.bIsWater) {
                if (!Rules::Movement::Get().CanEmbarkTo(formation, from, to, true)) return 0;
            } else if (previous.bIsWater && !child.bIsWater) {
                if (!Rules::Movement::Get().CanDisembarkTo(formation, from, to, true, (info & 0x2000) != 0))
                    return 0;
            } else if (!child.bCanEnterTerrain) return 0;
        }
    } else if (cache.IncludesNavalUnit()) {
        if (child.bIsRevealedToTeam && !child.bCanEnterTerrain) return 0;
    }
    if ((!canAttack ||
         !(info & 0x10 || ((info & 0x1000) && cache.m_iLastMovementTurns > 1)) ||
         ((info & 0x10) && destinationX != -9999 && destinationY != -9999 &&
          (location.x != destinationX || location.y != destinationY))) &&
        domain != static_cast<DomainTypes>(1)) {
        if (child.bContainsVisibleEnemyCity || child.bContainsVisibleEnemyOutpost ||
            child.bContainsVisibleEnemy) return 0;
    }
    if (canAttack && domain != static_cast<DomainTypes>(1) && child.bContainsVisibleEnemy && !unrestricted &&
        Map::IsAdjacentPlotCoord(formationLocation, location,
            m_pkParent->GetGridWidth(), m_pkParent->GetGridHeight(),
            m_pkParent->IsWrapX(), m_pkParent->IsWrapY())) {
        if (child.bContainsVisibleEnemyDefender) {
            if (previous.bIsAtFriendlyLimit) return 0;
        }
    }
    const bool owned = territory != static_cast<PlayerTypes>(-1);
    if (owned && (info & 2)) {
        if (Context::Globals::GetPlayer(territory).GetDiplomacy().IsAtWarWith(owner)) return 0;
    }
    if (owned && cache.GetBarbarianTribeIndex() >= 0) {
        const auto & barbarianManager = Barbarian::Manager::Get();
        if (barbarianManager.GetClansManager().IsActive()) {
            const auto * tribe = barbarianManager.GetTribe(cache.GetBarbarianTribeIndex());
            if (tribe->GetPlayerBribeTurnsRemaining(territory) > 0) return 0;
        }
    }
    if (automated || (info & 8)) {
        if (parent->m_iData2 <= 1) {
            if (Context::Globals::GetPlayer(owner).GetInfluenceMap().GetInfluence(to->GetIndex()) > 0)
                return 0;
        }
    }
    if ((info & 0x8000) && parent->m_iData2 <= 1 && child.bIsWater &&
        Context::Globals::GetPlayer(owner).GetInfluenceMap().GetInfluence(to->GetIndex()) > 0)
        return 0;
    if (formationLocation == fromLocation) return 1;
    if (info & 1) {
        if (!previous.bIsRevealedToTeam) return 0;
        if (territory == owner || !owned) return 1;
        const auto & plotOwner = Context::Globals::GetPlayer(territory);
        if (plotOwner.GetDiplomacy().CanEnforceBorders() &&
            !plotOwner.GetDiplomacy().IsAtWarWith(owner) &&
            !Context::Globals::GetPlayer(owner).GetDiplomacy().HasOpenBordersFrom(plotOwner.GetID()))
            return 0;
    }
    return 1;
}

// Linux XP2 RVA 0x2945160
int Movement::BreadthFirstPathValid(GameCore::Pathfinder::WorkingNode * parent,
                                    GameCore::Pathfinder::WorkingNode * node, int data,
                                    const void * pointer,
                                    GameCore::Pathfinder::Instance * baseFinder) {
    auto * finder = static_cast<MovementPathFinder *>(baseFinder);
    PathNodeInitializeCache(parent, node, data, pointer, finder);
    CalculateMovementPoints(parent, node, pointer, finder);
    auto * cache = static_cast<UnitPathCacheData *>(finder->GetScratchBuffer());
    if (parent && parent->m_kCostCacheData.bContainsVisibleEnemyDefender) return 0;
    const auto * formation = static_cast<const Formation::Instance *>(pointer);
    bool forcedStop = false;
    const auto & player = Context::Globals::GetPlayer(formation->GetOwner());
    const auto * plot = Context::Globals::GetMap()->GetPlot(PlotCoord(node->m_iX, node->m_iY));
    if (plot) {
        const auto districtType = plot->GetCityAttributes().GetDistrictType();
        if (districtType != static_cast<DistrictTypes>(-1) &&
            player.GetDiplomacy().IsAtWarWith(plot->GetOwner()) &&
            Definitions::GetDistrictDefinitions().At(static_cast<uint>(districtType))->GetHitPoints().IsValid() &&
            Definitions::GetDistrictDefinitions().At(static_cast<uint>(districtType))->GetHitPoints().Get() > 0) {
            forcedStop = true;
        } else if (plot->IsUnit() && !(finder->m_uiModifiers & 0x200)) {
            const auto & occupants = Context::Globals::GetMap()->GetUnits().GetUnits(
                plot->GetLocation(), cache->m_uiLayerID);
            for (auto it = occupants.begin(); it != occupants.end(); ++it) {
                if (player.GetDiplomacy().IsAtWarWith(it->GetOwner())) {
                    const auto * unit = Unit::CManager::GetUnit(*it);
                    if (unit && unit->IsCombat()) forcedStop = true;
                }
            }
        }
    }
    if (forcedStop) {
        const auto lastCost = cache->GetLastMovementCost();
        const auto remaining = cache->GetLastMovementRemaining();
        cache->m_xLastMovementRemaining = 0;
        cache->m_xLastMovementExitCost = 0;
        cache->m_xLastMovementCost = lastCost + remaining;
    }
    PlotCoord parentPos = parent != nullptr ? PlotCoord(parent->m_iX, parent->m_iY) : PlotCoord();
    const bool slowed = !(finder->m_uiModifiers & 0x200) && parent && parentPos != formation->GetLocation() &&
        IsSlowedByZOC(formation, nullptr, m_pkParent->GetPlotUnchecked(parentPos), nullptr);
    if (slowed && !forcedStop) return 0;
    if (cache->GetLastMovementTurns() > finder->m_searchTurns ||
        (cache->GetLastMovementTurns() == finder->m_searchTurns &&
         cache->GetLastMovementRemaining() < GameCore::FixedPoint(finder->m_searchMovesRemaining)))
        return 0;
    return PathValid(parent, node, data, pointer, finder);
}

// Linux XP2 RVA 0x2946520
GameCore::FixedPoint Movement::PathCost(
    GameCore::Pathfinder::WorkingNode * parent, GameCore::Pathfinder::WorkingNode * node,
    int, const void * pointer, GameCore::Pathfinder::Instance * finder) {
    const auto * from = m_pkParent->GetPlotUnchecked(parent->m_iX, parent->m_iY);
    const auto * to = m_pkParent->GetPlotUnchecked(node->m_iX, node->m_iY);
    auto * cache = static_cast<UnitPathCacheData *>(finder->GetScratchBuffer());
    CalculateMovementPoints(parent, node, pointer, finder);

    GameCore::FixedPoint score = cache->GetLastMovementCost();
    const auto movesLeft = cache->GetLastMovementRemaining();
    const bool revealed = node->m_kCostCacheData.bIsRevealedToTeam;
    const bool water = to->IsWater();
    const auto owner = cache->GetOwner();
    const bool explore = (finder->GetInfo() & 0x40) != 0;
    const uint modifiers = finder->GetInfo();
    const bool mixed = (modifiers & 0x2000) != 0;
    if (movesLeft <= GameCore::FixedPoint(0)) {
        score = score * GameCore::FixedPoint(1000) + GameCore::FixedPoint(4);
        if (revealed) {
            if (cache->IncludesLandUnit() && !from->IsWater() && water &&
                !Rules::Movement::Get().CanEmbarkTo(
                    static_cast<const Formation::Instance *>(pointer), from, to, true)) {
                score += GameCore::FixedPoint(1000000);
            }
            if (cache->IncludesLandUnit() && from->IsWater() && !water &&
                !Rules::Movement::Get().CanDisembarkTo(
                    static_cast<const Formation::Instance *>(pointer), from, to, true,
                    mixed)) {
                score += GameCore::FixedPoint(1000000);
            }
            if (explore && !to->IsHills()) score += GameCore::FixedPoint(300);
            const uint unitLimit = Context::Globals::GetParameters()->PLOT_UNIT_LIMIT();
            if (unitLimit && !(finder->GetInfo() & 4)) {
                const auto & occupants = m_pkParent->GetUnits().GetUnits(to->GetLocation(), cache->m_uiLayerID);
                if (Unit::Placement::GetFriendlyUnitsOfTypeCount(
                        static_cast<const Formation::Instance *>(pointer), occupants, false) >=
                    Context::Globals::GetParameters()->PLOT_UNIT_LIMIT()) {
                    score += GameCore::FixedPoint(1000000);
                }
            }
            if (to->IsMountain() && (!cache->IsHuman() || cache->IsAutomated()))
                score += GameCore::FixedPoint(1000000);
            if (to->IsCanyon() && (!cache->IsHuman() || cache->IsAutomated()))
                score += GameCore::FixedPoint(1000000);
            if (to->GetOwner() != owner) score += GameCore::FixedPoint(3);
        }
    } else {
        score = score * GameCore::FixedPoint(1000);
    }
    if (explore) {
        const unsigned int count = cache->GetPlayerVisibility().GetAdjacentNonRevealedCount(
            to->GetLocation());
        const unsigned int unseen = !cache->GetPlayerVisibility().IsRevealed(to->GetLocation());
        score += GameCore::FixedPoint(static_cast<int>(7u - count - unseen) * 10);
    }
    if (revealed && cache->IncludesLandUnit() && water &&
        (!cache->IsHuman() || cache->IsAutomated())) {
        score += GameCore::FixedPoint(1000);
    }
    if (revealed || explore) score += GameCore::FixedPoint(2);
    else score += GameCore::FixedPoint(3);
    return score;
}

// Linux XP2 RVA 0x2945150
int Movement::BreadthFirstPathDest(int, int, const void *, GameCore::Pathfinder::Instance *) { return 0; }

namespace {

using StepValues = GameCore::Formation::MovementCost::Values;
using PlotInstance = GameCore::Map::Plot::Instance;

// Both XP2 entry points forward the destination (0x29479c7 and 0x2947a3a).
// Without modifiers the step skips zone-of-control costs. Bind the protected
// movement rules here so both entry points can share the same calculation.
template<void ApplyRules(StepValues&)>
inline __attribute__((always_inline)) GameCore::FixedPoint StepCost(
    const Formation::Instance* formation, const PlotInstance* from, const PlotInstance* to,
    const PlotInstance* finalDestination, int baseMoves, const FixedPoint& maxMoves,
    const FixedPoint& movesRemaining, const uint* modifiers = nullptr) {
    using Zone = decltype(StepValues::eInZOC);
    StepValues values(formation, from, to, baseMoves, maxMoves, movesRemaining, FixedPoint(0),
                      modifiers ? Zone::NeedsCalculation : Zone::NotInZOC);
    if (modifiers)
        Movement::MovementCost(values, finalDestination, *modifiers);
    else
        ApplyRules(values);
    return values.GetFinalCost();
}

} // namespace

// Linux XP2 RVA 0x2948430
GameCore::FixedPoint Movement::MovementCostNoZOC(
    const Formation::Instance * formation, const Map::Plot::Instance * from,
    const Map::Plot::Instance * to, const Map::Plot::Instance * finalDestination, int baseMoves,
    GameCore::FixedPoint maxMoves, GameCore::FixedPoint movesRemaining, uint) {
    return StepCost<ApplyMovementRules>(formation, from, to, finalDestination, baseMoves,
                                       maxMoves, movesRemaining);
}

// Linux XP2 RVA 0x29484e0
GameCore::FixedPoint Movement::MovementCost(
    const Formation::Instance * formation, const Map::Plot::Instance * from,
    const Map::Plot::Instance * to, const Map::Plot::Instance * finalDestination,
    int baseMoves, GameCore::FixedPoint maxMoves, GameCore::FixedPoint movesRemaining,
    uint modifiers) {
    return StepCost<ApplyMovementRules>(formation, from, to, finalDestination, baseMoves,
                                       maxMoves, movesRemaining, &modifiers);
}

// Linux XP2 RVA 0x2949740
bool Movement::IsSlowedByZOC(const Formation::Instance * formation,
                              const Map::Plot::Instance *,
                              const Map::Plot::Instance * to,
                              const Map::Plot::Instance * finalDestination) {
    if (formation->IgnoresZOC()) return false;
    const PlayerTypes player = formation->GetOwner();
    const DomainTypes domain = formation->GetDomain();
    const ReligionTypes religion = formation->GetReligionType();
    const PlotCoord location = to->GetLocation();
    const uint layer = formation->GetLocationLayer();
    const LayeredPlotCoord layeredLocation(location, layer);
    auto * map = Context::Globals::GetMap();
    const auto & occupants = map->GetUnits().GetUnits(layeredLocation);
    const bool full = Unit::Placement::GetFriendlyUnitsOfTypeCount(formation, occupants, false) >=
                      Context::Globals::GetParameters()->PLOT_UNIT_LIMIT();
    return Rules::Movement::Get().IsInEnemyZOC(
        player, domain, religion, layeredLocation, finalDestination, full);
}

// Linux XP2 RVA 0x2949060
bool Movement::IsSlowedByZOC(const Formation::Instance * formation,
                              const Map::Plot::Instance *,
                              const Map::Plot::Instance * to,
                              const Map::Plot::Instance * finalDestination,
                              GameCore::Pathfinder::Instance * finder) {
    auto * cache = static_cast<UnitPathCacheData *>(finder->GetScratchBuffer());
    if (cache->IgnoresZOC()) return false;
    const auto location = to->GetLocation();
    const LayeredPlotCoord layeredLocation(location, cache->m_uiLayerID);
    auto * map = Context::Globals::GetMap();
    const auto & occupants = map->GetUnits().GetUnits(layeredLocation);
    const bool full = Unit::Placement::GetFriendlyUnitsOfTypeCount(formation, occupants, false) >=
                      Context::Globals::GetParameters()->PLOT_UNIT_LIMIT();
    return Rules::Movement::Get().IsInEnemyZOC(cache->GetOwner(), cache->GetDomainType(),
        cache->GetReligion(), layeredLocation, finalDestination, full);
}

// Linux XP2 RVA 0x29487d0
bool Movement::IsInZOC(const Formation::Instance * formation) {
    auto * map = Context::Globals::GetMap();
    const auto * plot = map->GetPlot(formation->GetLocation());
    if (plot) return IsSlowedByZOC(formation, nullptr, plot, nullptr);
    return false;
}

// Linux XP2 RVA 0x2947210
void Movement::PathInitialize(const void *, GameCore::Pathfinder::Instance * baseFinder) {
    auto * finder = static_cast<MovementPathFinder *>(baseFinder);
    const auto * formation = finder->m_pkPathFormation;
    auto * cache = static_cast<UnitPathCacheData *>(finder->GetScratchBuffer());
    cache->m_ePlayerID = formation->GetOwner();
    cache->m_bIncludesLandUnit = formation->IncludesUnitOfDomain(static_cast<DomainTypes>(2));
    cache->m_bIncludesNavalUnit = formation->IncludesUnitOfDomain(static_cast<DomainTypes>(0));
    cache->m_bIncludesAirUnit = formation->IncludesUnitOfDomain(static_cast<DomainTypes>(1));
    cache->m_bIncludesHoverUnit = formation->IncludesUnitOfDomain(static_cast<DomainTypes>(4));
    cache->m_eReligion = formation->GetReligionType();
    cache->m_bIgnoresZOC = formation->IgnoresZOC();
    cache->m_iBarbarianTribeIndex = formation->GetBarbarianTribeIndex();
    cache->m_bIsEmbarked = false;
    cache->m_bIsAutomated = false;
    cache->m_bCanAttack = false;
    cache->m_iMaxMoves = 0;
    cache->m_pkPlayerVisibility = &m_pkParent->GetPlayerVisibility(cache->m_ePlayerID);
    cache->m_uiUnitPlotLimit = Context::Globals::GetParameters()->PLOT_UNIT_LIMIT();
    cache->m_kStartLocation = formation->GetLocation();
    cache->m_pkFinalDestination = Context::Globals::GetMap()->GetPlot(
        finder->GetDestX(), finder->GetDestY());
    auto & player = Context::Globals::GetPlayer(formation->GetOwner());
    cache->m_bIsHuman = player.IsHuman();
    const auto & playerUnits = player.GetUnits();
    for (int i = 0; i < 5; ++i) cache->m_aBaseMoves[i] = 0x7fffffff;
    const uint unitCount = formation->GetUnitCount();
    for (uint i = 0; i < unitCount; ++i) {
        const auto * unit = playerUnits.Find(formation->GetUnitID(i));
        if (!unit) continue;
        cache->m_bIsEmbarked |= unit->IsEmbarked();
        cache->m_bIsAutomated |= unit->IsAutomated();
        cache->m_bCanAttack |= unit->CanAttack();
        cache->m_iMaxMoves = cache->m_iMaxMoves >= unit->GetMaxMoves()
            ? unit->GetMaxMoves() : cache->m_iMaxMoves;
        for (int domain = 0; domain < 5; ++domain) {
            cache->m_aBaseMoves[domain] =
                cache->m_aBaseMoves[domain] >= unit->GetBaseMoves(static_cast<DomainTypes>(domain))
                ? unit->GetBaseMoves(static_cast<DomainTypes>(domain))
                : cache->m_aBaseMoves[domain];
        }
    }
    if (cache->IncludesNavalUnit() || cache->IsEmbarked()) {
        cache->m_eDomainType = static_cast<DomainTypes>(0);
    } else if (cache->IncludesLandUnit()) {
        cache->m_eDomainType = static_cast<DomainTypes>(2);
    } else if (cache->IncludesAirUnit()) {
        cache->m_eDomainType = static_cast<DomainTypes>(1);
    } else if (cache->IncludesHoverUnit()) {
        cache->m_eDomainType = static_cast<DomainTypes>(4);
    }
    cache->m_uiLayerID = formation->GetLocationLayer();
    cache->m_uiModifiers = finder->m_uiModifiers;
    cache->m_pkLastCostSource = nullptr;
    cache->m_pkLastCostDest = nullptr;
    cache->m_xLastMovementCost = 0;
    cache->m_xLastMovementRemaining = 0;
    cache->m_xLastMovementExitCost = 0;
    cache->m_iLastMovementTurns = 0;
    cache->m_xStartingMovementRemaining = formation->GetMovesRemaining();
}

// Linux XP2 RVA 0x2949230
void Movement::PathNodeInitializeCache(GameCore::Pathfinder::WorkingNode * parent,
                                       GameCore::Pathfinder::WorkingNode * node, int,
                                       const void * pointer,
                                       GameCore::Pathfinder::Instance * finder) {
    auto & nodeCache = node->m_kCostCacheData;
    if (nodeCache.bInitialized) return;
    const PlotCoord location(node->m_iX, node->m_iY);
    const auto * plot = m_pkParent->GetPlotUnchecked(location);
    const auto * formation = static_cast<const Formation::Instance *>(pointer);
    auto * cache = static_cast<UnitPathCacheData *>(finder->GetScratchBuffer());
    const PlayerTypes owner = cache->GetOwner();
    const auto & units = m_pkParent->GetUnits().GetUnits(location, cache->m_uiLayerID);
    nodeCache.bInitialized = true;
    nodeCache.bPlotVisibleToTeam = cache->GetPlayerVisibility().IsVisible(
        static_cast<uint>(plot->GetIndex()));
    nodeCache.SetNumFriendlyUnitsOfType(Unit::Placement::GetFriendlyUnitsOfTypeCount(formation, units, false) -
                                        (plot->GetLocation() == formation->GetLocation() ? 1 : 0));
    nodeCache.bIsMountain = plot->IsMountain();
    nodeCache.bIsCanyon = plot->IsImpassable() && !plot->IsMountain();
    nodeCache.bIsWater = plot->IsWater();
    nodeCache.bCanEnterTerrain = Unit::Placement::IsValidLocation(
        formation, location, 1, nullptr, 0x7fffffff, {}) == 1;
    nodeCache.bCanEndTurnOnTerrain = nodeCache.bCanEnterTerrain;
    nodeCache.bIsRevealedToTeam = cache->GetPlayerVisibility().IsRevealed(
        static_cast<uint>(plot->GetIndex()));
    nodeCache.bIsAtFriendlyLimit = nodeCache.GetNumFriendlyUnitsOfType() >= cache->m_uiUnitPlotLimit;
    nodeCache.bContainsVisibleOtherFriendlyTeamCity = false;
    nodeCache.bContainsVisibleEnemyCity = false;
    nodeCache.bContainsVisibleOtherFriendlyTeamOutpost = false;
    nodeCache.bContainsVisibleEnemyOutpost = false;
    nodeCache.bBlockEntry = false;
    if (nodeCache.bPlotVisibleToTeam) {
        const auto & city = plot->GetCityAttributes();
        if (city.IsCity()) {
            const auto cityOwner = plot->GetCityAttributes().GetWorkingCity().GetOwner();
            if (cityOwner != static_cast<PlayerTypes>(-1) && owner != cityOwner) {
                if (!Context::Globals::GetPlayer(owner).GetDiplomacy().IsAtWarWith(cityOwner)) nodeCache.bContainsVisibleOtherFriendlyTeamCity = true;
                else nodeCache.bContainsVisibleEnemyCity = true;
            }
        }
        if (city.GetDistrict().IsValid()) {
            const auto * district = City::CManager::GetDistrict(plot->GetCityAttributes().GetDistrict());
            if (district && district->IsDefensible()) {
                const auto districtOwner = district->GetOwner();
                if (districtOwner != owner) {
                    if (!Context::Globals::GetPlayer(owner).GetDiplomacy().IsAtWarWith(districtOwner)) nodeCache.bContainsVisibleOtherFriendlyTeamOutpost = true;
                    else nodeCache.bContainsVisibleEnemyOutpost = true;
                }
            }
        }
        bool defender = false;
        nodeCache.bContainsVisibleEnemy = Unit::Placement::HasVisibleEnemyUnit(
            formation, units, &defender);
        nodeCache.bContainsVisibleEnemyDefender = defender;
        const auto featureType = plot->GetFeature().GetType();
        if (featureType != static_cast<decltype(featureType)>(-1)) {
            const auto * definition = Definitions::GetFeatureDefinitions().At(static_cast<uint>(featureType));
            if (definition) {
                if (definition->GetUnitMovements().GetCount()) {
                    if (!definition->GetUnitMovements().At(0)->IsAllowPassthrough() &&
                        !(definition->GetUnitMovements().At(0)->IsAllowDestination() &&
                          finder->GetDestX() == location.x && finder->GetDestY() == location.y))
                        nodeCache.bBlockEntry = true;
                } else if (definition->GetDangerValue() > 0 &&
                           finder->GetDestX() != location.x &&
                           finder->GetDestY() != location.y) {
                    if (!cache->IsHuman() || cache->IsAutomated()) nodeCache.bBlockEntry = true;
                }
            }
        }
    } else {
        nodeCache.bContainsVisibleEnemy = false;
        nodeCache.bContainsVisibleEnemyDefender = false;
    }
    if (nodeCache.bIsRevealedToTeam) {
        nodeCache.bLastRevealedIsWater = nodeCache.bIsWater;
    } else if (parent) {
        if (parent->m_kCostCacheData.bIsRevealedToTeam)
            nodeCache.bLastRevealedIsWater = nodeCache.bIsWater;
        else
            nodeCache.bLastRevealedIsWater = parent->m_kCostCacheData.bLastRevealedIsWater;
    } else {
        nodeCache.bLastRevealedIsWater = false;
    }
}

// Linux XP2 RVA 0x2945570
void Movement::CustomMovesRemainingPathInitialize(const void * pointer,
                                                   GameCore::Pathfinder::Instance * finder) {
    PathInitialize(pointer, finder);
    const auto * formation = static_cast<MovementPathFinder *>(finder)->m_pkPathFormation;
    auto * cache = static_cast<UnitPathCacheData *>(finder->GetScratchBuffer());
    cache->m_xStartingMovementRemaining = formation->GetMaxMoves();
}

// Linux XP2 RVA 0x2945790
void Movement::CalculateMovementPoints(GameCore::Pathfinder::WorkingNode * parent,
                                       GameCore::Pathfinder::WorkingNode * node,
                                       const void * pointer,
                                       GameCore::Pathfinder::Instance * finder) {
    auto * movementFinder = static_cast<MovementPathFinder *>(finder);
    auto * cache = static_cast<UnitPathCacheData *>(finder->GetScratchBuffer());
    if (cache->m_pkLastCostSource == parent && cache->m_pkLastCostDest == node) return;
    GameCore::FixedPoint remaining(0x7fffff);
    GameCore::FixedPoint exit(0);
    int turns = 1;
    GameCore::FixedPoint cost(0);
    const auto * formation = static_cast<const Formation::Instance *>(pointer);
    if (!parent) {
        remaining = cache->GetStartingMovementRemaining();
    } else {
        const auto * from = m_pkParent->GetPlotUnchecked(parent->m_iX, parent->m_iY);
        const auto * to = m_pkParent->GetPlotUnchecked(node->m_iX, node->m_iY);
        const auto * finalDestination = cache->GetFinalDestination();
        const bool fromRevealed = parent->m_kCostCacheData.bIsRevealedToTeam;
        const bool toRevealed = node->m_kCostCacheData.bIsRevealedToTeam;
        bool water;
        if (!fromRevealed && !toRevealed) {
            water = parent->m_kCostCacheData.bLastRevealedIsWater;
        } else {
            water = to->IsWater();
        }
        turns = parent->m_iData2;
        using Values = GameCore::Formation::MovementCost::Values;
        using ZOCValue = decltype(Values().eInZOC);
        auto zoc = ZOCValue::NeedsCalculation;
        GameCore::FixedPoint available;
        if (parent->m_xData1 > GameCore::FixedPoint(0)) {
            available = parent->m_xData1;
        } else {
            ++turns;
            const bool slowed = IsSlowedByZOC(formation, from, to, finalDestination, finder);
            if (!slowed) {
                zoc = ZOCValue::NotInZOC;
                available = cache->GetBaseMoves(static_cast<DomainTypes>(water ? 0 : 2));
            } else {
                zoc = ZOCValue::InZOC;
                available = cache->GetBaseMoves(static_cast<DomainTypes>(from->IsWater() ? 0 : 2));
            }
        }
        if (!fromRevealed && !toRevealed) {
            if (!parent->m_xExitCost.IsZero()) cost = parent->m_xExitCost;
            else cost = 1;
        } else {
            Values values(formation, from, to, cache->GetBaseMoves(static_cast<DomainTypes>(water ? 0 : 2)),
                          GameCore::FixedPoint(cache->GetMaxMoves()), available, GameCore::FixedPoint(0), zoc);
            MovementCost(values, finalDestination, movementFinder->m_uiModifiers);
            cost = values.GetFinalCost() + parent->m_xExitCost;
            exit = values.GetToPlotExitCost();
        }
        remaining = available - cost;
        if (remaining < GameCore::FixedPoint(0)) {
            remaining = 0;
            exit = 0;
            if (PlotCoord(parent->m_iX, parent->m_iY) != formation->GetLocation() &&
                 (finder->GetInfo() & 0x100) && parent->m_iData2 == turns) {
                ++turns;
            } else {
                if (available > GameCore::FixedPoint(0)) cost = available;
                else if (cost <= GameCore::FixedPoint(0)) cost = 1;
            }
        }
    }
    cache->m_pkLastCostSource = parent;
    cache->m_pkLastCostDest = node;
    cache->m_xLastMovementCost = cost;
    cache->m_xLastMovementRemaining = remaining;
    cache->m_xLastMovementExitCost = exit;
    cache->m_iLastMovementTurns = turns;
}

// Linux XP2 RVA 0x29475d0
void Movement::Initialize() {
    const auto & options = LocalOptions::GetLocalOptions(0xfbb4e6a9);
    const uint count = options.GetVariant(0xc181eb6e);
    if (count) SetMaxPathFinders(count);
}

// Linux XP2 RVA 0x2945f40
void Movement::Initialize(GameCore::Map::Instance * parent) {
    m_pkParent = parent;
    if (m_kPathFinders.size() > m_uiMaxPathFinders) m_kPathFinders.resize(m_uiMaxPathFinders);
    if (m_kPathFinders.size() > 0) {
        for (auto itr = m_kPathFinders.begin(); itr != m_kPathFinders.end();) {
            if ((*itr)->GetWidth() != m_pkParent->GetGridWidth() ||
                (*itr)->GetHeight() != m_pkParent->GetGridHeight()) {
                itr = m_kPathFinders.erase(itr);
            } else {
                (*itr)->SetWrap(m_pkParent->IsWrapX(), m_pkParent->IsWrapY());
                (*itr)->ForceReset();
                ++itr;
            }
        }
    }
    if (m_kPathFinders.size() < m_uiMaxPathFinders) {
        GameCore::Pathfinder::InitializationParameters kParams;
        kParams.iColumns = m_pkParent->GetGridWidth();
        kParams.iRows = m_pkParent->GetGridHeight();
        kParams.bWrapX = m_pkParent->IsWrapX();
        kParams.bWrapY = m_pkParent->IsWrapY();
        kParams.IsPathDestDelegate = fastdelegate::MakeDelegate(this, &Movement::PathDest);
        kParams.DestValidDelegate = fastdelegate::MakeDelegate(this, &Movement::PathDestValid);
        kParams.HeuristicDelegate = nullptr;
        kParams.CostDelegate = fastdelegate::MakeDelegate(this, &Movement::PathCost);
        kParams.ValidDelegate = fastdelegate::MakeDelegate(this, &Movement::PathValid);
        kParams.NotifyChildDelegate = fastdelegate::MakeDelegate(this, &Movement::PathAdd);
        kParams.NotifyListDelegate = fastdelegate::MakeDelegate(this, &Movement::PathNodeAdd);
        kParams.InitializeDelegate = fastdelegate::MakeDelegate(this, &Movement::PathInitialize);
        kParams.UninitializeDelegate = fastdelegate::MakeDelegate(this, &Movement::PathUninitialize);
        kParams.NumExtraChildrenDelegate = fastdelegate::MakeDelegate(this, &Movement::PathNodeExtraChildrenCount);
        kParams.GetExtraChildDelegate = fastdelegate::MakeDelegate(this, &Movement::PathNodeGetExtraChildren);
        while (m_kPathFinders.size() < m_uiMaxPathFinders) {
            MovementPathFinderPtr pkPathfinder(new (Platform::GetMemBlockType(),
                C6_SRC_XP2_COMMON("Formation_Movement.cpp"),
                211, 51, 0) MovementPathFinder());
            pkPathfinder->Initialize(kParams);
            m_kPathFinders.push_back(std::move(pkPathfinder));
        }
    }
    for (auto itr = m_kPathFinders.begin(); itr != m_kPathFinders.end(); ++itr) {
        (*itr)->SetScratchPointer1(nullptr);
        (*itr)->SetScratchPointer2(nullptr);
    }
}

template<class Planning>
int Movement::BreadthFirstPlanningPathNodeAdd(
    GameCore::Pathfinder::WorkingNode * parent, GameCore::Pathfinder::WorkingNode * node,
    int event, const void * pointer, GameCore::Pathfinder::Instance * baseFinder) {
    GameCore::Context::Globals::GetMap();
    auto * finder = static_cast<MovementPathFinder *>(baseFinder);
    auto * output = static_cast<Planning *>(finder->GetScratchPointer1());
    const PlotCoord location(node->m_iX, node->m_iY);
    const PlotCoord parentLocation = node->m_pParent
        ? PlotCoord(node->m_pParent->m_iX, node->m_pParent->m_iY) : location;
    if (event == 5 || (!parent && event == 3)) {
        if (output) {
            bool allowed = true;
            const auto & cacheData = node->m_kCostCacheData;
            const auto * formation = static_cast<const Formation::Instance *>(pointer);
            if (cacheData.bPlotVisibleToTeam) {
                if (cacheData.bIsMountain || cacheData.bIsCanyon || !cacheData.bCanEnterTerrain)
                    allowed = false;
                if (allowed && cacheData.GetNumFriendlyUnitsOfType()) {
                    auto * pathCache = static_cast<UnitPathCacheData *>(finder->GetScratchBuffer());
                    const auto & occupants = m_pkParent->GetUnits().GetUnits(
                        PlotCoord(node->m_iX, node->m_iY), pathCache->m_uiLayerID);
                    if (occupants.size()) {
                        if (formation->GetOwner() != occupants[0].GetOwner()) allowed = false;
                    }
                }
            }
            if (allowed && Unit::Placement::IsValidLocation(
                        formation, location,
                        MoveOptionsToPlacementValidateOptions(static_cast<uint>(finder->GetInfo())),
                        nullptr, 0x7fffffff,
                        std::function<bool(const Map::Plot::Instance *, const Unit::Instance *,
                                           const Definition::Unit *)>{})) {
                output->AddReachablePosition(location, parentLocation, node->m_iData2,
                                             node->m_xData1, false);
            }
        }
    }
    return PathNodeAdd(parent, node, event, pointer, finder);
}

template<class Planning>
int Movement::BreadthFirstPlanningChildNodeAdd(
    GameCore::Pathfinder::WorkingNode * parent, GameCore::Pathfinder::WorkingNode * node,
    int event, const void * pointer, GameCore::Pathfinder::Instance * baseFinder) {
    auto * finder = static_cast<MovementPathFinder *>(baseFinder);
    auto * output = static_cast<Planning *>(finder->GetScratchPointer1());
    const PlotCoord location(node->m_iX, node->m_iY);
    const PlotCoord parentLocation = parent
        ? PlotCoord(parent->m_iX, parent->m_iY) : location;
    if (!output || !output->GetsCombatInfo()) return PathAdd(parent, node, event, pointer, finder);
    CalculateMovementPoints(parent, node, pointer, finder);
    auto * cache = static_cast<UnitPathCacheData *>(finder->GetScratchBuffer());
    output->AddReachablePosition(location, parentLocation, cache->GetLastMovementTurns(),
                                 cache->GetLastMovementRemaining(), true);
    if (event != 5) {
        auto * updatedCache = static_cast<UnitPathCacheData *>(finder->GetScratchBuffer());
        node->m_xData1 = updatedCache->GetLastMovementRemaining();
        node->m_iData2 = updatedCache->GetLastMovementTurns();
        node->m_xExitCost = updatedCache->GetLastMovementExitCost();
    }
    return 1;
}

template<class Planning>
void Movement::BreadthFirstSearch(const Formation::Instance * formation, Planning & output,
                                  bool resetMovement, int turns, uint modifiers) {
    if (turns != 1 && turns != 2) return;
    auto & movement = ms_kInstance;
    auto * finder = movement.AcquirePathFinder();
    finder->SetScratchPointer1(&output);
    const auto oldDest = finder->SetIsPathDestDelegate(
        fastdelegate::MakeDelegate(&movement, &Movement::BreadthFirstPathDest));
    GameCore::Pathfinder::AHeuristicDelegate emptyHeuristic;
    const auto oldValid = finder->SetValidDelegate(
        fastdelegate::MakeDelegate(&movement, &Movement::BreadthFirstPathValid));
    const auto oldList = finder->SetNotifyListDelegate(fastdelegate::MakeDelegate(
        &movement, &Movement::BreadthFirstPlanningPathNodeAdd<Planning>));
    const auto oldChild = finder->SetNotifyChildDelegate(fastdelegate::MakeDelegate(
        &movement, &Movement::BreadthFirstPlanningChildNodeAdd<Planning>));
    const auto oldDestValid = finder->SetDestValidDelegate(GameCore::Pathfinder::APointDelegate());
    auto oldInitialize = finder->GetInitializeDelegate();
    if (resetMovement) {
        oldInitialize = finder->SetInitializeDelegate(
            fastdelegate::MakeDelegate(&movement, &Movement::CustomMovesRemainingPathInitialize));
    }
    finder->m_searchTurns = turns;
    finder->m_searchMovesRemaining = 0;
    finder->m_pkPathFormation = formation;
    finder->m_uiModifiers = modifiers | 0x800;
    if (!formation->m_bHasMoved.get()) finder->m_uiModifiers |= 0x100;
    finder->GeneratePathTo(formation, -9999, -9999, static_cast<int>(finder->m_uiModifiers), false);
    finder->SetIsPathDestDelegate(oldDest);
    finder->SetHeuristicDelegate(emptyHeuristic);
    finder->SetValidDelegate(oldValid);
    finder->SetNotifyListDelegate(oldList);
    finder->SetNotifyChildDelegate(oldChild);
    finder->SetInitializeDelegate(oldInitialize);
    finder->SetDestValidDelegate(oldDestValid);
    finder->SetScratchPointer1(nullptr);
    finder->ReleaseLock();
}

// Linux XP2 RVA 0x29498d0
template void Movement::BreadthFirstSearch<GameCore::AI::Planning::Instance>(
    const Formation::Instance *, GameCore::AI::Planning::Instance &, bool, int, uint);
// Linux XP2 RVA 0x294a2a0
template void Movement::BreadthFirstSearch<GameCore::AI::Planning::PlotsOnly>(
    const Formation::Instance *, GameCore::AI::Planning::PlotsOnly &, bool, int, uint);

template int Movement::BreadthFirstPlanningPathNodeAdd<GameCore::AI::Planning::Instance>(
    GameCore::Pathfinder::WorkingNode *, GameCore::Pathfinder::WorkingNode *, int,
    const void *, GameCore::Pathfinder::Instance *);
template int Movement::BreadthFirstPlanningPathNodeAdd<GameCore::AI::Planning::PlotsOnly>(
    GameCore::Pathfinder::WorkingNode *, GameCore::Pathfinder::WorkingNode *, int,
    const void *, GameCore::Pathfinder::Instance *);
template int Movement::BreadthFirstPlanningChildNodeAdd<GameCore::AI::Planning::Instance>(
    GameCore::Pathfinder::WorkingNode *, GameCore::Pathfinder::WorkingNode *, int,
    const void *, GameCore::Pathfinder::Instance *);
template int Movement::BreadthFirstPlanningChildNodeAdd<GameCore::AI::Planning::PlotsOnly>(
    GameCore::Pathfinder::WorkingNode *, GameCore::Pathfinder::WorkingNode *, int,
    const void *, GameCore::Pathfinder::Instance *);

} // namespace GameCore::Formation

namespace GameCore::Formation::MovementCost {

// Linux XP2 RVA 0x2945e70
void Values::ChangeRegularCost(GameCore::FixedPoint xValue) {
    xRegularCost += xValue;
}

// Linux XP2 RVA 0x2945eb0
void Values::UpdateSoftMaximumCost(GameCore::FixedPoint xMaximumToApply) {
    if (xMaximumToApply < xSoftMaximumCost) xSoftMaximumCost = xMaximumToApply;
}

// Linux XP2 RVA 0x2945ee0
void Values::ChangeToPlotExitCost(GameCore::FixedPoint xValue) {
    xToPlotExitMoves += xValue;
}

} // namespace GameCore::Formation::MovementCost

namespace GameCore::Formation {

// Linux XP2 RVA 0x2945100
MovementPathFinder * Movement::AcquirePathFinder() {
    for (;;) {
        for (auto itr = m_kPathFinders.begin(); itr != m_kPathFinders.end(); ++itr) {
            auto * pkFinder = itr->get();
            if (pkFinder->TryLock()) return pkFinder;
        }
    }
}

} // namespace GameCore::Formation

namespace GameCore::Formation::MovementCost {

// Linux XP2 RVA 0x2945de0
GameCore::FixedPoint Values::GetFinalCost() const {
    GameCore::FixedPoint xCost(xRegularCost);
    if (xCost > xSoftMaximumCost) xCost = xSoftMaximumCost;
    if (xCost < xHardMinimumCost) xCost = xHardMinimumCost;
    if (!(xCost > GameCore::FixedPoint(0))) xCost = 1;
    return xCost;
}

// Linux XP2 RVA 0x2945e80
void Values::UpdateHardMinimumCost(GameCore::FixedPoint xMinimumToApply) {
    if (xMinimumToApply > xHardMinimumCost) xHardMinimumCost = xMinimumToApply;
}

// Linux XP2 RVA 0x2945ef0
GameCore::FixedPoint Values::GetToPlotExitCost() const {
    return xToPlotExitMoves;
}

} // namespace GameCore::Formation::MovementCost

namespace GameCore::Formation {

// Linux XP2 RVA 0x2945f10
Movement::Movement() : m_pkParent(nullptr), m_uiMaxPathFinders(1), m_kPathFinders() {}

// Linux XP2 RVA 0x2947500
void Movement::PathUninitialize(const void *, GameCore::Pathfinder::Instance *) {}

// Linux XP2 RVA 0x2947610
void Movement::SetMaxPathFinders(uint maxPathFinders) {
    m_uiMaxPathFinders = maxPathFinders > 1 ? maxPathFinders : 1;
}

// Linux XP2 RVA 0x2947620
void Movement::Uninitialize() {
    m_kPathFinders.clear();
}

} // namespace GameCore::Formation

// Linux XP2 RVA 0x2947670
uint GameCore::Formation::Movement::GetMaxPathFinders() const { return m_uiMaxPathFinders; }

namespace GameCore::Formation {

// Linux XP2 RVA 0x2948fc0
int Movement::PathHeuristic(int fromX, int fromY, int toX, int toY, GameCore::FixedPoint cost) {
    GameCore::FixedPoint zero(0);
    int factor = 1000;
    if (cost < zero) {
        factor = 1000;
    } else {
        const int integerCost = cost.AsInt();
        if (integerCost < 1001) factor = integerCost;
    }
    return m_pkParent->GetPlotDistance(fromX, fromY, toX, toY) * factor;
}

} // namespace GameCore::Formation

// Linux XP2 RVA 0x2949050
bool GameCore::Formation::Movement::ConsumesAllMoves(const GameCore::Formation::Instance *, const GameCore::Map::Plot::Instance *, const GameCore::Map::Plot::Instance *, const GameCore::Map::Plot::Instance *) { return false; }

namespace GameCore::Formation {

// Linux XP2 RVA 0x2949730
int Movement::BreadthFirstPathHeuristic(int, int, int, int, GameCore::FixedPoint) { return 0; }

} // namespace GameCore::Formation

// Linux XP2 RVA 0x2949840
bool GameCore::Formation::Movement::CostsOnlyOne(const GameCore::Formation::Instance *, const GameCore::Map::Plot::Instance *, const GameCore::Map::Plot::Instance *, const GameCore::Map::Plot::Instance *) { return false; }

namespace GameCore::Formation {

// Linux XP2 RVA 0x2949850
void Movement::ApplyMovementRules(GameCore::Formation::MovementCost::Values & values) {
    auto & rules = Rules::Movement::Get();
    rules.ToPlotCity(values);
    rules.ToPlotTerrain(values);
    rules.ToPlotFeature(values);
    rules.ToPlotImprovement(values);
    rules.AlongRoute(values);
    rules.CrossingRiver(values);
    rules.CrossingPortal(values);
    rules.Embarking(values);
    rules.Disembarking(values);
}

} // namespace GameCore::Formation
