#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/OperationCityAttack.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.parts/BehaviorTree.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CivKnowledge.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CivArmyKnowledge.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.parts/CollectionIndexData.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Handle.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/OperationTargetPoint.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/Operation.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/OperationEnemyPlayer.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Trade.parts/City.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/TradeKnowledge.inl"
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
#include "Reconstruction/src/GameCore/Definition/DefinitionCollectionWithTypeIndexIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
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
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Modifiers.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.inl"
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
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/ArmyKnowledge.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.parts/BehaviorTree.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.parts/CityBuild.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.parts/CityEvaluationJob.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CityTradeInfo.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CivKnowledge.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Handle.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/Operation.auto.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.h"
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
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributes.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Reconstruction/auto/Platform/Job.inl"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/SharedData.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/TargetList.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Tactical.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IDList.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Tactical.parts/CombatOrders.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/OperationTeam.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/OperationTeamMovement.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/OperationTeamIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/TargetsIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/TargetListAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/District.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictPlacement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictOnePerCity.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictTravel.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictCapture.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitCombatRange.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitSettlement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitMeleeStrength.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitEvangelize.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitMaintenance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitPseudoYield.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitProductionTraits.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitAiInfoCollection.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/InstancePlayers.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceResources.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/ScoringAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceCultureAI.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceScratch.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/HeroesAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.parts/Units.inl"
#include "Civ6/Src/GameCore/Shared/Random.inl"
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
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/AiTarget.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.h"
#include "CivTech/Libs/Serialization/Common/StreamOperators/Stream_TypesContainers.h"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Moves.parts/MoveList.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/OperationTeam.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/TargetList.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/Targets.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/District.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.auto.inl"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/UnitID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.parts/Units.auto.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Factory.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Contracts.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAi.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/GrandStrategic.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitProduction.h"
#include "Reconstruction/inc/GameCore/Definitions/GetDistrictDefinitions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.inl"
#include "Reconstruction/inc/GameCore/Rules/Movement/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Movement.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_AirAttack.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_ReBase.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BoostSupport.parts/BoostSupport.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAiCongressSupport.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAiUnitEfficiency.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAiProjectModifiers.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/GrandStrategicRegions.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Utilities_ListManagement.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/AiTypes.parts/TriggeredTreeInfo.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.parts/BaseHandler.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/Request.inl"
#include "Reconstruction/src/MSVC2012.inl"
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.inl"
#include "CivTech/Libs/Types/Types_BitField.parts/DynamicBitField.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/CityPlanner.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.parts/CitySiteEvaluation.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Contract.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Contracts.parts/UnitRequestContract.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/EspionageManager.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAi.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/GrandStrategic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/MayhemTracker.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/ReligiousManager.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitProduction.parts/UnitProduction.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/VictoryStrategy.parts/VictoryStrategy.auto.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Location0.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.parts/BaseHandler.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/Request.auto.inl"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include <EASTL/vector.h>
#include <algorithm>
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitPlanning_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Fortify.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_MoveTo.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_SwapUnits.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitPlanning_Manager.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitPlanning_Manager.parts/Instance.auto.inl"
#include "Reconstruction/inc/GameCore/AI/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Combat.h"
#include "Reconstruction/inc/GameCore/Rules/Combat/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_CoastalRaid.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Pillage.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/CollectorDefault.inl"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Combat.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_CombatProposals.parts/CombatProposals.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/InstanceLocation.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/DistrictID.auto.inl"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26f4ae0
ACTION_STATE IsCityThreatenedNode::Update(NodeData &, ACTION_STATE, bool,
                                           const GameCore::Player::Instance &,
                                           BehaviorTree & currentTree) {
    const GameCore::AI::Operation::Operation * op = currentTree.GetOperation();
    if (!op) return ACTION_STATE::BT_FAILURE;
    if (op->IsFinished()) return ACTION_STATE::BT_SUCCESS;

    GameCore::PlotCoord goalLocation = op->GetTargetPoint();
    if (!goalLocation.IsValid()) return ACTION_STATE::BT_SUCCESS;

    const GameCore::Map::Plot::Instance * plot =
        GameCore::Context::Globals::GetMap()->GetPlot(goalLocation);
    const GameCore::Player::CityID cityId = plot->GetCityAttributes().GetOwningCity();
    const GameCore::City::Instance * city = GameCore::City::CManager::GetCity(cityId);
    if (!city) return ACTION_STATE::BT_FAILURE;

    return city->GetCityBuildAI().IsUnderThreat()
        ? ACTION_STATE::BT_SUCCESS
        : ACTION_STATE::BT_FAILURE;
}

} // namespace GameCore::AI::BehaviorTree

namespace GameCore::AI {
extern AiTargetType TARGET_ENEMY_COMBAT_DISTRICT;
}

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26f4ec0
ACTION_STATE OperationAttackCityNode::Update(NodeData &, const GameCore::Player::Instance & owner, BehaviorTree & currentTree) {
    if (currentTree.GetOperation()->IsFinished()) return ACTION_STATE::BT_SUCCESS;

    const auto * map = Context::Globals::GetMap();
    const auto * targetPlot = map->GetPlot(currentTree.GetOperation()->GetTargetPoint());
    const GameCore::DistrictTypes district = targetPlot->GetCityAttributes().GetDistrictType();
    if (!targetPlot->IsCity()) {
        if (static_cast<int>(district) == -1) return ACTION_STATE::BT_FAILURE;
        const auto * definition = Definitions::GetDistrictDefinitions().At(static_cast<uint>(district));
        if (!definition->IsZOC()) return ACTION_STATE::BT_FAILURE;
    }

    GameCore::IdList myUnits;
    owner.GetAiControlManager().GetMyUnits(currentTree.GetControlId(), myUnits);
    return myUnits.size() == 0 ? ACTION_STATE::BT_FAILURE : ACTION_STATE::BT_RUNNING;
}

// Linux XP2 RVA 0x26f4fe0
const char * OperationAttackCityNode::Log(const NodeData &, ACTION_STATE, const BehaviorTree &, ::String::Basic & output) {
    return output.c_str();
}

// Linux XP2 RVA 0x26f4ff0
void OperationAttackCityNode::Execute(NodeData & data, BehaviorTree & currentTree, Manager & manager, GameCore::Player::Instance & player) {
    const GameCore::AI::Operation::OPERATION_POINTS movePoint = GameCore::AI::Operation::OP_TARGET_POSITION;
    const GameCore::AI::Operation::OPERATION_POINTS teamPoint = GameCore::AI::Operation::OP_CURRENT_TEAM_POSITION;
    const auto * op = currentTree.GetOperation();
    const GameCore::Map::Instance * map = Context::Globals::GetMap();
    if (player.IsHuman()) return;

    GameCore::Interfaces::ILogFile1 * log = Context::Globals::GetLogging()->GetLogFile(0x52137a3fu);
    using UnitList = ::Types::Vector<const GameCore::Unit::Instance *, ::Types::LinearAlloc::Default<1, 0>>;
    for (const auto & team : *op) {
        UnitList teamUnits;
        teamUnits.reserve(team.size());
        for (const unsigned int & unitId : team) {
            GameCore::Unit::Instance * const & unit = player.GetUnits().Find(unitId);
            if (unit && !unit->IsDelayedDeath() && unit->CanMove()) teamUnits.push_back(unit);
        }

        const GameCore::PlotCoord & targetLocation = op->GetTargetPoint();
        const int CITY_RANGE = 3;
        GameCore::AI::TargetList targetList = player.GetTargets().GetTargetList().Filter([map, targetLocation, CITY_RANGE](const GameCore::AI::AiTarget & target) {
            return target.TargetType == GameCore::AI::TARGET_ENEMY_COMBAT_DISTRICT
                && map->GetPlotDistance(target.Location, targetLocation) <= CITY_RANGE;
        });

        GameCore::AI::CombatOrderVector orders;
        player.GetTacticalAI().PlanCombatMoves(teamUnits, targetList, orders, false, true);

        const int gameTurn = Context::Globals::GetGame()->GetCurrentGameTurn();
        for (const GameCore::AI::CombatOrders & order : orders) {
            if (order.MoveIndex >= 0 && log) {
                GameCore::Unit::Instance * const unit = player.GetUnits().Find(order.SourceUnit.GetID());
                log->Message("%d, %d, %s, Operation City Attack, %s, %d:%d, Move %d:%d, Attack %d:%d",
                    gameTurn, player.GetID(), op->GetOpDef().OpName.c_str(), unit->GetDefinition()->GetUnitType(),
                    unit->GetLocation().x, unit->GetLocation().y,
                    order.MovePosition.x, order.MovePosition.y,
                    order.AttackPosition.x, order.AttackPosition.y);
            }
        }

        player.GetTacticalAI().ExecuteAttack(orders);
        if (op->begin() == op->end()) {
            log->Message("%d, %d, %s, Exiting OperationAttackCityNode::Execute() early because operation was completed",
                gameTurn, player.GetID(), op->GetOpDef().OpName.c_str());
            break;
        }
    }
}

} // namespace GameCore::AI::BehaviorTree

namespace GameCore::AI {
extern AiTargetType TARGET_ENEMY_IMPROVEMENT;
extern AiTargetType TARGET_ENEMY_COMBAT_DISTRICT;
extern AiTargetType TARGET_ENEMY_PASSIVE_DISTRICT;
}

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26f54e0
ACTION_STATE OperationAirstrikeCityNode::Update(NodeData &, const GameCore::Player::Instance &, BehaviorTree & currentTree) {
    const auto * op = currentTree.GetOperation();
    if (op->IsFinished()) return ACTION_STATE::BT_SUCCESS;
    const auto * plot = Context::Globals::GetMap()->GetPlot(op->GetTargetPoint());
    const DistrictTypes district = plot->GetCityAttributes().GetDistrictType();
    if (!plot->IsCity() &&
        (district == DistrictTypes(-1) ||
         !Definitions::GetDistrictDefinitions().At(static_cast<unsigned int>(district))->IsZOC()))
        return ACTION_STATE::BT_FAILURE;
    return ACTION_STATE::BT_SUCCESS;
}

// Linux XP2 RVA 0x26f55c0
void OperationAirstrikeCityNode::Execute(NodeData & data, BehaviorTree & currentTree, Manager &,
                                         GameCore::Player::Instance & player) {
    auto & myData = data.OperationAirAssault;
    const auto * op = currentTree.GetOperation();
    if (!op) return;
    const auto * map = Context::Globals::GetMap();
    if (player.IsHuman()) return;

    auto * log = Context::Globals::GetLogging()->GetLogFile(0x52137a3fu);
    ::Types::Vector<Unit::Instance *, ::Types::LinearAlloc::Default<1, 0>> teamUnits;
    teamUnits.reserve(10);
    for (const auto & team : *op) {
        for (const unsigned int & unitId : team) {
            Unit::Instance * const & unit = player.GetUnits().Find(unitId);
            if (unit && unit->GetDomain() == DomainTypes::DOMAIN_AIR && unit->GetBombardCombat() > 0 &&
                !unit->IsDelayedDeath() && unit->CanMove()) {
                teamUnits.push_back(unit);
            }
        }

        const PlotCoord & targetLocation = op->GetTargetPoint();
        for (auto & unit : player.EditUnits()) {
            if (unit.GetAiController() == UINT32_MAX && unit.GetDomain() == DomainTypes::DOMAIN_AIR &&
                unit.GetBombardCombat() > 0 && !unit.IsDelayedDeath() && unit.CanMove() &&
                map->GetPlotDistance(unit.GetLocation(), targetLocation) <= unit.GetRange()) {
                teamUnits.push_back(&unit);
            }
        }
    }

    if (teamUnits.size() > 0) {
        ::Types::Vector<AiTargetType, ::Types::LinearAlloc::Default<1, 0>> prioritizedTargets;
        prioritizedTargets.assign(3, AiTargetType::NO_AI_TARGET);
        if (myData.ImprovementPriority.Get()) {
            int index = std::max(0, std::min(2, *myData.ImprovementPriority.Get() - 1));
            prioritizedTargets[index] = TARGET_ENEMY_IMPROVEMENT;
        }
        if (myData.CombatDistrictPriority.Get()) {
            int index = std::max(0, std::min(2, *myData.CombatDistrictPriority.Get() - 1));
            prioritizedTargets[index] = TARGET_ENEMY_COMBAT_DISTRICT;
        }
        if (myData.PassiveDistrictPriority.Get()) {
            int index = std::max(0, std::min(2, *myData.PassiveDistrictPriority.Get() - 1));
            prioritizedTargets[index] = TARGET_ENEMY_PASSIVE_DISTRICT;
        }

        const int CITY_RANGE = 3;
        const PlotCoord & targetLocation = op->GetTargetPoint();
        int gameTurn = Context::Globals::GetGame()->GetCurrentGameTurn();
        for (const auto & targetType : prioritizedTargets) {
            if (targetType == AiTargetType::NO_AI_TARGET) continue;

            // Linux XP2 RVA 0x26f6200
            TargetList targetList = player.GetTargets().GetTargetList().Filter(
                // Linux XP2 RVA 0x26f8490
                [map, targetLocation, targetType, CITY_RANGE](const AiTarget & target) {
                    return target.TargetType == targetType &&
                           map->GetPlotDistance(target.Location, targetLocation) <= CITY_RANGE;
                });
            for (auto & target : targetList) {
                for (auto & unit : teamUnits) {
                    if (unit->CanMove() && map->GetPlotDistance(unit->GetLocation(), target.Location) <= unit->GetRange()) {
                        Unit::Operations::Request req;
                        Unit::Operations::AirAttack::MakeRequest(target.Location, &req);
                        Unit::Operations::Manager::Edit().Add(unit, req, Unit::Operations::USE_REQUEST);
                        if (log) {
                            log->Message("%d, %d, %s, Operation Air Attack, %s, %d:%d, Attack %d:%d",
                                gameTurn, player.GetID(), op->GetOpDef().OpName.c_str(), unit->GetDefinition()->GetUnitType(),
                                unit->GetLocation().x, unit->GetLocation().y, target.Location.x, target.Location.y);
                        }
                    }
                }
            }
        }

        for (auto & unit : teamUnits) {
            if (unit->CanMove()) {
                eastl::vector<unsigned int, eastl::allocator> targetPlots;
                targetPlots.reserve(64);
                Rules::Movement::Get().GetReBaseLocations(unit, unit->GetPlot(), targetPlots);

                int bestDistance = map->GetPlotDistance(unit->GetLocation(), op->GetTargetPoint());
                PlotCoord bestPlot = unit->GetLocation();
                for (const auto & plot : targetPlots) {
                    const auto * const curPlot = map->GetPlot(plot);
                    if (curPlot->GetLocation() != unit->GetLocation() &&
                        (bestDistance < 0 || map->GetPlotDistance(curPlot->GetLocation(), op->GetTargetPoint()) < bestDistance)) {
                        bestDistance = map->GetPlotDistance(curPlot->GetLocation(), op->GetTargetPoint());
                        bestPlot = curPlot->GetLocation();
                    }
                }

                if (bestPlot.IsValid() && bestPlot != unit->GetLocation()) {
                    if (log) {
                        log->Message("%d, %d, %s, Operation Air Attack, %s, %d:%d, ReBase %d:%d",
                            gameTurn, player.GetID(), op->GetOpDef().OpName.c_str(), unit->GetDefinition()->GetUnitType(),
                            unit->GetLocation().x, unit->GetLocation().y, bestPlot.x, bestPlot.y);
                    }
                    Unit::Operations::Request req;
                    Unit::Operations::ReBase::MakeRequest(bestPlot, &req);
                    Unit::Operations::Manager::Edit().Add(unit, req, Unit::Operations::USE_REQUEST);
                    unit->FinishMoves();
                    unit->SetProcessedTurn(true);
                } else {
                    auto * editableOp = currentTree.EditOperation();
                    editableOp->RemoveUnit(unit);
                }
            }
        }
    } else {
        const auto contract = currentTree.GetContract(myData.ContractId);
        using Progress = Control::Contract::ContractProgress;
        if (!contract.get() || (contract->GetProgress() != Progress::CP_ACCEPTED &&
                                contract->GetProgress() != Progress::CP_IN_PROGRESS)) {
            const char * const unitTypeToMake = myData.AirBomberUnitType.Get()
                ? myData.AirBomberUnitType.Get()->c_str() : "UNITTYPE_AIR_SIEGE";
            UnitTypes unitToMake = player.GetGrandStrategicAI().GetUnitProduction().GetBestUnitWith(
                Utilities::MakeHash(unitTypeToMake));
            if (static_cast<int>(unitToMake) == -1) return;

            int value = myData.PresentValue.Get() ? *myData.PresentValue.Get() : 0;
            auto contract = Context::Globals::GetGame()->GetGlobalAi().GetControlFactory().CreateContract(
                Control::ContractType::CreateUnit);
            auto * unitContract = contract.As<Control::UnitRequestContract>();
            if (unitContract) {
                contract = unitContract->Initialize(unitToMake, player.GetID(), currentTree.GetControlId(),
                                                    currentTree.GetRequestPriority(), value, UINT32_MAX, true);
                currentTree.ManageContract(contract);
                player.GetAiControlManager().SubmitContract(contract);
                myData.ContractId = contract->GetId();
            }
        }
    }
}

// Linux XP2 RVA 0x26f62b0
ACTION_STATE OperationGarrisonCityNode::Update(NodeData &, const GameCore::Player::Instance & owner,
                                                BehaviorTree & currentTree) {
    const GameCore::AI::Operation::Operation * op = currentTree.GetOperation();
    if (op->IsFinished()) return ACTION_STATE::BT_SUCCESS;

    GameCore::IdList myUnits;
    owner.GetAiControlManager().GetMyUnits(currentTree.GetControlId(), myUnits);
    return myUnits.size() <= 0 ? ACTION_STATE::BT_FAILURE : ACTION_STATE::BT_RUNNING;
}

// Linux XP2 RVA 0x26f6360
void OperationGarrisonCityNode::Execute(NodeData &, BehaviorTree & currentTree, Manager &,
                                        GameCore::Player::Instance & player) {
    int combatStrengthAtCity = 0;
    int rangedStrengthAtCity = 0;
    int bestStrengthThatCanGetToCity = 0;
    int bestRangedStrengthThatCanGetToCity = 0;
    GameCore::Unit::Instance * garrisonedUnit = nullptr;
    GameCore::Unit::Instance * unitToMove = nullptr;

    const GameCore::AI::Operation::Operation * op = currentTree.GetOperation();
    GameCore::PlotCoord target(op->GetTargetPoint());

    GameCore::IdList myUnits;
    player.GetAiControlManager().GetMyUnits(currentTree.GetControlId(), myUnits);

    for (const unsigned int & unitId : myUnits) {
        GameCore::Unit::Instance * unit = player.GetUnits().Find(unitId);
        if (unit->GetLocation() == target) {
            garrisonedUnit = unit;
            combatStrengthAtCity = unit->GetCombat(false);
            rangedStrengthAtCity = std::max(unit->GetRangedCombat(), unit->GetBombardCombat() - 5);
            continue;
        }

        if (!unit->GetAiPlanner()) continue;
        if (!unit->GetAiPlanner()->CanReach(target, 1, false, 0, nullptr)) continue;

        if (unit->GetRangedCombat() > bestRangedStrengthThatCanGetToCity &&
            unit->GetRangedCombat() > rangedStrengthAtCity) {
            bestRangedStrengthThatCanGetToCity = unit->GetRangedCombat();
            unitToMove = unit;
        } else if (unit->GetBombardCombat() - 5 > bestRangedStrengthThatCanGetToCity &&
                   rangedStrengthAtCity == 0) {
            bestRangedStrengthThatCanGetToCity = unit->GetBombardCombat() - 5;
            unitToMove = unit;
        }

        if (unit->GetCombat(false) > bestStrengthThatCanGetToCity &&
            unit->GetCombat(false) > combatStrengthAtCity) {
            bestStrengthThatCanGetToCity = unit->GetCombat(false);
            if (!unitToMove && bestRangedStrengthThatCanGetToCity == 0 && rangedStrengthAtCity == 0)
                unitToMove = unit;
        }
    }

    bool fortifyCity = true;
    for (const GameCore::AI::Operation::OperationTeam & team : *op) {
        if (team.GetStrengthAdvantage() > 10) fortifyCity = false;
    }

    if (!garrisonedUnit) {
        const GameCore::Map::ComponentIDFixedVector & plotUnits = GameCore::Context::Globals::GetMap()->GetUnits().GetUnits(target, 0u);
        for (const GameCore::Player::ComponentID & unitId : plotUnits) {
            GameCore::Unit::Instance * unit = GameCore::Unit::CManager::EditUnit(unitId);
            if (unit && (unit->GetFormationClass() == static_cast<GameCore::FormationClassTypes>(0) ||
                unit->GetFormationClass() == static_cast<GameCore::FormationClassTypes>(3))) {
                garrisonedUnit = unit;
                break;
            }
        }
    }

    if (garrisonedUnit) {
        garrisonedUnit->SetProcessedTurn(true);
        if (rangedStrengthAtCity >= bestRangedStrengthThatCanGetToCity &&
            (rangedStrengthAtCity > 0 || combatStrengthAtCity >= bestStrengthThatCanGetToCity)) {
            unitToMove = nullptr;
        }
        if (!unitToMove) {
            if (!garrisonedUnit->GetRange() && fortifyCity) {
                GameCore::Unit::Operations::Manager::Edit().Add(
                    garrisonedUnit, GameCore::Unit::Operations::Fortify::MakeRequest(),
                    GameCore::Unit::Operations::USE_REQUEST);
                garrisonedUnit->FinishMoves();
            }
            garrisonedUnit->SetAIType(static_cast<GameCore::UnitAITypes>(4));
        } else {
            unitToMove->SetProcessedTurn(true);
            GameCore::PlotCoord approach;
            unitToMove->GetAiPlanner()->CanReach(target, 1, true, 1, &approach);
            if (approach.IsValid() && approach != unitToMove->GetLocation()) {
                GameCore::Unit::Operations::Manager::Edit().Add(
                    unitToMove, GameCore::Unit::Operations::MoveTo::MakeRequest(approach.x, approach.y, 0),
                    GameCore::Unit::Operations::USE_REQUEST);
            }
            GameCore::Unit::Operations::Manager::Edit().Add(
                unitToMove, GameCore::Unit::Operations::SwapUnits::MakeRequest(target.x, target.y, 0),
                GameCore::Unit::Operations::USE_REQUEST);
            if (unitToMove->GetLocation() == target) unitToMove->FinishMoves();
            unitToMove->SetAIType(static_cast<GameCore::UnitAITypes>(4));
            garrisonedUnit->SetAIType(GameCore::AI::UnitProduction::DefaultUnitAi(garrisonedUnit->GetType()));
        }
    } else if (unitToMove) {
        unitToMove->SetProcessedTurn(true);
        const GameCore::Map::ComponentIDFixedVector & plotUnits =
            GameCore::Context::Globals::GetMap()->GetUnits().GetUnits(target, unitToMove->GetLocationLayer());
        if (GameCore::Unit::Placement::GetFriendlyUnitsOfTypeCount(unitToMove, plotUnits, false)) return;

        GameCore::Unit::Operations::Manager::Edit().Add(
            unitToMove, GameCore::Unit::Operations::MoveTo::MakeRequest(target.x, target.y, 0),
            GameCore::Unit::Operations::USE_REQUEST);
        if (unitToMove->GetLocation() == target && !unitToMove->GetRangedCombat()) unitToMove->FinishMoves();
    }
}

} // namespace GameCore::AI::BehaviorTree

namespace GameCore::AI {
extern AiTargetType TARGET_ENEMY_IMPROVEMENT;
extern AiTargetType TARGET_ENEMY_PASSIVE_DISTRICT;
extern AiTargetType TARGET_GOODY_HUT;
}

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26f6970
GameCore::AI::BehaviorTree::ACTION_STATE OperationPillageCityNode::Update(
    GameCore::AI::BehaviorTree::NodeData& data,
    const GameCore::Player::Instance& owner,
    GameCore::AI::BehaviorTree::BehaviorTree& currentTree) {
    const OperationPillageData& myData = data.OperationPillage;
    bool pillageDistricts = myData.PillageDistricts.Get() ? *myData.PillageDistricts.Get() : true;
    bool pillageImprovements = myData.PillageImprovements.Get() ? *myData.PillageImprovements.Get() : true;
    bool getGoodyHuts = myData.GoodyHuts.Get() ? *myData.GoodyHuts.Get() : true;

    if (!pillageDistricts && !pillageImprovements && !getGoodyHuts)
        return ACTION_STATE::BT_ERROR;

    const GameCore::AI::Operation::Operation* op = currentTree.GetOperation();
    if (op->IsFinished()) return ACTION_STATE::BT_SUCCESS;

    GameCore::IdList myUnits;
    owner.GetAiControlManager().GetMyUnits(currentTree.GetControlId(), myUnits);
    return myUnits.size() ? ACTION_STATE::BT_SUCCESS : ACTION_STATE::BT_FAILURE;
}

// Linux XP2 RVA 0x26f6a90
void OperationPillageCityNode::Execute(
    GameCore::AI::BehaviorTree::NodeData& data,
    GameCore::AI::BehaviorTree::BehaviorTree& currentTree,
    GameCore::AI::BehaviorTree::Manager&,
    GameCore::Player::Instance& player) {
    const OperationPillageData& myData = data.OperationPillage;
    GameCore::AI::Operation::OPERATION_POINTS movePoint =
        GameCore::AI::Operation::OP_TARGET_POSITION;
    const GameCore::AI::Operation::Operation* op = currentTree.GetOperation();
    const GameCore::Map::Instance* map = GameCore::Context::Globals::GetMap();
    if (player.IsHuman()) return;

    GameCore::IDType cityTargetId = static_cast<GameCore::IDType>(-1);
    const GameCore::Map::Plot::Instance* targetPlot = map->GetPlot(op->GetTargetPoint());
    if (targetPlot)
        cityTargetId = static_cast<GameCore::IDType>(targetPlot->GetCityAttributes().GetOwningCity().GetID());

    bool pillageDistricts = myData.PillageDistricts.Get() ? *myData.PillageDistricts.Get() : true;
    bool pillageImprovements = myData.PillageImprovements.Get() ? *myData.PillageImprovements.Get() : true;
    bool getGoodyHuts = myData.GoodyHuts.Get() ? *myData.GoodyHuts.Get() : true;

    GameCore::Interfaces::ILogFile1* log =
        GameCore::Context::Globals::GetLogging()->GetLogFile(0x52137a3f);
    const int gameTurn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
    for (const GameCore::AI::AiTarget& target : player.GetTargets()) {
        bool pillagingWater = false;
        if ((pillageImprovements && target.TargetType == GameCore::AI::TARGET_ENEMY_IMPROVEMENT) ||
            (pillageDistricts && target.TargetType == GameCore::AI::TARGET_ENEMY_PASSIVE_DISTRICT) ||
            (getGoodyHuts && target.TargetType == GameCore::AI::TARGET_GOODY_HUT)) {
            int bestDistance = 0;
            GameCore::PlotCoord bestMoveLocation;
            GameCore::Unit::Instance* bestUnit = nullptr;
            bool bestUnitIsCoastalRaider = false;

            const GameCore::Map::Plot::Instance* const plot = map->GetPlot(target.Location);
            pillagingWater = plot->IsWater();
            if (cityTargetId != -1 &&
                static_cast<GameCore::IDType>(plot->GetCityAttributes().GetOwningCity().GetID()) != cityTargetId || target.TargetType == GameCore::AI::TARGET_ENEMY_IMPROVEMENT && plot->IsImprovementPillaged()) continue;
            if (target.TargetType == GameCore::AI::TARGET_ENEMY_PASSIVE_DISTRICT &&
                (!plot->GetCityAttributes().IsDistrictComplete() ||
                 plot->GetCityAttributes().IsDistrictPillaged() ||
                 plot->GetCityAttributes().GetWonderType() != static_cast<GameCore::BuildingTypes>(-1)))
                continue;

            for (const GameCore::AI::Operation::OperationTeam& team : *op) {
                for (const unsigned int& unitId : team) {
                    GameCore::Unit::Instance* unit = player.GetUnits().Find(unitId);
                    if (!unit || (unit->GetDomain() == GameCore::DomainTypes::DOMAIN_LAND && pillagingWater) ||
                        unit->GetBombardCombat() > 0 || unit->GetFormation()->GetUnitCount() > 1)
                        continue;
                    if (unit->IsDelayedDeath() || !(unit->GetMovesRemaining() > GameCore::FixedPoint(0)) ||
                        (target.TargetType != GameCore::AI::TARGET_GOODY_HUT &&
                         !GameCore::Rules::Combat::Get().CanPillage(unit)))
                        continue;
                    if (unit->GetLocation() != target.Location ||
                        !GameCore::Unit::Operations::Manager::Get().CanStart(
                            unit, GameCore::Unit::Operations::Pillage::MakeRequest(), nullptr, false, nullptr))
                        continue;

                    GameCore::FixedPoint movesRemaining = unit->GetFormation()->GetMovesRemaining();
                    GameCore::Rules::Combat::Get().GetMinimumCoastalRaidMovement(unit);
                    bool coastalRaider = unit->GetDomain() == GameCore::DomainTypes::DOMAIN_SEA &&
                        unit->GetCombatModifiers().CanConductRaid();
                    const int distToTarget = coastalRaider ? 1 : 0;
                    const GameCore::PlotCoord& curLocation = unit->GetLocation();
                    if (map->GetPlotDistance(target.Location, curLocation) >= 2 * movesRemaining.AsInt() &&
                        target.TargetType != GameCore::AI::TARGET_GOODY_HUT)
                        continue;

                    GameCore::PlotCoord moveLocation;
                    if (unit->GetAiPlanner() &&
                        unit->GetAiPlanner()->CanReach(target.Location, 2, true, distToTarget, &moveLocation) &&
                        GameCore::Unit::Placement::IsValidLocation(
                            unit->GetFormation(), moveLocation, 0, nullptr, 0x7fffffff, {})) {
                        if (!bestMoveLocation.IsValid() ||
                            map->GetPlotDistance(curLocation, moveLocation) < bestDistance) {
                            bestDistance = map->GetPlotDistance(curLocation, moveLocation);
                            bestMoveLocation = moveLocation;
                            bestUnitIsCoastalRaider = coastalRaider;
                            bestUnit = unit;
                        }
                    } else if (target.TargetType == GameCore::AI::TARGET_GOODY_HUT &&
                               (!bestMoveLocation.IsValid() ||
                                map->GetPlotDistance(curLocation, target.Location) < bestDistance)) {
                        bestDistance = map->GetPlotDistance(curLocation, target.Location);
                        bestMoveLocation = target.Location;
                        bestUnitIsCoastalRaider = coastalRaider;
                        bestUnit = unit;
                    }
                }
            }

            if (bestMoveLocation.IsValid() && bestUnit) {
                bestUnit->SetProcessedTurn(true);
                const GameCore::PlotCoord startLocation = bestUnit->GetLocation();
                GameCore::Unit::Operations::Manager::Edit().Add(
                    bestUnit, GameCore::Unit::Operations::MoveTo::MakeRequest(
                                  bestMoveLocation.x, bestMoveLocation.y, 0),
                    GameCore::Unit::Operations::USE_REQUEST);

                if (bestUnitIsCoastalRaider) {
                    GameCore::Unit::Operations::Request req;
                    GameCore::Unit::Operations::CoastalRaid::MakeRequest(target.Location, &req);
                    GameCore::Unit::Operations::Manager::Edit().Add(
                        bestUnit, req, GameCore::Unit::Operations::USE_REQUEST);
                    if (log) {
                        log->Message("%d, %d, %s, Operation Pillage City, %s, From %d:%d, Goal: %d:%d, Move %d:%d",
                                     gameTurn, player.GetID(), op->GetOpDef().OpName.c_str(),
                                     bestUnit->GetDefinition()->GetUnitType(), startLocation.x, startLocation.y,
                                     target.Location.x, target.Location.y, bestUnit->GetLocation().x, bestUnit->GetLocation().y);
                    }
                } else if (bestUnit->GetLocation() == target.Location) {
                    GameCore::Unit::Operations::Manager::Edit().Add(
                        bestUnit, GameCore::Unit::Operations::Pillage::MakeRequest(),
                        GameCore::Unit::Operations::USE_REQUEST);
                    if (log) {
                        log->Message("%d, %d, %s, Operation Pillage City, %s, From %d:%d, Goal: %d:%d, Move %d:%d",
                                     gameTurn, player.GetID(), op->GetOpDef().OpName.c_str(),
                                     bestUnit->GetDefinition()->GetUnitType(), startLocation.x, startLocation.y,
                                     target.Location.x, target.Location.y, bestUnit->GetLocation().x, bestUnit->GetLocation().y);
                    }
                }

                if (bestUnit->GetLocation() == target.Location) bestUnit->FinishMoves();
                if (startLocation != bestUnit->GetLocation() && log) {
                    log->Message("%d, %d, %s, Operation Pillage City, %s, From %d:%d, Goal: %d:%d, Move %d:%d",
                                 gameTurn, player.GetID(), op->GetOpDef().OpName.c_str(),
                                 bestUnit->GetDefinition()->GetUnitType(), startLocation.x, startLocation.y,
                                 target.Location.x, target.Location.y, bestUnit->GetLocation().x, bestUnit->GetLocation().y);
                }
            }
        }
    }
    (void)movePoint;
}

} // namespace GameCore::AI::BehaviorTree

#include "Civ6/Src/GameCore/XP2/Common/FreeCities_Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/UrbanDefenses.inl"
#include "Reconstruction/inc/GameCore/GENERALIZEDASSIGNMENT_ALGORITHM/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/FreeCities_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/FreeCities_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_RangeAttack.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/CitiesOwner.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.parts/Placement.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.auto.inl"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26f75d0
ACTION_STATE OperationSiegeCityNode::Update(NodeData &, const GameCore::Player::Instance & owner, BehaviorTree & currentTree) {
    const GameCore::AI::Operation::Operation * op = currentTree.GetOperation();
    if (op->IsFinished()) return ACTION_STATE::BT_SUCCESS;
    if (op->GetEnemyPlayer() == static_cast<GameCore::PlayerTypes>(-1)) return ACTION_STATE::BT_ERROR;
    GameCore::IdList myUnits;
    owner.GetAiControlManager().GetMyUnits(currentTree.GetControlId(), myUnits);
    if (myUnits.size() > 0) return ACTION_STATE::BT_SUCCESS;
    return ACTION_STATE::BT_FAILURE;
}

// Linux XP2 RVA 0x26f7690
void OperationSiegeCityNode::Execute(NodeData &, BehaviorTree & currentTree, Manager &, GameCore::Player::Instance & player) {
    const GameCore::AI::Operation::Operation * op = currentTree.GetOperation();
    const GameCore::PlotCoord & target = op->GetTargetPoint();
    const GameCore::PlayerTypes enemyPlayer = op->GetEnemyPlayer();
    GameCore::Interfaces::ILogFile1 * log = GameCore::Context::Globals::GetLogging()->GetLogFile(0x52137a3f);
    int gameTurn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();

    GameCore::IdList myUnits;
    player.GetAiControlManager().GetMyUnits(currentTree.GetControlId(), myUnits);

    const GameCore::Player::Units & kMyUnitList = player.GetUnits();

    bool bHasUrbanDefenses = false;
    bool bPreventBypassOuterDefenses = false;
    bool bMeleeAttackOuterDefenseses = false;
    if (enemyPlayer != static_cast<GameCore::PlayerTypes>(-1)) {
        const GameCore::Player::Instance & kEnemyPlayer = GameCore::Context::Globals::GetPlayer(enemyPlayer);
        if (kEnemyPlayer.IsFreeCities()) {
            const GameCore::District::Instance * pkDistrict = GameCore::City::CManager::GetDistrictAt(target);
            if (pkDistrict && pkDistrict->IsDefensible()) {
                const GameCore::City::Instance * pkCity = pkDistrict->GetCity();
                const GameCore::FreeCities::Manager & kManager = GameCore::FreeCities::Manager::Get();
                const GameCore::FreeCities::Instance * pkFreeCity = kManager.GetFreeCityAt(pkCity->GetLocation());
                if (pkFreeCity) bHasUrbanDefenses = pkFreeCity->GetUrbanDefenses() > 0;
            }
        } else {
            bHasUrbanDefenses = kEnemyPlayer.GetCities().GetCityUrbanDefenses() > 0;
            const GameCore::District::Instance * pkDistrict = GameCore::City::CManager::GetDistrictAt(target);
            if (pkDistrict && pkDistrict->IsDefensible()) {
                const GameCore::City::Instance * pkCity = pkDistrict->GetCity();
                if (pkCity) {
                    bPreventBypassOuterDefenses = pkCity->GetPreventBypassOuterDefenses();
                    bMeleeAttackOuterDefenseses = pkCity->GetPreventMeleeAttackOuterDefenses();
                }
            }
        }
    }

    for (unsigned int unitId : myUnits) {
        GameCore::Unit::Instance * unit = kMyUnitList.Find(unitId);
        if (!unit || unit->IsDelayedDeath() || !unit->CanMove()) continue;
        const GameCore::Unit::CombatModifiers & combatMods = unit->GetCombatModifiers();
        if (bHasUrbanDefenses || bPreventBypassOuterDefenses || bMeleeAttackOuterDefenseses) continue;
        if (!combatMods.IsBypassWalls() && !combatMods.IsEnableWallAttack() &&
            !unit->HasAnyBypassWallsPromotionClass() && !unit->HasAnyEnableWallAttackPromotionClass()) continue;
        const GameCore::AI::Planning::Instance * const & planning = unit->GetAiPlanner();
        GameCore::PlotCoord adjacentLocation;
        if (!planning->CanReach(target, 1, false, 1, &adjacentLocation)) continue;
        if (log) {
            log->Message("%d, %d, %s, Operation Siege City, %s %d:%d, Move %d:%d",
                         gameTurn, player.GetID(), op->GetOpDef().OpName.c_str(), unit->GetDefinition()->GetUnitType(),
                         unit->GetLocation().x, unit->GetLocation().y, adjacentLocation.x, adjacentLocation.y);
        }
        unit->SetProcessedTurn(true);
        GameCore::Unit::Operations::Manager::Edit().Add(
            unit, GameCore::Unit::Operations::MoveTo::MakeRequest(adjacentLocation.x, adjacentLocation.y, 0),
            GameCore::Unit::Operations::USE_REQUEST);
    }

    const GameCore::Map::Instance * const map = GameCore::Context::Globals::GetMap();
    const GameCore::Player::DistrictID districtId =
        map->GetPlot(target)->GetCityAttributes().GetDistrict();
    const GameCore::District::Instance * district = GameCore::City::CManager::GetDistrict(districtId);
    if (!district) return;
    bool alreadyBesieged = district->IsBesieged();
    if (!alreadyBesieged) {
        struct CoverageRecord {
            GameCore::PlotCoord location;
            GameCore::DomainTypes domain;
            bool next;
            bool previous;
            int count;
            GameCore::Unit::Instance * assigned;
            CoverageRecord() : location() {}
            void Initialize(const GameCore::Map::Instance * map, const GameCore::PlotCoord & center, int i) {
                location = map->GetAdjacentPlotLocation(center, static_cast<GameCore::DirectionTypes>(i));
                assigned = nullptr;
                const GameCore::Map::Plot::Instance * plot =
                    location.IsValid() ? map->GetPlot(location) : nullptr;
                if (plot) {
                    domain = static_cast<GameCore::DomainTypes>(plot->IsWater() ? 0 : 2);
                    count = 0;
                    int direction = i + 1;
                    if (i == 5) direction = 0;
                    int otherDirection = i - 1;
                    if (i == 0) otherDirection = 5;
                    const GameCore::Map::Plot::Instance * nextPlot = map->GetAdjacentPlot(center, static_cast<GameCore::DirectionTypes>(direction));
                    next = nextPlot && nextPlot->IsWater() == plot->IsWater() &&
                        !plot->IsRiverCrossing(static_cast<GameCore::DirectionTypes>(i > 3 ? i - 4 : i + 2));
                    const GameCore::Map::Plot::Instance * previousPlot = map->GetAdjacentPlot(center, static_cast<GameCore::DirectionTypes>(otherDirection));
                    previous = previousPlot && previousPlot->IsWater() == plot->IsWater() &&
                        !plot->IsRiverCrossing(static_cast<GameCore::DirectionTypes>(i < 2 ? i + 4 : i - 2));
                } else {
                    count = 1;
                }
            }
        };

        CoverageRecord coverage[6];
        for (unsigned int i = 0; i < 6; ++i) coverage[i].Initialize(map, district->GetLocation(), i);

        using SiegeUnits = ::Types::Vector<GameCore::Unit::Instance *, ::Types::LinearAlloc::Default<1, 0>>;
        SiegeUnits units;
        for (unsigned int unitId : myUnits) {
            GameCore::Unit::Instance * unit = kMyUnitList.Find(unitId);
            if (!unit || !unit->CanMove() || unit->GetBombardCombat() || !unit->GetAiPlanner()) continue;
            units.push_back(unit);
        }

        // Linux XP2 RVA 0x26f8970
        const auto profit = [&units, &coverage](unsigned int i, unsigned int j, unsigned int old) -> unsigned int {
            const CoverageRecord & record = coverage[j];
            const GameCore::PlotCoord & location = record.location;
            if (location.IsValid()) {
                GameCore::Unit::Instance * const unit = units[i];
                unsigned int numTurns = 0;
                GameCore::FixedPoint movesRemaining(0);
                if (unit->GetDomain() == record.domain &&
                    unit->GetAiPlanner()->TurnsTo(location, numTurns, movesRemaining)) {
                    if (old != -1) {
                        CoverageRecord & fromRecord = coverage[old];
                        --fromRecord.count;
                        if (unit->ExertsZOC()) {
                            if (fromRecord.next) {
                                --coverage[old + 1 == 6 ? 0 : old + 1].count;
                            }
                            if (fromRecord.previous) {
                                --coverage[old == 0 ? 5 : old - 1].count;
                            }
                        }
                    }
                    const unsigned int turnBase = 1 + (numTurns == 1) + !(movesRemaining == GameCore::FixedPoint(0));
                    const bool isAssigned = unit == record.assigned;
                    std::int64_t uncoveredSpots = std::count_if(coverage, coverage + 6,
                        [](const CoverageRecord & neighbor) { return neighbor.count == 0; });
                    bool getsBonus = isAssigned && !uncoveredSpots;
                    if (!isAssigned && !uncoveredSpots) return 0;
                    const unsigned int doubledScore = isAssigned;
                    unsigned int score = 1 + (record.count == doubledScore);
                    if (isAssigned) getsBonus &= record.count == 1;
                    else if (!record.count) --uncoveredSpots;
                    if (unit->ExertsZOC()) {
                        if (record.next) {
                            const CoverageRecord & neighborRecord = coverage[j + 1 == 6 ? 0 : j + 1];
                            score += 1 + (neighborRecord.count == doubledScore);
                            if (isAssigned) getsBonus &= neighborRecord.count == 1;
                            else if (!neighborRecord.count) --uncoveredSpots;
                        }
                        if (record.previous) {
                            const CoverageRecord & neighborRecord = coverage[j == 0 ? 5 : j - 1];
                            score += 1 + (neighborRecord.count == doubledScore);
                            if (isAssigned) getsBonus &= neighborRecord.count == 1;
                            else if (!neighborRecord.count) --uncoveredSpots;
                        }
                    }
                    if (!isAssigned && numTurns == 1 && uncoveredSpots == 0) getsBonus = true;
                    if (old != -1) {
                        CoverageRecord & fromRecord = coverage[old];
                        ++fromRecord.count;
                        if (unit->ExertsZOC()) {
                            if (fromRecord.next) {
                                ++coverage[old + 1 == 6 ? 0 : old + 1].count;
                            }
                            if (fromRecord.previous) {
                                ++coverage[old == 0 ? 5 : old - 1].count;
                            }
                        }
                    }
                    return score * turnBase + (getsBonus ? 100 : 0);
                }
            }
            return 0;
        };
        const auto unitWeight = [](unsigned int, unsigned int) { return 1u; };
        const auto plotCapacity = [](unsigned int) { return 1u; };
        // Linux XP2 RVA 0x26f8640
        const auto assign = [&units, &coverage](unsigned int i, int j, int old, int) {
            GameCore::Unit::Instance * unit = units[i];
            if (old >= 0) {
                CoverageRecord & fromRecord = coverage[old];
                if (fromRecord.assigned == unit) {
                    fromRecord.assigned = nullptr;
                    unsigned int numTurns = 0;
                    GameCore::FixedPoint movesRemaining(0);
                    if (unit->GetDomain() == fromRecord.domain &&
                        unit->GetAiPlanner()->TurnsTo(fromRecord.location, numTurns, movesRemaining) && numTurns == 1) {
                        --fromRecord.count;
                        if (unit->ExertsZOC()) {
                            if (fromRecord.next) {
                                --coverage[old + 1 == 6 ? 0 : old + 1].count;
                            }
                            if (fromRecord.previous) {
                                --coverage[old == 0 ? 5 : old - 1].count;
                            }
                        }
                    }
                }
            }
            CoverageRecord & record = coverage[j];
            GameCore::Unit::Instance * currentUnit = record.assigned;
            int currentUnitIndex = -1;
            if (currentUnit) {
                auto foundUnit = std::find(units.begin(), units.end(), currentUnit);
                if (foundUnit != units.end()) currentUnitIndex = static_cast<int>(foundUnit - units.begin());
            }
            record.assigned = unit;
            unsigned int numTurns = 0;
            GameCore::FixedPoint movesRemaining(0);
            if (unit->GetDomain() == record.domain &&
                unit->GetAiPlanner()->TurnsTo(record.location, numTurns, movesRemaining) && numTurns == 1) {
                ++record.count;
                if (unit->ExertsZOC()) {
                    if (record.next) {
                        ++coverage[j + 1 == 6 ? 0 : j + 1].count;
                    }
                    if (record.previous) {
                        ++coverage[j == 0 ? 5 : j - 1].count;
                    }
                }
            }
            return currentUnitIndex;
        };
        // Linux XP2 RVA 0x26f9070
        const auto knapsack = [](GameCore::GENERALIZEDASSIGNMENT_ALGORITHM::IntVector weights,
                                 GameCore::GENERALIZEDASSIGNMENT_ALGORITHM::IntVector profits,
                                 unsigned int capacity) {
            GameCore::GENERALIZEDASSIGNMENT_ALGORITHM::IntVector selected;
            selected.assign(weights.size(), 0);
            if (capacity) {
                int * bestProfit = std::max_element(profits.begin(), profits.end());
                if (bestProfit != profits.end() && *bestProfit > 0) {
                    int bestIndex = static_cast<int>(bestProfit - profits.begin());
                    selected[bestIndex] = 1;
                }
            }
            return selected;
        };
        // Linux XP2 RVA 0x26f8590
        const auto setup = [&units, &coverage, &assign](GameCore::GENERALIZEDASSIGNMENT_ALGORITHM::IntVector & result) {
            for (int j = 0; j < 6; ++j) {
                CoverageRecord & record = coverage[j];
                for (unsigned int i = 0; i < units.size(); ++i) {
                    if (units[i]->GetLocation() == record.location) {
                        assign(i, j, -1, 0);
                        result[i] = j;
                    }
                }
            }
        };
        GameCore::GENERALIZEDASSIGNMENT_ALGORITHM::IntVector assignments =
            GameCore::GENERALIZEDASSIGNMENT_ALGORITHM::generalized_assignment(
                units.size(), 6, setup, profit, unitWeight, plotCapacity, assign, knapsack, 3);

        bool unitMoved;
        do {
            unitMoved = false;
            for (int i = 0; i < 6; ++i) {
                CoverageRecord & record = coverage[i];
                if (!record.assigned) continue;
                const GameCore::Map::ComponentIDFixedVector & plotUnits =
                    map->GetUnits().GetUnits(record.location, record.assigned->GetLocationLayer());
                bool movingTarget = false;
                for (const GameCore::Player::ComponentID & plotUnitId : plotUnits) {
                    // Linux XP2 RVA 0x26f9160
                    if (std::find_if(coverage, coverage + 6, [plotUnitId](const CoverageRecord & other) {
                            return other.assigned && other.assigned->GetComponentID() == plotUnitId;
                        }) != coverage + 6) {
                        movingTarget = true;
                        break;
                    }
                }
                if (movingTarget) continue;
                GameCore::Unit::Instance * unit = record.assigned;
                const GameCore::PlotCoord unitStartLocation = unit->GetLocation();
                unit->SetProcessedTurn(true);
                GameCore::Unit::Operations::Manager::Edit().Add(
                    unit, GameCore::Unit::Operations::MoveTo::MakeRequest(record.location.x, record.location.y, 0x10),
                    GameCore::Unit::Operations::USE_REQUEST);
                if (unitStartLocation != unit->GetLocation()) {
                    unitMoved = true;
                    if (log) {
                        log->Message("%d, %d, %s, Operation Siege City, %s, From %d:%d, Goal: %d:%d, Move %d:%d",
                                     gameTurn, player.GetID(), op->GetOpDef().OpName.c_str(),
                                     unit->GetDefinition()->GetUnitType(), unitStartLocation.x, unitStartLocation.y,
                                     record.location.x, record.location.y, unit->GetLocation().x, unit->GetLocation().y);
                    }
                }
            }
        } while (unitMoved);
    }

    if (!district->IsBesieged()) return;
    for (unsigned int unitId : myUnits) {
        GameCore::Unit::Instance * unit = kMyUnitList.Find(unitId);
        if (!unit || !unit->CanMove() || unit->IsDelayedDeath() || unit->GetRange() <= 0) continue;
        GameCore::Unit::Operations::Request rangedAttack;
        GameCore::Unit::Operations::RangeAttack::MakeRequest(target, &rangedAttack);
        if (!GameCore::Unit::Operations::Manager::Get().CanStart(unit, rangedAttack, nullptr, false, nullptr)) continue;
        if (log) {
            log->Message("%d, %d, %s, Operation Siege City Attack, %s %d:%d",
                         gameTurn, player.GetID(), op->GetOpDef().OpName.c_str(), unit->GetDefinition()->GetUnitType(),
                         unit->GetLocation().x, unit->GetLocation().y);
        }
        GameCore::Unit::Operations::Manager::Edit().Add(
            unit, rangedAttack, GameCore::Unit::Operations::USE_REQUEST);
        unit->SetProcessedTurn(true);
    }
}

} // namespace GameCore::AI::BehaviorTree

namespace GameCore::AI {
extern AiTargetType TARGET_ENEMY_COMBAT_DISTRICT;
}

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26f4bc0
ACTION_STATE CanAlphaStrikeCityNode::Update(NodeData &, ACTION_STATE, bool,
                                             const GameCore::Player::Instance & owner,
                                             BehaviorTree & currentTree) {
    const GameCore::AI::Operation::Operation * op = currentTree.GetOperation();
    if (!op) return ACTION_STATE::BT_FAILURE;
    if (op->IsFinished()) return ACTION_STATE::BT_FAILURE;

    GameCore::PlotCoord goalLocation = op->GetTargetPoint();
    if (!goalLocation.IsValid()) return ACTION_STATE::BT_FAILURE;

    const GameCore::Player::CityID cityId =
        GameCore::Context::Globals::GetMap()->GetPlot(goalLocation)->GetCityAttributes().GetOwningCity();
    const auto & city = GameCore::City::CManager::GetCity(cityId);
    if (!city) return ACTION_STATE::BT_FAILURE;

    GameCore::Player::DistrictID cityCenterId = city->GetDistrict().GetComponentID();
    const GameCore::Map::Instance * const map = GameCore::Context::Globals::GetMap();
    (void)map;

    int expectedGarrisonDamage = 0;
    for (const GameCore::AI::Operation::OperationTeam & team : *op) {
        ::Types::Vector<const GameCore::Unit::Instance *, ::Types::LinearAlloc::Default<1, 0> > teamUnits;
        teamUnits.reserve(team.size());

        for (const unsigned int & unitId : team) {
            const auto & unit = owner.GetUnits().Find(unitId);
            if (unit && !unit->IsDelayedDeath() && unit->CanMove()) {
                if (unit->GetAiPlanner()) {
                    const auto * cityTarget = unit->GetAiPlanner()->TargetInfo(
                        cityCenterId, GameCore::AI::TARGET_ENEMY_COMBAT_DISTRICT);
                    if (cityTarget && cityTarget->NumAttackPositions > 0) {
                        const int bestDamage = *std::max_element(
                            cityTarget->ExpectedDamage,
                            cityTarget->ExpectedDamage + cityTarget->NumAttackPositions);
                        expectedGarrisonDamage = static_cast<int>(
                            static_cast<unsigned int>(expectedGarrisonDamage) +
                            static_cast<unsigned int>(bestDamage));
                    }
                }
                teamUnits.push_back(unit);
            }
        }
    }

    if (expectedGarrisonDamage >= 0.5f * (
            city->GetDistrict().GetMaxDamage(GameCore::DefenseTypes::DISTRICT_DEFENSE_GARRISON) -
            city->GetDistrict().GetDamage(GameCore::DefenseTypes::DISTRICT_DEFENSE_GARRISON)))
        return ACTION_STATE::BT_SUCCESS;

    return ACTION_STATE::BT_FAILURE;
}

} // namespace GameCore::AI::BehaviorTree

#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/NodeDataStructs.h"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26f4ba0
const char* IsCityThreatenedNode::Log(const NodeData&, ACTION_STATE result, const BehaviorTree&, ::String::Basic&) {
    return result == ACTION_STATE::BT_SUCCESS ? "City under threat" : "City safe";
}

// Linux XP2 RVA 0x26f4ea0
const char* CanAlphaStrikeCityNode::Log(const NodeData&, ACTION_STATE result, const BehaviorTree&, ::String::Basic&) {
    return result == ACTION_STATE::BT_SUCCESS ? "Can Alpha Strike" : "No Alpha";
}

// Linux XP2 RVA 0x26f5590
const char* OperationAirstrikeCityNode::Log(const NodeData& data, ACTION_STATE, const BehaviorTree&, ::String::Basic& output) {
    if (data.OperationAirAssault.ContractId) output.Format("Contract %d", data.OperationAirAssault.ContractId);
    return output.c_str();
}

// Linux XP2 RVA 0x26f6350
const char* OperationGarrisonCityNode::Log(const NodeData&, ACTION_STATE, const BehaviorTree&, ::String::Basic& output) {
    return output.c_str();
}

// Linux XP2 RVA 0x26f6a80
const char* OperationPillageCityNode::Log(const NodeData&, ACTION_STATE, const BehaviorTree&, ::String::Basic& output) {
    return output.c_str();
}

// Linux XP2 RVA 0x26f7680
const char* OperationSiegeCityNode::Log(const NodeData&, ACTION_STATE, const BehaviorTree&, ::String::Basic& output) {
    return output.c_str();
}

} // namespace GameCore::AI::BehaviorTree
