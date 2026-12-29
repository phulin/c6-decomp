#include "Reconstruction/inc/GameCore/AI/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_WMDs.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include <algorithm>
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Manager.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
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
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CivKnowledge.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CivArmyKnowledge.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/GrandStrategicUnitProduction.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/GrandStrategicRegions.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/GrandStrategic.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.parts/Military.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/OperationTargetPoint.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/Operation.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/OperationEnemyPlayer.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.parts/RegionEvaluator.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/TargetList.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/TargetsIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/TargetListAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/TradeKnowledge.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/WarKnowledgeOpponent.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.parts/Placement.inl"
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
#include "Reconstruction/src/GameCore/Definition/DefinitionCollectionWithTypeIndexIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.parts/InstanceData.inl"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.parts/InstanceState.inl"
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
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstanceIsPlot.inl"
#include "Reconstruction/src/GameCore/Map/PlotIndex.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstancePlotXY.inl"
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
#include "Civ6/Src/GameCore/Shared/Optional.inl"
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
#include "Reconstruction/src/GameCore/Types/Functions.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Command_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.parts/EmergencyReference.inl"
#include "Reconstruction/src/MSVC2012.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValueLoad.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValueShrinkToFit.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_BlockAllocator.parts/BlockAllocator.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/ArmyKnowledge.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/CityPlanner.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CityTradeInfo.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CivKnowledge.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/GrandStrategic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.parts/Military.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/Operation.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/OperationTarget.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/TargetList.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/Targets.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/TradeKnowledge.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitProduction.parts/UnitProduction.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/VictoryStrategy.parts/VictoryStrategy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/WarKnowledge.auto.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParameters.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributes.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/CasusBelliData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/Diplomacy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.parts/DiplomacyBlackboard.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_WMDs.inl"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ChangedObjects.auto.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.parts/CommonData.auto.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.parts/MapSettings.auto.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.parts/MetaData.auto.inl"
#include "Reconstruction/auto/Platform/Job.inl"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.auto.inl"
#include "Reconstruction/inc/GameCore/AI/Control/Functions.hpp"
#include "CivTech/Libs/Platform/Common/Platform_Time.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Contract.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Contract.auto.inl"
#include "CivTech/Libs/Platform/Common/Platform_Time.inl"

namespace GameCore {

PseudoYieldTypes PSEUDOYIELD_CLEAR_BANDIT_CAMPS;
PseudoYieldTypes PSEUDOYIELD_CITY_BASE;
PseudoYieldTypes PSEUDOYIELD_CITY_DEFENSES;
PseudoYieldTypes PSEUDOYIELD_CITY_DEFENDING_UNITS;
PseudoYieldTypes PSEUDOYIELD_CITY_ORIGINAL_CAPITAL;
PseudoYieldTypes PSEUDOYIELD_CITY_POPULATION;
PseudoYieldTypes PSEUDOYIELD_DIPLOMATIC_FAVOR;
PseudoYieldTypes PSEUDOYIELD_DIPLOMATIC_GRIEVANCE;
PseudoYieldTypes PSEUDOYIELD_DIPLOMATIC_VICTORY_POINT;
PseudoYieldTypes PSEUDOYIELD_GOLDENAGE_POINT;
PseudoYieldTypes PSEUDOYIELD_GOVERNOR;
PseudoYieldTypes PSEUDOYIELD_GPP_GENERAL;
PseudoYieldTypes PSEUDOYIELD_GPP_ADMIRAL;
PseudoYieldTypes PSEUDOYIELD_GPP_ENGINEER;
PseudoYieldTypes PSEUDOYIELD_GPP_MERCHANT;
PseudoYieldTypes PSEUDOYIELD_GPP_PROPHET;
PseudoYieldTypes PSEUDOYIELD_GPP_SCIENTIST;
PseudoYieldTypes PSEUDOYIELD_GPP_WRITER;
PseudoYieldTypes PSEUDOYIELD_GPP_ARTIST;
PseudoYieldTypes PSEUDOYIELD_GPP_MUSICIAN;
PseudoYieldTypes PSEUDOYIELD_HAPPINESS;
PseudoYieldTypes PSEUDOYIELD_INFLUENCE;
PseudoYieldTypes PSEUDOYIELD_IMPROVEMENT;
PseudoYieldTypes PSEUDOYIELD_ENVIRONMENT;
PseudoYieldTypes PSEUDOYIELD_RELIGIOUS_CONVERT_EMPIRE;
PseudoYieldTypes PSEUDOYIELD_UNIT_ARCHAEOLOGIST;
PseudoYieldTypes PSEUDOYIELD_UNIT_COMBAT;
PseudoYieldTypes PSEUDOYIELD_UNIT_NAVAL_COMBAT;
PseudoYieldTypes PSEUDOYIELD_UNIT_AIR_COMBAT;
PseudoYieldTypes PSEUDOYIELD_UNIT_EXPLORER;
PseudoYieldTypes PSEUDOYIELD_UNIT_SETTLER;
PseudoYieldTypes PSEUDOYIELD_UNIT_RELIGIOUS;
PseudoYieldTypes PSEUDOYIELD_UNIT_TRADE;
PseudoYieldTypes PSEUDOYIELD_UNIT_SPY;
PseudoYieldTypes PSEUDOYIELD_DISTRICT;
PseudoYieldTypes PSEUDOYIELD_WONDER;
PseudoYieldTypes PSEUDOYIELD_GREATWORK_SCULPTURE;
PseudoYieldTypes PSEUDOYIELD_GREATWORK_PORTRAIT;
PseudoYieldTypes PSEUDOYIELD_GREATWORK_LANDSCAPE;
PseudoYieldTypes PSEUDOYIELD_GREATWORK_RELIGIOUS;
PseudoYieldTypes PSEUDOYIELD_GREATWORK_ARTIFACT;
PseudoYieldTypes PSEUDOYIELD_GREATWORK_WRITING;
PseudoYieldTypes PSEUDOYIELD_GREATWORK_MUSIC;
PseudoYieldTypes PSEUDOYIELD_GREATWORK_RELIC;
PseudoYieldTypes PSEUDOYIELD_DIPLOMATIC_BONUS;
PseudoYieldTypes PSEUDOYIELD_NUCLEAR_WEAPON;
PseudoYieldTypes PSEUDOYIELD_RESOURCE_LUXURY;
PseudoYieldTypes PSEUDOYIELD_CIVIC;
PseudoYieldTypes PSEUDOYIELD_SPACE_RACE;
PseudoYieldTypes PSEUDOYIELD_STANDING_ARMY_NUMBER;
PseudoYieldTypes PSEUDOYIELD_STANDING_ARMY_VALUE;
PseudoYieldTypes PSEUDOYIELD_TECHNOLOGY;
PseudoYieldTypes PSEUDOYIELD_TOURISM;
UnitTypes UNIT_BUILDER;

} // namespace GameCore

namespace GameCore::AI {

AiEvent AI_EVENT_GAIN_TECH;
AiEvent AI_EVENT_GAIN_CIVIC;
AiEvent AI_EVENT_UNIT_CAPTURED;
AiEvent AI_EVENT_DESIRE_SETTLE;
AiEvent AI_EVENT_MANAGE_GREAT_PERSON;
AiEvent AI_EVENT_MANAGE_SPY;
AiEvent AI_EVENT_MANAGE_ARCHAEOLOGIST;
AiEvent AI_EVENT_NEEDS_RAILROAD;
AiEvent AI_EVENT_RELIGIOUS_CITY_CONVERTED;
AiEvent AI_EVENT_FOUNDED_RELIGION;
CitySiteConditions NEAREST_ENEMY_CITY;
CitySiteConditions NEAREST_FRIENDLY_CITY;
CitySiteConditions NEW_RESOURCES;
CitySiteConditions YIELD_INNER;
CitySiteConditions YIELD_TOTAL;
CitySiteConditions COAST;
CitySiteConditions FRESH_WATER;
CitySiteConditions SPECIFIC_RESOURCE;
CitySiteConditions SPECIFIC_FEATURE;
CitySiteConditions RESOURCE_CLASS;
CitySiteConditions FOREIGN_CONTINENT;
CitySiteConditions CULTURAL_PRESSURE;
CitySettlementPreferences SETTLEMENT_MIN_VALUE_NEEDED;
CitySettlementPreferences SETTLEMENT_ADDITIONAL_VALUE_PER_CITY;
CitySettlementPreferences SETTLEMENT_DECAY_TURNS;
CitySettlementPreferences SETTLEMENT_DECAY_AMOUNT;
CitySettlementPreferences SETTLEMENT_CITY_MINIMUM_VALUE;
CitySettlementPreferences SETTLEMENT_CITY_VALUE_MULTIPLIER;
MoveType MOVE_FIRST_TURN_SETTLER;
MoveType MOVE_TO_SAFETY;
MoveType MOVE_EXPLORE;
MoveType MOVE_END_TURN;
MoveType MOVE_ATTACK_HIGH_PRIORITY;
MoveType MOVE_ATTACK_MEDIUM_PRIORITY;
MoveType MOVE_ATTACK_LOW_PRIORITY;
MoveType MOVE_ATTACK_CIVILIANS;
MoveType MOVE_ATTACK_ENEMY_DISTRICT;
MoveType MOVE_ATTACK_LEADER_FORMATION;
MoveType MOVE_ATTACK_SUPPORT_FORMATION;
MoveType MOVE_BUILDER_OUTSIDE_RING;
MoveType MOVE_DEFEND_CAMP;
MoveType MOVE_ATTACK_CAMP;
MoveType MOVE_HEAL;
MoveType MOVE_MAKE_MILITARY_FORMATION;
MoveType MOVE_CHASE_TARGET;
MoveType MOVE_WANDER;
MoveType MOVE_PILLAGE_IMPROVEMENT;
MoveType MOVE_PILLAGE_DISTRICT;
MoveType MOVE_PLUNDER_TRADER;
MoveType MOVE_GATHER_GOODY_HUT;
MoveType MOVE_GREAT_PERSON;
MoveType MOVE_PROMOTE_UNIT;
MoveType MOVE_ROCKBAND;
MoveType MOVE_MISSIONARIES;
MoveType MOVE_WANDER_NEAR_CAMP;
MoveType MOVE_RELIGIOUS_COMBAT;
MoveType MOVE_RELIGIOUS_HEAL;
MoveType MOVE_WANDER_NEAR_CITY;
MoveType MOVE_COASTAL_RAID;
MoveType MOVE_FOUND_NATIONAL_PARK;
MoveType MOVE_AIR_DEPLOY;
MoveType MOVE_AIR_ASSAULT;
MoveType MOVE_AIR_REBASE;
MoveType MOVE_BARBARIAN_RAMPAGE;
MoveType MOVE_ZOMBIE_HORDE;
AiScoutUseType DEFAULT_LAND_SCOUTS;
AiScoutUseType DEFAULT_NAVAL_SCOUTS;
AiScoutUseType LAND_SCOUTS_PER_PRIMARY_REGION;
AiScoutUseType LAND_SCOUTS_PER_SECONDARY_REGION;
AiScoutUseType NAVAL_SCOUTS_FOR_WORLD_EXPLORATION;
AiTargetType TARGET_MY_CITY;
AiTargetType TARGET_ENEMY_COMBAT_DISTRICT;
AiTargetType TARGET_ENEMY_PASSIVE_DISTRICT;
AiTargetType TARGET_NEUTRAL_CITY;
AiTargetType TARGET_BARBARIAN_CAMP;
AiTargetType TARGET_NEUTRAL_CIVILIAN;
AiTargetType TARGET_RELIGIOUS_UNIT;
AiTargetType TARGET_TRADER;
AiTargetType TARGET_CIVILIAN;
AiTargetType TARGET_LOW_PRIORITY_UNIT;
AiTargetType TARGET_MEDIUM_PRIORITY_UNIT;
AiTargetType TARGET_HIGH_PRIORITY_UNIT;
AiTargetType TARGET_ENEMY_IMPROVEMENT;
AiTargetType TARGET_SETTLE_LOCATION;
AiTargetType TARGET_GOODY_HUT;
AiTargetType TARGET_ALLY_SUPPORT;
AiTargetType TARGET_AIR_UNIT;
AiTargetType TARGET_NAVAL_SUPERIORITY;
AiTargetType TARGET_SCRIPT_SUPPLIED;
AiTargetType TARGET_DISASTER_CAPABLE;
GameCore::RouteTypes ROUTE_RAILROAD;

// Linux XP2 RVA 0x1fc84a0
void InitializeIndices() {
    const auto resolve = [](auto& index, const char* name) {
        using T = std::remove_reference_t<decltype(index)>;
        index = Types::GetIndex(static_cast<T>(Utilities::MakeHash(name)));
    };

    PSEUDOYIELD_CLEAR_BANDIT_CAMPS = Types::GetIndex(static_cast<decltype(PSEUDOYIELD_CLEAR_BANDIT_CAMPS)>(Utilities::MakeHash("PSEUDOYIELD_CLEAR_BANDIT_CAMPS")));
    PSEUDOYIELD_CITY_BASE = Types::GetIndex(static_cast<decltype(PSEUDOYIELD_CITY_BASE)>(Utilities::MakeHash("PSEUDOYIELD_CITY_BASE")));
    PSEUDOYIELD_CITY_DEFENSES = Types::GetIndex(static_cast<decltype(PSEUDOYIELD_CITY_DEFENSES)>(Utilities::MakeHash("PSEUDOYIELD_CITY_DEFENSES")));
    PSEUDOYIELD_CITY_DEFENDING_UNITS = Types::GetIndex(static_cast<decltype(PSEUDOYIELD_CITY_DEFENDING_UNITS)>(Utilities::MakeHash("PSEUDOYIELD_CITY_DEFENDING_UNITS")));
    PSEUDOYIELD_CITY_ORIGINAL_CAPITAL = Types::GetIndex(static_cast<decltype(PSEUDOYIELD_CITY_ORIGINAL_CAPITAL)>(Utilities::MakeHash("PSEUDOYIELD_CITY_ORIGINAL_CAPITAL")));
    PSEUDOYIELD_CITY_POPULATION = Types::GetIndex(static_cast<decltype(PSEUDOYIELD_CITY_POPULATION)>(Utilities::MakeHash("PSEUDOYIELD_CITY_POPULATION")));
    PSEUDOYIELD_DIPLOMATIC_FAVOR = Types::GetIndex(static_cast<decltype(PSEUDOYIELD_DIPLOMATIC_FAVOR)>(Utilities::MakeHash("PSEUDOYIELD_DIPLOMATIC_FAVOR")));
    PSEUDOYIELD_DIPLOMATIC_GRIEVANCE = Types::GetIndex(static_cast<decltype(PSEUDOYIELD_DIPLOMATIC_GRIEVANCE)>(Utilities::MakeHash("PSEUDOYIELD_DIPLOMATIC_GRIEVANCE")));
    PSEUDOYIELD_DIPLOMATIC_VICTORY_POINT = Types::GetIndex(static_cast<decltype(PSEUDOYIELD_DIPLOMATIC_VICTORY_POINT)>(Utilities::MakeHash("PSEUDOYIELD_DIPLOMATIC_VICTORY_POINT")));
    PSEUDOYIELD_GOLDENAGE_POINT = Types::GetIndex(static_cast<decltype(PSEUDOYIELD_GOLDENAGE_POINT)>(Utilities::MakeHash("PSEUDOYIELD_GOLDENAGE_POINT")));
    PSEUDOYIELD_GOVERNOR = Types::GetIndex(static_cast<decltype(PSEUDOYIELD_GOVERNOR)>(Utilities::MakeHash("PSEUDOYIELD_GOVERNOR")));
    PSEUDOYIELD_GPP_GENERAL = Types::GetIndex(static_cast<decltype(PSEUDOYIELD_GPP_GENERAL)>(Utilities::MakeHash("PSEUDOYIELD_GPP_GENERAL")));
    PSEUDOYIELD_GPP_ADMIRAL = Types::GetIndex(static_cast<decltype(PSEUDOYIELD_GPP_ADMIRAL)>(Utilities::MakeHash("PSEUDOYIELD_GPP_ADMIRAL")));
    PSEUDOYIELD_GPP_ENGINEER = Types::GetIndex(static_cast<decltype(PSEUDOYIELD_GPP_ENGINEER)>(Utilities::MakeHash("PSEUDOYIELD_GPP_ENGINEER")));
    PSEUDOYIELD_GPP_MERCHANT = Types::GetIndex(static_cast<decltype(PSEUDOYIELD_GPP_MERCHANT)>(Utilities::MakeHash("PSEUDOYIELD_GPP_MERCHANT")));
    PSEUDOYIELD_GPP_PROPHET = Types::GetIndex(static_cast<decltype(PSEUDOYIELD_GPP_PROPHET)>(Utilities::MakeHash("PSEUDOYIELD_GPP_PROPHET")));
    PSEUDOYIELD_GPP_SCIENTIST = Types::GetIndex(static_cast<decltype(PSEUDOYIELD_GPP_SCIENTIST)>(Utilities::MakeHash("PSEUDOYIELD_GPP_SCIENTIST")));
    PSEUDOYIELD_GPP_WRITER = Types::GetIndex(static_cast<decltype(PSEUDOYIELD_GPP_WRITER)>(Utilities::MakeHash("PSEUDOYIELD_GPP_WRITER")));
    PSEUDOYIELD_GPP_ARTIST = Types::GetIndex(static_cast<decltype(PSEUDOYIELD_GPP_ARTIST)>(Utilities::MakeHash("PSEUDOYIELD_GPP_ARTIST")));
    PSEUDOYIELD_GPP_MUSICIAN = Types::GetIndex(static_cast<decltype(PSEUDOYIELD_GPP_MUSICIAN)>(Utilities::MakeHash("PSEUDOYIELD_GPP_MUSICIAN")));
    PSEUDOYIELD_HAPPINESS = Types::GetIndex(static_cast<decltype(PSEUDOYIELD_HAPPINESS)>(Utilities::MakeHash("PSEUDOYIELD_HAPPINESS")));
    PSEUDOYIELD_INFLUENCE = Types::GetIndex(static_cast<decltype(PSEUDOYIELD_INFLUENCE)>(Utilities::MakeHash("PSEUDOYIELD_INFLUENCE")));
    PSEUDOYIELD_IMPROVEMENT = Types::GetIndex(static_cast<decltype(PSEUDOYIELD_IMPROVEMENT)>(Utilities::MakeHash("PSEUDOYIELD_IMPROVEMENT")));
    PSEUDOYIELD_ENVIRONMENT = Types::GetIndex(static_cast<decltype(PSEUDOYIELD_ENVIRONMENT)>(Utilities::MakeHash("PSEUDOYIELD_ENVIRONMENT")));
    PSEUDOYIELD_RELIGIOUS_CONVERT_EMPIRE = Types::GetIndex(static_cast<decltype(PSEUDOYIELD_RELIGIOUS_CONVERT_EMPIRE)>(Utilities::MakeHash("PSEUDOYIELD_RELIGIOUS_CONVERT_EMPIRE")));
    PSEUDOYIELD_UNIT_ARCHAEOLOGIST = Types::GetIndex(static_cast<decltype(PSEUDOYIELD_UNIT_ARCHAEOLOGIST)>(Utilities::MakeHash("PSEUDOYIELD_UNIT_ARCHAEOLOGIST")));
    PSEUDOYIELD_UNIT_COMBAT = Types::GetIndex(static_cast<decltype(PSEUDOYIELD_UNIT_COMBAT)>(Utilities::MakeHash("PSEUDOYIELD_UNIT_COMBAT")));
    PSEUDOYIELD_UNIT_NAVAL_COMBAT = Types::GetIndex(static_cast<decltype(PSEUDOYIELD_UNIT_NAVAL_COMBAT)>(Utilities::MakeHash("PSEUDOYIELD_UNIT_NAVAL_COMBAT")));
    PSEUDOYIELD_UNIT_AIR_COMBAT = Types::GetIndex(static_cast<decltype(PSEUDOYIELD_UNIT_AIR_COMBAT)>(Utilities::MakeHash("PSEUDOYIELD_UNIT_AIR_COMBAT")));
    PSEUDOYIELD_UNIT_EXPLORER = Types::GetIndex(static_cast<decltype(PSEUDOYIELD_UNIT_EXPLORER)>(Utilities::MakeHash("PSEUDOYIELD_UNIT_EXPLORER")));
    PSEUDOYIELD_UNIT_SETTLER = Types::GetIndex(static_cast<decltype(PSEUDOYIELD_UNIT_SETTLER)>(Utilities::MakeHash("PSEUDOYIELD_UNIT_SETTLER")));
    PSEUDOYIELD_UNIT_RELIGIOUS = Types::GetIndex(static_cast<decltype(PSEUDOYIELD_UNIT_RELIGIOUS)>(Utilities::MakeHash("PSEUDOYIELD_UNIT_RELIGIOUS")));
    PSEUDOYIELD_UNIT_TRADE = Types::GetIndex(static_cast<decltype(PSEUDOYIELD_UNIT_TRADE)>(Utilities::MakeHash("PSEUDOYIELD_UNIT_TRADE")));
    PSEUDOYIELD_UNIT_SPY = Types::GetIndex(static_cast<decltype(PSEUDOYIELD_UNIT_SPY)>(Utilities::MakeHash("PSEUDOYIELD_UNIT_SPY")));
    PSEUDOYIELD_DISTRICT = Types::GetIndex(static_cast<decltype(PSEUDOYIELD_DISTRICT)>(Utilities::MakeHash("PSEUDOYIELD_DISTRICT")));
    PSEUDOYIELD_WONDER = Types::GetIndex(static_cast<decltype(PSEUDOYIELD_WONDER)>(Utilities::MakeHash("PSEUDOYIELD_WONDER")));
    PSEUDOYIELD_GREATWORK_SCULPTURE = Types::GetIndex(static_cast<decltype(PSEUDOYIELD_GREATWORK_SCULPTURE)>(Utilities::MakeHash("PSEUDOYIELD_GREATWORK_SCULPTURE")));
    PSEUDOYIELD_GREATWORK_PORTRAIT = Types::GetIndex(static_cast<decltype(PSEUDOYIELD_GREATWORK_PORTRAIT)>(Utilities::MakeHash("PSEUDOYIELD_GREATWORK_PORTRAIT")));
    PSEUDOYIELD_GREATWORK_LANDSCAPE = Types::GetIndex(static_cast<decltype(PSEUDOYIELD_GREATWORK_LANDSCAPE)>(Utilities::MakeHash("PSEUDOYIELD_GREATWORK_LANDSCAPE")));
    PSEUDOYIELD_GREATWORK_RELIGIOUS = Types::GetIndex(static_cast<decltype(PSEUDOYIELD_GREATWORK_RELIGIOUS)>(Utilities::MakeHash("PSEUDOYIELD_GREATWORK_RELIGIOUS")));
    PSEUDOYIELD_GREATWORK_ARTIFACT = Types::GetIndex(static_cast<decltype(PSEUDOYIELD_GREATWORK_ARTIFACT)>(Utilities::MakeHash("PSEUDOYIELD_GREATWORK_ARTIFACT")));
    PSEUDOYIELD_GREATWORK_WRITING = Types::GetIndex(static_cast<decltype(PSEUDOYIELD_GREATWORK_WRITING)>(Utilities::MakeHash("PSEUDOYIELD_GREATWORK_WRITING")));
    PSEUDOYIELD_GREATWORK_MUSIC = Types::GetIndex(static_cast<decltype(PSEUDOYIELD_GREATWORK_MUSIC)>(Utilities::MakeHash("PSEUDOYIELD_GREATWORK_MUSIC")));
    PSEUDOYIELD_GREATWORK_RELIC = Types::GetIndex(static_cast<decltype(PSEUDOYIELD_GREATWORK_RELIC)>(Utilities::MakeHash("PSEUDOYIELD_GREATWORK_RELIC")));
    PSEUDOYIELD_DIPLOMATIC_BONUS = Types::GetIndex(static_cast<decltype(PSEUDOYIELD_DIPLOMATIC_BONUS)>(Utilities::MakeHash("PSEUDOYIELD_DIPLOMATIC_BONUS")));
    PSEUDOYIELD_NUCLEAR_WEAPON = Types::GetIndex(static_cast<decltype(PSEUDOYIELD_NUCLEAR_WEAPON)>(Utilities::MakeHash("PSEUDOYIELD_NUCLEAR_WEAPON")));
    PSEUDOYIELD_RESOURCE_LUXURY = Types::GetIndex(static_cast<decltype(PSEUDOYIELD_RESOURCE_LUXURY)>(Utilities::MakeHash("PSEUDOYIELD_RESOURCE_LUXURY")));
    PSEUDOYIELD_CIVIC = Types::GetIndex(static_cast<decltype(PSEUDOYIELD_CIVIC)>(Utilities::MakeHash("PSEUDOYIELD_CIVIC")));
    PSEUDOYIELD_SPACE_RACE = Types::GetIndex(static_cast<decltype(PSEUDOYIELD_SPACE_RACE)>(Utilities::MakeHash("PSEUDOYIELD_SPACE_RACE")));
    PSEUDOYIELD_STANDING_ARMY_NUMBER = Types::GetIndex(static_cast<decltype(PSEUDOYIELD_STANDING_ARMY_NUMBER)>(Utilities::MakeHash("PSEUDOYIELD_STANDING_ARMY_NUMBER")));
    PSEUDOYIELD_STANDING_ARMY_VALUE = Types::GetIndex(static_cast<decltype(PSEUDOYIELD_STANDING_ARMY_VALUE)>(Utilities::MakeHash("PSEUDOYIELD_STANDING_ARMY_VALUE")));
    PSEUDOYIELD_TECHNOLOGY = Types::GetIndex(static_cast<decltype(PSEUDOYIELD_TECHNOLOGY)>(Utilities::MakeHash("PSEUDOYIELD_TECHNOLOGY")));
    PSEUDOYIELD_TOURISM = Types::GetIndex(static_cast<decltype(PSEUDOYIELD_TOURISM)>(Utilities::MakeHash("PSEUDOYIELD_TOURISM")));

    UNIT_BUILDER = Types::GetIndex(static_cast<decltype(UNIT_BUILDER)>(Utilities::MakeHash("UNIT_BUILDER")));

    AI_EVENT_GAIN_TECH = Types::GetIndex(static_cast<decltype(AI_EVENT_GAIN_TECH)>(Utilities::MakeHash("AI_EVENT_GAIN_TECH")));
    AI_EVENT_GAIN_CIVIC = Types::GetIndex(static_cast<decltype(AI_EVENT_GAIN_CIVIC)>(Utilities::MakeHash("AI_EVENT_GAIN_civic")));
    AI_EVENT_UNIT_CAPTURED = Types::GetIndex(static_cast<decltype(AI_EVENT_UNIT_CAPTURED)>(Utilities::MakeHash("AI_EVENT_UNIT_CAPTURED")));
    AI_EVENT_DESIRE_SETTLE = Types::GetIndex(static_cast<decltype(AI_EVENT_DESIRE_SETTLE)>(Utilities::MakeHash("AI_EVENT_DESIRE_SETTLE")));
    AI_EVENT_MANAGE_GREAT_PERSON = Types::GetIndex(static_cast<decltype(AI_EVENT_MANAGE_GREAT_PERSON)>(Utilities::MakeHash("AI_EVENT_GREAT_PERSON_GAINED")));
    AI_EVENT_MANAGE_SPY = Types::GetIndex(static_cast<decltype(AI_EVENT_MANAGE_SPY)>(Utilities::MakeHash("AI_EVENT_MANAGE_SPY")));
    AI_EVENT_MANAGE_ARCHAEOLOGIST = Types::GetIndex(static_cast<decltype(AI_EVENT_MANAGE_ARCHAEOLOGIST)>(Utilities::MakeHash("AI_EVENT_MANAGE_ARCHAEOLOGIST")));
    AI_EVENT_NEEDS_RAILROAD = Types::GetIndex(static_cast<decltype(AI_EVENT_NEEDS_RAILROAD)>(Utilities::MakeHash("AI_EVENT_NEEDS_RAILROAD")));
    AI_EVENT_RELIGIOUS_CITY_CONVERTED = Types::GetIndex(static_cast<decltype(AI_EVENT_RELIGIOUS_CITY_CONVERTED)>(Utilities::MakeHash("AI_EVENT_RELIGIOUS_CITY_CONVERTED")));
    AI_EVENT_FOUNDED_RELIGION = Types::GetIndex(static_cast<decltype(AI_EVENT_FOUNDED_RELIGION)>(Utilities::MakeHash("AI_EVENT_FOUNDED_RELIGION")));

    NEAREST_ENEMY_CITY = Types::GetIndex(static_cast<decltype(NEAREST_ENEMY_CITY)>(Utilities::MakeHash("Nearest Enemy City")));
    NEAREST_FRIENDLY_CITY = Types::GetIndex(static_cast<decltype(NEAREST_FRIENDLY_CITY)>(Utilities::MakeHash("Nearest Friendly City")));
    NEW_RESOURCES = Types::GetIndex(static_cast<decltype(NEW_RESOURCES)>(Utilities::MakeHash("New Resources")));
    YIELD_INNER = Types::GetIndex(static_cast<decltype(YIELD_INNER)>(Utilities::MakeHash("Inner Ring Yield")));
    YIELD_TOTAL = Types::GetIndex(static_cast<decltype(YIELD_TOTAL)>(Utilities::MakeHash("Total Yield")));
    COAST = Types::GetIndex(static_cast<decltype(COAST)>(Utilities::MakeHash("Coastal")));
    FRESH_WATER = Types::GetIndex(static_cast<decltype(FRESH_WATER)>(Utilities::MakeHash("Fresh Water")));
    SPECIFIC_RESOURCE = Types::GetIndex(static_cast<decltype(SPECIFIC_RESOURCE)>(Utilities::MakeHash("Specific Resource")));
    SPECIFIC_FEATURE = Types::GetIndex(static_cast<decltype(SPECIFIC_FEATURE)>(Utilities::MakeHash("Specific Feature")));
    RESOURCE_CLASS = Types::GetIndex(static_cast<decltype(RESOURCE_CLASS)>(Utilities::MakeHash("Resource Class")));
    FOREIGN_CONTINENT = Types::GetIndex(static_cast<decltype(FOREIGN_CONTINENT)>(Utilities::MakeHash("Foreign Continent")));
    CULTURAL_PRESSURE = Types::GetIndex(static_cast<decltype(CULTURAL_PRESSURE)>(Utilities::MakeHash("Cultural Pressure")));

    SETTLEMENT_MIN_VALUE_NEEDED = Types::GetIndex(static_cast<decltype(SETTLEMENT_MIN_VALUE_NEEDED)>(Utilities::MakeHash("SETTLEMENT_MIN_VALUE_NEEDED")));
    SETTLEMENT_ADDITIONAL_VALUE_PER_CITY = Types::GetIndex(static_cast<decltype(SETTLEMENT_ADDITIONAL_VALUE_PER_CITY)>(Utilities::MakeHash("SETTLEMENT_ADDITIONAL_VALUE_PER_CITY")));
    SETTLEMENT_DECAY_TURNS = Types::GetIndex(static_cast<decltype(SETTLEMENT_DECAY_TURNS)>(Utilities::MakeHash("SETTLEMENT_DECAY_TURNS")));
    SETTLEMENT_DECAY_AMOUNT = Types::GetIndex(static_cast<decltype(SETTLEMENT_DECAY_AMOUNT)>(Utilities::MakeHash("SETTLEMENT_DECAY_AMOUNT")));
    SETTLEMENT_CITY_MINIMUM_VALUE = Types::GetIndex(static_cast<decltype(SETTLEMENT_CITY_MINIMUM_VALUE)>(Utilities::MakeHash("SETTLEMENT_CITY_MINIMUM_VALUE")));
    SETTLEMENT_CITY_VALUE_MULTIPLIER = Types::GetIndex(static_cast<decltype(SETTLEMENT_CITY_VALUE_MULTIPLIER)>(Utilities::MakeHash("SETTLEMENT_CITY_VALUE_MULTIPLIER")));

    MOVE_FIRST_TURN_SETTLER = Types::GetIndex(static_cast<decltype(MOVE_FIRST_TURN_SETTLER)>(Utilities::MakeHash("First Turn Settler")));
    MOVE_TO_SAFETY = Types::GetIndex(static_cast<decltype(MOVE_TO_SAFETY)>(Utilities::MakeHash("Move to Safety")));
    MOVE_EXPLORE = Types::GetIndex(static_cast<decltype(MOVE_EXPLORE)>(Utilities::MakeHash("Explore Land")));
    MOVE_END_TURN = Types::GetIndex(static_cast<decltype(MOVE_END_TURN)>(Utilities::MakeHash("End Turn")));
    MOVE_ATTACK_HIGH_PRIORITY = Types::GetIndex(static_cast<decltype(MOVE_ATTACK_HIGH_PRIORITY)>(Utilities::MakeHash("Attack High Priority")));
    MOVE_ATTACK_MEDIUM_PRIORITY = Types::GetIndex(static_cast<decltype(MOVE_ATTACK_MEDIUM_PRIORITY)>(Utilities::MakeHash("Attack Medium Priority")));
    MOVE_ATTACK_LOW_PRIORITY = Types::GetIndex(static_cast<decltype(MOVE_ATTACK_LOW_PRIORITY)>(Utilities::MakeHash("Attack Low Priority")));
    MOVE_ATTACK_CIVILIANS = Types::GetIndex(static_cast<decltype(MOVE_ATTACK_CIVILIANS)>(Utilities::MakeHash("Attack Civilians")));
    MOVE_ATTACK_ENEMY_DISTRICT = Types::GetIndex(static_cast<decltype(MOVE_ATTACK_ENEMY_DISTRICT)>(Utilities::MakeHash("Attack District")));
    MOVE_ATTACK_LEADER_FORMATION = Types::GetIndex(static_cast<decltype(MOVE_ATTACK_LEADER_FORMATION)>(Utilities::MakeHash("Leader Formation")));
    MOVE_ATTACK_SUPPORT_FORMATION = Types::GetIndex(static_cast<decltype(MOVE_ATTACK_SUPPORT_FORMATION)>(Utilities::MakeHash("Support Formation")));
    MOVE_BUILDER_OUTSIDE_RING = Types::GetIndex(static_cast<decltype(MOVE_BUILDER_OUTSIDE_RING)>(Utilities::MakeHash("Builder Outside Ring")));
    MOVE_DEFEND_CAMP = Types::GetIndex(static_cast<decltype(MOVE_DEFEND_CAMP)>(Utilities::MakeHash("Defend Camps")));
    MOVE_ATTACK_CAMP = Types::GetIndex(static_cast<decltype(MOVE_ATTACK_CAMP)>(Utilities::MakeHash("Attack Camps")));
    MOVE_HEAL = Types::GetIndex(static_cast<decltype(MOVE_HEAL)>(Utilities::MakeHash("Heal")));
    MOVE_MAKE_MILITARY_FORMATION = Types::GetIndex(static_cast<decltype(MOVE_MAKE_MILITARY_FORMATION)>(Utilities::MakeHash("Make Military Formation")));
    MOVE_CHASE_TARGET = Types::GetIndex(static_cast<decltype(MOVE_CHASE_TARGET)>(Utilities::MakeHash("Chase Target")));
    MOVE_WANDER = Types::GetIndex(static_cast<decltype(MOVE_WANDER)>(Utilities::MakeHash("Wander")));
    MOVE_PILLAGE_IMPROVEMENT = Types::GetIndex(static_cast<decltype(MOVE_PILLAGE_IMPROVEMENT)>(Utilities::MakeHash("Pillage Improvement")));
    MOVE_PILLAGE_DISTRICT = Types::GetIndex(static_cast<decltype(MOVE_PILLAGE_DISTRICT)>(Utilities::MakeHash("Pillage District")));
    MOVE_PLUNDER_TRADER = Types::GetIndex(static_cast<decltype(MOVE_PLUNDER_TRADER)>(Utilities::MakeHash("Plunder Trader")));
    MOVE_GATHER_GOODY_HUT = Types::GetIndex(static_cast<decltype(MOVE_GATHER_GOODY_HUT)>(Utilities::MakeHash("Gather Goody Hut")));
    MOVE_GREAT_PERSON = Types::GetIndex(static_cast<decltype(MOVE_GREAT_PERSON)>(Utilities::MakeHash("Great Person Move")));
    MOVE_PROMOTE_UNIT = Types::GetIndex(static_cast<decltype(MOVE_PROMOTE_UNIT)>(Utilities::MakeHash("Promotion")));
    MOVE_ROCKBAND = Types::GetIndex(static_cast<decltype(MOVE_ROCKBAND)>(Utilities::MakeHash("Rock Band Move")));
    MOVE_MISSIONARIES = Types::GetIndex(static_cast<decltype(MOVE_MISSIONARIES)>(Utilities::MakeHash("Missionary Move")));
    MOVE_WANDER_NEAR_CAMP = Types::GetIndex(static_cast<decltype(MOVE_WANDER_NEAR_CAMP)>(Utilities::MakeHash("Wander Near Camp")));
    MOVE_RELIGIOUS_COMBAT = Types::GetIndex(static_cast<decltype(MOVE_RELIGIOUS_COMBAT)>(Utilities::MakeHash("Religious Combat")));
    MOVE_RELIGIOUS_HEAL = Types::GetIndex(static_cast<decltype(MOVE_RELIGIOUS_HEAL)>(Utilities::MakeHash("Charge Heal")));
    MOVE_WANDER_NEAR_CITY = Types::GetIndex(static_cast<decltype(MOVE_WANDER_NEAR_CITY)>(Utilities::MakeHash("Wander Near City")));
    MOVE_COASTAL_RAID = Types::GetIndex(static_cast<decltype(MOVE_COASTAL_RAID)>(Utilities::MakeHash("Coastal Raid")));
    MOVE_FOUND_NATIONAL_PARK = Types::GetIndex(static_cast<decltype(MOVE_FOUND_NATIONAL_PARK)>(Utilities::MakeHash("Found Park")));
    MOVE_AIR_DEPLOY = Types::GetIndex(static_cast<decltype(MOVE_AIR_DEPLOY)>(Utilities::MakeHash("Air Deploy")));
    MOVE_AIR_ASSAULT = Types::GetIndex(static_cast<decltype(MOVE_AIR_ASSAULT)>(Utilities::MakeHash("Air Assault")));
    MOVE_AIR_REBASE = Types::GetIndex(static_cast<decltype(MOVE_AIR_REBASE)>(Utilities::MakeHash("Air Rebase")));
    MOVE_BARBARIAN_RAMPAGE = Types::GetIndex(static_cast<decltype(MOVE_BARBARIAN_RAMPAGE)>(Utilities::MakeHash("Barbarian Rampage")));
    MOVE_ZOMBIE_HORDE = Types::GetIndex(static_cast<decltype(MOVE_ZOMBIE_HORDE)>(Utilities::MakeHash("Zombie Horde Attack")));

    DEFAULT_LAND_SCOUTS = Types::GetIndex(static_cast<decltype(DEFAULT_LAND_SCOUTS)>(Utilities::MakeHash("DEFAULT_LAND_SCOUTS")));
    DEFAULT_NAVAL_SCOUTS = Types::GetIndex(static_cast<decltype(DEFAULT_NAVAL_SCOUTS)>(Utilities::MakeHash("DEFAULT_NAVAL_SCOUTS")));
    LAND_SCOUTS_PER_PRIMARY_REGION = Types::GetIndex(static_cast<decltype(LAND_SCOUTS_PER_PRIMARY_REGION)>(Utilities::MakeHash("LAND_SCOUTS_PER_PRIMARY_REGION")));
    LAND_SCOUTS_PER_SECONDARY_REGION = Types::GetIndex(static_cast<decltype(LAND_SCOUTS_PER_SECONDARY_REGION)>(Utilities::MakeHash("LAND_SCOUTS_PER_SECONDARY_REGION")));
    NAVAL_SCOUTS_FOR_WORLD_EXPLORATION = Types::GetIndex(static_cast<decltype(NAVAL_SCOUTS_FOR_WORLD_EXPLORATION)>(Utilities::MakeHash("NAVAL_SCOUTS_FOR_WORLD_EXPLORATION")));

    TARGET_MY_CITY = Types::GetIndex(static_cast<decltype(TARGET_MY_CITY)>(Utilities::MakeHash("TARGET_FRIENDLY_CITY")));
    TARGET_ENEMY_COMBAT_DISTRICT = Types::GetIndex(static_cast<decltype(TARGET_ENEMY_COMBAT_DISTRICT)>(Utilities::MakeHash("TARGET_ENEMY_COMBAT_DISTRICT")));
    TARGET_ENEMY_PASSIVE_DISTRICT = Types::GetIndex(static_cast<decltype(TARGET_ENEMY_PASSIVE_DISTRICT)>(Utilities::MakeHash("TARGET_ENEMY_PASSIVE_DISTRICT")));
    TARGET_NEUTRAL_CITY = Types::GetIndex(static_cast<decltype(TARGET_NEUTRAL_CITY)>(Utilities::MakeHash("TARGET_NEUTRAL_CITY")));
    TARGET_BARBARIAN_CAMP = Types::GetIndex(static_cast<decltype(TARGET_BARBARIAN_CAMP)>(Utilities::MakeHash("TARGET_BARBARIAN_CAMP")));
    TARGET_NEUTRAL_CIVILIAN = Types::GetIndex(static_cast<decltype(TARGET_NEUTRAL_CIVILIAN)>(Utilities::MakeHash("TARGET_NEUTRAL_CIVILIAN_UNIT")));
    TARGET_RELIGIOUS_UNIT = Types::GetIndex(static_cast<decltype(TARGET_RELIGIOUS_UNIT)>(Utilities::MakeHash("TARGET_RELIGIOUS_CIVILIAN")));
    TARGET_TRADER = Types::GetIndex(static_cast<decltype(TARGET_TRADER)>(Utilities::MakeHash("TARGET_TRADER")));
    TARGET_CIVILIAN = Types::GetIndex(static_cast<decltype(TARGET_CIVILIAN)>(Utilities::MakeHash("TARGET_CIVILIAN_UNIT")));
    TARGET_LOW_PRIORITY_UNIT = Types::GetIndex(static_cast<decltype(TARGET_LOW_PRIORITY_UNIT)>(Utilities::MakeHash("TARGET_LOW_PRIORITY_UNIT")));
    TARGET_MEDIUM_PRIORITY_UNIT = Types::GetIndex(static_cast<decltype(TARGET_MEDIUM_PRIORITY_UNIT)>(Utilities::MakeHash("TARGET_MEDIUM_PRIORITY_UNIT")));
    TARGET_HIGH_PRIORITY_UNIT = Types::GetIndex(static_cast<decltype(TARGET_HIGH_PRIORITY_UNIT)>(Utilities::MakeHash("TARGET_HIGH_PRIORITY_UNIT")));
    TARGET_ENEMY_IMPROVEMENT = Types::GetIndex(static_cast<decltype(TARGET_ENEMY_IMPROVEMENT)>(Utilities::MakeHash("TARGET_ENEMY_IMPROVEMENT")));
    TARGET_SETTLE_LOCATION = Types::GetIndex(static_cast<decltype(TARGET_SETTLE_LOCATION)>(Utilities::MakeHash("TARGET_SETTLE_LOCATION")));
    TARGET_GOODY_HUT = Types::GetIndex(static_cast<decltype(TARGET_GOODY_HUT)>(Utilities::MakeHash("TARGET_GOODY_HUT")));
    TARGET_ALLY_SUPPORT = Types::GetIndex(static_cast<decltype(TARGET_ALLY_SUPPORT)>(Utilities::MakeHash("TARGET_ALLY_SUPPORT")));
    TARGET_AIR_UNIT = Types::GetIndex(static_cast<decltype(TARGET_AIR_UNIT)>(Utilities::MakeHash("TARGET_AIR_UNIT")));
    TARGET_NAVAL_SUPERIORITY = Types::GetIndex(static_cast<decltype(TARGET_NAVAL_SUPERIORITY)>(Utilities::MakeHash("TARGET_NAVAL_SUPERIORITY")));
    TARGET_SCRIPT_SUPPLIED = Types::GetIndex(static_cast<decltype(TARGET_SCRIPT_SUPPLIED)>(Utilities::MakeHash("TARGET_SCRIPT_SUPPLIED")));
    TARGET_DISASTER_CAPABLE = Types::GetIndex(static_cast<decltype(TARGET_DISASTER_CAPABLE)>(Utilities::MakeHash("TARGET_DISASTER_CAPABLE")));

    ROUTE_RAILROAD = Types::GetIndex(static_cast<decltype(ROUTE_RAILROAD)>(Utilities::MakeHash("ROUTE_RAILROAD")));
}

// Linux XP2 RVA 0x1fc9480
bool IsActive() {
    return !WorldBuilder::Manager::GetInstance().IsActive();
}

// Linux XP2 RVA 0x2086db0
GameCore::FixedPoint PeaceDealValue(const GameCore::Player::Instance & owner,
                                    const GameCore::Player::Instance & other,
                                    const GameCore::AI::Diplomatic * diplo) {
    GameCore::FixedPoint peaceValue(0);
    const GameCore::Emergency::Instance *const currentEmergency =
        GameCore::Emergency::Manager::Get().GetEmergency(
            other.GetID(), static_cast<GameCore::EmergencyTypes>(-1));

    if (currentEmergency != nullptr && !currentEmergency->IsComplete()) {
        const GameCore::FixedPoint discount = owner.GetGrandStrategicAI().GetPlayerDiscount();
        bool ignoreFavoredEmergency = false;
        peaceValue -= GameCore::AI::ValueManager::Value(
            currentEmergency->GetType(), discount, 0,
            currentEmergency->GetTurnsRemaining(), owner, other.GetID(), ignoreFavoredEmergency);
    } else if (owner.GetMilitaryAI().HasActiveOperationAgainst(
                   other.GetID(), true, GameCore::PlotCoord(), 5)) {
        for (const auto & operation : owner.GetMilitaryAI().GetAllOperations()) {
            if (operation.GetEnemyPlayer() != other.GetID()) continue;
            if (operation.GetTargetType() != TARGET_ENEMY_COMBAT_DISTRICT) continue;

            const GameCore::Map::Plot::Instance *targetPoint =
                GameCore::Context::Globals::GetMap()->GetPlot(operation.GetTargetPoint());
            const GameCore::Player::CityID enemyCityId =
                targetPoint->GetCityAttributes().GetOwningCity();
            if (!enemyCityId.IsValid()) continue;

            const GameCore::AI::CityKnowledge *const cityKnowledge =
                owner.GetTargets().GetKnowledgeBase().GetKnownCity(enemyCityId);
            if (!cityKnowledge) continue;

            peaceValue -=
                GameCore::AI::ValueManager::CityValue(*cityKnowledge, &owner);
        }
    }

    const int MAJOR_WAR_BIAS = 10;
    const int MINOR_WAR_BIAS = 5;
    for (const auto & player : GameCore::Player::Manager::GetInstance().GetAliveMajorIDs()) {
        if (player != owner.GetID() && player != other.GetID() && owner.IsAtWarWith(player)) {
            peaceValue += GameCore::FixedPoint(MAJOR_WAR_BIAS);
        }
    }
    for (const auto & player : GameCore::Player::Manager::GetInstance().GetAliveMinorIDs()) {
        if (player != owner.GetID() && player != other.GetID() && owner.IsAtWarWith(player)) {
            peaceValue += GameCore::FixedPoint(MINOR_WAR_BIAS);
        }
    }

    const int MINIMUM_SCORE = 50;
    GameCore::FixedPoint warTrack = owner.GetTargets().GetKnowledgeBase()
        .GetWarKnowledge(other.GetID()).CurrentWarScore();
    if (currentEmergency != nullptr && !currentEmergency->IsComplete()) {
        warTrack = std::max(warTrack, GameCore::FixedPoint(0));
    }
    if (warTrack.Abs() > GameCore::FixedPoint(MINIMUM_SCORE)) {
        peaceValue -= warTrack;
    }

    const int currentWeariness = owner.GetDiplomacy().GetWarWearinessFrom(other.GetID());
    if (GameCore::Context::Globals::GetParameters()->WAR_WEARINESS_POINTS_FOR_AMENITY_LOSS() > 0) {
        const int currentLostAmenities = currentWeariness /
            GameCore::Context::Globals::GetParameters()->WAR_WEARINESS_POINTS_FOR_AMENITY_LOSS();
        if (currentLostAmenities > 0) {
            const int postPeaceWeariness =
                std::max(0, currentWeariness -
                    GameCore::Context::Globals::GetParameters()->WAR_WEARINESS_DECAY_PEACE_DECLARED()) /
                GameCore::Context::Globals::GetParameters()->WAR_WEARINESS_POINTS_FOR_AMENITY_LOSS();
            if (postPeaceWeariness > 0) {
                GameCore::FixedPoint amenityValue(0);
                for (const auto & city : owner.GetCities()) {
                    amenityValue = std::max(amenityValue,
                        GameCore::AI::ValueManager::AmenityValue(
                            owner, city, postPeaceWeariness,
                            owner.GetGrandStrategicAI().GetPlayerDiscount(), 0, 75));
                }
                peaceValue += amenityValue;
            }
            const int instantGainAmenities = currentLostAmenities - postPeaceWeariness;
            if (instantGainAmenities > 0) {
                GameCore::FixedPoint amenityValue(0);
                for (const auto & city : owner.GetCities()) {
                    amenityValue = std::max(amenityValue,
                        GameCore::AI::ValueManager::AmenityValue(
                            owner, city, instantGainAmenities,
                            owner.GetGrandStrategicAI().GetPlayerDiscount(), 37, 75));
                }
                peaceValue += amenityValue;
            }
        }
    }

    for (const auto & city : owner.GetCities()) {
        if (city.GetOriginalOwner() == other.GetID() && city.IsOccupied(true)) {
            const GameCore::AI::CityKnowledge *const cityKnowledge =
                owner.GetTargets().GetKnowledgeBase().GetKnownCity(city.GetComponentID());
            if (cityKnowledge) {
                peaceValue += GameCore::AI::ValueManager::CityValue(*cityKnowledge, &owner);
            }
        }
    }

    bool occupiesMyCity = false;
    for (const auto & city : other.GetCities()) {
        if (city.GetOriginalOwner() == owner.GetID() && city.IsOccupied(true)) {
            occupiesMyCity = true;
            break;
        }
    }
    if (!occupiesMyCity) {
        if (warTrack < GameCore::FixedPoint(0))
            peaceValue = std::min(peaceValue, warTrack.Abs());
        else
            peaceValue = std::min(peaceValue, GameCore::FixedPoint(0));
    }

    const int NO_NUKE_PENALTY = 1000;
    if (owner.GetStats().GetOtherPlayerKnownWMDCount(other.GetID()) > 0 ||
        owner.GetDiplomacy().NukesUsedAgainstMe(other.GetID()) > 0) {
        if (owner.GetWMDs().GetAllWMDCounts() == 0) {
            peaceValue += GameCore::FixedPoint(NO_NUKE_PENALTY);
        }
        peaceValue = std::max(GameCore::FixedPoint(0), peaceValue);
    } else if (owner.GetWMDs().GetAllWMDCounts() > 0 &&
               owner.GetStats().GetOtherPlayerKnownWMDCount(other.GetID()) == 0) {
        peaceValue = std::min(GameCore::FixedPoint(0), peaceValue);
    }
    return peaceValue;
}

} // namespace GameCore::AI

namespace GameCore::AI::Control {

static Platform::SimpleTimer g_TurnTimer;
static uint64 g_totalAITurnTime;
static unsigned int g_numAITurns;

// Linux XP2 RVA 0x1fc94a0
void SetStartTurnTime() {
    g_TurnTimer.Reset();
}

// Linux XP2 RVA 0x1fc94b0
void TurnComplete() {
    g_totalAITurnTime += static_cast<uint64>(g_TurnTimer.Mark() * 1000.0);
    ++g_numAITurns;
}

// Linux XP2 RVA 0x1fc9510
uint64 GetAccumulatedTurnTime() {
    return g_totalAITurnTime;
}

// Linux XP2 RVA 0x1fc9520
void ResetAccumulatedTurnTime() {
    g_totalAITurnTime = 0;
}

} // namespace GameCore::AI::Control
