#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Reconstruction/inc/GameCore/LocalOptions/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Route_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Player_Shared.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Pillage.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_SkipTurn.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Movement.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.parts/ScratchPointers.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/Trade_MovementPathfinder.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Core/Common/Route_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Movement.parts/TradePathCacheData.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/Core/Common/Feature_Instance.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Map_Route.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.inl"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "Reconstruction/inc/Platform/Functions.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/MakeDelegate.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementBuild.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementDefense.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementTypeHash.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/UrbanDefenses.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/CitiesOwner.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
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
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.parts/BaseHandler.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.inl"
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValueLoad.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValueShrinkToFit.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate4.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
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
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/District.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/Feature.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/Improvement.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.auto.inl"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParameters.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.inl"
#include "Civ6/Src/GameCore/Core/Common/Feature_Instance.inl"
#include "Reconstruction/auto/GameCore/Map/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributes.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Map_Route.inl"
#include "Civ6/Src/GameCore/Core/Common/Route_Instance.parts/Portal_Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.parts/PackedCoord.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.parts/WorkingNode.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.parts/WorkingNodeCacheData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/CasusBelliData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/Diplomacy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.parts/DiplomacyBlackboard.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/DistrictID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.inl"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Movement.inl"

inline GameCore::PlayerTypes GameCore::Trade::TradePathCacheData::GetOwner() const { return m_ePlayerID; }
inline bool GameCore::Trade::TradePathCacheData::GetOwnerIsMajor() const { return m_bOwnerIsMajor; }
inline bool GameCore::Trade::TradePathCacheData::IsWaterRouteAllowed() const { return m_bWaterRouteAllowed; }
inline bool GameCore::Trade::TradePathCacheData::IsLandRouteAllowed() const { return m_bLandRouteAllowed; }
inline GameCore::RouteTypes GameCore::Trade::TradePathCacheData::GetBestRoute() const { return m_eBestRoute; }
namespace GameCore::Trade {
inline const Map::Player::Visibility::Instance & TradePathCacheData::GetPlayerVisibility() const {
    return *m_pkPlayerVisibility;
}
}

#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.parts/Vertex.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.parts/BaseHandler.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.inl"
#include "Reconstruction/auto/Platform/Functions.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.auto.inl"

// Linux XP2 RVA 0x2c10230
uint GameCore::Trade::Movement::GetMaxPathFinders() const {
    return m_uiMaxPathFinders;
}

namespace GameCore::Trade {

Movement Movement::ms_kInstance;

// Linux XP2 RVA 0x2c0f450
void Movement::Initialize(GameCore::Map::Instance * pkParent) {
    m_pkParent = pkParent;
    if (m_kPathFinders.size() > m_uiMaxPathFinders)
        m_kPathFinders.resize(m_uiMaxPathFinders);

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
        kParams.InitializeDelegate = fastdelegate::MakeDelegate(this, &Movement::PathInitialize);
        kParams.UninitializeDelegate = fastdelegate::MakeDelegate(this, &Movement::PathUninitialize);
        kParams.NumExtraChildrenDelegate = fastdelegate::MakeDelegate(this, &Movement::PathNodeExtraChildrenCount);
        kParams.GetExtraChildDelegate = fastdelegate::MakeDelegate(this, &Movement::PathNodeGetExtraChildren);

        while (m_kPathFinders.size() < m_uiMaxPathFinders) {
            MovementPathFinderPtr pkPathfinder(new (Platform::GetMemBlockType(),
                C6_SRC_XP2_COMMON("Trade_Movement.cpp"),
                0x6a, 0x33, 0) MovementPathFinder());
            pkPathfinder->Initialize(kParams);
            pkPathfinder->SetScratchPointer1(nullptr);
            pkPathfinder->SetScratchPointer2(nullptr);
            m_kPathFinders.push_back(std::move(pkPathfinder));
        }
    }
}

// Linux XP2 RVA 0x2c10190
void Movement::Initialize() {
    const auto & kOptions = GameCore::LocalOptions::GetLocalOptions(0xfbb4e6a9);
    const auto uiMaxThreads = static_cast<uint>(kOptions.GetVariant(0xe09781a7));
    if (uiMaxThreads != 0)
        SetMaxPathFinders(uiMaxThreads);
}

// Linux XP2 RVA 0x2c0ff00
void Movement::PathInitialize(const void * pointer, GameCore::Pathfinder::Instance * pkFinder) {
    auto * pCacheData = static_cast<TradePathCacheData *>(pkFinder->GetScratchBuffer());
    pCacheData->m_ePlayerID = static_cast<MovementPathFinder *>(pkFinder)->m_ePlayer;
    pCacheData->m_pkPlayerVisibility = &m_pkParent->GetPlayerVisibility(pCacheData->m_ePlayerID);
    auto & kPlayer = Context::Globals::GetPlayer(pCacheData->GetOwner());
    pCacheData->m_pkPlayer = &kPlayer;
    pCacheData->m_bIsHuman = kPlayer.IsHuman();

    pCacheData->m_bWaterRouteAllowed = Trade::Manager::Get().IsWaterRouteAllowed(
        static_cast<MovementPathFinder *>(pkFinder)->m_ePlayer);
    pCacheData->m_bLandRouteAllowed = Trade::Manager::Get().IsLandRouteAllowed(
        static_cast<MovementPathFinder *>(pkFinder)->m_ePlayer, pkFinder->GetDestX(), pkFinder->GetDestY());
    pCacheData->m_bOwnerIsMajor = kPlayer.IsMajor();
    pCacheData->m_iBaseRange = pCacheData->m_bLandRouteAllowed ? kPlayer.GetTrade().GetRouteRange() : 3;
    pCacheData->m_iLandRangeRefuel = pCacheData->m_bLandRouteAllowed ? kPlayer.GetTrade().GetLandRangeRefuel() : 3;
    pCacheData->m_iWaterRangeRefuel = kPlayer.GetTrade().GetWaterRangeRefuel();
    pCacheData->m_iDestinationDistrictRangeRefuel = 3;

    if (Context::Globals::GetMap())
        pCacheData->m_eBestRoute = Context::Globals::GetMap()->GetRouteBuilder().GetBestRoutePossibleInGame();
    else
        pCacheData->m_eBestRoute = static_cast<RouteTypes>(-1);
    pCacheData->m_uiModifiers = static_cast<MovementPathFinder *>(pkFinder)->m_uiModifiers;
    pCacheData->m_pkLastRangeSource = nullptr;
    pCacheData->m_pkLastRangeDest = nullptr;
    pCacheData->m_xLastMovementRange = -1;
    pCacheData->m_bLastMovementRefueled = false;

    const auto & kPlayerDiplomacy = kPlayer.GetDiplomacy();
    for (int iPlayer = 0; iPlayer < 64; ++iPlayer) {
        if (iPlayer == static_cast<int>(kPlayer.GetID()))
            pCacheData->m_abIsAtWarWith[iPlayer] = false;
        else
            pCacheData->m_abIsAtWarWith[iPlayer] = kPlayerDiplomacy.IsAtWarWith(static_cast<PlayerTypes>(iPlayer));
    }
}

// Linux XP2 RVA 0x2c0f910
GameCore::FixedPoint Movement::PathCost(GameCore::Pathfinder::WorkingNode * pkParent,
                                        GameCore::Pathfinder::WorkingNode * pkNode, int data,
                                        const void * pointer, GameCore::Pathfinder::Instance * pkFinder) {
    const auto * pkFromPlot = m_pkParent->GetPlotUnchecked(pkParent->m_iX, pkParent->m_iY);
    const auto * pkToPlot = m_pkParent->GetPlotUnchecked(pkNode->m_iX, pkNode->m_iY);
    auto * pkCacheData = static_cast<TradePathCacheData *>(pkFinder->GetScratchBuffer());
    GameCore::FixedPoint xCost(100);
    CalculateMovementPoints(pkParent, pkNode, pointer, pkFinder);
    if (!pkCacheData->m_bLastMovementRefueled && IsHardDomainTransition(pkFromPlot, pkToPlot)) {
        const GameCore::FixedPoint xTransitionCost(10000);
        xCost += xTransitionCost;
    }

    if (pkToPlot->HasCityAttributes() &&
        pkToPlot->GetCityAttributes().AreAllDomainsValid(static_cast<GameCore::DomainMask>(5))) {
        xCost += GameCore::FixedPoint(0);
    } else if (pkToPlot->IsMountain() && Map::Route::Manager::Get().GetPortalAtPlot(pkToPlot)) {
        xCost += GameCore::FixedPoint(0);
    } else if (pkToPlot->IsCity()) {
        xCost += GameCore::FixedPoint(0);
    } else if (pkToPlot->IsRoute()) {
        if (pkCacheData->GetBestRoute() != static_cast<RouteTypes>(-1) &&
            pkCacheData->GetBestRoute() == pkToPlot->GetRouteType()) {
            xCost += GameCore::FixedPoint(10);
        } else {
            xCost += GameCore::FixedPoint(50);
        }
    } else if (pkToPlot->IsWater()) {
        xCost += GameCore::FixedPoint(50);
    } else {
        const int iPlotMovementCost = pkToPlot->GetMovementCost();
        if (iPlotMovementCost > 0) {
            if (iPlotMovementCost == 0x7fffffff)
                return GameCore::FixedPoint(0x7fffffff);
            xCost += GameCore::FixedPoint(iPlotMovementCost * 100);
        }
    }
    return xCost;
}

// Linux XP2 RVA 0x2c0fb10
int Movement::PathValid(GameCore::Pathfinder::WorkingNode * pkParent,
                        GameCore::Pathfinder::WorkingNode * pkCheckNode, int data,
                        const void * pointer, GameCore::Pathfinder::Instance * pkFinder) {
    const GameCore::PlotCoord kToLocation(pkCheckNode->m_iX, pkCheckNode->m_iY);
    const auto * pkToPlot = m_pkParent->GetPlotUnchecked(kToLocation);
    auto & kToNodeCacheData = pkCheckNode->m_kCostCacheData;
    auto * pkCacheData = static_cast<TradePathCacheData *>(pkFinder->GetScratchBuffer());
    kToNodeCacheData.bPlotVisibleToTeam = true;
    kToNodeCacheData.bIsMountain = pkToPlot->IsMountain();
    kToNodeCacheData.bIsCanyon = pkToPlot->IsImpassable() ? !kToNodeCacheData.bIsMountain : false;
    kToNodeCacheData.bIsWater = pkToPlot->IsWater();
    kToNodeCacheData.bIsRevealedToTeam = pkCacheData->GetPlayerVisibility().IsRevealed(pkToPlot->GetIndex());
    kToNodeCacheData.bContainsVisibleOtherFriendlyTeamCity = false;
    kToNodeCacheData.bContainsVisibleEnemyCity = false;
    kToNodeCacheData.bBlockEntry = false;

    const auto & kToPlotCityAttributes = pkToPlot->GetCityAttributes();
    if (kToPlotCityAttributes.IsCity()) {
        const auto eCityOwner = kToPlotCityAttributes.GetWorkingCity().GetOwner();
        if (eCityOwner != PlayerTypes::NO_PLAYER && pkCacheData->GetOwner() != eCityOwner) {
            if (pkCacheData->m_abIsAtWarWith[static_cast<int>(eCityOwner)])
                kToNodeCacheData.bContainsVisibleEnemyCity = true;
            else
                kToNodeCacheData.bContainsVisibleOtherFriendlyTeamCity = true;
        }
    }
    kToNodeCacheData.bContainsVisibleEnemy = false;
    kToNodeCacheData.bContainsVisibleEnemyDefender = false;

    const auto eFeatureType = pkToPlot->GetFeature().GetType();
    if (eFeatureType != FeatureTypes::NO_FEATURE) {
        const auto *const pFeatureDef = Definitions::GetFeatureDefinitions().At(static_cast<uint>(eFeatureType));
        if (pFeatureDef && pFeatureDef->GetDangerValue() > 0 &&
            pkFinder->GetDestX() != kToLocation.x && pkFinder->GetDestY() != kToLocation.y)
            kToNodeCacheData.bBlockEntry = true;
    }

    if (!pkParent)
        return 1;
    if (kToNodeCacheData.bIsCanyon || kToNodeCacheData.bContainsVisibleEnemyCity || kToNodeCacheData.bBlockEntry)
        return 0;
    if (kToNodeCacheData.bIsMountain && !Map::Route::Manager::Get().GetPortalAtPlot(pkToPlot))
        return 0;
    if (!kToNodeCacheData.bIsRevealedToTeam && pkCacheData->GetOwnerIsMajor())
        return 0;
    if (!pkCacheData->IsWaterRouteAllowed() && IsOnlyWaterPlot(pkToPlot))
        return 0;

    const GameCore::PlotCoord kFromLocation(pkParent->m_iX, pkParent->m_iY);
    if (kFromLocation.IsValid()) {
        const auto *const pkFromPlot = m_pkParent->GetPlotUnchecked(kFromLocation);
        if (pkFromPlot && IsHardDomainTransition(pkFromPlot, pkToPlot)) {
            const auto eFromPlotDistrict = pkFromPlot->GetCityAttributes().GetDistrictType();
            const auto eToPlotDistrict = kToPlotCityAttributes.GetDistrictType();
            if (eFromPlotDistrict == DistrictTypes::NO_DISTRICT && eToPlotDistrict == DistrictTypes::NO_DISTRICT)
                return 0;
            const auto *const pkFromPlotDistrictInfo =
                Definitions::GetDistrictDefinitions().At(static_cast<uint>(eFromPlotDistrict));
            const auto *const pkToPlotDistrictInfo =
                Definitions::GetDistrictDefinitions().At(static_cast<uint>(eToPlotDistrict));
            const bool bValidEmbarkTransition =
                (pkFromPlotDistrictInfo && pkFromPlotDistrictInfo->IsTradeEmbark()) ||
                (pkToPlotDistrictInfo && pkToPlotDistrictInfo->IsTradeEmbark());
            if (!bValidEmbarkTransition)
                return 0;
        }
    }

    CalculateMovementPoints(pkParent, pkCheckNode, pointer, pkFinder);
    return !(pkCacheData->m_xLastMovementRange < GameCore::FixedPoint(0));
}

// Linux XP2 RVA 0x2c10740
void Movement::CalculateMovementPoints(GameCore::Pathfinder::WorkingNode * pkParent,
                                       GameCore::Pathfinder::WorkingNode * pkNode, const void * pointer,
                                       GameCore::Pathfinder::Instance * pkFinder) {
    auto * pkCacheData = static_cast<TradePathCacheData *>(pkFinder->GetScratchBuffer());
    if (pkCacheData->m_pkLastRangeSource == pkParent && pkCacheData->m_pkLastRangeDest == pkNode)
        return;

    bool bLastMovementRefueled = false;
    GameCore::FixedPoint xMoveRangeAtParent = pkParent
        ? pkParent->m_xData1
        : GameCore::FixedPoint(pkCacheData->m_iBaseRange);
    if (xMoveRangeAtParent >= GameCore::FixedPoint(0) && pkParent && pkNode) {
        const GameCore::PlotCoord kFromLocation(pkParent->m_iX, pkParent->m_iY);
        const GameCore::PlotCoord kToLocation(pkNode->m_iX, pkNode->m_iY);
        if (kFromLocation.IsValid() && kToLocation.IsValid()) {
            const auto *const pkFromPlot = m_pkParent->GetPlot(kFromLocation);
            const auto *const pkToPlot = m_pkParent->GetPlot(kToLocation);
            if (IsHardDomainTransition(pkFromPlot, pkToPlot) && xMoveRangeAtParent > GameCore::FixedPoint(1)) {
                xMoveRangeAtParent = 1;
            } else if (!pkCacheData->IsLandRouteAllowed() && IsOnlyLandPlot(pkToPlot) &&
                       xMoveRangeAtParent > GameCore::FixedPoint(1)) {
                xMoveRangeAtParent = 1;
            }

            int iRefuelAmount = 0;
            const auto *const pkFromDistrict = City::CManager::GetDistrict(
                pkFromPlot->GetCityAttributes().GetDistrict());
            const auto *const pkDistrictRef = pkFromDistrict
                ? pkFromDistrict->GetDefinition() : nullptr;
            if (pkDistrictRef && pkDistrictRef->IsTradeEmbark()) {
                const auto *const pkCity = pkFromDistrict->GetCity();
                if (pkCity) {
                    const bool bTradingPost = pkCity->GetTrade().HasActiveTradingPost(pkCacheData->m_ePlayerID);
                    const bool bStartCity = pkCity->GetX() == pkFinder->GetStartX() &&
                                            pkCity->GetY() == pkFinder->GetStartY();
                    const bool bEndCity = pkCity->GetX() == pkFinder->GetDestX() &&
                                          pkCity->GetY() == pkFinder->GetDestY();
                    if (bTradingPost || bStartCity) {
                        if (IsOnlyLandPlot(pkToPlot)) {
                            iRefuelAmount = pkCacheData->m_iLandRangeRefuel;
                        } else if (IsOnlyWaterPlot(pkToPlot)) {
                            iRefuelAmount = pkCacheData->m_iWaterRangeRefuel;
                        } else {
                            iRefuelAmount = pkCacheData->m_iLandRangeRefuel > pkCacheData->m_iWaterRangeRefuel
                                ? pkCacheData->m_iLandRangeRefuel
                                : pkCacheData->m_iWaterRangeRefuel;
                        }
                    } else if (bEndCity) {
                        iRefuelAmount = pkCacheData->m_iDestinationDistrictRangeRefuel;
                    }
                }
            }
            if (iRefuelAmount > 0) {
                xMoveRangeAtParent = iRefuelAmount;
                bLastMovementRefueled = true;
            }
        }
    }

    GameCore::FixedPoint xMoveRangeAtNode = pkNode
        ? xMoveRangeAtParent - GameCore::FixedPoint(1)
        : GameCore::FixedPoint(-1);
    pkCacheData->m_pkLastRangeSource = pkParent;
    pkCacheData->m_pkLastRangeDest = pkNode;
    pkCacheData->m_xLastMovementRange = xMoveRangeAtNode;
    pkCacheData->m_bLastMovementRefueled = bLastMovementRefueled;
}

// Linux XP2 RVA 0x2c10500
GameCore::City::Instance * Movement::GetNearestPlayerCity(GameCore::PlayerTypes ePlayer,
                                                          GameCore::PlotCoord kLocation, int iMaxDistance) {
    if (!Player::Manager::Edit().EditValidPlayer(ePlayer))
        return nullptr;
    const auto & kMap = GameCore::Map::Get();
    auto & playerCities = Player::Manager::Edit().EditValidPlayer(ePlayer)->EditCities();
    auto city = playerCities.Begin();
    GameCore::City::Instance * pkNearestCity = nullptr;
    if (city != playerCities.End()) {
        int iBestDistance = iMaxDistance + 1;
        do {
            const int iDistance = kMap.GetPlotDistance(city->GetLocation(), kLocation);
            if (iDistance < iBestDistance) {
                const auto kCityID = city->GetComponentID();
                pkNearestCity = GameCore::City::CManager::EditCity(kCityID);
                iBestDistance = iDistance;
            }
            ++city;
        } while (city != playerCities.End());
    }
    return pkNearestCity;
}

// Linux XP2 RVA 0x2c10290
void Movement::MoveTo(GameCore::Formation::Instance * pkFormation, const GameCore::PlotCoord & kLocation) {
    auto * pMap = Context::Globals::GetMap();
    if (!pMap)
        return;
    const auto * pLocation = pMap->GetPlot(kLocation);
    if (!pLocation)
        return;
    const GameCore::PlotCoord kOrigin(pkFormation->GetLocation());
    if (!pkFormation->CanMove())
        return;

    GameCore::Unit::Placement::Set(pkFormation, kLocation, 2, 0);
    pkFormation->FinishMoves();
    if (Context::Globals::GetParameters()->TRADE_ROUTE_PLACES_ROADS()) {
        const auto eRouteType = pMap->GetRouteBuilder().GetBestRouteToBuild(
            pLocation, pkFormation->GetOwner(), static_cast<UnitTypes>(-1));
        if (eRouteType != static_cast<RouteTypes>(-1) &&
            pMap->GetRouteBuilder().CanHaveRoute(pLocation, eRouteType)) {
            if (pLocation->GetRouteType() != eRouteType || pLocation->IsRoutePillaged()) {
                auto * pkEditMap = Context::Globals::EditMap();
                auto * pkEditMapForPlot = Context::Globals::EditMap();
                auto * pkEditPlot = pkEditMapForPlot->EditPlot(pLocation->GetIndex());
                pkEditMap->GetRouteBuilder().SetRouteType(pkEditPlot, eRouteType, pkFormation->GetOwner());
            }
        }
        if (pLocation->IsRoute()) {
            auto nConnectivityMask = GameCore::Map::EditInstance().GetRouteBuilder().CalculateRouteConnectivity(pLocation, 0x3f);
            GameCore::Reporting::Event::Send(
                GameCore::Reporting::Event::Type(0x7b65ff2e, 0xa5eea1c0), pLocation->GetLocation(),
                nConnectivityMask.GetHighBits(), nConnectivityMask.GetLowBits());
        }
    }

    if (Context::Globals::GetPlayer(pkFormation->GetOwner()).GetTrade().IsGainTilesEnRoute() &&
        pLocation->GetOwner() == PlayerTypes::NO_PLAYER) {
        const int iMaxDistance = Context::Globals::GetPlayer(pkFormation->GetOwner()).GetTrade().GetGainTilesEnRouteRadius();
        auto * pkNearestCity = GetNearestPlayerCity(pkFormation->GetOwner(), kLocation, iMaxDistance);
        if (pkNearestCity)
            pkNearestCity->EditCulture().AnnexPlot(kLocation);
    }
}

// Linux XP2 RVA 0x2c101e0
void Movement::Uninitialize() {
    m_kPathFinders.clear();
}

// Linux XP2 RVA 0x2c10240
MovementPathFinder * Movement::AcquirePathFinder() {
    for (;;) {
        for (auto finder = m_kPathFinders.begin(); finder != m_kPathFinders.end(); ++finder) {
            auto* pathFinder = finder->get();
            if (pathFinder->TryLock()) return pathFinder;
        }
    }
}

// Linux XP2 RVA 0x2c10620
bool Movement::TestPath(PlayerTypes ePlayer, const PlotCoord & kFromLocation, const PlotCoord & kToLocation, uint uiModifiers, Pathfinder::ResultNodeArray * pkPath) {
    auto* finder = ms_kInstance.AcquirePathFinder();
    if (finder) {
        const bool result = TestPath(finder, ePlayer, kFromLocation, kToLocation, uiModifiers, pkPath);
        finder->ReleaseLock();
        return result;
    }
    return false;
}

// Linux XP2 RVA 0x2c10690
bool Movement::TestPath(MovementPathFinder * pkPathFinder, PlayerTypes ePlayer, const PlotCoord & kFromLocation, const PlotCoord & kToLocation, uint uiModifiers, Pathfinder::ResultNodeArray * pkPath) {
    if (pkPathFinder) return ms_kInstance.GeneratePath(pkPathFinder, ePlayer, kFromLocation, kToLocation, uiModifiers, pkPath);
    return false;
}

// Linux XP2 RVA 0x2c0f8c0
int Movement::PathDest(int iToX, int iToY, const void * pointer, Pathfinder::Instance * pkFinder) {
#ifdef _MSC_VER
    return iToX == pkFinder->GetDestX() && iToY == pkFinder->GetDestY();
#else
    if (pkFinder->GetDestX() == iToX) {
        if (pkFinder->GetDestY() == iToY) return 1;
    }
    return 0;
#endif
}

// Linux XP2 RVA 0x2c10b00
bool Movement::IsOnlyWaterPlot(const Map::Plot::Instance * pkPlot) {
    if (!pkPlot) return false;
    if (pkPlot->HasCityAttributes()) return !pkPlot->GetCityAttributes().IsDomainValid(DomainTypes::DOMAIN_LAND) &&
           pkPlot->GetCityAttributes().IsDomainValid(DomainTypes::DOMAIN_SEA);
    return pkPlot->IsWater();
}

// Linux XP2 RVA 0x2c10b60
bool Movement::IsOnlyLandPlot(const Map::Plot::Instance * pkPlot) {
    if (!pkPlot) return false;
    if (pkPlot->HasCityAttributes()) return pkPlot->GetCityAttributes().IsDomainValid(DomainTypes::DOMAIN_LAND) &&
           !pkPlot->GetCityAttributes().IsDomainValid(DomainTypes::DOMAIN_SEA);
    return !pkPlot->IsWater();
}

// Linux XP2 RVA 0x2c10aa0
bool Movement::IsHardDomainTransition(const Map::Plot::Instance * pkFromPlot, const Map::Plot::Instance * pkToPlot) {
    if (!pkFromPlot || !pkToPlot) return false;
    if (IsOnlyLandPlot(pkFromPlot) && IsOnlyWaterPlot(pkToPlot)) return true;
    if (IsOnlyWaterPlot(pkFromPlot) && IsOnlyLandPlot(pkToPlot)) return true;
    return false;
}

// Linux XP2 RVA 0x2c100e0
int Movement::PathNodeExtraChildrenCount(Pathfinder::WorkingNode * pkNode, Pathfinder::Instance * pkFinder) {
    const auto* portal = Map::Route::Manager::Get().GetPortalAtPlot(pkNode->m_iX, pkNode->m_iY);
    return portal ? portal->GetExitCount() : 0;
}

// Linux XP2 RVA 0x2c10110
int Movement::PathNodeGetExtraChildren(Pathfinder::WorkingNode * pkNode, int iIndex, int & x, int & y, Pathfinder::Instance * pkFinder) {
    const auto* portal = Map::Route::Manager::Get().GetPortalAtPlot(pkNode->m_iX, pkNode->m_iY);
    if (!portal || iIndex >= static_cast<int>(portal->GetExitCount())) return 0;
    const auto location = portal->GetExitPlotLocation(iIndex);
    x = location.x;
    y = location.y;
    return 1;
}

// Linux XP2 RVA 0x2c0fe60
int Movement::PathAdd(Pathfinder::WorkingNode * pkParent, Pathfinder::WorkingNode * pkNode, int data, const void * pointer, Pathfinder::Instance * pkFinder) {
    if (data == 5) return 1;
    auto* cache = static_cast<TradePathCacheData*>(pkFinder->GetScratchBuffer());
    if (pkParent && pkFinder && pkParent->m_iX == pkFinder->GetStartX() && pkParent->m_iY == pkFinder->GetStartY())
        pkParent->m_xData1 = cache->m_iBaseRange;
    CalculateMovementPoints(pkParent, pkNode, pointer, pkFinder);
    pkNode->m_xData1 = cache->m_xLastMovementRange;
    return 1;
}

// Linux XP2 RVA 0x2c0f900
int Movement::PathDestValid(int iToX, int iToY, const void * pointer, Pathfinder::Instance * pkFinder) {
    return 1;
}

} // namespace GameCore::Trade

// Linux XP2 RVA 0x2c100d0
void GameCore::Trade::Movement::PathUninitialize(const void *, GameCore::Pathfinder::Instance *) {}

namespace GameCore::Trade {

// Linux XP2 RVA 0x2c101d0
void Movement::SetMaxPathFinders(uint uiMaxPathFinders) {
    m_uiMaxPathFinders = std::max(1u, uiMaxPathFinders);
}

// Linux XP2 RVA 0x2c106c0
bool Movement::GeneratePath(MovementPathFinder * pkPathFinder, PlayerTypes ePlayer, const PlotCoord & kFromLocation, const PlotCoord & kToLocation, uint uiModifiers, Pathfinder::ResultNodeArray * pkPath) {
    pkPathFinder->m_ePlayer = ePlayer;
    bool result = false;
    if (pkPathFinder) result = pkPathFinder->GeneratePath(kFromLocation.x, kFromLocation.y,
                                                          kToLocation.x, kToLocation.y, uiModifiers, false);
    if (pkPath) Pathfinder::Instance::CopyPath(pkPathFinder->GetLastNode(), *pkPath);
    return result;
}

// Linux XP2 RVA 0x2c10730
int Movement::PathHeuristic(int iFromX, int iFromY, int iToX, int iToY, FixedPoint cost) {
    return 100 * m_pkParent->GetPlotDistance(iFromX, iFromY, iToX, iToY);
}

} // namespace GameCore::Trade
