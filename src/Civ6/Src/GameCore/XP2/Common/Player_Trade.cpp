#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/Enum.inl"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Homeland.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/OperationEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Operations_Types.h"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Route.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/BehaviorTreePriority.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Configuration.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EditGame.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/Improvement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementTerritory.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementBuild.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementDefense.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.parts/Terrain.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitAiInfoCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.parts/Yield.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/TreasuryAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditDiplomacy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/CultureAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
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
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "Reconstruction/src/String/Base.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/Buffer.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_Array.parts/StaticArray.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/Improvement.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.parts/Terrain.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.parts/Yield.auto.inl"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/OldPromiseData_Do_Not_Use.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/PromiseData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.inl"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include "Reconstruction/auto/Serialization/Functions.inl"
#include "Reconstruction/auto/Serialization/IStream.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Discussion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiScoutUse.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resolution.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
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
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.parts/Instance.inl"
#include "Reconstruction/src/GameCore/Definition/GrievanceEra.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.parts/EraReferences.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.parts/Era.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Route.parts/Route.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitCombatRange.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitSettlement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitMeleeStrength.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitEvangelize.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitMaintenance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitPseudoYield.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitProductionTraits.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitTypeHash.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/UrbanDefenses.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/CitiesOwner.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/Culture.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.parts/Units.inl"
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
#include "CivTech/Libs/FileSystem/Common/Path_Buffer.inl"
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.inl"
#include "CivTech/Libs/Platform/Common/Platform_Atomics.inl"
#include "CivTech/Libs/String/Common/String_Palette.inl"
#include "CivTech/Libs/Types/Types_BlockAllocator.parts/BlockAllocator.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/BufferVector.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/ConstHashTableForwardIterator.inl"
#include "CivTech/Libs/Types/Types_List.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashMap.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashTable.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashTableForwardIterator.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/FixedBuffer.inl"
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
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.parts/Era.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Route.parts/Route.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParameters.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/BeliefYield.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/BuildingFavor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/CultureBombTrigger.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/FeatureUnlock.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/GreatWorkObjectTourismModifier.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/PolicyFavor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/ReligionBuildingYieldModifier.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/TourismIntoFavor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.parts/Units.auto.inl"
#include "Reconstruction/auto/GameCore/Reporting/Notification/Functions.inl"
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
#include "Reconstruction/src/FAutoVariableArithmetic.inl"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Route.h"
#include "Reconstruction/inc/GameCore/Definitions/GetImprovementDefinitions.hpp"
#include "Reconstruction/inc/GameCore/Definitions/GetTerrainDefinitions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Route_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.inl"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Trade.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/src/Localization/Functions.hpp"

namespace Serialization {

using TradeYields = GameCore::IndexList<FixedPointT<8>,
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>,
    &GameCore::Definitions::GetYieldDefinitions, void>;

static const int CurrentVersion = 35;

// Linux XP2 RVA 0x2b92910
OStream& operator<<(OStream& stream, const GameCore::Player::Trade& value) {
    stream << CurrentVersion;

    const GameCore::PlayerTypes player = value.m_pPlayer != nullptr
        ? value.GetPlayer().GetID() : static_cast<GameCore::PlayerTypes>(-1);
    EnumToStream<GameCore::PlayerTypes>(stream, player);

    stream << value.m_iOutgoingRouteCapacity;
    stream << value.m_iNotifiedOutgoingRouteCapacity;
    stream << value.m_iExtraRouteRange;
    stream << value.m_iImprovedRouteLevel;
    stream << value.m_iImmediateTradingPostCount;
    stream << value.m_iGainTilesEnRouteRadius;
    stream << value.m_iAnyonePlunderFavor;
    stream << value.m_iAnyoneTradeToFavor;
    stream << value.m_iExtraLandRangeRefuel;
    stream << value.m_iExtraWaterRangeRefuel;
    stream << value.m_iFreeTechBoostFirstTradingPostEachCiv;
    stream << value.m_iFreeCivicBoostFirstTradingPostEachCiv;
    stream << value.m_iTradeRouteCapacityIncreaseOnMeeting;
    stream << value.m_iForbidLandRouteDomestic;
    stream << value.m_iForbidLandRouteInternational;
    stream << value.m_vbCivReceivedCivicBoostFirstTradingPost;
    stream << value.m_vbCivReceivedTechBoostFirstTradingPost;

    WriteIndexHashArray(stream, value.m_axFlatYieldBonus.get().begin(),
                        GameCore::Definitions::GetYieldDefinitions());
    WriteIndexHashArray(stream, value.m_axFlatYieldBonusForDomestic.get().begin(),
                        GameCore::Definitions::GetYieldDefinitions());
    WriteIndexHashArray(stream, value.m_axFlatYieldBonusForCityState.get().begin(),
                        GameCore::Definitions::GetYieldDefinitions());
    WriteIndexHashArray(stream, value.m_axFlatYieldBonusForInternational.get().begin(),
                        GameCore::Definitions::GetYieldDefinitions());
    WriteIndexHashArray(stream, value.m_axFlatYieldBonusForIntercontinentalDomestic.get().begin(),
                        GameCore::Definitions::GetYieldDefinitions());
    WriteIndexHashArray(stream, value.m_axFlatYieldBonusForIntercontinentalInternational.get().begin(),
                        GameCore::Definitions::GetYieldDefinitions());
    WriteIndexHashArray(stream, value.m_axFlatYieldBonusForCulturalDominance.get().begin(),
                        GameCore::Definitions::GetYieldDefinitions());
    WriteIndexHashArray(stream, value.m_axYieldBonusForDistrictsCityState.get().begin(),
                        GameCore::Definitions::GetYieldDefinitions());
    WriteIndexHashArray(stream, value.m_axOriginYieldForAllyRoute.get().begin(),
                        GameCore::Definitions::GetYieldDefinitions());
    WriteIndexHashArray(stream, value.m_axDestinationYieldForAllyRoute.get().begin(),
                        GameCore::Definitions::GetYieldDefinitions());
    WriteIndexHashArray(stream, value.m_axOriginYieldForSuzerainRoute.get().begin(),
                        GameCore::Definitions::GetYieldDefinitions());
    WriteIndexHashArray(stream, value.m_axDestinationYieldForSuzerainRoute.get().begin(),
                        GameCore::Definitions::GetYieldDefinitions());
    WriteIndexHashArray(stream, value.m_axFlatYieldBonusToOthers.get().begin(),
                        GameCore::Definitions::GetYieldDefinitions());

    stream << value.m_iTechsCivicsPerYield;
    WriteIndexHashArray(stream,
                        value.m_axPerSpecialtyDistrictYieldBonusForDomestic.get().begin(),
                        GameCore::Definitions::GetYieldDefinitions());
    WriteIndexHashArray(stream, value.m_axYieldBonusPerTradingPostInForeignCity.get().begin(),
                        GameCore::Definitions::GetYieldDefinitions());
    WriteIndexHashArray(stream, value.m_axYieldBonusPerTradingPostInOwnCity.get().begin(),
                        GameCore::Definitions::GetYieldDefinitions());
    WriteIndexHashArray(stream, value.m_axYieldBonusPerPathTile.get().begin(),
                        GameCore::Definitions::GetYieldDefinitions());
    WriteIndexHashArray(stream, value.m_axYieldBonusPerFollower.get().begin(),
                        GameCore::Definitions::GetYieldDefinitions());
    WriteIndexHashArray(stream, value.m_axInternationalYieldModifier.get().begin(),
                        GameCore::Definitions::GetYieldDefinitions());
    WriteIndexHashArray(stream, value.m_axOriginYieldModifier.get().begin(),
                        GameCore::Definitions::GetYieldDefinitions());
    WriteIndexHashArray(stream, value.m_axDestinationYieldModifier.get().begin(),
                        GameCore::Definitions::GetYieldDefinitions());

    for (const TradeYields& mYieldType : value.m_axFlatYieldBonusPerPlayer.get())
        stream << mYieldType;
    WriteIndexHashArray(stream,
                        value.m_axFlatOriginYieldPerImprovementAtDestination.get().begin(),
                        GameCore::Definitions::GetImprovementDefinitions());
    WriteIndexHashArray(stream,
                        value.m_axFlatDestinationYieldPerImprovementAtDestination.get().begin(),
                        GameCore::Definitions::GetImprovementDefinitions());
    WriteIndexHashArray(stream,
                        value.m_axFlatInternationalYieldPerImprovementAtOrigin.get().begin(),
                        GameCore::Definitions::GetImprovementDefinitions());
    WriteIndexHashArray(stream,
                        value.m_axPerSpecialtyDistrictYieldBonusForInternational.get().begin(),
                        GameCore::Definitions::GetYieldDefinitions());
    WriteIndexHashArray(stream, value.m_axFlatOriginYieldPerTerrainForDomestic.get().begin(),
                        GameCore::Definitions::GetTerrainDefinitions());
    WriteIndexHashArray(stream, value.m_axFlatDestinationYieldPerTerrainForDomestic.get().begin(),
                        GameCore::Definitions::GetTerrainDefinitions());
    WriteIndexHashArray(stream, value.m_axFlatOriginYieldPerTerrainForInternational.get().begin(),
                        GameCore::Definitions::GetTerrainDefinitions());
    WriteIndexHashArray(stream, value.m_axFlatDestinationYieldPerTerrainForInternational.get().begin(),
                        GameCore::Definitions::GetTerrainDefinitions());
    stream << value.m_iInternationalMajorsTradeDisabledCount;
    stream << value.m_iInternationalMinorsTradeDisabledCount;
    stream << value.m_iDomesticTradeDisabledCount;
    return stream;
}

// Linux XP2 RVA 0x2b92f00
IStream& operator>>(IStream& stream, GameCore::Player::Trade& value) {
    int iVersion;
    stream >> iVersion;

    GameCore::PlayerTypes player = static_cast<GameCore::PlayerTypes>(-1);
    EnumFromStream<GameCore::PlayerTypes>(stream, player);
    value.Initialize(&GameCore::Context::Globals::GetPlayer(player));

    stream >> value.m_iOutgoingRouteCapacity;
    ReadVersioned(stream, value.m_iNotifiedOutgoingRouteCapacity.edit(), iVersion, 9,
                  value.m_iOutgoingRouteCapacity.get());
    ReadVersioned(stream, value.m_iExtraRouteRange.edit(), iVersion, 2, 0);
    ReadVersioned(stream, value.m_iImprovedRouteLevel.edit(), iVersion, 10, 0);
    ReadVersioned(stream, value.m_iImmediateTradingPostCount.edit(), iVersion, 14, 0);
    ReadVersioned(stream, value.m_iGainTilesEnRouteRadius.edit(), iVersion, 15, 0);
    ReadVersioned(stream, value.m_iAnyonePlunderFavor.edit(), iVersion, 21, 0);
    ReadVersioned(stream, value.m_iAnyoneTradeToFavor.edit(), iVersion, 22, 0);
    ReadVersioned(stream, value.m_iExtraLandRangeRefuel.edit(), iVersion, 2, 0);
    ReadVersioned(stream, value.m_iExtraWaterRangeRefuel.edit(), iVersion, 2, 0);
    ReadVersioned(stream, value.m_iFreeTechBoostFirstTradingPostEachCiv.edit(), iVersion, 24, 0);
    ReadVersioned(stream, value.m_iFreeCivicBoostFirstTradingPostEachCiv.edit(), iVersion, 29, 0);
    ReadVersioned(stream, value.m_iTradeRouteCapacityIncreaseOnMeeting.edit(), iVersion, 28, 0);
    ReadVersioned(stream, value.m_iForbidLandRouteDomestic.edit(), iVersion, 26, 0);
    ReadVersioned(stream, value.m_iForbidLandRouteInternational.edit(), iVersion, 26, 0);
    ReadVersioned(stream, value.m_vbCivReceivedCivicBoostFirstTradingPost.edit(), iVersion, 35,
                  value.m_vbCivReceivedCivicBoostFirstTradingPost.get());
    ReadVersioned(stream, value.m_vbCivReceivedTechBoostFirstTradingPost.edit(), iVersion, 35,
                  value.m_vbCivReceivedTechBoostFirstTradingPost.get());

    ReadIndexHashArray(stream, value.m_axFlatYieldBonus.edit().begin(),
                       GameCore::Definitions::GetYieldDefinitions());
    ReadIndexHashArray(stream, value.m_axFlatYieldBonusForDomestic.edit().begin(),
                       GameCore::Definitions::GetYieldDefinitions());
    ReadIndexHashArrayVersioned(stream, value.m_axFlatYieldBonusForCityState.edit().begin(),
                                GameCore::Definitions::GetYieldDefinitions(), iVersion, 30, 0);
    ReadIndexHashArray(stream, value.m_axFlatYieldBonusForInternational.edit().begin(),
                       GameCore::Definitions::GetYieldDefinitions());
    ReadIndexHashArrayVersioned(
        stream, value.m_axFlatYieldBonusForIntercontinentalDomestic.edit().begin(),
        GameCore::Definitions::GetYieldDefinitions(), iVersion, 5, 0);
    ReadIndexHashArrayVersioned(
        stream, value.m_axFlatYieldBonusForIntercontinentalInternational.edit().begin(),
        GameCore::Definitions::GetYieldDefinitions(), iVersion, 5, 0);
    ReadIndexHashArrayVersioned(stream, value.m_axFlatYieldBonusForCulturalDominance.edit().begin(),
                                GameCore::Definitions::GetYieldDefinitions(), iVersion, 34, 0);
    ReadIndexHashArrayVersioned(stream, value.m_axYieldBonusForDistrictsCityState.edit().begin(),
                                GameCore::Definitions::GetYieldDefinitions(), iVersion, 6, 0);
    ReadIndexHashArrayVersioned(stream, value.m_axOriginYieldForAllyRoute.edit().begin(),
                                GameCore::Definitions::GetYieldDefinitions(), iVersion, 8, 0);
    ReadIndexHashArrayVersioned(stream, value.m_axDestinationYieldForAllyRoute.edit().begin(),
                                GameCore::Definitions::GetYieldDefinitions(), iVersion, 8, 0);
    ReadIndexHashArrayVersioned(stream, value.m_axOriginYieldForSuzerainRoute.edit().begin(),
                                GameCore::Definitions::GetYieldDefinitions(), iVersion, 33, 0);
    ReadIndexHashArrayVersioned(stream, value.m_axDestinationYieldForSuzerainRoute.edit().begin(),
                                GameCore::Definitions::GetYieldDefinitions(), iVersion, 33, 0);
    ReadIndexHashArray(stream, value.m_axFlatYieldBonusToOthers.edit().begin(),
                       GameCore::Definitions::GetYieldDefinitions());
    ReadVersioned(stream, value.m_iTechsCivicsPerYield.edit(), iVersion, 3, 0);

    ReadIndexHashArrayVersioned(
        stream, value.m_axPerSpecialtyDistrictYieldBonusForDomestic.edit().begin(),
        GameCore::Definitions::GetYieldDefinitions(), iVersion, 4, 0);
    ReadIndexHashArrayVersioned(stream, value.m_axYieldBonusPerTradingPostInForeignCity.edit().begin(),
                                GameCore::Definitions::GetYieldDefinitions(), iVersion, 7, 0);
    ReadIndexHashArrayVersioned(stream, value.m_axYieldBonusPerTradingPostInOwnCity.edit().begin(),
                                GameCore::Definitions::GetYieldDefinitions(), iVersion, 7, 0);
    ReadIndexHashArrayVersioned(stream, value.m_axYieldBonusPerPathTile.edit().begin(),
                                GameCore::Definitions::GetYieldDefinitions(), iVersion, 25, 0);
    ReadIndexHashArrayVersioned(stream, value.m_axYieldBonusPerFollower.edit().begin(),
                                GameCore::Definitions::GetYieldDefinitions(), iVersion, 32, 0);
    ReadIndexHashArrayVersioned(stream, value.m_axInternationalYieldModifier.edit().begin(),
                                GameCore::Definitions::GetYieldDefinitions(), iVersion, 27, 1);
    ReadIndexHashArrayVersioned(stream, value.m_axOriginYieldModifier.edit().begin(),
                                GameCore::Definitions::GetYieldDefinitions(), iVersion, 18, 1);
    ReadIndexHashArrayVersioned(stream, value.m_axDestinationYieldModifier.edit().begin(),
                                GameCore::Definitions::GetYieldDefinitions(), iVersion, 18, 1);

    if (iVersion == 11) {
        eastl::vector<short> dummy;
        stream >> dummy;
    }

    for (TradeYields& mYieldType : value.m_axFlatYieldBonusPerPlayer.edit())
        ReadVersioned(stream, mYieldType, iVersion, 12, TradeYields(GameCore::FixedPoint(0)));

    if (iVersion < 17) {
        for (TradeYields& mYieldType : value.m_axFlatOriginYieldPerImprovementAtDestination.edit())
            ReadVersioned(stream, mYieldType, iVersion, 16, TradeYields(GameCore::FixedPoint(0)));
        for (TradeYields& mYieldType : value.m_axFlatDestinationYieldPerImprovementAtDestination.edit())
            ReadVersioned(stream, mYieldType, iVersion, 16, TradeYields(GameCore::FixedPoint(0)));
    }

    ReadIndexHashArrayVersioned(
        stream, value.m_axFlatOriginYieldPerImprovementAtDestination.edit().begin(),
        GameCore::Definitions::GetImprovementDefinitions(), iVersion, 17,
        TradeYields(GameCore::FixedPoint(0)));
    ReadIndexHashArrayVersioned(
        stream, value.m_axFlatDestinationYieldPerImprovementAtDestination.edit().begin(),
        GameCore::Definitions::GetImprovementDefinitions(), iVersion, 17,
        TradeYields(GameCore::FixedPoint(0)));
    ReadIndexHashArrayVersioned(
        stream, value.m_axFlatInternationalYieldPerImprovementAtOrigin.edit().begin(),
        GameCore::Definitions::GetImprovementDefinitions(), iVersion, 31,
        TradeYields(GameCore::FixedPoint(0)));
    ReadIndexHashArrayVersioned(
        stream, value.m_axPerSpecialtyDistrictYieldBonusForInternational.edit().begin(),
        GameCore::Definitions::GetYieldDefinitions(), iVersion, 13, 0);
    ReadIndexHashArrayVersioned(stream, value.m_axFlatOriginYieldPerTerrainForDomestic.edit().begin(),
                                GameCore::Definitions::GetTerrainDefinitions(), iVersion, 20,
                                TradeYields(GameCore::FixedPoint(0)));
    ReadIndexHashArrayVersioned(
        stream, value.m_axFlatDestinationYieldPerTerrainForDomestic.edit().begin(),
        GameCore::Definitions::GetTerrainDefinitions(), iVersion, 20,
        TradeYields(GameCore::FixedPoint(0)));
    ReadIndexHashArrayVersioned(
        stream, value.m_axFlatOriginYieldPerTerrainForInternational.edit().begin(),
        GameCore::Definitions::GetTerrainDefinitions(), iVersion, 19,
        TradeYields(GameCore::FixedPoint(0)));
    ReadIndexHashArrayVersioned(
        stream, value.m_axFlatDestinationYieldPerTerrainForInternational.edit().begin(),
        GameCore::Definitions::GetTerrainDefinitions(), iVersion, 19,
        TradeYields(GameCore::FixedPoint(0)));
    ReadVersioned(stream, value.m_iInternationalMajorsTradeDisabledCount.edit(), iVersion, 23, 0);
    ReadVersioned(stream, value.m_iInternationalMinorsTradeDisabledCount.edit(), iVersion, 23, 0);
    ReadVersioned(stream, value.m_iDomesticTradeDisabledCount.edit(), iVersion, 23, 0);
    return stream;
}

// Linux XP2 RVA 0x2b980f0
template IStream& ReadVersioned(IStream&, eastl::vector<bool>&, int, int&&, const eastl::vector<bool>&);

// Linux XP2 RVA 0x2b98240
template IStream& ReadVersioned(IStream&, TradeYields&, int, int&&, TradeYields&&);

} // namespace Serialization

namespace GameCore::Player {

// Linux XP2 RVA 0x2b93ea0
Trade::Trade()
    : m_syncArchive(*this, "Player::Trade", AutoVariable::GetSyncManager()),
      m_iOutgoingRouteCapacity("m_iOutgoingRouteCapacity", m_syncArchive),
      m_iNotifiedOutgoingRouteCapacity("m_iNotifiedOutgoingRouteCapacity", m_syncArchive),
      m_iExtraRouteRange("m_iExtraRouteRange", m_syncArchive),
      m_iImprovedRouteLevel("m_iImprovedRouteLevel", m_syncArchive),
      m_iImmediateTradingPostCount("m_iImmediateTradingPostCount", m_syncArchive),
      m_iExtraLandRangeRefuel("m_iExtraLandRangeRefuel", m_syncArchive),
      m_iExtraWaterRangeRefuel("m_iExtraWaterRangeRefuel", m_syncArchive),
      m_iFreeTechBoostFirstTradingPostEachCiv("m_iFreeTechBoostFirstTradingPostEachCiv", m_syncArchive),
      m_iFreeCivicBoostFirstTradingPostEachCiv("m_iFreeCivicBoostFirstTradingPostEachCiv", m_syncArchive),
      m_iTradeRouteCapacityIncreaseOnMeeting("m_iTradeRouteCapacityIncreaseOnMeeting", m_syncArchive),
      m_iForbidLandRouteDomestic("m_iForbidLandRouteDomestic", m_syncArchive),
      m_iForbidLandRouteInternational("m_iForbidLandRouteInternational", m_syncArchive),
      m_vbCivReceivedCivicBoostFirstTradingPost("m_vbCivReceivedCivicBoostFirstTradingPost", m_syncArchive),
      m_vbCivReceivedTechBoostFirstTradingPost("m_vbCivReceivedTechBoostFirstTradingPost", m_syncArchive),
      m_axFlatYieldBonus("m_axFlatYieldBonus", m_syncArchive),
      m_axFlatYieldBonusForDomestic("m_axFlatYieldBonusForDomestic", m_syncArchive),
      m_axFlatYieldBonusForCityState("m_axFlatYieldBonusForCityState", m_syncArchive),
      m_axPerSpecialtyDistrictYieldBonusForDomestic("m_axPerSpecialtyDistrictYieldBonusForDomestic", m_syncArchive),
      m_axPerSpecialtyDistrictYieldBonusForInternational("m_axPerSpecialtyDistrictYieldBonusForInternational", m_syncArchive),
      m_axFlatYieldBonusForInternational("m_axFlatYieldBonusForInternational", m_syncArchive),
      m_axFlatYieldBonusForIntercontinentalDomestic("m_axFlatYieldBonusForIntercontinentalDomestic", m_syncArchive),
      m_axFlatYieldBonusForIntercontinentalInternational("m_axFlatYieldBonusForIntercontinentalInternational", m_syncArchive),
      m_axFlatYieldBonusForCulturalDominance("m_axFlatYieldBonusForCulturalDominance", m_syncArchive),
      m_axYieldBonusForDistrictsCityState("m_axYieldBonusForDistrictsCityState", m_syncArchive),
      m_axOriginYieldForAllyRoute("m_axOriginYieldForAllyRoute", m_syncArchive),
      m_axDestinationYieldForAllyRoute("m_axDestinationYieldForAllyRoute", m_syncArchive),
      m_axOriginYieldForSuzerainRoute("m_axOriginYieldForSuzerainRoute", m_syncArchive),
      m_axDestinationYieldForSuzerainRoute("m_axDestinationYieldForSuzerainRoute", m_syncArchive),
      m_axFlatYieldBonusToOthers("m_axFlatYieldBonusToOthers", m_syncArchive),
      m_iTechsCivicsPerYield("m_iTechsCivicsPerYield", m_syncArchive),
      m_axYieldBonusPerTradingPostInForeignCity("m_axYieldBonusPerTradingPostInForeignCity", m_syncArchive),
      m_axYieldBonusPerTradingPostInOwnCity("m_axYieldBonusPerTradingPostInOwnCity", m_syncArchive),
      m_axYieldBonusPerPathTile("m_axYieldBonusPerPathTile", m_syncArchive),
      m_axYieldBonusPerFollower("m_axYieldBonusPerFollower", m_syncArchive),
      m_axInternationalYieldModifier("m_axInternationalYieldModifier", m_syncArchive),
      m_axOriginYieldModifier("m_axOriginYieldModifier", m_syncArchive),
      m_axDestinationYieldModifier("m_axDestinationYieldModifier", m_syncArchive),
      m_axFlatYieldBonusPerPlayer("m_axFlatYieldBonusPerPlayer", m_syncArchive),
      m_axFlatOriginYieldPerImprovementAtDestination("m_axFlatOriginYieldPerImprovementAtDestination", m_syncArchive),
      m_axFlatDestinationYieldPerImprovementAtDestination("m_axFlatDestinationYieldPerImprovementAtDestination", m_syncArchive),
      m_axFlatInternationalYieldPerImprovementAtOrigin("m_axFlatInternationalYieldPerImprovementAtOrigin", m_syncArchive),
      m_axFlatOriginYieldPerTerrainForDomestic("m_axFlatOriginYieldPerTerrainForDomestic", m_syncArchive),
      m_axFlatDestinationYieldPerTerrainForDomestic("m_axFlatDestinationYieldPerTerrainForDomestic", m_syncArchive),
      m_axFlatOriginYieldPerTerrainForInternational("m_axFlatOriginYieldPerTerrainForInternational", m_syncArchive),
      m_axFlatDestinationYieldPerTerrainForInternational("m_axFlatDestinationYieldPerTerrainForInternational", m_syncArchive),
      m_iGainTilesEnRouteRadius("m_iGainTilesEnRouteRadius", m_syncArchive),
      m_iAnyonePlunderFavor("m_iAnyonePlunderFavor", m_syncArchive),
      m_iAnyoneTradeToFavor("m_iAnyoneTradeToFavor", m_syncArchive),
      m_iInternationalMajorsTradeDisabledCount("m_iInternationalMajorsTradeDisabledCount", m_syncArchive),
      m_iInternationalMinorsTradeDisabledCount("m_iInternationalMinorsTradeDisabledCount", m_syncArchive),
      m_iDomesticTradeDisabledCount("m_iDomesticTradeDisabledCount", m_syncArchive),
      m_pPlayer(nullptr) {
    Reset();
}

// Linux XP2 RVA 0x2b95270
void Trade::Reset() {
    m_iOutgoingRouteCapacity = 0;
    m_iNotifiedOutgoingRouteCapacity = 0;
    m_iExtraRouteRange = 0;
    m_iImprovedRouteLevel = 0;
    m_iImmediateTradingPostCount = 0;
    m_iGainTilesEnRouteRadius = 0;
    m_iAnyonePlunderFavor = 0;
    m_iAnyoneTradeToFavor = 0;
    m_iExtraLandRangeRefuel = 0;
    m_iExtraWaterRangeRefuel = 0;
    m_iFreeTechBoostFirstTradingPostEachCiv = 0;
    m_iFreeCivicBoostFirstTradingPostEachCiv = 0;
    m_iTradeRouteCapacityIncreaseOnMeeting = 0;
    m_iForbidLandRouteDomestic = 0;
    m_iForbidLandRouteInternational = 0;

    m_vbCivReceivedCivicBoostFirstTradingPost.edit().clear();
    m_vbCivReceivedCivicBoostFirstTradingPost.edit().resize(64, false);
    m_vbCivReceivedTechBoostFirstTradingPost.edit().clear();
    m_vbCivReceivedTechBoostFirstTradingPost.edit().resize(64, false);

    const uint uiNumYields = Definitions::GetYieldDefinitions().GetCount();
    m_axFlatYieldBonus.edit().assign(uiNumYields, FixedPoint(0));
    m_axFlatYieldBonusForDomestic.edit().assign(uiNumYields, FixedPoint(0));
    m_axFlatYieldBonusForCityState.edit().assign(uiNumYields, FixedPoint(0));
    m_axPerSpecialtyDistrictYieldBonusForDomestic.edit().assign(uiNumYields, FixedPoint(0));
    m_axPerSpecialtyDistrictYieldBonusForInternational.edit().assign(uiNumYields, FixedPoint(0));
    m_axFlatYieldBonusForInternational.edit().assign(uiNumYields, FixedPoint(0));
    m_axFlatYieldBonusForIntercontinentalDomestic.edit().assign(uiNumYields, FixedPoint(0));
    m_axFlatYieldBonusForIntercontinentalInternational.edit().assign(uiNumYields, FixedPoint(0));
    m_axFlatYieldBonusForCulturalDominance.edit().assign(uiNumYields, FixedPoint(0));
    m_axYieldBonusForDistrictsCityState.edit().assign(uiNumYields, FixedPoint(0));
    m_axOriginYieldForAllyRoute.edit().assign(uiNumYields, FixedPoint(0));
    m_axDestinationYieldForAllyRoute.edit().assign(uiNumYields, FixedPoint(0));
    m_axOriginYieldForSuzerainRoute.edit().assign(uiNumYields, FixedPoint(0));
    m_axDestinationYieldForSuzerainRoute.edit().assign(uiNumYields, FixedPoint(0));
    m_axFlatYieldBonusToOthers.edit().assign(uiNumYields, FixedPoint(0));
    m_iTechsCivicsPerYield = 0;
    m_axYieldBonusPerTradingPostInForeignCity.edit().assign(uiNumYields, FixedPoint(0));
    m_axYieldBonusPerTradingPostInOwnCity.edit().assign(uiNumYields, FixedPoint(0));
    m_axYieldBonusPerPathTile.edit().assign(uiNumYields, FixedPoint(0));
    m_axYieldBonusPerFollower.edit().assign(uiNumYields, FixedPoint(0));
    m_axInternationalYieldModifier.edit().assign(uiNumYields, FixedPoint(1));
    m_axOriginYieldModifier.edit().assign(uiNumYields, FixedPoint(1));
    m_axDestinationYieldModifier.edit().assign(uiNumYields, FixedPoint(1));

    m_axFlatYieldBonusPerPlayer.edit().resize(64);
    for (auto& item : m_axFlatYieldBonusPerPlayer.edit()) item.Reset(FixedPoint(0));

    const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>& xImprovementDefs =
        Definitions::GetImprovementDefinitions();
    m_axFlatOriginYieldPerImprovementAtDestination.edit().resize(xImprovementDefs.size());
    for (auto& item : m_axFlatOriginYieldPerImprovementAtDestination.edit()) item.Reset(FixedPoint(0));
    m_axFlatDestinationYieldPerImprovementAtDestination.edit().resize(xImprovementDefs.size());
    for (auto& item : m_axFlatDestinationYieldPerImprovementAtDestination.edit()) item.Reset(FixedPoint(0));
    m_axFlatInternationalYieldPerImprovementAtOrigin.edit().resize(xImprovementDefs.size());
    for (auto& item : m_axFlatInternationalYieldPerImprovementAtOrigin.edit()) item.Reset(FixedPoint(0));

    const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>& xTerrainDefs =
        Definitions::GetTerrainDefinitions();
    m_axFlatOriginYieldPerTerrainForDomestic.edit().resize(xTerrainDefs.size());
    for (auto& item : m_axFlatOriginYieldPerTerrainForDomestic.edit()) item.Reset(FixedPoint(0));
    m_axFlatDestinationYieldPerTerrainForDomestic.edit().resize(xTerrainDefs.size());
    for (auto& item : m_axFlatDestinationYieldPerTerrainForDomestic.edit()) item.Reset(FixedPoint(0));
    m_axFlatOriginYieldPerTerrainForInternational.edit().resize(xTerrainDefs.size());
    for (auto& item : m_axFlatOriginYieldPerTerrainForInternational.edit()) item.Reset(FixedPoint(0));
    m_axFlatDestinationYieldPerTerrainForInternational.edit().resize(xTerrainDefs.size());
    for (auto& item : m_axFlatDestinationYieldPerTerrainForInternational.edit()) item.Reset(FixedPoint(0));

    m_iInternationalMajorsTradeDisabledCount = 0;
    m_iInternationalMinorsTradeDisabledCount = 0;
    m_iDomesticTradeDisabledCount = 0;
}

// Linux XP2 RVA 0x2b97ae0
void Trade::OnPlayerEraChanged(GameCore::Player::Instance * player, GameCore::EraTypes era) {
    if (!player) return;
    if (player->GetID() != GetPlayer().GetID()) return;

    for (GameCore::Definition::Route * const pkRouteInfo : Definitions::GetRouteDefinitions()) {
        if (!pkRouteInfo) continue;
        const GameCore::Definition::Era * const pkPrereqEraInfo = pkRouteInfo->GetPrereqEraReference();
        if (!pkPrereqEraInfo) continue;
        if (static_cast<uint32>(era) != pkPrereqEraInfo->GetCollectionIndex()) continue;

        GameCore::Map::Instance * pkMap = Context::Globals::EditMap();
        if (!pkMap) continue;

        pkMap->GetRouteBuilder().UpgradePlayerRoutes(GetPlayer().GetID());
        const GameCore::Game::Capabilities::Manager * pCapabilities =
            Context::Globals::GetContext()->GetCapabilities();
        if (pCapabilities->HasCapability(0x1ea085e4u)) {
            Localization::String szMessage = Localization::Lookup("LOC_NOTIFICATION_ROADS_UPGRADED_MESSAGE");
            Localization::String szSummary = Localization::Lookup("LOC_NOTIFICATION_ROADS_UPGRADED_SUMMARY");
            szSummary << pkRouteInfo->GetName() << pkRouteInfo->GetMovementCost();
            Reporting::Notification::Send(
                GetPlayer().GetID(), 0x5c608b27u,
                ComponentID(player->GetID(), 0, ComponentID::PLAYER), szMessage, szSummary);
        }
        return;
    }
}

// Linux XP2 RVA 0x2b95c40
void Trade::Uninitialize() {
    m_syncArchive.SetID(0xffffffffu);
}

// Linux XP2 RVA 0x2b95dc0
int Trade::GetOutgoingRouteCapacity() const {
    return m_iOutgoingRouteCapacity.get();
}

// Linux XP2 RVA 0x2b95f00
int Trade::GetImprovedRouteLevel() const {
    return m_iImprovedRouteLevel.get();
}

// Linux XP2 RVA 0x2b96040
bool Trade::IsInternationalMajorsTradeDisabled() const {
    return m_iInternationalMajorsTradeDisabledCount.get() > 0;
}

// Linux XP2 RVA 0x2b960c0
bool Trade::IsInternationalMinorsTradeDisabled() const {
    return m_iInternationalMinorsTradeDisabledCount.get() > 0;
}

// Linux XP2 RVA 0x2b96140
bool Trade::IsDomesticTradeDisabled() const {
    return m_iDomesticTradeDisabledCount.get() > 0;
}

// Linux XP2 RVA 0x2b96cb0
void Trade::ChangeYieldBonusForProgressDifference(int iTechsCivicsPerYield) {
    m_iTechsCivicsPerYield = iTechsCivicsPerYield;
}

// Linux XP2 RVA 0x2b95e80
int Trade::GetRouteRange() const {
    return Context::Globals::GetParameters()->TRADE_ROUTE_BASE_RANGE() + m_iExtraRouteRange.get();
}

// Linux XP2 RVA 0x2b95f10
void Trade::ChangeImprovedRouteLevel(int iChange) {
    if (iChange) m_iImprovedRouteLevel += iChange;
}

// Linux XP2 RVA 0x2b95f40
int Trade::GetLandRangeRefuel() const {
    return Context::Globals::GetParameters()->TRADE_ROUTE_LAND_RANGE_REFUEL() + m_iExtraLandRangeRefuel.get();
}

// Linux XP2 RVA 0x2b95fc0
int Trade::GetWaterRangeRefuel() const {
    return Context::Globals::GetParameters()->TRADE_ROUTE_WATER_RANGE_REFUEL() + m_iExtraWaterRangeRefuel.get();
}

} // namespace GameCore::Player

namespace GameCore { extern YieldTypes YIELD_GOLD; }

namespace GameCore::Player {

// Linux XP2 RVA 0x2b96260
void Trade::ChangeFlatYieldBonus(YieldTypes eYield, FixedPoint xChange) {
    const auto index = static_cast<unsigned>(eYield);
    if (index < m_axFlatYieldBonus.get().size())
        m_axFlatYieldBonus.edit()[index] = m_axFlatYieldBonus.get()[index] + xChange;
}

// Linux XP2 RVA 0x2b96210
FixedPoint Trade::GetFlatYieldBonus(YieldTypes eYield) const {
    const auto index = static_cast<unsigned>(eYield);
    if (index < m_axFlatYieldBonus.get().size()) return m_axFlatYieldBonus.get()[index];
    return FixedPoint(0);
}

// Linux XP2 RVA 0x2b962d0
FixedPoint Trade::GetFlatYieldBonusForDomestic(YieldTypes eYield, bool bIntercontinental) const {
    const auto index = static_cast<unsigned>(eYield);
    if (bIntercontinental) {
        if (index < m_axFlatYieldBonusForIntercontinentalDomestic.get().size())
            return m_axFlatYieldBonusForIntercontinentalDomestic.get()[index];
    } else if (index < m_axFlatYieldBonusForDomestic.get().size()) {
        return m_axFlatYieldBonusForDomestic.get()[index];
    }
    return FixedPoint(0);
}

// Linux XP2 RVA 0x2b96330
void Trade::ChangeFlatYieldBonusForDomestic(YieldTypes eYield, bool bIntercontinental, FixedPoint xChange) {
    const auto index = static_cast<unsigned>(eYield);
    if (bIntercontinental) {
        if (index < m_axFlatYieldBonusForIntercontinentalDomestic.get().size())
            m_axFlatYieldBonusForIntercontinentalDomestic.edit()[index] = m_axFlatYieldBonusForIntercontinentalDomestic.get()[index] + xChange;
    } else if (index < m_axFlatYieldBonusForDomestic.get().size()) {
        m_axFlatYieldBonusForDomestic.edit()[index] = m_axFlatYieldBonusForDomestic.get()[index] + xChange;
    }
}

// Linux XP2 RVA 0x2b963e0
FixedPoint Trade::GetPerSpecialtyDistrictYieldBonusForDomestic(YieldTypes eYield) const {
    const auto index = static_cast<unsigned>(eYield);
    if (index < m_axPerSpecialtyDistrictYieldBonusForDomestic.get().size()) return m_axPerSpecialtyDistrictYieldBonusForDomestic.get()[index];
    return FixedPoint(0);
}

// Linux XP2 RVA 0x2b96430
void Trade::ChangePerSpecialtyDistrictYieldBonusForDomestic(YieldTypes eYield, FixedPoint xChange) {
    const auto index = static_cast<unsigned>(eYield);
    if (index < m_axPerSpecialtyDistrictYieldBonusForDomestic.get().size())
        m_axPerSpecialtyDistrictYieldBonusForDomestic.edit()[index] = m_axPerSpecialtyDistrictYieldBonusForDomestic.get()[index] + xChange;
}

// Linux XP2 RVA 0x2b964a0
FixedPoint Trade::GetPerSpecialtyDistrictYieldBonusForInternational(YieldTypes eYield) const {
    const auto index = static_cast<unsigned>(eYield);
    if (index < m_axPerSpecialtyDistrictYieldBonusForInternational.get().size()) return m_axPerSpecialtyDistrictYieldBonusForInternational.get()[index];
    return FixedPoint(0);
}

// Linux XP2 RVA 0x2b964f0
void Trade::ChangePerSpecialtyDistrictYieldBonusForInternational(YieldTypes eYield, FixedPoint xChange) {
    const auto index = static_cast<unsigned>(eYield);
    if (index < m_axPerSpecialtyDistrictYieldBonusForInternational.get().size())
        m_axPerSpecialtyDistrictYieldBonusForInternational.edit()[index] = m_axPerSpecialtyDistrictYieldBonusForInternational.get()[index] + xChange;
}

// Linux XP2 RVA 0x2b96620
FixedPoint Trade::GetFlatYieldBonusForInternational(YieldTypes eYield, bool bIntercontinental) const {
    const auto index = static_cast<unsigned>(eYield);
    if (bIntercontinental) {
        if (index < m_axFlatYieldBonusForIntercontinentalInternational.get().size())
            return m_axFlatYieldBonusForIntercontinentalInternational.get()[index];
    } else if (index < m_axFlatYieldBonusForInternational.get().size()) {
        return m_axFlatYieldBonusForInternational.get()[index];
    }
    return FixedPoint(0);
}

// Linux XP2 RVA 0x2b96680
void Trade::ChangeFlatYieldBonusForInternational(YieldTypes eYield, bool bIntercontinental, FixedPoint xChange) {
    const auto index = static_cast<unsigned>(eYield);
    if (bIntercontinental) {
        if (index < m_axFlatYieldBonusForIntercontinentalInternational.get().size())
            m_axFlatYieldBonusForIntercontinentalInternational.edit()[index] = m_axFlatYieldBonusForIntercontinentalInternational.get()[index] + xChange;
    } else if (index < m_axFlatYieldBonusForInternational.get().size()) {
        m_axFlatYieldBonusForInternational.edit()[index] = m_axFlatYieldBonusForInternational.get()[index] + xChange;
    }
}

// Linux XP2 RVA 0x2b96730
FixedPoint Trade::GetCityStateDistrictTradeRouteBonus(YieldTypes eYield) const {
    const auto index = static_cast<unsigned>(eYield);
    if (index < m_axYieldBonusForDistrictsCityState.get().size()) return m_axYieldBonusForDistrictsCityState.get()[index];
    return FixedPoint(0);
}

// Linux XP2 RVA 0x2b96780
void Trade::ChangeCityStateDistrictTradeRouteBonus(YieldTypes eYield, FixedPoint xChange) {
    const auto index = static_cast<unsigned>(eYield);
    if (index < m_axYieldBonusForDistrictsCityState.get().size())
        m_axYieldBonusForDistrictsCityState.edit()[index] = m_axYieldBonusForDistrictsCityState.get()[index] + xChange;
}

// Linux XP2 RVA 0x2b967f0
FixedPoint Trade::GetOriginYieldForAllyRoute(YieldTypes eYield) const {
    const auto index = static_cast<unsigned>(eYield);
    if (index < m_axOriginYieldForAllyRoute.get().size()) return m_axOriginYieldForAllyRoute.get()[index];
    return FixedPoint(0);
}

// Linux XP2 RVA 0x2b96840
void Trade::ChangeOriginYieldForAllyRoute(YieldTypes eYield, FixedPoint xChange) {
    const auto index = static_cast<unsigned>(eYield);
    if (index < m_axOriginYieldForAllyRoute.get().size())
        m_axOriginYieldForAllyRoute.edit()[index] = m_axOriginYieldForAllyRoute.get()[index] + xChange;
}

// Linux XP2 RVA 0x2b968b0
FixedPoint Trade::GetDestinationYieldForAllyRoute(YieldTypes eYield) const {
    const auto index = static_cast<unsigned>(eYield);
    if (index < m_axDestinationYieldForAllyRoute.get().size()) return m_axDestinationYieldForAllyRoute.get()[index];
    return FixedPoint(0);
}

// Linux XP2 RVA 0x2b96900
void Trade::ChangeDestinationYieldForAllyRoute(YieldTypes eYield, FixedPoint xChange) {
    const auto index = static_cast<unsigned>(eYield);
    if (index < m_axDestinationYieldForAllyRoute.get().size())
        m_axDestinationYieldForAllyRoute.edit()[index] = m_axDestinationYieldForAllyRoute.get()[index] + xChange;
}

// Linux XP2 RVA 0x2b96af0
FixedPoint Trade::GetFlatYieldBonusToOthers(YieldTypes eYield) const {
    const auto index = static_cast<unsigned>(eYield);
    if (index < m_axFlatYieldBonusToOthers.get().size()) return m_axFlatYieldBonusToOthers.get()[index];
    return FixedPoint(0);
}

// Linux XP2 RVA 0x2b96cd0
FixedPoint Trade::GetYieldPerTradingPostInForeignCity(YieldTypes eYield) const {
    const auto index = static_cast<unsigned>(eYield);
    FixedPoint result(0);
    if (index < m_axYieldBonusPerTradingPostInForeignCity.get().size()) {
        result += m_axYieldBonusPerTradingPostInForeignCity.get()[index];
        if (eYield == YIELD_GOLD)
            result += FixedPoint(Context::Globals::GetParameters()->TRADING_POST_GOLD_IN_FOREIGN_CITY());
    }
    return result;
}

// Linux XP2 RVA 0x2b96d50
void Trade::ChangeYieldPerTradingPostInForeignCity(YieldTypes eYield, FixedPoint xChange) {
    const auto index = static_cast<unsigned>(eYield);
    if (index < m_axYieldBonusPerTradingPostInForeignCity.get().size())
        m_axYieldBonusPerTradingPostInForeignCity.edit()[index] += xChange;
}

// Linux XP2 RVA 0x2b96da0
FixedPoint Trade::GetYieldPerTradingPostInOwnCity(YieldTypes eYield) const {
    const auto index = static_cast<unsigned>(eYield);
    FixedPoint result(0);
    if (index < m_axYieldBonusPerTradingPostInOwnCity.get().size()) {
        result += m_axYieldBonusPerTradingPostInOwnCity.get()[index];
        if (eYield == YIELD_GOLD)
            result += FixedPoint(Context::Globals::GetParameters()->TRADING_POST_GOLD_IN_OWN_CITY());
    }
    return result;
}

// Linux XP2 RVA 0x2b96e20
void Trade::ChangeYieldPerTradingPostInOwnCity(YieldTypes eYield, FixedPoint xChange) {
    const auto index = static_cast<unsigned>(eYield);
    if (index < m_axYieldBonusPerTradingPostInOwnCity.get().size())
        m_axYieldBonusPerTradingPostInOwnCity.edit()[index] += xChange;
}

// Linux XP2 RVA 0x2b97590
FixedPoint Trade::GetYieldPerPathTile(YieldTypes eYield) const {
    const auto index = static_cast<unsigned>(eYield);
    if (index < m_axYieldBonusPerPathTile.get().size()) return m_axYieldBonusPerPathTile.get()[index];
    return FixedPoint(0);
}

// Linux XP2 RVA 0x2b975e0
void Trade::ChangeYieldPerPathTile(YieldTypes eYield, FixedPoint xChange) {
    const auto index = static_cast<unsigned>(eYield);
    if (index < m_axYieldBonusPerPathTile.get().size())
        m_axYieldBonusPerPathTile.edit()[index] += xChange;
}

// Linux XP2 RVA 0x2b96e70
FixedPoint Trade::GetInternationalYieldModifier(YieldTypes eYield) const {
    const auto index = static_cast<unsigned>(eYield);
    if (index < m_axInternationalYieldModifier.get().size()) return m_axInternationalYieldModifier.get()[index];
    return FixedPoint(1);
}

// Linux XP2 RVA 0x2b96ec0
void Trade::ChangeInternationalYieldModifier(YieldTypes eYield, FixedPoint xChange) {
    const auto index = static_cast<unsigned>(eYield);
    if (index < m_axInternationalYieldModifier.get().size())
        m_axInternationalYieldModifier.edit()[index] = m_axInternationalYieldModifier.get()[index] + xChange;
}

// Linux XP2 RVA 0x2b96f30
FixedPoint Trade::GetOriginYieldModifier(YieldTypes eYield) const {
    const auto index = static_cast<unsigned>(eYield);
    if (index < m_axOriginYieldModifier.get().size()) return m_axOriginYieldModifier.get()[index];
    return FixedPoint(1);
}

// Linux XP2 RVA 0x2b96f80
void Trade::ChangeOriginYieldModifier(YieldTypes eYield, FixedPoint xChange) {
    const auto index = static_cast<unsigned>(eYield);
    if (index < m_axOriginYieldModifier.get().size())
        m_axOriginYieldModifier.edit()[index] = m_axOriginYieldModifier.get()[index] + xChange;
}

// Linux XP2 RVA 0x2b96ff0
FixedPoint Trade::GetDestinationYieldModifier(YieldTypes eYield) const {
    const auto index = static_cast<unsigned>(eYield);
    if (index < m_axDestinationYieldModifier.get().size()) return m_axDestinationYieldModifier.get()[index];
    return FixedPoint(1);
}

// Linux XP2 RVA 0x2b97040
void Trade::ChangeDestinationYieldModifier(YieldTypes eYield, FixedPoint xChange) {
    const auto index = static_cast<unsigned>(eYield);
    if (index < m_axDestinationYieldModifier.get().size())
        m_axDestinationYieldModifier.edit()[index] = m_axDestinationYieldModifier.get()[index] + xChange;
}

// Linux XP2 RVA 0x2b972c0
FixedPoint Trade::GetOriginYieldPerImprovementAtDestination(YieldTypes eYield, ImprovementTypes eImprovement) const {
    const auto index = static_cast<unsigned>(eYield);
    const auto row = static_cast<unsigned>(eImprovement);
    if (row < m_axFlatOriginYieldPerImprovementAtDestination.get().size() && index < Definitions::GetYieldDefinitions().GetCount()) return m_axFlatOriginYieldPerImprovementAtDestination.get()[row][index];
    return FixedPoint(0);
}

// Linux XP2 RVA 0x2b97340
void Trade::ChangeOriginYieldPerImprovementAtDestination(YieldTypes eYield, ImprovementTypes eImprovement, FixedPoint xChange) {
    const auto index = static_cast<unsigned>(eYield);
    const auto row = static_cast<unsigned>(eImprovement);
    if (row < m_axFlatOriginYieldPerImprovementAtDestination.get().size() && index < Definitions::GetYieldDefinitions().GetCount())
        m_axFlatOriginYieldPerImprovementAtDestination.edit()[row][index] += xChange;
}

// Linux XP2 RVA 0x2b973b0
FixedPoint Trade::GetDestinationYieldPerImprovementAtDestination(YieldTypes eYield, ImprovementTypes eImprovement) const {
    const auto index = static_cast<unsigned>(eYield);
    const auto row = static_cast<unsigned>(eImprovement);
    if (row < m_axFlatDestinationYieldPerImprovementAtDestination.get().size() && index < Definitions::GetYieldDefinitions().GetCount()) return m_axFlatDestinationYieldPerImprovementAtDestination.get()[row][index];
    return FixedPoint(0);
}

// Linux XP2 RVA 0x2b97430
void Trade::ChangeDestinationYieldPerImprovementAtDestination(YieldTypes eYield, ImprovementTypes eImprovement, FixedPoint xChange) {
    const auto index = static_cast<unsigned>(eYield);
    const auto row = static_cast<unsigned>(eImprovement);
    if (row < m_axFlatDestinationYieldPerImprovementAtDestination.get().size() && index < Definitions::GetYieldDefinitions().GetCount())
        m_axFlatDestinationYieldPerImprovementAtDestination.edit()[row][index] += xChange;
}

// Linux XP2 RVA 0x2b97720
FixedPoint Trade::GetOriginYieldPerTerrainForDomestic(YieldTypes eYield, TerrainTypes eTerrain) const {
    const auto index = static_cast<unsigned>(eYield);
    const auto row = static_cast<unsigned>(eTerrain);
    if (row < m_axFlatOriginYieldPerTerrainForDomestic.get().size() && index < Definitions::GetYieldDefinitions().GetCount()) return m_axFlatOriginYieldPerTerrainForDomestic.get()[row][index];
    return FixedPoint(0);
}

// Linux XP2 RVA 0x2b977a0
void Trade::ChangeOriginYieldPerTerrainForDomestic(YieldTypes eYield, TerrainTypes eTerrain, FixedPoint xChange) {
    const auto index = static_cast<unsigned>(eYield);
    const auto row = static_cast<unsigned>(eTerrain);
    if (row < m_axFlatOriginYieldPerTerrainForDomestic.get().size() && index < Definitions::GetYieldDefinitions().GetCount())
        m_axFlatOriginYieldPerTerrainForDomestic.edit()[row][index] += xChange;
}

// Linux XP2 RVA 0x2b97810
FixedPoint Trade::GetDestinationYieldPerTerrainForDomestic(YieldTypes eYield, TerrainTypes eTerrain) const {
    const auto index = static_cast<unsigned>(eYield);
    const auto row = static_cast<unsigned>(eTerrain);
    if (row < m_axFlatDestinationYieldPerTerrainForDomestic.get().size() && index < Definitions::GetYieldDefinitions().GetCount()) return m_axFlatDestinationYieldPerTerrainForDomestic.get()[row][index];
    return FixedPoint(0);
}

// Linux XP2 RVA 0x2b97890
void Trade::ChangeDestinationYieldPerTerrainForDomestic(YieldTypes eYield, TerrainTypes eTerrain, FixedPoint xChange) {
    const auto index = static_cast<unsigned>(eYield);
    const auto row = static_cast<unsigned>(eTerrain);
    if (row < m_axFlatDestinationYieldPerTerrainForDomestic.get().size() && index < Definitions::GetYieldDefinitions().GetCount())
        m_axFlatDestinationYieldPerTerrainForDomestic.edit()[row][index] += xChange;
}

// Linux XP2 RVA 0x2b97900
FixedPoint Trade::GetOriginYieldPerTerrainForInternational(YieldTypes eYield, TerrainTypes eTerrain) const {
    const auto index = static_cast<unsigned>(eYield);
    const auto row = static_cast<unsigned>(eTerrain);
    if (row < m_axFlatOriginYieldPerTerrainForInternational.get().size() && index < Definitions::GetYieldDefinitions().GetCount()) return m_axFlatOriginYieldPerTerrainForInternational.get()[row][index];
    return FixedPoint(0);
}

// Linux XP2 RVA 0x2b97980
void Trade::ChangeOriginYieldPerTerrainForInternational(YieldTypes eYield, TerrainTypes eTerrain, FixedPoint xChange) {
    const auto index = static_cast<unsigned>(eYield);
    const auto row = static_cast<unsigned>(eTerrain);
    if (row < m_axFlatOriginYieldPerTerrainForInternational.get().size() && index < Definitions::GetYieldDefinitions().GetCount())
        m_axFlatOriginYieldPerTerrainForInternational.edit()[row][index] += xChange;
}

// Linux XP2 RVA 0x2b979f0
FixedPoint Trade::GetDestinationYieldPerTerrainForInternational(YieldTypes eYield, TerrainTypes eTerrain) const {
    const auto index = static_cast<unsigned>(eYield);
    const auto row = static_cast<unsigned>(eTerrain);
    if (row < m_axFlatDestinationYieldPerTerrainForInternational.get().size() && index < Definitions::GetYieldDefinitions().GetCount()) return m_axFlatDestinationYieldPerTerrainForInternational.get()[row][index];
    return FixedPoint(0);
}

// Linux XP2 RVA 0x2b97a70
void Trade::ChangeDestinationYieldPerTerrainForInternational(YieldTypes eYield, TerrainTypes eTerrain, FixedPoint xChange) {
    const auto index = static_cast<unsigned>(eYield);
    const auto row = static_cast<unsigned>(eTerrain);
    if (row < m_axFlatDestinationYieldPerTerrainForInternational.get().size() && index < Definitions::GetYieldDefinitions().GetCount())
        m_axFlatDestinationYieldPerTerrainForInternational.edit()[row][index] += xChange;
}

// Linux XP2 RVA 0x2b95e20
void Trade::ChangeOutgoingRouteCapacity(int iChange) {
    if (!iChange) return;
    m_iOutgoingRouteCapacity += iChange;
    Reporting::Event::Send(0xa5423bfeu, static_cast<int>(GetPlayer().GetID()));
}

// Linux XP2 RVA 0x2b96050
void Trade::ChangeInternationalMajorsTradeDisabledCount(int iDelta) {
    const bool wasDisabled = IsInternationalMajorsTradeDisabled();
    m_iInternationalMajorsTradeDisabledCount += iDelta;
#ifdef _MSC_VER
    if (!wasDisabled && IsInternationalMajorsTradeDisabled()) {
        auto& manager = GameCore::Trade::Manager::Edit();
        manager.DisableInternationalMajorsRoutesForPlayer(GetPlayer().GetID());
    }
#else
    if (IsInternationalMajorsTradeDisabled() && !wasDisabled)
        GameCore::Trade::Manager::Edit().DisableInternationalMajorsRoutesForPlayer(GetPlayer().GetID());
#endif
}

// Linux XP2 RVA 0x2b960d0
void Trade::ChangeInternationalMinorsTradeDisabledCount(int iDelta) {
    const bool wasDisabled = IsInternationalMinorsTradeDisabled();
    m_iInternationalMinorsTradeDisabledCount += iDelta;
#ifdef _MSC_VER
    if (!wasDisabled && IsInternationalMinorsTradeDisabled()) {
        auto& manager = GameCore::Trade::Manager::Edit();
        manager.DisableInternationalMinorsRoutesForPlayer(GetPlayer().GetID());
    }
#else
    if (IsInternationalMinorsTradeDisabled() && !wasDisabled)
        GameCore::Trade::Manager::Edit().DisableInternationalMinorsRoutesForPlayer(GetPlayer().GetID());
#endif
}

// Linux XP2 RVA 0x2b96150
void Trade::ChangeDomesticTradeDisabledCount(int iDelta) {
    const bool wasDisabled = IsDomesticTradeDisabled();
    m_iDomesticTradeDisabledCount += iDelta;
#ifdef _MSC_VER
    if (!wasDisabled && IsDomesticTradeDisabled()) {
        auto& manager = GameCore::Trade::Manager::Edit();
        manager.DisableDomesticRoutesForPlayer(GetPlayer().GetID());
    }
#else
    if (IsDomesticTradeDisabled() && !wasDisabled)
        GameCore::Trade::Manager::Edit().DisableDomesticRoutesForPlayer(GetPlayer().GetID());
#endif
}

// Linux XP2 RVA 0x2b95dd0
int Trade::CountOutgoingRoutes() const {
    if (!Context::Globals::GetGame()) return 0;
    return GameCore::Trade::Manager::Get().CountOutgoingRoutes(GetPlayer().GetID());
}

// Linux XP2 RVA 0x2b961c0
int Trade::CalcFavorPerTurnFromTradePartners() const {
    const int count = GameCore::Trade::Manager::Get().CountOutgoingMajorTradingPartners(GetPlayer().GetID());
    return count * Context::Globals::GetParameters()->WORLD_CONGRESS_TRADE_PARTNER_FAVOR_PER_TURN();
}

// Linux XP2 RVA 0x2b97e00
void Trade::OnPlayersMet(Instance * firstPlayer, Instance * secondPlayer) {
    if (!firstPlayer || !secondPlayer || !firstPlayer->IsMajor() || !secondPlayer->IsMajor()) return;
    if (firstPlayer->GetID() != GetPlayer().GetID() && secondPlayer->GetID() != GetPlayer().GetID()) return;
    if (GetTradeRouteCapacityIncreaseOnMeeting() > 0)
        ChangeOutgoingRouteCapacity(GetTradeRouteCapacityIncreaseOnMeeting());
}

} // namespace GameCore::Player

namespace GameCore { extern YieldTypes YIELD_CULTURE, YIELD_SCIENCE; }

namespace GameCore::Player {

// Linux XP2 RVA 0x2b93e00
void Trade::Initialize(Instance * pPlayer) {
    m_pPlayer = ParentPtr<Instance>(pPlayer);
    Reset();
    if (pPlayer->IsParticipant())
        m_syncArchive.SetID(ComponentID(GetPlayer().GetID(), 0, ComponentID::PLAYER_TRADE).GetBits());
    else
        m_syncArchive.SetID(0xffffffffu);
}

// Linux XP2 RVA 0x2b95c50
void Trade::DoTurnActivate() {
    for (const auto& unit : GetPlayer().GetUnits()) {
        if (!unit.IsDelayedDeath() && unit.GetDefinition() && unit.GetDefinition()->IsMakeTradeRoute() &&
            !unit.GetTrade().IsOnActiveRoute())
            GameCore::Trade::Manager::Edit().UpdatePathsForIdleTrader(unit);
    }
}

// Linux XP2 RVA 0x2b95d30
void Trade::CheckCapacityNotification() {
    const int capacity = GetOutgoingRouteCapacity();
    const int previous = m_iNotifiedOutgoingRouteCapacity.get();
    if (capacity == previous) return;
    if (capacity > previous && capacity > 0 && capacity > CountOutgoingRoutes())
        Reporting::Notification::Send(GetPlayer().GetID(), 0xcce487d2u);
    m_iNotifiedOutgoingRouteCapacity = GetOutgoingRouteCapacity();
}

// Linux XP2 RVA 0x2b96bb0
FixedPoint Trade::GetYieldBonusForProgressDifference(YieldTypes eYield, PlayerTypes eTradingPartner) const {
    int result = 0;
    if (Context::Globals::GetPlayer(eTradingPartner).IsMajor()) {
        int difference;
        if (eYield == YIELD_CULTURE) {
            difference = Context::Globals::GetPlayer(eTradingPartner).GetCulture().GetNumCivicsCompleted(false);
            difference -= m_pPlayer->GetCulture().GetNumCivicsCompleted(false);
            if (difference > 0) {
                const int divisor = m_iTechsCivicsPerYield.get();
                if (divisor) result = (difference + divisor - 1) / divisor;
            }
        } else if (eYield == YIELD_SCIENCE) {
            difference = Context::Globals::GetPlayer(eTradingPartner).GetTechs().GetNumTechsResearched(false);
            difference -= m_pPlayer->GetTechs().GetNumTechsResearched(false);
            if (difference > 0) {
                const int divisor = m_iTechsCivicsPerYield.get();
                if (divisor) result = (difference + divisor - 1) / divisor;
            }
        }
    }
    return FixedPoint(result);
}

// Linux XP2 RVA 0x2b970b0
bool Trade::HasTradingPostInOpponentCity(PlayerTypes eOpponent, bool bMustBeActive) const {
    const auto& cities = Context::Globals::GetPlayer(eOpponent).GetCities();
    for (auto city = cities.begin(); city != cities.end(); city++) {
        if (city->GetTrade().HasActiveTradingPost(m_pPlayer->GetID())) return true;
        if (!bMustBeActive && city->GetTrade().HasInactiveTradingPost(m_pPlayer->GetID())) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2b97cc0
void Trade::OnTradePostToBeCreated(City::Instance * city, Instance & player) {
    if (player.GetID() != GetPlayer().GetID() || !city) return;
    const auto owner = city->GetOwner();
    const auto index = static_cast<unsigned>(owner);
    if (index >= 64 || owner == player.GetID() || city->IsCityState()) return;
    if (GetFreeTechBoostFirstTradingPostEachCiv() > 0 && !m_vbCivReceivedTechBoostFirstTradingPost.get()[index]) {
        player.EditTechs().GrantRandomBoostGoodyHut(GetFreeTechBoostFirstTradingPostEachCiv(), BOOST_SOURCE_TRADING_POST);
        m_vbCivReceivedTechBoostFirstTradingPost.edit()[index] = true;
    }
    if (GetFreeCivicBoostFirstTradingPostEachCiv() > 0 && !m_vbCivReceivedCivicBoostFirstTradingPost.get()[index]) {
        player.EditCulture().GrantRandomBoostGoodyHut(GetFreeCivicBoostFirstTradingPostEachCiv(), BOOST_SOURCE_TRADING_POST);
        m_vbCivReceivedCivicBoostFirstTradingPost.edit()[index] = true;
    }
}

} // namespace GameCore::Player

#include "Reconstruction/inc/AutoVariableBodies.hpp"

namespace GameCore::Player {

FixedPoint Trade::GetFlatYieldBonusForCulturalDominance(YieldTypes eYield) const {
    const auto index = static_cast<unsigned>(eYield);
    if (index < m_axFlatYieldBonusForCulturalDominance.get().size()) return m_axFlatYieldBonusForCulturalDominance.get()[index];
    return FixedPoint(0);
}

FixedPoint Trade::GetFlatYieldBonusForCityState(YieldTypes eYield) const {
    const auto index = static_cast<unsigned>(eYield);
    if (index < m_axFlatYieldBonusForCityState.get().size()) return m_axFlatYieldBonusForCityState.get()[index];
    return FixedPoint(0);
}

FixedPoint Trade::GetOriginYieldForSuzerainRoute(YieldTypes eYield) const {
    const auto index = static_cast<unsigned>(eYield);
    if (index < m_axOriginYieldForSuzerainRoute.get().size()) return m_axOriginYieldForSuzerainRoute.get()[index];
    return FixedPoint(0);
}

FixedPoint Trade::GetDestinationYieldForSuzerainRoute(YieldTypes eYield) const {
    const auto index = static_cast<unsigned>(eYield);
    if (index < m_axDestinationYieldForSuzerainRoute.get().size()) return m_axDestinationYieldForSuzerainRoute.get()[index];
    return FixedPoint(0);
}

FixedPoint Trade::GetInternationalYieldPerImprovementAtOrigin(YieldTypes eYield, ImprovementTypes eImprovement) const {
    const auto index = static_cast<unsigned>(eYield);
    const auto row = static_cast<unsigned>(eImprovement);
    if (row < m_axFlatInternationalYieldPerImprovementAtOrigin.get().size() && index < Definitions::GetYieldDefinitions().GetCount()) return m_axFlatInternationalYieldPerImprovementAtOrigin.get()[row][index];
    return FixedPoint(0);
}

FixedPoint Trade::GetYieldPerFollower(YieldTypes eYield) const {
    const auto index = static_cast<unsigned>(eYield);
    if (index < m_axYieldBonusPerFollower.get().size()) return m_axYieldBonusPerFollower.get()[index];
    return FixedPoint(0);
}

ReligionTypes Trade::GetYieldPerFollowerReligion() const {
    const auto& religion = GetPlayer().GetReligion();
    if (religion.GetReligionTypeCreated() != ReligionTypes::NO_RELIGION)
        return religion.GetReligionTypeCreated();
    if (religion.GetReligionInMajorityOfCities() != ReligionTypes::NO_RELIGION)
        return religion.GetReligionInMajorityOfCities();
    return ReligionTypes::NO_RELIGION;
}

// Linux XP2 RVA 0x2b95ea0
void Trade::ChangeExtraRouteRange(int iChange) {
    if (!iChange) return;
    m_iExtraRouteRange += iChange;
    Reporting::Event::Send(0x39a17bf7u, static_cast<int>(GetPlayer().GetID()));
}

// Linux XP2 RVA 0x2b95f60
void Trade::ChangeExtraLandRangeRefuel(int iChange) {
    if (!iChange) return;
    m_iExtraLandRangeRefuel += iChange;
    Reporting::Event::Send(0x39a17bf7u, static_cast<int>(GetPlayer().GetID()));
}

// Linux XP2 RVA 0x2b965b0
void Trade::ChangeFlatYieldBonusForCulturalDominance(YieldTypes eYield, FixedPoint xChange) {
    const auto index = static_cast<unsigned>(eYield);
    if (index < m_axFlatYieldBonusForCulturalDominance.get().size())
        m_axFlatYieldBonusForCulturalDominance.edit()[index] = m_axFlatYieldBonusForCulturalDominance.get()[index] + xChange;
}

// Linux XP2 RVA 0x2b96b40
void Trade::ChangeFlatYieldBonusToOthers(YieldTypes eYield, FixedPoint xChange) {
    const auto index = static_cast<unsigned>(eYield);
    if (index < m_axFlatYieldBonusToOthers.get().size())
        m_axFlatYieldBonusToOthers.edit()[index] = m_axFlatYieldBonusToOthers.get()[index] + xChange;
}

// Linux XP2 RVA 0x2b971d0
FixedPoint Trade::GetYieldForPlayer(YieldTypes eYield, PlayerTypes eTradingPartner) const {
    const auto index = static_cast<unsigned>(eYield);
    const auto row = static_cast<unsigned>(eTradingPartner);
    if (row < m_axFlatYieldBonusPerPlayer.get().size() && index < Definitions::GetYieldDefinitions().GetCount()) return m_axFlatYieldBonusPerPlayer.get()[row][index];
    return FixedPoint(0);
}

// Linux XP2 RVA 0x2b97250
void Trade::ChangeYieldForPlayer(YieldTypes eYield, PlayerTypes eTradingPartner, FixedPoint xChange) {
    const auto index = static_cast<unsigned>(eYield);
    const auto row = static_cast<unsigned>(eTradingPartner);
    if (row < m_axFlatYieldBonusPerPlayer.get().size() && index < Definitions::GetYieldDefinitions().GetCount())
        m_axFlatYieldBonusPerPlayer.edit()[row][index] += xChange;
}

// Linux XP2 RVA 0x2b97520
void Trade::ChangeInternationalYieldPerImprovementAtOrigin(YieldTypes eYield, ImprovementTypes eImprovement, FixedPoint xChange) {
    const auto index = static_cast<unsigned>(eYield);
    const auto row = static_cast<unsigned>(eImprovement);
    if (row < m_axFlatInternationalYieldPerImprovementAtOrigin.get().size() && index < Definitions::GetYieldDefinitions().GetCount())
        m_axFlatInternationalYieldPerImprovementAtOrigin.edit()[row][index] += xChange;
}

} // namespace GameCore::Player
