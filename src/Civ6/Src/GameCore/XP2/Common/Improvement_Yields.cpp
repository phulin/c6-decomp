#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"

#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Adjacency_YieldChange.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/District.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_Adjacency.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ExcludedAdjacency.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_Adjacency.parts/Improvement_Adjacency.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_BonusYieldChange.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_YieldChange.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Reconstruction/inc/GameCore/Definitions/GetDistrictDefinitions.hpp"
#include "Reconstruction/inc/GameCore/Definitions/GetImprovementDefinitions.hpp"
#include "Reconstruction/inc/GameCore/Definitions/GetResourceDefinitions.hpp"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributesAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/RiverAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/TerrainAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_PlotYields.h"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/CivicCosts.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/Civic.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/CivicReferences.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.parts/CivilizationAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.parts/CivilizationHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.parts/CivilizationTraits.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.parts/Civilization.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictPlacement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictOnePerCity.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictTravel.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictHolyCity.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictCapture.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_Adjacency.parts/District_Adjacency.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/FeatureRemovalTech.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/FeatureHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/Feature.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/Improvement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementTerritory.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementBuild.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementDefense.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.parts/LeaderCivilizations.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.parts/LeaderTraits.inl"
#include "Reconstruction/src/GameCore/Definition/TechGoalPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/Resource.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/ResourceDistrictValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/TechnologyCosts.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/TechnologyReferences.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/Technology.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.parts/Terrain.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitAiInfoCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.parts/Yield.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/InstanceLocation.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstanceIsPlot.inl"
#include "Reconstruction/src/GameCore/Map/PlotIndex.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstancePlotXY.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.parts/VisibilityUpdates.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributesWonder.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributesWorking.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributes.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/ContinentAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/GeographyAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/FeatureAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/LandmassAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/ImprovementOwner.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/UnitCount.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/RouteType.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.parts/UnitContainer.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/AliveIDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerTeams.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerLocalPlayer.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerMinorIDs.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/Shared/Random.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Modifiers.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.inl"
#include "CivTech/Libs/FileSystem/Common/Path_Buffer.inl"
#include "CivTech/Libs/Platform/Common/Platform_Atomics.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate2.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "CivTech/Libs/String/Common/String_Palette.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_BlockAllocator.parts/BlockAllocator.inl"
#include "CivTech/Libs/Types/Types_List.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.inl"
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
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Adjacency_YieldChange.parts/Adjacency_YieldChange.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/Civic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.parts/Civilization.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/District.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_Adjacency.parts/District_Adjacency.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ExcludedAdjacency.parts/ExcludedAdjacency.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/Feature.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/Improvement.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_Adjacency.parts/Improvement_Adjacency.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_BonusYieldChange.parts/Improvement_BonusYieldChange.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_YieldChange.parts/Improvement_YieldChange.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.parts/Leader.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/Resource.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/Technology.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.parts/Terrain.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.parts/Yield.auto.inl"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributes.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/BuildingFavor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/CultureBombTrigger.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictAndBuildingsCreateUnitWithAbilityByClass.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictCreateUnit.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictCreateYield.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/DistrictID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictUnlockCivic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictUnlockTech.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/Districts.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/FeatureUnlock.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/GreatWorkObjectTourismModifier.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/PolicyFavor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/TourismIntoFavor.auto.inl"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_DatabaseUtility.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_MetaDataProvider.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_PlotYields.parts/PlotYieldData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_PlotYields.parts/PlotYields.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TextProvider.inl"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.parts/Coordinates.inl"

#include <algorithm>
#include <cstring>
#include <functional>
#include <vector>

namespace GameCore::Map::Improvement {

// Linux XP2 RVA 0x2a3e910
int Yields::GetYieldFrom(GameCore::DistrictTypes district, GameCore::YieldTypes yield, int x, int y, const GameCore::AI::AiMapChanges * changes) const {
    const auto * map = Context::Globals::GetMap();
    const auto * plot = map->GetPlot(x, y);
    if (plot) {
        return GetYieldFrom(district, yield, plot, changes);
    }
    return 0;
}

// Linux XP2 RVA 0x2a3e980
int Yields::GetYieldFrom(GameCore::DistrictTypes district, GameCore::YieldTypes yield, const GameCore::Map::Plot::Instance * plot, const GameCore::AI::AiMapChanges * changes) const {
    if (district != static_cast<GameCore::DistrictTypes>(-1) && plot) {
        const GameCore::PlayerTypes owner = plot->GetCityAttributes().GetPlayer();
        if (owner != static_cast<GameCore::PlayerTypes>(-1)) {
            return GetPlayerYieldFrom(owner, plot->GetCityAttributes().GetOwningCity().GetID(), district, yield, plot, changes);
        }
    }
    return 0;
}

// Linux XP2 RVA 0x2a3ea20
int Yields::GetYieldFrom(GameCore::DistrictTypes district, GameCore::YieldTypes yield, const GameCore::PlotCoord & loc, const GameCore::AI::AiMapChanges * changes) const {
    const auto * map = Context::Globals::GetMap();
    const auto * plot = map->GetPlot(loc);
    if (plot) {
        return GetYieldFrom(district, yield, plot, changes);
    }
    return 0;
}

// Linux XP2 RVA 0x2a3ea80
int Yields::GetPlayerYieldFrom(GameCore::PlayerTypes player, GameCore::IDType cityID, GameCore::DistrictTypes district, GameCore::YieldTypes yield, const GameCore::Map::Plot::Instance * plot, const GameCore::AI::AiMapChanges * changes) const {
    int currentBonus = 0;
    const GameCore::Definition::District * const & districtDef =
        GameCore::Definitions::GetDistrictDefinitions().At(static_cast<unsigned int>(district));
    if (!districtDef) return currentBonus;

    const auto & yieldChanges = districtDef->GetAdjacencyYieldChanges();
    for (const auto & change : yieldChanges) {
        currentBonus += GetPlayerYieldFrom(player, change->GetYieldChangeReference(), yield, plot, nullptr, nullptr);
    }

    auto & manager = GameCore::Player::Manager::Get();
    if (!manager.IsValid(player)) {
        return currentBonus;
    }
    const auto & owner = Context::Globals::GetPlayer(player);
    const auto * city = owner.GetCities().Find(cityID);
    if (city) {
        const auto pkCity = city;
        auto dynamicBonuses = pkCity->GetDynamicAdjacencyBonuses(district, yield);
        for (const auto & bonus : dynamicBonuses) {
            int thisBonus = 0;
            if (bonus.m_eFeatureType == static_cast<GameCore::FeatureTypes>(-1)
                && bonus.m_eImprovementType == static_cast<GameCore::ImprovementTypes>(-1)
                && !bonus.m_bAdjacentDistrict && bonus.m_iAppeal < 0 && !bonus.m_bRiver) {
                thisBonus += GetYieldFrom(bonus.m_eTerrainType, bonus.m_iAmount, plot);
            }
            if (bonus.m_eTerrainType == static_cast<GameCore::TerrainTypes>(-1)
                && bonus.m_eImprovementType == static_cast<GameCore::ImprovementTypes>(-1)
                && !bonus.m_bAdjacentDistrict && bonus.m_iAppeal < 0 && !bonus.m_bRiver) {
                thisBonus += GetYieldFrom(bonus.m_eFeatureType, bonus.m_iAmount, plot);
            }
            if (bonus.m_eTerrainType == static_cast<GameCore::TerrainTypes>(-1)
                && bonus.m_eFeatureType == static_cast<GameCore::FeatureTypes>(-1)
                && !bonus.m_bAdjacentDistrict && bonus.m_iAppeal < 0 && !bonus.m_bRiver) {
                thisBonus += GetYieldFrom(bonus.m_eImprovementType, bonus.m_iAmount, plot);
            }
            if (plot->GetCityAttributes().GetPlayer() == player && bonus.m_bAdjacentDistrict) {
                thisBonus += GetYieldFromAdjacentDistrict(bonus.m_iAmount, plot, changes);
            }
            if (bonus.m_iAppeal >= 0 && plot->GetAppeal() >= bonus.m_iAppeal) {
                thisBonus += bonus.m_iAmount;
            }
            if (bonus.m_bRiver && plot->IsRiver()) {
                thisBonus += bonus.m_iAmount;
            }
            if (bonus.m_iTilesRequired > 1) {
                thisBonus /= bonus.m_iTilesRequired;
            }
            currentBonus += thisBonus;
        }
        return currentBonus;
    }
    return currentBonus;
}

// Linux XP2 RVA 0x2a3ed90
int Yields::GetYieldFrom(GameCore::ImprovementTypes improvement, GameCore::YieldTypes yield, const GameCore::Map::Plot::Instance * plot, GameCore::Map::Improvement::Yields::YieldContributionsList * contributions) const {
    if (improvement == static_cast<GameCore::ImprovementTypes>(-1) || !plot) {
        return 0;
    }
    const GameCore::PlayerTypes owner = plot->GetCityAttributes().GetPlayer();
    if (owner == static_cast<GameCore::PlayerTypes>(-1)) {
        return 0;
    }
    return GetPlayerYieldFrom(owner, improvement, yield, plot, contributions);
}

// Linux XP2 RVA 0x2a3ee50
int Yields::GetPlayerYieldFrom(GameCore::PlayerTypes player, GameCore::ImprovementTypes improvement, GameCore::YieldTypes yield, const GameCore::Map::Plot::Instance * plot, GameCore::Map::Improvement::Yields::YieldContributionsList * contributions) const {
    GameCore::FixedPoint currentBonus(0);
    (void)Context::Globals::GetMap();
    const GameCore::Definition::Improvement * const & improvementDef =
        GameCore::Definitions::GetImprovementDefinitions().At(static_cast<unsigned int>(improvement));
    if (!improvementDef) return 0;
    const auto & improvementYieldChanges = improvementDef->GetYieldChanges();
    for (const auto & improvementYield : improvementYieldChanges) {
        if (yield == static_cast<GameCore::YieldTypes>(-1)) {
            currentBonus += GameCore::AI::ValueManager::NormalizeYields(
                GameCore::FixedPoint(improvementYield->GetYieldChange()),
                static_cast<GameCore::YieldTypes>(improvementYield->GetYieldReference()->GetCollectionIndex()), nullptr);
        } else if (improvementYield->GetYieldReference()->GetCollectionIndex() == static_cast<unsigned int>(yield)) {
            currentBonus += GameCore::FixedPoint(improvementYield->GetYieldChange());
            break;
        }
    }

    const auto & yieldChanges = improvementDef->GetAdjacencyYieldChanges();
    for (const auto & change : yieldChanges) {
        std::vector<int> kPlots;
        currentBonus += GameCore::FixedPoint(GetPlayerYieldFrom(
            player, change->GetYieldChangeReference(), yield, plot, nullptr, contributions ? &kPlots : nullptr));
        if (contributions && kPlots.size() > 0) {
            contributions->push_back(YieldContributions());
            contributions->back().uiAdjacencyYieldChangeType = Utilities::MakeHash(change->GetYieldChangeId());
            contributions->back().kPlots = std::move(kPlots);
        }
    }

    if (contributions) {
        currentBonus += GetPlayerBonusYieldFromModifiers(improvement, plot, yield);
    }
    currentBonus += GetPlayerBonusTechYieldFrom(player, improvement, yield);
    currentBonus += GetPlayerBonusCivicYieldFrom(player, improvement, yield);
    return currentBonus.AsInt();
}

// Linux XP2 RVA 0x2a3f150
int Yields::GetPlayerYieldFrom(GameCore::PlayerTypes player, const GameCore::Definition::Adjacency_YieldChangeReference yieldChange, GameCore::YieldTypes yield, const GameCore::Map::Plot::Instance * plot, const GameCore::AI::AiMapChanges * changes, GameCore::Map::Improvement::Yields::PlotIndexArray * plotArray) const {
    if (!yieldChange || !plot) {
        return 0;
    }
    const auto & resources = GameCore::Definitions::GetResourceDefinitions();
    if (!IsBonusValid(player, yieldChange)) {
        return 0;
    }
    const auto & playerInstance = Context::Globals::GetPlayer(player);
    const int amount = yieldChange->GetYieldChange();
    auto * map = Context::Globals::GetMap();
    const unsigned int yieldTypeIndex = yieldChange->GetYieldTypeReference()->GetCollectionIndex();
    if (yield != static_cast<GameCore::YieldTypes>(-1)
        && yieldTypeIndex != static_cast<unsigned int>(yield)) {
        return 0;
    }

    GameCore::FixedPoint total(0);
    if (yieldChange->IsSelf()) {
        total += GameCore::FixedPoint(amount);
    }
    if (yieldChange->IsAdjacentRiver() && plot->IsRiver()) {
        total += GameCore::FixedPoint(amount);
        if (plotArray) {
            plotArray->push_back(plot->GetIndex());
        }
    }

    const auto location = plot->GetLocation();
    for (int direction = 0; direction != 6; ++direction) {
        const auto * adjacent = map->GetAdjacentPlot(location, static_cast<GameCore::DirectionTypes>(direction));
        if (!adjacent) {
            continue;
        }

        bool includePlot = false;
        auto & visibility = map->GetPlayerVisibility();
        const auto resource = visibility.GetRevealedResourceType(playerInstance.GetID(), adjacent->GetIndex());
        if (yieldChange->IsAdjacentSeaResource() && adjacent->IsWater() && resource != static_cast<GameCore::ResourceTypes>(-1)) {
            const auto * resourceDefinition = resources.At(static_cast<unsigned int>(resource));
            if (resourceDefinition->GetResourceClassTypeHash() != Utilities::MakeHash("RESOURCECLASS_ARTIFACT")) {
                total += GameCore::FixedPoint(amount);
                includePlot = true;
            }
        }
        if (yieldChange->IsAdjacentResource() && resource != static_cast<GameCore::ResourceTypes>(-1)) {
            const auto * resourceDefinition = resources.At(static_cast<unsigned int>(resource));
            if (resourceDefinition->GetResourceClassTypeHash() != Utilities::MakeHash("RESOURCECLASS_ARTIFACT")) {
                total += GameCore::FixedPoint(amount);
                includePlot = true;
            }
        }
        if (resource != static_cast<GameCore::ResourceTypes>(-1)) {
            const auto * resourceDefinition = resources.At(static_cast<unsigned int>(resource));
            if (std::strcmp(resourceDefinition->GetResourceClassType(), yieldChange->GetAdjacentResourceClass()) == 0) {
                total += GameCore::FixedPoint(amount);
                includePlot = true;
            }
        }

        if (yieldChange->IsAdjacentWonder()
            && static_cast<int>(adjacent->GetCityAttributes().GetWonderType()) != -1
            && adjacent->GetCityAttributes().IsWonderComplete()) {
            total += GameCore::FixedPoint(amount);
            includePlot = true;
        }
        if (yieldChange->IsOtherDistrictAdjacent() && adjacent->GetCityAttributes().GetPlayer() == player) {
            const auto districtType = adjacent->GetCityAttributes().GetDistrictType();
            if (districtType != static_cast<GameCore::DistrictTypes>(-1)) {
                if (changes) {
                    // Linux XP2 RVA 0x2a41070
                    const auto change = std::find_if(changes->begin(), changes->end(), [adjacent](const GameCore::AI::AiMapChange & row) {
                        if (row.PlotIndex == adjacent->GetIndex()) return true;
                        return false;
                    });
                    if (change != changes->end() && change->AddedDistrict == districtType) {
                        total += GameCore::FixedPoint(amount);
                        includePlot = true;
                    }
                }
                const auto * districtDefinition = GameCore::Definitions::GetDistrictDefinitions().At(static_cast<unsigned int>(districtType));
                if (!districtDefinition->IsInternalOnly()) {
                    const auto districtID = adjacent->GetCityAttributes().GetDistrict().GetID();
                    const auto * districtInstance = playerInstance.GetDistricts().Find(districtID);
                    if (districtInstance->IsComplete() && !districtInstance->IsPillaged()) {
                        total += GameCore::FixedPoint(amount);
                        includePlot = true;
                    }
                }
            }
        }
        if (yieldChange->IsAdjacentNaturalWonder() && adjacent->IsNaturalWonder()) {
            total += GameCore::FixedPoint(amount);
            includePlot = true;
        }
        if (yieldChange->GetFeatureReference()
            && yieldChange->GetFeatureReference()->GetCollectionIndex() == static_cast<unsigned int>(adjacent->GetFeatureType())) {
            total += GameCore::FixedPoint(amount);
            includePlot = true;
        }
        if (yieldChange->GetImprovementReference()
            && yieldChange->GetImprovementReference()->GetCollectionIndex() == static_cast<unsigned int>(adjacent->GetImprovementType())) {
            includePlot = true;
            if (!adjacent->IsImprovementPillaged()) {
                total += GameCore::FixedPoint(amount);
            }
        }
        if (yieldChange->GetTerrainReference()
            && yieldChange->GetTerrainReference()->GetCollectionIndex() == static_cast<unsigned int>(adjacent->GetTerrainType())) {
            total += GameCore::FixedPoint(amount);
            includePlot = true;
        }

        if (yieldChange->GetDistrictReference()) {
            if (changes && changes->size() != 0) {
                // Linux XP2 RVA 0x2a41090
                const auto change = std::find_if(changes->begin(), changes->end(), [adjacent](const GameCore::AI::AiMapChange & row) {
                    if (row.PlotIndex == adjacent->GetIndex()) return true;
                    return false;
                });
                if (change != changes->end() && change->AddedDistrict == static_cast<GameCore::DistrictTypes>(
                        yieldChange->GetDistrictReference()->GetCollectionIndex())) {
                    total += GameCore::FixedPoint(amount);
                    includePlot = true;
                }
            } else if (static_cast<GameCore::DistrictTypes>(yieldChange->GetDistrictReference()->GetCollectionIndex())
                           == adjacent->GetCityAttributes().GetDistrictType()
                && adjacent->GetCityAttributes().IsDistrictComplete()
                && !adjacent->GetCityAttributes().IsDistrictPillaged()) {
                total += GameCore::FixedPoint(amount);
                includePlot = true;
            }
        }

        if (includePlot && plotArray) {
            plotArray->push_back(adjacent->GetIndex());
        }
    }

    if (yieldChange->GetTilesRequired() > 1) {
        total /= GameCore::FixedPoint(yieldChange->GetTilesRequired());
    }
    if (yield == static_cast<GameCore::YieldTypes>(-1)) {
        total = GameCore::AI::ValueManager::NormalizeYields(total, yield, nullptr);
    }
    return total.AsInt();
}

// Linux XP2 RVA 0x2a3f9c0
int Yields::GetYieldFrom(GameCore::TerrainTypes terrain, int amount, const GameCore::Map::Plot::Instance * plot) const {
    int total = 0;
    auto * map = Context::Globals::GetMap();
    for (int direction = 0; direction < 6; ++direction) {
        const auto * adjacent = map->GetAdjacentPlot(plot->GetLocation(), static_cast<GameCore::DirectionTypes>(direction));
        if (adjacent && terrain != static_cast<GameCore::TerrainTypes>(-1) && terrain == adjacent->GetTerrainType()) {
            total += amount;
        }
    }
    return total;
}

// Linux XP2 RVA 0x2a3fa50
int Yields::GetYieldFrom(GameCore::FeatureTypes feature, int amount, const GameCore::Map::Plot::Instance * plot) const {
    int total = 0;
    auto * map = Context::Globals::GetMap();
    for (int direction = 0; direction < 6; ++direction) {
        const auto * adjacent = map->GetAdjacentPlot(plot->GetLocation(), static_cast<GameCore::DirectionTypes>(direction));
        if (adjacent && feature != static_cast<GameCore::FeatureTypes>(-1) && feature == adjacent->GetFeatureType()) {
            total += amount;
        }
    }
    return total;
}

// Linux XP2 RVA 0x2a3fae0
int Yields::GetYieldFrom(GameCore::ImprovementTypes improvement, int amount, const GameCore::Map::Plot::Instance * plot) const {
    int total = 0;
    auto * map = Context::Globals::GetMap();
    for (int direction = 0; direction < 6; ++direction) {
        const auto * adjacent = map->GetAdjacentPlot(plot->GetLocation(), static_cast<GameCore::DirectionTypes>(direction));
        if (adjacent && improvement != static_cast<GameCore::ImprovementTypes>(-1) && improvement == adjacent->GetImprovementType()) {
            total += amount;
        }
    }
    return total;
}

// Linux XP2 RVA 0x2a3fb70
int Yields::GetYieldFromAdjacentDistrict(int amount, const GameCore::Map::Plot::Instance * plot, const GameCore::AI::AiMapChanges * changes) const {
    int total = 0;
    const auto player = plot ? plot->GetCityAttributes().GetPlayer() : static_cast<GameCore::PlayerTypes>(-1);
    auto & players = GameCore::Player::Manager::Get();
    if (!players.IsValid(player)) {
        return total;
    }
    (void)Context::Globals::GetPlayer(plot->GetCityAttributes().GetPlayer());
    auto * map = Context::Globals::GetMap();
    // Linux XP2 RVA 0x2a41190
    const auto callback = [player, amount, changes, &total](const GameCore::Map::Plot::Instance * adjacent) {
        if (changes) {
            // Linux XP2 RVA 0x2a41270
            auto it = std::find_if(changes->begin(), changes->end(), [adjacent](const GameCore::AI::AiMapChange & change) {
                return change.PlotIndex == adjacent->GetIndex();
            });
            if (it != changes->end() && it->AddedDistrict != static_cast<GameCore::DistrictTypes>(-1)) {
                total += amount;
                return;
            }
        }
        const auto districtID = adjacent->GetCityAttributes().GetDistrict();
        const auto * district = GameCore::City::CManager::GetDistrict(districtID);
        if (district && district->GetOwner() == player && district->IsComplete()
            && !district->GetDefinition()->IsInternalOnly()) {
            total += amount;
        }
    };
    map->IterateRing(plot, 1, callback);
    return total;
}

// Linux XP2 RVA 0x2a3fd30
GameCore::FixedPoint Yields::GetPlayerBonusTechYieldFrom(GameCore::PlayerTypes player, GameCore::ImprovementTypes improvement, GameCore::YieldTypes yield) const {
    GameCore::FixedPoint total(0);
    auto & manager = GameCore::Player::Manager::Get();
    if (!manager.IsValid(player)) {
        return total;
    }
    const auto & owner = Context::Globals::GetPlayer(player);
    const auto & techs = owner.GetTechs();
    const auto * definition = GameCore::Definitions::GetImprovementDefinitions().Find(static_cast<unsigned int>(improvement));
    if (!definition) {
        return total;
    }
    const auto & changes = definition->GetBonusYieldChanges();
    const auto end = changes.end();
    auto it = changes.begin();
    for (; end != it; ++it) {
        if (!*it) {
            continue;
        }
        const auto * yieldReference = (*it)->GetYieldReference();
        if (!yieldReference || yieldReference->GetCollectionIndex() != static_cast<unsigned int>(yield)) {
            continue;
        }
        const auto * techReference = (*it)->GetPrereqTechReference();
        if (!techReference) {
            continue;
        }
        const auto tech = techReference->GetCollectionIndex();
        if (techs.HasTech(static_cast<GameCore::TechTypes>(tech))) {
            total += GameCore::FixedPoint((*it)->GetBonusYieldChange());
        }
    }
    return total;
}

// Linux XP2 RVA 0x2a3fe40
GameCore::FixedPoint Yields::GetPlayerBonusCivicYieldFrom(GameCore::PlayerTypes player, GameCore::ImprovementTypes improvement, GameCore::YieldTypes yield) const {
    GameCore::FixedPoint total(0);
    auto & manager = GameCore::Player::Manager::Get();
    if (!manager.IsValid(player)) {
        return total;
    }
    const auto & owner = Context::Globals::GetPlayer(player);
    const auto & culture = owner.GetCulture();
    const auto * definition = GameCore::Definitions::GetImprovementDefinitions().Find(static_cast<unsigned int>(improvement));
    if (!definition) {
        return total;
    }
    const auto & changes = definition->GetBonusYieldChanges();
    const auto end = changes.end();
    auto it = changes.begin();
    for (; end != it; ++it) {
        if (!*it) {
            continue;
        }
        const auto * yieldReference = (*it)->GetYieldReference();
        if (!yieldReference || yieldReference->GetCollectionIndex() != static_cast<unsigned int>(yield)) {
            continue;
        }
        const auto * civicReference = (*it)->GetPrereqCivicReference();
        if (!civicReference) {
            continue;
        }
        const auto civic = civicReference->GetCollectionIndex();
        if (culture.HasCivic(static_cast<GameCore::CivicTypes>(civic))) {
            total += GameCore::FixedPoint((*it)->GetBonusYieldChange());
        }
    }
    return total;
}

// Linux XP2 RVA 0x2a3ff50
bool Yields::IsBonusValid(GameCore::PlayerTypes player, const GameCore::Definition::Adjacency_YieldChangeReference yieldChange) const {
    if (!yieldChange) {
        return false;
    }
    const auto & owner = Context::Globals::GetPlayer(player);
    if (yieldChange->GetYieldChange() == 0) {
        return false;
    }
    if (const auto * civic = yieldChange->GetPrereqCivicReference()) {
        const auto index = civic->GetCollectionIndex();
        if (!owner.GetCulture().HasCivic(static_cast<GameCore::CivicTypes>(index))) {
            return false;
        }
    }
    if (const auto * civic = yieldChange->GetObsoleteCivicReference()) {
        const auto index = civic->GetCollectionIndex();
        if (owner.GetCulture().HasCivic(static_cast<GameCore::CivicTypes>(index))) {
            return false;
        }
    }
    if (const auto * tech = yieldChange->GetPrereqTechReference()) {
        const auto index = tech->GetCollectionIndex();
        if (!owner.GetTechs().HasTech(static_cast<GameCore::TechTypes>(index))) {
            return false;
        }
    }
    if (const auto * tech = yieldChange->GetObsoleteTechReference()) {
        const auto index = tech->GetCollectionIndex();
        if (owner.GetTechs().HasTech(static_cast<GameCore::TechTypes>(index))) {
            return false;
        }
    }

    auto it = GameCore::Definitions::GetExcludedAdjacencyDefinitions().begin();
    const auto end = GameCore::Definitions::GetExcludedAdjacencyDefinitions().end();
    for (; it != end; ++it) {
        const auto & exclusion = *it;
        if (std::strcmp(exclusion->GetYieldChangeId(), yieldChange->GetID()) != 0) {
            continue;
        }
        const auto * trait = exclusion->GetTraitReference();
        auto * context = Context::Globals::GetContext();
        const auto & configuration = context->GetConfiguration();
        const auto playerID = owner.GetID();
        const auto & playerConfig = configuration.GetPlayerConfiguration(static_cast<unsigned int>(playerID));
        const auto civilizationID = playerConfig.GetCivilizationTypeID();
        const auto& defs_ = GameCore::Definitions::GetCivilizationDefinitions();
        const auto * civilization = defs_.Find(static_cast<unsigned int>(civilizationID));
        if (!civilization || civilization->GetTraitCollection().Contains(trait)) {
            return false;
        }
        const auto & leaderConfig = configuration.GetPlayerConfiguration(static_cast<unsigned int>(owner.GetID()));
        const auto leaderID = leaderConfig.GetLeaderTypeID();
        const auto * leader = GameCore::Definitions::GetLeaderDefinitions().Find(static_cast<unsigned int>(leaderID));
        if (!leader || leader->GetTraitCollection().Contains(trait)) {
            return false;
        }
    }
    return true;
}

// Linux XP2 RVA 0x2a40190
GameCore::AdjacencyBonusTypes Yields::GetAdjacencyBonusType(GameCore::PlayerTypes player, GameCore::IDType cityID, GameCore::DistrictTypes district, const GameCore::Map::Plot::Instance * plot, GameCore::DirectionTypes direction, int & subtype) const {
    using Bonus = GameCore::AdjacencyBonusTypes;
    const auto & playerInstance = Context::Globals::GetPlayer(player);
    const auto & resources = GameCore::Definitions::GetResourceDefinitions();
    const auto & districtDefinition = GameCore::Definitions::GetDistrictDefinitions().At(static_cast<unsigned int>(district));
    if (!districtDefinition) {
        return Bonus::NO_ADJACENCY;
    }

    const auto & adjacency = districtDefinition->GetAdjacencyYieldChanges();
    for (const auto & change : adjacency) {
        const auto * row = change->GetYieldChangeReference();
        if (!row || !IsBonusValid(player, row)) {
            continue;
        }

        const auto resource = Context::Globals::GetMap()->GetPlayerVisibility().GetRevealedResourceType(player, plot->GetIndex());
        if (row->IsAdjacentSeaResource() && plot->IsWater() && resource != static_cast<GameCore::ResourceTypes>(-1)) {
            const auto * resourceDefinition = resources.At(static_cast<unsigned int>(resource));
            if (resourceDefinition->GetResourceClassTypeHash() != Utilities::MakeHash("RESOURCECLASS_ARTIFACT")) {
                return Bonus::ADJACENCY_SEA_RESOURCE;
            }
        }
        if (row->IsAdjacentResource() && resource != static_cast<GameCore::ResourceTypes>(-1)) {
            const auto * resourceDefinition = resources.At(static_cast<unsigned int>(resource));
            if (resourceDefinition->GetResourceClassTypeHash() != Utilities::MakeHash("RESOURCECLASS_ARTIFACT")) {
                return Bonus::ADJACENCY_RESOURCE;
            }
        }
        if (resource != static_cast<GameCore::ResourceTypes>(-1)) {
            const auto * resourceDefinition = resources.At(static_cast<unsigned int>(resource));
            if (std::strcmp(resourceDefinition->GetResourceClassType(), row->GetAdjacentResourceClass()) == 0) {
                return Bonus::ADJACENCY_RESOURCE_CLASS;
            }
        }

        if (row->IsOtherDistrictAdjacent() && plot->GetCityAttributes().GetPlayer() == player) {
            const auto type = plot->GetCityAttributes().GetDistrictType();
            if (type != static_cast<GameCore::DistrictTypes>(-1)) {
                const auto * definition = GameCore::Definitions::GetDistrictDefinitions().At(static_cast<unsigned int>(type));
                if (!definition->IsInternalOnly()) {
                    const auto districtID = plot->GetCityAttributes().GetDistrict().GetID();
                    const auto * districtInstance = playerInstance.GetDistricts().Find(districtID);
                    if (districtInstance->IsComplete() && !districtInstance->IsPillaged()) {
                        subtype = static_cast<int>(type);
                        return Bonus::ADJACENCY_DISTRICT;
                    }
                }
            }
        }
        if (row->IsAdjacentNaturalWonder() && plot->IsNaturalWonder()) {
            return Bonus::ADJACENCY_NATURAL_WONDER;
        }
        if (row->GetFeatureReference()
            && row->GetFeatureReference()->GetCollectionIndex() == static_cast<unsigned int>(plot->GetFeatureType())) {
            subtype = static_cast<int>(plot->GetFeatureType());
            return Bonus::ADJACENCY_FEATURE;
        }
        if (row->GetImprovementReference()
            && row->GetImprovementReference()->GetCollectionIndex() == static_cast<unsigned int>(plot->GetImprovementType())
            && !plot->IsImprovementPillaged()) {
            subtype = static_cast<int>(plot->GetImprovementType());
            return Bonus::ADJACENCY_IMPROVEMENT;
        }
        if (row->GetTerrainReference()
            && row->GetTerrainReference()->GetCollectionIndex() == static_cast<unsigned int>(plot->GetTerrainType())) {
            subtype = static_cast<int>(plot->GetTerrainType());
            return Bonus::ADJACENCY_TERRAIN;
        }
        if (row->GetDistrictReference()
            && row->GetDistrictReference()->GetCollectionIndex() == static_cast<unsigned int>(plot->GetCityAttributes().GetDistrictType())) {
            subtype = static_cast<int>(plot->GetCityAttributes().GetDistrictType());
            const auto & districts = GameCore::Definitions::GetDistrictDefinitions();
            return districts.At(static_cast<unsigned int>(subtype))->IsInternalOnly()
                ? Bonus::ADJACENCY_WONDER : Bonus::ADJACENCY_DISTRICT;
        }
        if (row->IsAdjacentRiver()) {
            const int directionValue = static_cast<int>(direction);
            const int opposite = directionValue > 2 ? directionValue - 3 : directionValue + 3;
            const auto * across = Context::Globals::GetMap()->GetAdjacentPlot(plot->GetX(), plot->GetY(),
                static_cast<GameCore::DirectionTypes>(opposite));
            if (across && across->IsRiverCrossing(Context::Globals::GetMap()->GetDirectionToPlot(
                    across->GetLocation(), plot->GetLocation()))) return Bonus::ADJACENCY_RIVER;
        }
    }

    if (GameCore::Player::Manager::Get().IsValid(player)) {
        auto * city = Context::Globals::GetPlayer(player).GetCities().Find(cityID);
        if (city) {
            auto bonuses = city->GetDynamicAdjacencyBonuses(district, static_cast<GameCore::YieldTypes>(-1));
            for (auto & row : bonuses) {
                if (row.m_eFeatureType == static_cast<GameCore::FeatureTypes>(-1)
                    && row.m_eImprovementType == static_cast<GameCore::ImprovementTypes>(-1)
                    && !row.m_bAdjacentDistrict && row.m_iAppeal < 0 && !row.m_bRiver) {
                    if (plot->GetTerrainType() == row.m_eTerrainType) {
                        subtype = static_cast<int>(plot->GetTerrainType());
                        return Bonus::ADJACENCY_TERRAIN;
                    }
                }
                if (row.m_eTerrainType == static_cast<GameCore::TerrainTypes>(-1)
                    && row.m_eImprovementType == static_cast<GameCore::ImprovementTypes>(-1)
                    && !row.m_bAdjacentDistrict && row.m_iAppeal < 0 && !row.m_bRiver) {
                    if (plot->GetFeatureType() == row.m_eFeatureType) {
                        subtype = static_cast<int>(plot->GetFeatureType());
                        return Bonus::ADJACENCY_FEATURE;
                    }
                }
                if (row.m_eTerrainType == static_cast<GameCore::TerrainTypes>(-1)
                    && row.m_eFeatureType == static_cast<GameCore::FeatureTypes>(-1)
                    && !row.m_bAdjacentDistrict && row.m_iAppeal < 0 && !row.m_bRiver) {
                    if (plot->GetImprovementType() == row.m_eImprovementType) {
                        subtype = static_cast<int>(plot->GetImprovementType());
                        return Bonus::ADJACENCY_IMPROVEMENT;
                    }
                }
                if (row.m_bRiver) {
                    const int directionValue = static_cast<int>(direction);
                    const int opposite = directionValue > 2 ? directionValue - 3 : directionValue + 3;
                    const auto * across = Context::Globals::GetMap()->GetAdjacentPlot(plot->GetX(), plot->GetY(),
                        static_cast<GameCore::DirectionTypes>(opposite));
                    if (across && across->IsRiverCrossing(Context::Globals::GetMap()->GetDirectionToPlot(
                            across->GetLocation(), plot->GetLocation()))) return Bonus::ADJACENCY_RIVER;
                }
                const auto type = plot->GetCityAttributes().GetDistrictType();
                if (plot->GetCityAttributes().GetPlayer() == player) {
                    if (row.m_bAdjacentDistrict && type != static_cast<GameCore::DistrictTypes>(-1)) {
                        const auto * definition = GameCore::Definitions::GetDistrictDefinitions().At(static_cast<unsigned int>(type));
                        if (!definition->IsInternalOnly()) {
                            const auto districtID = plot->GetCityAttributes().GetDistrict().GetID();
                            const auto * districtInstance = playerInstance.GetDistricts().Find(districtID);
                            if (districtInstance->IsComplete()) {
                                subtype = static_cast<int>(type);
                                return Bonus::ADJACENCY_DISTRICT;
                            }
                        }
                    }
                }
            }
        }
    }
    return Bonus::NO_ADJACENCY;
}

// Linux XP2 RVA 0x2a3fc60
GameCore::FixedPoint Yields::GetPlayerBonusYieldFromModifiers(GameCore::ImprovementTypes improvement, const GameCore::Map::Plot::Instance * plot, GameCore::YieldTypes yield) const {
    GameCore::FixedPoint total(0);
    auto * game = Context::Globals::GetGame();
    if (game) {
        auto * effects = game->GetGameEffects();
        if (effects) {
            auto & plotYields = effects->GetPlotYields();
            const auto cityID = plot->GetCityAttributes().GetOwningCity();
            const auto * city = GameCore::City::CManager::GetCity(cityID);
            const unsigned int handle = plotYields.AddPlotYields(plot, city, improvement);
            const auto * data = plotYields.GetPlotYields(handle);
            total += GameCore::FixedPoint(data->GetPlotYield(yield));
            plotYields.RemovePlotYields(handle);
        }
    }
    return total;
}

} // namespace GameCore::Map::Improvement
