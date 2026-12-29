#include "CivTech/Libs/Math/Common/Math_Hex.h"
#include "CivTech/Libs/Math/Common/Math_Hex.parts/HEXVec.inl"
#include "CivTech/Libs/Math/Common/Math_Hex.parts/HEXVec.auto.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/Enum.inl"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/OperationEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Operations_Types.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/BehaviorTreePriority.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/FeatureRemovalTech.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/FeatureHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/Feature.inl"
#include "Reconstruction/src/GameCore/Definition/TechGoalPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/Resource.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/ResourceDistrictValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitAiInfoCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.parts/Yield.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "Reconstruction/src/String/Buffer.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_Array.parts/StaticArray.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.parts/CitySiteEvaluation.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/Feature.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/Resource.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.parts/Yield.auto.inl"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/OldPromiseData_Do_Not_Use.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/PromiseData.auto.inl"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include "Reconstruction/auto/Serialization/Functions.inl"
#include "Reconstruction/auto/Serialization/IStream.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"
#include "Reconstruction/src/AutoVariable/ToString.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/GameAttribute.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorLifetime.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/EvalFunc.hpp"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/InfluenceMap.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/AiTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PlotEvalCondition.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/GameAttributeModifier.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BoostSupport.parts/BoostSupport.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CityKnowledge.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CityKnowledgeOwner.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CivKnowledge.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CivArmyKnowledge.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Contract.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAiCongressSupport.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAiUnitEfficiency.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAiProjectModifiers.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAi.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Utilities_ListManagement.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.parts/RegionEvaluator.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/TargetList.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/TargetsIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/TargetListAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/TradeKnowledge.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/AiTypes.parts/TriggeredTreeInfo.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.parts/Instance.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.parts/LeaderCivilizations.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.parts/LeaderTraits.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.parts/DiplomaticRelationship.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/TradeParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/WaterDamageParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersDistrictValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GrievanceParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GarrisonParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/BuyPlotRange.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/EconomicParameters.inl"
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
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.parts/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstanceIsPlot.inl"
#include "Reconstruction/src/GameCore/Map/PlotIndex.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstancePlotXY.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.parts/Instance.inl"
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
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Sparse_Plot_Vector.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.parts/UnitContainer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/UrbanDefenses.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/CitiesOwner.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.parts/ResourcesAccess.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/Shared/Random.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Modifiers.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.inl"
#include "Reconstruction/src/MSVC2012.inl"
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValueLoad.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValueShrinkToFit.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "CivTech/Libs/Types/Types_BlockAllocator.parts/BlockAllocator.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/ConstHashTableForwardIterator.inl"
#include "CivTech/Libs/Types/Types_BitField.parts/DynamicBitField.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashTable.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashTableForwardIterator.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/GameAttribute.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/ArmyKnowledge.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CityKnowledge.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/CityPlanner.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/CitySettleSiteEvaluation.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CityTradeInfo.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CivKnowledge.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Contract.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/EspionageManager.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAi.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/InfluenceMap.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/MayhemTracker.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/ReligiousManager.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/TargetList.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/Targets.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitProduction.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.parts/Instance.auto.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.parts/Leader.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PlotEvalCondition.parts/PlotEvalCondition.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParameters.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.inl"
#include "Reconstruction/auto/GameCore/Map/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/CasusBelliData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/Diplomacy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.parts/DiplomacyBlackboard.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.parts/Resources.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
#include "Reconstruction/auto/Platform/Job.inl"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.auto.inl"

namespace Serialization {

// Linux XP2 RVA 0x211e6c0
OStream& operator<<(OStream& stream, const GameCore::AI::CitySiteEvaluation& value) {
    const unsigned int version = 4;
    stream << version;
    EnumToStream(stream, value.Condition);
    stream << value.ThresholdValue;
    stream << value.Value;
    WriteIndexHashArray(stream, value.YieldValues.data(),
                        GameCore::Definitions::GetYieldDefinitions());
    WriteIndexHashArray(stream, value.ResourceValues.data(),
                        GameCore::Definitions::GetResourceDefinitions());
    WriteIndexHashArray(stream, value.FeatureValues.data(),
                        GameCore::Definitions::GetFeatureDefinitions());
    stream << value.ResourceClassValues;
    stream << value.TooltipString;
    return stream;
}

// Linux XP2 RVA 0x211e790
IStream& operator>>(IStream& stream, GameCore::AI::CitySiteEvaluation& value) {
    unsigned int version;
    stream >> version;
    EnumFromStream(stream, value.Condition);
    if (version <= 2) {
        bool dummy;
        stream >> dummy;
    }
    ReadVersioned(stream, value.ThresholdValue, version, 3, 0);
    stream >> value.Value;
    ReadIndexHashArray(stream, value.YieldValues.data(),
                        GameCore::Definitions::GetYieldDefinitions());
    ReadIndexHashArray(stream, value.ResourceValues.data(),
                        GameCore::Definitions::GetResourceDefinitions());
    ReadIndexHashArrayVersioned(stream, value.FeatureValues.data(),
                                GameCore::Definitions::GetFeatureDefinitions(), version, 2, 0);
    ReadVersioned(stream, value.ResourceClassValues, version, 2, value.ResourceClassValues);
    ReadVersioned(stream, value.TooltipString, version, 4, String::Basic());
    return stream;
}

// Linux XP2 RVA 0x211e990
OStream& operator<<(OStream& stream, const GameCore::AI::CityPlanner& value) {
    const unsigned int version = 2;
    stream << version;
    EnumToStream(stream, value.m_player->GetID());
    stream << value.m_expansionScore;
    stream << value.m_turnsSinceCityFounding;
    return stream;
}

// Linux XP2 RVA 0x211e9f0
IStream& operator>>(IStream& stream, GameCore::AI::CityPlanner& value) {
    unsigned int version;
    stream >> version;
    int player;
    stream >> player;
    value.m_player = &GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes(player));
    value.Initialize(value.m_player);
    stream >> value.m_expansionScore;
    stream >> value.m_turnsSinceCityFounding;
    if (version <= 1) {
        Types::Vector<GameCore::AI::CitySiteEvaluation, Types::LinearAlloc::Default<1, 0>> sites;
        stream >> sites;
    }
    return stream;
}

} // namespace Serialization

namespace GameCore::AI {

// Linux XP2 RVA 0x211ea90
void CityPlanner::Initialize(GameCore::Player::Instance * player) {
    Uninitialize();
    m_player = player;
    m_turnsSinceCityFounding = 0;
    if (GlobalAi::HasAiPersonality(player)) {
        const LeaderTypes leaderType = GlobalAi::GetLeaderType(player);
        auto & wonderHandler = Context::Globals::GetGame()->GetGlobalAi().GetWondersHandler();
        auto & districtHandler = Context::Globals::GetGame()->GetGlobalAi().GetDistrictsHandler();
        auto & specializationHandler = Context::Globals::GetGame()->GetGlobalAi().GetCitySpecializationHandler();
        auto & settlePreferenceHandler = Context::Globals::GetGame()->GetGlobalAi().GetCitySiteHandler();
        if (leaderType != static_cast<LeaderTypes>(-1)) {
            const auto * leader = Definitions::GetLeaderDefinitions().At(static_cast<unsigned int>(leaderType));
            const char * leaderName = leader->GetLeaderType();
            wonderHandler.ExecuteLeaderQuery(m_wonderPreferences, leaderName,
                m_player->GetCivilizationType(), m_player->GetHandicap());
            districtHandler.ExecuteLeaderQuery(m_districtPreferences, leaderName,
                m_player->GetCivilizationType(), m_player->GetHandicap());
            specializationHandler.ExecuteLeaderQuery(m_defaultCitySpecializationOffsets, leaderName,
                m_player->GetCivilizationType(), m_player->GetHandicap());
            settlePreferenceHandler.ExecuteLeaderQuery(m_settlePreferences, leaderName,
                m_player->GetCivilizationType(), m_player->GetHandicap());
        } else {
            m_wonderPreferences.assign(Definitions::GetBuildingDefinitions().GetCount(), 0);
            m_districtPreferences.assign(Definitions::GetDistrictDefinitions().GetCount(), 0);
        }
    }
    m_expansionScore = 0;
}

// Linux XP2 RVA 0x211f220
bool CityPlanner::EvaluateSettleLocation(
    const GameCore::Map::Plot::Instance * plot,
    GameCore::AI::CitySettleSiteEvaluation & evaluation,
    GameCore::AI::PlotEvaluation & scratchpad) const {
    scratchpad.Reset();
    evaluation.Location = plot->GetLocation();
    evaluation.Score = 0;

    const GameCore::PlayerTypes playerId = m_player->GetID();
    const auto & visibility = Context::Globals::GetPlayerVisibility(playerId);
    if (!plot || !visibility.IsRevealed(plot->GetLocation()) ||
        !GameCore::City::Placement::IsValidFoundLocation(playerId, plot->GetLocation())) return false;

    scratchpad.Continent = plot->GetContinentType();
    if (plot->IsCoastalLand(-1)) scratchpad.IsCoastal = true;
    if (plot->IsFreshWater()) scratchpad.HasFreshWater = true;

    const auto * map = Context::Globals::GetMap();
    bool firstCity = true;
    for (const auto & city : m_player->GetCities().GetList()) {
        const int distance = map->GetPlotDistance(city.GetLocation(), plot->GetLocation());
        if (firstCity || distance < scratchpad.MyNearestCity) {
            scratchpad.MyNearestCity = distance;
            firstCity = false;
        }
    }

    const GameCore::Player::Diplomacy & playerDiplomacy = m_player->GetDiplomacy();
    const int incursionDistance = Context::Globals::GetParameters()->CITY_MIN_DISTANCE_FOR_INCURSION();
    for (const auto & knownCity : m_player->GetTargets().GetKnowledgeBase().GetKnownCities()) {
        if (playerDiplomacy.IsPromiseMade(
                knownCity.GetOwner(), static_cast<GameCore::PromiseTypes>(0xfadf5055u), nullptr, nullptr, nullptr) &&
            map->GetPlotDistance(plot->GetLocation(), knownCity.GetLocation()) < incursionDistance)
            return false;
    }

    scratchpad.Danger = m_player->GetInfluenceMap().GetInfluence(plot->GetIndex());
    scratchpad.CulturalPressure = GameCore::City::CulturalIdentity::CalculateLoyaltyPerTurnAtPlot(
        m_player->GetID(), evaluation.Location, false).AsInt();

    GameCore::Player::Instance * const player = m_player;
    // Linux XP2 RVA 0x2124190
    auto plotCheck = [&visibility, &scratchpad, map, plot, player, playerId](
        const GameCore::Map::Plot::Instance * cell) {
        if (!visibility.IsRevealed(cell->GetLocation())) return;

        const int distance = map->GetPlotDistance(cell->GetLocation(), plot->GetLocation());
        if (static_cast<GameCore::PlayerTypes>(-1) != cell->GetOwner()) {
            if (cell->GetOwner() != playerId) {
                if (cell->IsCity())
                    scratchpad.NearestEnemyCity = std::min(distance, scratchpad.NearestEnemyCity);
                return;
            }
        }
        if (!distance || distance > Context::Globals::GetParameters()->CITY_MIN_RANGE()) return;

        ++scratchpad.NumTerrains[static_cast<int>(cell->GetTerrainType())];
        for (const auto & yield : Definitions::GetYieldDefinitions()) {
            const int index = yield->GetCollectionIndex();
            const int amount = cell->GetYield(static_cast<GameCore::YieldTypes>(index), playerId, true);
            scratchpad.FullCityYield[index] += amount;
            if (distance == 1) scratchpad.InnerRingYield[index] += amount;
        }

        const auto feature = cell->GetFeatureType();
        if (distance <= 2 && feature != static_cast<GameCore::FeatureTypes>(-1))
            ++scratchpad.NumFeatures[static_cast<std::uint64_t>(feature)];

        const auto resource = player->GetResources().GetVisibleResource(cell->GetResourceType());
        if (resource == static_cast<GameCore::ResourceTypes>(-1)) return;

        const int count = cell->GetResourceCount();
        scratchpad.NumResources[static_cast<std::uint64_t>(resource)] += count;
        if (distance != 1) return;

        if (!player->GetResources().GetResourceAmount(
                resource, GameCore::ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, true) &&
            !Definition::Utility::IsResourceBonus(resource))
            ++scratchpad.NewResourcesInInnerRing;
        scratchpad.NumResourcesInnerRing[static_cast<std::uint64_t>(resource)] += cell->GetResourceCount();
    };
    map->IterateNeighbors(plot, 5, plotCheck);

    scratchpad.IsValid = true;
    evaluation.Score = ScorePlot(scratchpad, nullptr).Value();
    return evaluation.Score > GameCore::FixedPoint{0};
}

namespace SiteEvaluators {
std::array<EvalFunc, 12> evalFunctions{{
    // Linux XP2 RVA 0x21244a0
    [](const CitySiteEvaluation & eval, const PlotEvaluation & plot, const GameCore::Player::Instance &) {
        if (eval.ThresholdValue > 0) {
            return plot.NearestEnemyCity < eval.ThresholdValue ? -9999 : 0;
        } else {
            return eval.Value * plot.NearestEnemyCity;
        }
    },
    // Linux XP2 RVA 0x2124590
    [](const CitySiteEvaluation & eval, const PlotEvaluation & plot, const GameCore::Player::Instance &) {
        if (eval.ThresholdValue > 0) {
            return plot.MyNearestCity < eval.ThresholdValue ? -9999 : 0;
        } else {
            return eval.Value * plot.MyNearestCity;
        }
    },
    // Linux XP2 RVA 0x2124680
    [](const CitySiteEvaluation & eval, const PlotEvaluation & plot, const GameCore::Player::Instance &) {
        if (eval.ThresholdValue > 0) {
            return plot.NewResourcesInInnerRing < eval.ThresholdValue ? -9999 : 0;
        } else {
            return eval.Value * plot.NewResourcesInInnerRing;
        }
    },
    // Linux XP2 RVA 0x2124780
    [](const CitySiteEvaluation & eval, const PlotEvaluation & plot, const GameCore::Player::Instance &) {
        unsigned total = 0;
        for (const auto & yield : Definitions::GetYieldDefinitions()) {
            const int index = yield->GetCollectionIndex();
            if (!eval.YieldValues[index]) continue;
            total += unsigned(eval.YieldValues[index]) * plot.InnerRingYield[index];
        }
        return static_cast<int>(total);
    },
    // Linux XP2 RVA 0x2124900
    [](const CitySiteEvaluation & eval, const PlotEvaluation & plot, const GameCore::Player::Instance &) {
        unsigned total = 0;
        for (const auto & yield : Definitions::GetYieldDefinitions()) {
            const int index = yield->GetCollectionIndex();
            if (!eval.YieldValues[index]) continue;
            total += unsigned(eval.YieldValues[index]) * plot.FullCityYield[index];
        }
        return static_cast<int>(total);
    },
    // Linux XP2 RVA 0x2124a80
    [](const CitySiteEvaluation & eval, const PlotEvaluation & plot, const GameCore::Player::Instance &) {
        if (eval.ThresholdValue > 0) return plot.IsCoastal ? 0 : -9999;
        return plot.IsCoastal && !plot.HasFreshWater ? eval.Value : 0;
    },
    // Linux XP2 RVA 0x2124b80
    [](const CitySiteEvaluation & eval, const PlotEvaluation & plot, const GameCore::Player::Instance &) {
        if (eval.ThresholdValue > 0) return plot.HasFreshWater ? 0 : -9999;
        return plot.HasFreshWater ? eval.Value : 0;
    },
    // Linux XP2 RVA 0x2124c70
    [](const CitySiteEvaluation & eval, const PlotEvaluation & plot, const GameCore::Player::Instance &) {
        unsigned total = 0;
        for (const auto & resource : Definitions::GetResourceDefinitions()) {
            const int index = resource->GetCollectionIndex();
            if (!eval.ResourceValues[index]) continue;
            total += unsigned(eval.ResourceValues[index]) * plot.NumResources[index];
        }
        return static_cast<int>(total);
    },
    // Linux XP2 RVA 0x2124df0
    [](const CitySiteEvaluation & eval, const PlotEvaluation & plot, const GameCore::Player::Instance &) {
        unsigned total = 0;
        for (const auto & feature : Definitions::GetFeatureDefinitions()) {
            const int index = feature->GetCollectionIndex();
            if (!eval.FeatureValues[index]) continue;
            total += unsigned(eval.FeatureValues[index]) * plot.NumFeatures[index];
        }
        return static_cast<int>(total);
    },
    // Linux XP2 RVA 0x2124f70
    [](const CitySiteEvaluation & eval, const PlotEvaluation & plot, const GameCore::Player::Instance &) {
        const uint bonus = Utilities::MakeHash("RESOURCECLASS_BONUS");
        const uint luxury = Utilities::MakeHash("RESOURCECLASS_LUXURY");
        const uint strategic = Utilities::MakeHash("RESOURCECLASS_STRATEGIC");
        unsigned total = 0;
        for (const auto & resource : Definitions::GetResourceDefinitions()) {
            const int index = resource->GetCollectionIndex();
            if (plot.NumResources[index] <= 0) continue;
            const uint resourceClass = Utilities::MakeHash(resource->GetResourceClassType());
            if (resourceClass == bonus) {
                total += unsigned(eval.ResourceClassValues[0]) * plot.NumResources[index];
            } else if (resourceClass == luxury) {
                total += unsigned(eval.ResourceClassValues[1]) * plot.NumResources[index];
            } else if (resourceClass == strategic) {
                total += unsigned(eval.ResourceClassValues[2]) * plot.NumResources[index];
            }
        }
        return static_cast<int>(total);
    },
    // Linux XP2 RVA 0x2125190
    [](const CitySiteEvaluation & eval, const PlotEvaluation & plot, const GameCore::Player::Instance & player) {
        int total = 0;
        if (eval.ThresholdValue > 0 && plot.Continent != static_cast<ContinentTypes>(-1) &&
            !player.GetCities().HasCityOnContinent(plot.Continent))
            total = eval.ThresholdValue;
        if (plot.Continent != static_cast<ContinentTypes>(-1) &&
            player.GetCities().GetHomeContinent() != static_cast<ContinentTypes>(-1) &&
            player.GetCities().GetHomeContinent() != plot.Continent)
            total += eval.Value;
        return total;
    },
    // Linux XP2 RVA 0x21252e0
    [](const CitySiteEvaluation & eval, const PlotEvaluation & plot, const GameCore::Player::Instance &) {
        if (eval.ThresholdValue < 0) {
            return plot.CulturalPressure <= eval.ThresholdValue ? -9999 : 0;
        } else {
            return eval.Value * plot.CulturalPressure;
        }
    }
}};
}

// Linux XP2 RVA 0x211f6e0
GameAttribute CityPlanner::ScorePlot(
    const GameCore::AI::PlotEvaluation & plotEval,
    GameCore::AI::SettleScoreInformation * info) const {
    GameAttribute score(false, GameCore::FixedPoint{0}, GameCore::FixedPoint{0});
    score.Base().SetMinValue(GameCore::FixedPoint{0});
    const auto & plotEvalDefs = Definitions::GetPlotEvalConditionDefinitions();

    if (plotEval.IsValid) {
        int def = 0;
        auto curEvaluator = SiteEvaluators::evalFunctions.data();
        for (const auto & eval : m_settlePreferences) {
            if (!eval.ThresholdValue && !eval.Value) {
                ++curEvaluator;
                ++def;
                continue;
            }

            const auto * const & curDef = plotEvalDefs.At(static_cast<unsigned int>(def));
            const GameCore::FixedPoint curScore = (*curEvaluator)(eval, plotEval, *m_player);
            if (curScore == GameCore::FixedPoint{-9999}) {
                if (!m_player->IsHuman()) {
                    score.Modifier().AddStep(GameCore::FixedPoint{-100},
                        curDef->GetPoorTooltipString());
                    break;
                }
            } else {
                if (info) {
                    if (curScore <= GameCore::FixedPoint{curDef->GetPoorValue()} &&
                        curDef->GetPoorTooltipString()) {
                        info->IsGoodReason.push_back(false);
                        info->Title.push_back(eval.TooltipString);
                        info->Explanation.push_back(::String::Basic(curDef->GetPoorTooltipString()));
                    } else if (curScore >= GameCore::FixedPoint{curDef->GetGoodValue()} &&
                        curDef->GetGoodTooltipString()) {
                        info->IsGoodReason.push_back(true);
                        info->Title.push_back(eval.TooltipString);
                        info->Explanation.push_back(::String::Basic(curDef->GetGoodTooltipString()));
                    }
                }

                score.Base().AddStep(curScore, eval.TooltipString.c_str());
            }

            ++curEvaluator;
            ++def;
        }

        score.Base().AddStep(
            GameCore::FixedPoint{int(0u - plotEval.Danger)},
            "LOC_SETTLEMENT_RECOMMENDATION_DANGER");
    }

    if (info) {
        info->PlotIndex = GameCore::Map::GetInstance().GetPlotIndex(plotEval.Location);
        info->Score = score.Value();
    }
    return score;
}

// Linux XP2 RVA 0x211ecc0
AutoVariableString CityPlanner::toString() const {
    AutoVariableString text;
    text.reserve(0x40);
    text.sprintf("Expansion: %d, Turns since last city: %d, Wonders: ",
        m_expansionScore, m_turnsSinceCityFounding);
    AutoVariable::toStringVec(text, m_wonderPreferences);
    text.append("Districts: ");
    AutoVariable::toStringVec(text, m_districtPreferences);
    text.append("Evaluators: ");
    text << m_settlePreferences;
    return text;
}

} // namespace GameCore::AI

// Linux XP2 RVA 0x211ec70
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::CityPlanner & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

// Linux XP2 RVA 0x211ed60
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::CitySettleSiteEvaluation & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

// file-local operators declared elsewhere: leave them as external calls
#define C6_LENIENT
#include "Reconstruction/inc/c6ops.hpp"
#include "Reconstruction/inc/c6prog.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/Trade.h"
#include "Reconstruction/src/ASL/StdLib/Sort.inl"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariable.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Economic.h"
#include "Reconstruction/inc/GameCore/AI/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/GrandStrategic.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/City_Utility.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Agenda.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CommemorationType.h"
#include "Reconstruction/src/GameCore/Definition/DefinitionCollectionWithTypeIndexIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PseudoYield.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_SettlementPreference.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Strategy.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitSettlement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GreatPeople.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Reconstruction/inc/GameCore/IndexSerializer/Functions.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Area_Container.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Region_Container.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_PlayerOperations.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Operations_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Modifiers_DynamicModifier.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorSize.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/ActionEvalVector.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.parts/BehaviorTree.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.parts/Blackboard.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.parts/CityPlotEvaluation.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/CivicAnalysis.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.parts/CollectionIndexData.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Tactical.parts/CombatOrders.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/CultureAiAnalyzers.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.parts/DiplomaticEvaluators.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/DiplomaticActionHandler.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/DiplomaticState.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Espionage.parts/EspionageCityAnalysis.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.parts/GameEffectAnalysis.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.parts/GameRequirementAnalysis.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/GrandStrategicRegions.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Homeland.parts/HomelandUnit.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/OperationTargetPoint.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/Operation.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/OperationEnemyPlayer.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/OperationTeam.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/OperationTeamMovement.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/OperationTeamIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitPlanning_Manager.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/ResolutionBestOption.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/StateVector.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Tactical.parts/TacticalUnit.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.parts/TechTreeAnalysis.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Trade.parts/City.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.parts/TradeItem.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Ability.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.parts/InstanceID.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.parts/InstanceOwner.inl"
#include "Civ6/Src/GameCore/Core/Common/City_Utility.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/GameValues.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/PlayerAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/MapAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.parts/PlayerID.inl"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.parts/Discussion.inl"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.parts/Policy.inl"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress_Resolutions.parts/Resolution.inl"
#include "Reconstruction/src/GameCore/Definition/AgendaAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Alliance.parts/Alliance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Boost.parts/Boost.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingPlacement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingProduction.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingDefense.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingMaintenance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingGrantFortification.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/CivicCosts.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/Civic.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/CivicReferences.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.parts/CivilizationAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.parts/CivilizationHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.parts/Civilization.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.parts/DiplomaticAction.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Discussion.parts/Discussion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Discussion.parts/DiscussionEmergency.inl"
#include "Reconstruction/src/GameCore/Definition/GrievanceEra.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.parts/EraReferences.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GoodyHut.parts/GoodyHut.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.parts/Governor.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotion.parts/GovernorPromotion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.parts/GreatPersonClassDistrictValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.parts/GreatPersonClassName.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.parts/GreatPersonClass.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClass.parts/HeroClass.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementTerritory.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementDefense.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/Project.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/ProjectDistrict.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/ProjectSpaceRace.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/ProjectTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PseudoYield.parts/PseudoYield.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resolution.parts/ResolutionEras.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resolution.parts/Resolution.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/TechnologyCosts.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/TechnologyReferences.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/Technology.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.parts/Terrain.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitCombatRange.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitMeleeStrength.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitEvangelize.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitMaintenance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitPseudoYield.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitProductionTraits.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation.parts/UnitOperation.inl"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.parts/InstanceProposal.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/InstanceLocation.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.parts/DroughtID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.parts/InstanceData.inl"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.parts/InstanceState.inl"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/FreeCities_Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/ClimateDataModel.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/Drought.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/ManagerResourceModel.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/NotificationData.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/OneOff.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/ResourceModel.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_HeroesManager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.parts/PossibleEvent.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/ReligionData.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/ReligionCondemnFavor.inl"
#include "Civ6/Src/GameCore/Shared/GameSummary_NewRepository.parts/Repository.inl"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/GameCore_IndexTypes_Serializer.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Area_Container.parts/Container.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.parts/Volcano.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Landmass_Container.parts/Container.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Landmass.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.parts/VisibilityUpdates.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributesWonder.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributesAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributesWorking.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributes.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.parts/Chokepoint.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.parts/InstanceDistrictValue.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_StartRegion.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.parts/CoastalLowlandDataHandler.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/CollectorOr.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/CollectorDefault.inl"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_BaseMessage.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.parts/OneOffID.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.parts/ScratchPointers.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.parts/Coordinates.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_NodeVector.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Congress.parts/Congress.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/Districts.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/AliveIDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerTeams.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerLocalPlayer.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerMinorIDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/OffMapSpy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.parts/Treasury.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.parts/TreasuryUnitMaintenance.inl"
#include "Civ6/Src/GameCore/Shared/Base/Quests_Manager.parts/ManagerAccess.inl"
#include "Civ6/Src/GameCore/Shared/Base/Quests_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Player.parts/PlayerNotifications.inl"
#include "Civ6/Src/GameCore/Shared/GameSummary_Repository.parts/GameSummaryRepository.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/GreatPersonAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/BarbarianTribeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/BuildCharges.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/IgnoreRivers.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.parts/BaseHandler.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/Request.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/ReligionInitiation.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/PlunderFaith.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/ReligionHealCharges.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/SightModifiers.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ChangedObjectEntry.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ValueChangeHandler.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ValueChangedEntry.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.parts/EmergencyReference.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_FactoryRepository.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Modifiers_DynamicModifier.parts/DynamicModifierArchive.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_RequirementLibrary.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate3.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate4.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/BufferVector.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashMap.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/FixedBuffer.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/ActionEvalVector.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/AiTarget.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/BarbarianKnowledge.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.parts/BehaviorTree.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.parts/DataEntry.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.h"
#include "CivTech/Libs/Serialization/Common/StreamOperators/Stream_TypesContainers.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.parts/BeliefAnalysis.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.parts/BeliefAnalysisJob.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.parts/CityBuild.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.parts/CityEvaluationJob.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.parts/CityPlotEvaluation.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.parts/CityPlotInfo.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.parts/CityPlotReservationInfo.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/CivicAnalysis.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/CivicAnalyzer.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Handle.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/CultureAi.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Culture_GreatWorks.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.parts/DealItemEval.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.parts/Diplomatic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/DiplomaticActionHandler.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/DiplomaticState.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/DiplomaticTransition.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Economic.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Espionage.parts/Espionage.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Espionage.parts/EspionageCityAnalysis.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/ExplorationInfo.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Governors.parts/GovernorAnalysis.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Governors.parts/GovernorAnalyzer.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Governors.parts/GovernorPromotionAnalysis.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/GrandStrategic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/GreatWorkCollectionAnalysis.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Homeland.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotion.parts/UnitPromotion.inl"
#include "Reconstruction/inc/c6elems.hpp"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.parts/Instance.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/TPlotCoord2.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Tactical.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Moves.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Homeland.parts/HomelandAiRecruiter.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitPlanning_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AllowedMove.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Reconstruction/src/GameCore/InvalidID.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Movement.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/XP2/Common/Route_Builder.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Player_Shared.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/FormationAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_PlunderTradeRoute.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Promote.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_ActivateGreatPerson.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Formation.h"
#include "Civ6/Src/GameCore/Shared/XP1/UnitCommands/Unit_Commands_SpreadDissent.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_DesignatePark.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_EvangelizeBelief.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_FoundReligion.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_BuildImprovement.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Fortify.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_FoundCity.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_MakeTradeRoute.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_MoveTo.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Pillage.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_ReligiousHeal.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_RemoveHeresy.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_RestRepair.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_SpreadReligion.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.h"
#include "Civ6/Src/GameCore/Shared/XP2/UnitOperations/XP2_Unit_Operations_TourismBomb.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Tourism.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_NameManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_DatabaseUtility.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Shared/Random.h"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate2.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/MakeDelegate.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_SkipTurn.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Homeland.parts/HomelandUnit.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.parts/Military.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.parts/MilitaryDefense.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Moves.parts/Move.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Moves.parts/MoveList.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/Operation.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/OperationEvaluator.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/OperationTeam.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/TeamDefinition.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/TeamRequirement.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitPlanning_Manager.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/PlayerKnowledge.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/PolicyAnalysis.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/PolicyAnalyzer.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.parts/Religious.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.parts/Research.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/ResolutionAnalysis.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/ResolutionAnalyzer.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/RockBandAnalysis.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/RockBandAnalyzer.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/StateVector.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Tactical.parts/TacticalUnit.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.parts/TechAnalyzer.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.parts/TechTreeAnalysis.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Trade.parts/CityTradeConnection.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/TriggeredTransition.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitProduction.parts/UnitEfficiencyInfo.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitProduction.parts/UnitProduction.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/VictoryStrategy.parts/VictoryStrategy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/WarKnowledge.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.parts/CampLocation.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.parts/CampLocationEvaluation.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/BarbarianClans_Manager.parts/ClansManager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/BarbarianClans_Manager.parts/UniqueUnitClaimData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Dispatcher.parts/Entry.auto.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Visibility_Instance.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.inl"
#include "Civ6/Src/GameCore/Core/Cache/Cache_System_EventStream_IComponentManager.parts/EntryStatus.auto.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Archaeology.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Experience.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Manager.parts/MovementNode.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.parts/CityIdentityPressure.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/CityReligiousPressure.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_BaseHandler.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.parts/GreatWorkBuilding.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Map.inl"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.parts/Policy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Context_Achievements.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Landmass.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Buildings.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Game_CapabilityTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Eras.h"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"
#include "EASTL/string.h"
#include "Civ6/Src/GameCore/Shared/Base/BarbarianClans_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress_Resolutions.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/Building.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Continent.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Difficulty.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/District.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonIndividual.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Happiness.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/Improvement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Map.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedVolcano.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy_XP1.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resolution.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ResolutionEffect.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Route.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Victory.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_WMD.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_DealTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.h"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_HeroesManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_NationalParks.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Reconstruction/src/GameCore/Interfaces/IAchievements1.hpp"
#include "Reconstruction/src/GameCore/Interfaces/IEngineUtility1.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_CityContainer.h"
#include "Civ6/Src/GameCore/Core/Common/Map_CityPlots.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Scoring.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Reconstruction/inc/GameCore/Rules/Buildings/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Route.h"
#include "CivTech/Libs/FileSystem/Common/Path_Buffer.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Agenda.parts/Agenda.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiScoutUse.parts/AiScoutUse.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Alliance.parts/Alliance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Boost.parts/Boost.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/Building.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/Civic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.parts/Civilization.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CommemorationType.parts/CommemorationType.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.parts/DiplomaticAction.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Discussion.parts/Discussion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.parts/Era.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GoodyHut.parts/GoodyHut.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government.parts/Government.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.parts/Governor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotion.parts/GovernorPromotion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.parts/GreatPersonClass.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClass.parts/HeroClass.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/Improvement.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/Project.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PseudoYield.parts/PseudoYield.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resolution.parts/Resolution.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ScoringLineItem.parts/ScoringLineItem.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_SettlementPreference.parts/SettlementPreference.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Strategy.parts/Strategy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TargetType.parts/TargetType.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/Technology.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.parts/Terrain.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TurnPhase.parts/TurnPhase.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation.parts/UnitOperation.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Diplomacy_Types.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/ItemCreator.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/PendingDeal.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/PlayerDeals.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/PlayerWorkingDeals.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/WorkingDeal.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Manager.parts/PendingAction.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Session.inl"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.parts/DroughtID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.parts/EmergencySignal.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Archaeology.parts/ArchaeologicalRecord.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.parts/PlayerAllowances.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.parts/CivicNode.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/AtmosphereModel.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/ClimateData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/ClimateDataHandler.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/ClimateDataModel.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/Drought.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/DroughtModel.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/OneOff.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/OneOffModel.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/ResourceModel.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/SeaLevelModel.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/Storm.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/StormModel.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.parts/DiplomaticRelations.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.parts/PlayerIndustry.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.parts/ResourceMonopolySummary.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.parts/NuclearReactors.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GossipManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Gossip.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GossipManager.parts/TurnVisibility.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_NameManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Gossip_Occurrence.parts/Occurrence.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GossipManager.parts/RegistrationEntry.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GossipManager.parts/TurnVisibility.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.parts/GreatWork.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_NationalParks.parts/ParkData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.parts/RandomEvents.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/ReligionData.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP1/Game_SecretSocietyManager.parts/SecretSociety.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP1/Game_SecretSocietyManager.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Core/Common/Game_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotionCondition.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_SecretSociety.h"
#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.inl"
#include "Civ6/Src/GameCore/Shared/Reporting_Value.h"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Stats.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Techs.parts/TechNode.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Techs.parts/Techs.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Archaeology.parts/TempArchaeologicalRecord.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Archaeology.parts/TempVectorRecord.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_VictoryManager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Summary.inl"
#include "Civ6/Src/GameCore/Shared/GameSummary_NewRepository.parts/InternedString.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/HashID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.parts/Boundaries.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.parts/Eruption.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.parts/Ice.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_FeaturePlots.parts/FeatureLayout.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Landmass.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/MapAnalysis.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/MapAnalysis.parts/CircumCircleFuncPtr.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributes.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.parts/Chokepoint.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Region_Container.inl"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Region_Builder.parts/ContinentMarking.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/MapAnalysis.parts/RegionCell.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.parts/IRiverDataModel.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedRiver.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.parts/SparseComponentIDGridEntry.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Start_Positioner.parts/StartPosInfo.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.parts/CoastalLowlandDataHandler.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.parts/CoastalLowlandDataModel.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.parts/NationalParkID.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.parts/PackedCoord.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.parts/ResultNode.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_TwoLayer.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.parts/WorkingNode.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.parts/WorkingNodeCacheData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/BeliefYield.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/BuildingFavor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/CapturedSpy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/CityWithSources.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Congress.parts/Congress.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_CulturalIdentity.parts/CulturalIdentity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/CultureBombTrigger.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.parts/DiplomaticModifierTracker.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictAndBuildingsCreateUnitWithAbilityByClass.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictCreateUnit.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictCreateYield.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictUnlockCivic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictUnlockTech.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/Districts.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Eras.parts/Eras.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/Espionage.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaForCivic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Visibility.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Initializer.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/FeatureUnlock.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Formations.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.parts/GreatPeoplePoints.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/GreatWorkObjectTourismModifier.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Player_Heroes.parts/HeroClaimData.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Player_Heroes.parts/Heroes.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Improvements.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/MessageData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/MissionHistoryRecord.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/NotificationID.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Player_Operations_Types.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/PolicyFavor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Quests.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Player_Reflection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/ReligionBuildingYieldModifier.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/TourismIntoFavor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.parts/Treasury.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/UnitID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.parts/Units.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_WMDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.parts/YieldChangePerEarnedGreatPersonClassOnResourceType.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerCulture_Reflection.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.parts/StormID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.parts/Edge.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Route.inl"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.parts/Vertex.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/AttackRangeModifiers.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/CombatModifiers.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_BaseHandler.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Request.parts/Command.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Request.parts/Request.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.parts/Espionage.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/HealthModifiers.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/HealthReligionModifiers.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/MovementModifiers.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.parts/MovementNode.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.parts/BaseHandler.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/Node.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/Operation.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/PreOperationState.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/Request.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/SightModifiers.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.parts/ArgumentDefinition.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentFunction.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_DatabaseUtility.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Modifier.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierDefinition.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Requirement.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementDefinition.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.parts/IRequirementFactory.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementSet.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementSetDefinition.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_MetaDataProvider.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ModifierLibrary.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ModifierSystem.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Modifiers_DynamicModifier.parts/DynamicModifierComparator.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_RequirementSystem.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TextProvider.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.parts/TypeInfoArgument.auto.inl"
#include "CivTech/Libs/Math/Common/Math_Hex.parts/HEXVec_i.auto.inl"
#include <algorithm>
#include <functional>
#include <utility>

// The XP2 analysis records can unwind through their last fixed-point copy.

// (conversion instantiation removed)
template const GameCore::AI::CitySettleSiteEvaluation*
::Types::Vector<GameCore::AI::CitySettleSiteEvaluation, ::Types::LinearAlloc::Default<1, 0>>::begin() const;
template const GameCore::AI::CitySettleSiteEvaluation*
::Types::Vector<GameCore::AI::CitySettleSiteEvaluation, ::Types::LinearAlloc::Default<1, 0>>::end() const;

namespace GameCore::AI {
extern CitySettlementPreferences SETTLEMENT_MIN_VALUE_NEEDED;
extern CitySettlementPreferences SETTLEMENT_ADDITIONAL_VALUE_PER_CITY;
extern CitySettlementPreferences SETTLEMENT_DECAY_AMOUNT;
extern CitySettlementPreferences SETTLEMENT_DECAY_TURNS;
extern CitySettlementPreferences SETTLEMENT_CITY_MINIMUM_VALUE;
extern CitySettlementPreferences SETTLEMENT_CITY_VALUE_MULTIPLIER;
extern AiEvent AI_EVENT_RELIGIOUS_CITY_CONVERTED;
extern AiEvent AI_EVENT_DESIRE_SETTLE;
extern AiEvent AI_EVENT_MANAGE_GREAT_PERSON;
}

namespace GameCore {
extern PseudoYieldTypes PSEUDOYIELD_GOLDENAGE_POINT;
extern PseudoYieldTypes PSEUDOYIELD_UNIT_SETTLER;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x211fe30
GrandStrategic::GrandStrategic()
    : m_syncArchive(*this, AutoVariableString("AI::GrandStrategic"), AutoVariable::GetSyncManager()),
      m_pPlayer(nullptr),
      m_priority("m_priority", m_syncArchive, static_cast<Control::ControlPriority>(4), false),
      m_settleCities("m_settleCities", m_syncArchive),
      m_cityPlanner("m_cityPlanner", m_syncArchive),
      m_primaryRegions("m_primaryRegions", m_syncArchive),
      m_expansionRegions("m_expansionRegions", m_syncArchive),
      m_tertiaryRegions("m_tertiaryRegions", m_syncArchive),
      m_doneIslandCheck("m_doneIslandCheck", m_syncArchive, false, false),
      m_isOnIsland("m_isOnIsland", m_syncArchive, false, false),
      m_commemorateEra("m_commemorateEra", m_syncArchive, false, false),
      m_victoryManager("m_victoryManager", m_syncArchive),
      m_yieldSensitivityBoost("m_yieldSensitivityBoost", m_syncArchive) {
    auto* logging = Context::Globals::GetLogging();
    logging->SetLogFileName(
        GameCore::Utilities::MakeHash("PLAYER_SETTLEMENT_ANALYSIS_LOG_ID"), L"AI_SiteEval.csv", 0,
        "Game Turn, Player, Region, Plot, Yield Inner, Yields Total, Terrains, My nearest, Enemy nearest, Coastal, River, Valid, New Resources, Num Resources Inner, Num Resources Total, Num Features");
}

// Linux XP2 RVA 0x21214c0
void GrandStrategic::InitializePostLoad() {
    m_victoryManager.edit().InitializePostLoad();
    auto& cities = m_pPlayer->EditCities();
    for (auto& city : cities) city.EditCityBuildAI().InitializePostLoad();
}

// Linux XP2 RVA 0x2120740
void GrandStrategic::Initialize(GameCore::Player::Instance* player) {
    m_pPlayer = player;
    InitArchive();
    if (Context::Globals::GetParameters()) {
        m_unitProduction.Initialize(player);
        m_victoryManager.edit().Initialize(player);
    }
    m_cityPlanner.edit().Initialize(player);
    m_cityPlanner.edit().ResetExpansionScore(
        m_settlementValues[static_cast<std::int64_t>(SETTLEMENT_MIN_VALUE_NEEDED)],
        m_settlementValues[static_cast<std::int64_t>(SETTLEMENT_ADDITIONAL_VALUE_PER_CITY)]);
    auto& pseudoYieldAdjustments = m_pseudoYieldAdjustments;
    FixedPointT<8> zeroPseudoYieldAdjustment(0);
    pseudoYieldAdjustments.Initialize(zeroPseudoYieldAdjustment);
    auto& yieldSensitivityBoost = m_yieldSensitivityBoost.edit();
    FixedPointT<8> zeroYieldSensitivityBoost(0);
    yieldSensitivityBoost.Initialize(zeroYieldSensitivityBoost);
    auto& yieldSensitivity = m_yieldSensitivity;
    FixedPointT<8> zeroYieldSensitivity(0);
    yieldSensitivity.Initialize(zeroYieldSensitivity);
    bool doneIslandCheck;
    bool isOnIsland;
    bool commemorateEra;
    doneIslandCheck = false;
    m_doneIslandCheck = std::move(doneIslandCheck);
    isOnIsland = false;
    m_isOnIsland = std::move(isOnIsland);
    commemorateEra = false;
    m_commemorateEra = std::move(commemorateEra);
    InitializeSignals();
}

// Linux XP2 RVA 0x2120ea0
void GrandStrategic::InitializeSignals() {
    m_unitProduction.Reset();
    m_turnActivatedSignal = m_pPlayer->GetSignals().OnTurnActivate.Subscribe(
        Message::Slot(this, &GrandStrategic::DoTurnActivate));
    m_startTurnSignal = m_pPlayer->GetSignals().OnStartNewTurn.Subscribe(
        Message::Slot(this, &GrandStrategic::BeginTurn));
    m_offTurnSignal = m_pPlayer->GetSignals().OnOffTurnProcessing.Subscribe(
        Message::Slot(this, &GrandStrategic::DoOffTurn));
    m_playerYieldBonus = m_pPlayer->GetSignals().YieldBonus.Subscribe(
        Message::Slot(this, &GrandStrategic::DesiredYieldBonus));
    m_cityConverted = Context::Globals::GetGame()->GetSignals().OnCityChangesReligion.Subscribe(
        Message::Slot(this, &GrandStrategic::OnCityConverted));
    m_eraChanged = Context::Globals::GetGame()->GetSignals().OnGameEraChanged.Subscribe(
        Message::Slot(this, &GrandStrategic::OnEraChanged));
    m_populationChangedHandle = Context::Globals::GetGame()->GetSignals().OnCityPopulationChanged.Subscribe(
        Message::Slot(this, &GrandStrategic::OnPopulationChanged));
}

// Linux XP2 RVA 0x2122f70
GameCore::AI::OffTurnProcessingStatus GrandStrategic::DoOffTurn(
    GameCore::AI::ShouldContinueFunction shouldContinue) {
    if (!m_unitProduction.IsReady()) {
        auto& globalAi = Context::Globals::GetGame()->GetGlobalAi();
        globalAi.SubmitJob(m_victoryManager.edit(), "Victory Conditions");
        for (auto& region : m_settleCities.edit())
            globalAi.SubmitJob(region, "Settle City Evaluation");
        globalAi.RunJobs();
        m_unitProduction.CalculateBestUnits();
        return shouldContinue();
    }
    return GameCore::AI::OffTurnProcessingStatus::NOT_PROCESSED;
}

// Linux XP2 RVA 0x2123670
int GrandStrategic::GetBestSettleLocationInArea(GameCore::PlotCoord& location,
                                                GameCore::IDType area) const {
    GameCore::FixedPoint bestScore(0);
    const auto& regions = Context::Globals::GetMap()->GetRegions();
    for (const auto& evaluator : m_settleCities.get()) {
        if (!evaluator.HasLocation()) continue;
        const auto* region = regions.Get(evaluator.GetRegion());
        if (!region || region->GetArea() != area) continue;
        if (evaluator.begin()->Score > bestScore) {
            bestScore = evaluator.begin()->Score;
            location = evaluator.begin()->Location;
        }
    }
    return bestScore.AsInt();
}

// Linux XP2 RVA 0x2121570
void GrandStrategic::Uninitialize() {
    m_syncArchive.SetID(UINT32_MAX);
    m_cityPlanner.edit().Uninitialize();
    if (m_pPlayer) {
        m_pPlayer->GetSignals().OnTurnActivate.Unsubscribe(m_turnActivatedSignal);
        m_pPlayer->GetSignals().OnStartNewTurn.Unsubscribe(m_startTurnSignal);
        m_pPlayer->GetSignals().OnOffTurnProcessing.Unsubscribe(m_offTurnSignal);
        m_pPlayer->GetSignals().YieldBonus.Unsubscribe(m_playerYieldBonus);
        Context::Globals::GetGame()->GetSignals().OnCityChangesReligion.Unsubscribe(m_cityConverted);
        Context::Globals::GetGame()->GetSignals().OnCityPopulationChanged.Unsubscribe(m_populationChangedHandle);
        Context::Globals::GetGame()->GetSignals().OnGameEraChanged.Unsubscribe(m_eraChanged);
    }
    m_pPlayer = nullptr;
    m_settleCities.edit().clear();
    m_unitProduction.Uninitialize();
    m_victoryManager.edit().Uninitialize();
    m_scenarioSpecificCommands.clear();
    m_primaryRegions.edit().clear();
    m_expansionRegions.edit().clear();
    m_tertiaryRegions.edit().clear();
}

// Linux XP2 RVA 0x2121710
bool GrandStrategic::BeginTurn(GameCore::AI::Control::ControlPriority priority) {
    (void)priority;
    m_unitProduction.Reset();
    m_victoryManager.edit().BeginTurn();
    for (auto& region : m_settleCities.edit()) region.Reset();
    return true;
}

// Linux XP2 RVA 0x21217a0
void GrandStrategic::DoTurnActivate(GameCore::AI::Control::ControlPriority priority,
                                    bool firstActivation) {
    if (priority != m_priority.get() || !firstActivation) return;

    if (m_settleCities.get().size() == 0) {
        const auto& map = Context::Globals::GetMap();
        const auto& regions = map->GetRegions();
        m_settleCities.edit().reserve(regions.GetCount());
        for (const auto& region : regions) {
            const auto& area = map->GetAreas().Get(region.GetArea());
            if (!area || region.GetPlotCount() <= 0) continue;
            m_settleCities.edit().push_back();
            m_settleCities.edit().back().Initialize(
                static_cast<GameCore::PlayerTypes>(m_pPlayer->GetID()), region.GetID(),
                [this](const GameCore::Map::Plot::Instance* plot,
                       GameCore::AI::CitySettleSiteEvaluation& site,
                       GameCore::AI::PlotEvaluation& scratch) {
                    return m_cityPlanner.get().EvaluateSettleLocation(plot, site, scratch);
                },
                [](GameCore::AI::PlotEvaluation& scratch) { scratch.Initialize(); });
        }

        auto& globalAi = Context::Globals::GetGame()->GetGlobalAi();
        for (auto& region : m_settleCities.edit()) globalAi.SubmitJob(region, "Settle City Evaluation");
        globalAi.RunJobs();
        globalAi.WaitForJobs();
    }

    m_cityPlanner.edit().SetBaseExpansionScore(
        m_settlementValues[static_cast<std::int64_t>(SETTLEMENT_MIN_VALUE_NEEDED)]);
    m_cityPlanner.edit().DoTurnActivate(
        m_settlementValues[static_cast<std::int64_t>(SETTLEMENT_DECAY_TURNS)],
        m_settlementValues[static_cast<std::int64_t>(SETTLEMENT_DECAY_AMOUNT)]);
    m_victoryManager.edit().DoTurnActivate();

    GameCore::PlotCoord settleLocation;
    const int settleScore = GetBestSettleLocation(settleLocation, GameCore::PlotCoord());
    const GameCore::Definition::Era* const& playerEra = Definitions::GetEraDefinitions().At(
        static_cast<unsigned>(m_pPlayer->GetEra()));
    const FixedPoint eraMultiplier(
        playerEra ? 1.0f + playerEra->GetChronologyIndex() * 0.5f : 1.0f);
    FixedPoint baseScore(m_settlementValues[static_cast<std::int64_t>(SETTLEMENT_CITY_MINIMUM_VALUE)]);
    const int cityMultiplier = m_settlementValues[static_cast<std::int64_t>(SETTLEMENT_CITY_VALUE_MULTIPLIER)];
    FixedPoint basePriorityMod(0);

    if (settleScore >= m_cityPlanner.get().GetExpansionScore() && !m_pPlayer->IsHuman()) {
        GameModifierAnalysis treeTrigger;
        GameCore::UnitTypes settler = static_cast<GameCore::UnitTypes>(-1);
        for (const auto& unitDef : Definitions::GetUnitDefinitions()) {
            if (!unitDef->IsFoundCity()) continue;
            settler = static_cast<GameCore::UnitTypes>(static_cast<int>(unitDef->GetCollectionIndex()));
            break;
        }

        if (settler == static_cast<GameCore::UnitTypes>(-1)) {
            treeTrigger.Count = (eraMultiplier *
                FixedPoint(std::max(cityMultiplier * settleScore, baseScore.AsInt()))).AsInt();
        } else {
            for (const auto& city : m_pPlayer->GetCities()) {
                baseScore = std::max(baseScore, city.GetCityBuildAI().PresentValueOf(settler));
            }
            treeTrigger.Count = (eraMultiplier * baseScore).AsInt();
        }

        treeTrigger.Count -= 50 * ValueManager::NormalizePseudoYields(
            FixedPoint(Context::Globals::GetParameters()->THRESHOLD_SHIFT_PER_CITY()),
            PSEUDOYIELD_GOLDENAGE_POINT, m_pPlayer, static_cast<GameCore::PlayerTypes>(-1)).Abs().AsInt();
        m_pPlayer->GetSignals().OnAiUnitEvent.Dispatch(AI_EVENT_DESIRE_SETTLE, &treeTrigger);

        baseScore = eraMultiplier * std::max(baseScore, FixedPoint(1));
        basePriorityMod = std::max(FixedPoint(settleScore) / baseScore, FixedPoint(1));
    }

    m_pseudoYieldAdjustments[static_cast<int>(PSEUDOYIELD_UNIT_SETTLER)] =
        basePriorityMod * cityMultiplier;

    if (!m_pPlayer->IsHuman()) {
        for (const auto& unit : m_pPlayer->GetUnits()) {
            if (!unit.GetGreatPerson().IsGreatPerson() || unit.GetAiController() != UINT32_MAX) continue;
            GameModifierAnalysis treeTrigger;
            treeTrigger.UnitList.push_back(unit.GetID());
            if (unit.GetGreatPerson().HasPassiveEffect() &&
                unit.GetGreatPerson().GetGreatPersonEra() != static_cast<GameCore::EraTypes>(-1) &&
                unit.GetGreatPerson().GetGreatPersonEraChronologyIndex() + 1 >=
                    static_cast<int>(m_pPlayer->GetEra()))
                continue;
            m_pPlayer->GetSignals().OnAiUnitEvent.Dispatch(AI_EVENT_MANAGE_GREAT_PERSON, &treeTrigger);
        }
    }

    if (m_commemorateEra.get()) {
        CommemorateEraChange();
        m_commemorateEra = false;
    }

    m_yieldSensitivityBoost.edit().Reset(FixedPoint(0));
    for (const auto& yield : Definitions::GetYieldDefinitions()) {
        const auto yieldType = static_cast<GameCore::YieldTypes>(static_cast<int>(yield->GetCollectionIndex()));
        const int yieldIndex = static_cast<int>(yieldType);
        const FixedPoint& weight = m_yieldSensitivity[yieldIndex];
        if (!(weight > FixedPoint(0))) continue;

        int numKnownMajors = 0;
        FixedPoint yieldTotal(0);
        FixedPoint maxYield(0);
        FixedPoint myYield = m_pPlayer->GetStats().GetYield(yieldType, true);
        for (auto* const majorCiv : GameCore::Player::Manager::GetInstance().GetAliveMajors()) {
            if (m_pPlayer->GetID() == majorCiv->GetID() ||
                m_pPlayer->GetDiplomacy().HasMet(majorCiv->GetID())) {
                ++numKnownMajors;
                const FixedPoint majorYield = majorCiv->GetStats().GetYield(yieldType, true);
                yieldTotal += majorYield;
                maxYield = std::max(majorYield, maxYield);
            }
        }

        FixedPoint stdDev(0);
        if (numKnownMajors > 1) {
            const FixedPoint yieldAverage = yieldTotal / FixedPoint(numKnownMajors);
            for (auto* const majorCiv : GameCore::Player::Manager::GetInstance().GetAliveMajors()) {
                if (m_pPlayer->GetID() == majorCiv->GetID() ||
                    m_pPlayer->GetDiplomacy().HasMet(majorCiv->GetID())) {
                    const FixedPoint difference = majorCiv->GetStats().GetYield(yieldType, true) - yieldAverage;
                    stdDev += difference * difference;
                }
            }

            stdDev = std::sqrt(stdDev.AsFloat() / (numKnownMajors - 1));
        }
        if (stdDev > FixedPoint(0) && myYield < maxYield) {
            const FixedPoint gap = (maxYield - myYield) / stdDev;
            m_yieldSensitivityBoost.edit()[yieldIndex] = m_yieldSensitivity[yieldIndex] * gap;
        }
    }

    if (!m_doneIslandCheck.get() || m_isOnIsland.get()) {
        for (const auto& city : m_pPlayer->GetCities().GetList()) {
            const auto* area = city.GetPlot()->GetArea();
            if (!(m_pPlayer->GetTargets().GetAreaPercentRevealed(area->GetID()) > 0.5f)) continue;
            m_doneIslandCheck = true;
            const int numAreaPlots = area->GetPlotCount();
            const int numAreaCoastPlots = area->GetCoastalPlotCount();
            const int minimum = numAreaPlots *
                Context::Globals::GetParameters()->AI_ISLAND_COAST_PERCENTAGE() / 100;
            if (numAreaCoastPlots < minimum) {
                m_isOnIsland = false;
                break;
            }
            m_isOnIsland = true;
        }
    }

    const auto& timeline = GameCore::Game::GreatPeople::Get();
    for (const auto& gpClass : Definitions::GetGreatPersonClassDefinitions()) {
        if (!gpClass->GetPseudoYieldReference()) continue;
        const GameCore::PseudoYieldTypes pseudoYieldType = static_cast<GameCore::PseudoYieldTypes>(static_cast<int>(
            gpClass->GetPseudoYieldReference()->GetCollectionIndex()));
        const GameCore::GreatPersonClassTypes greatPersonClass = static_cast<GameCore::GreatPersonClassTypes>(static_cast<int>(gpClass->GetCollectionIndex()));
        const int pseudoYieldIndex = static_cast<int>(pseudoYieldType);
        m_pseudoYieldAdjustments[pseudoYieldIndex] = 0;

        if (!timeline.IsClassAvailable(greatPersonClass) ||
            (gpClass->GetMaxPlayerInstances().IsValid() &&
             timeline.CountPeopleReceivedByPlayer(greatPersonClass,
                                                  static_cast<GameCore::PlayerTypes>(m_pPlayer->GetID())) >=
                 gpClass->GetMaxPlayerInstances().Get())) {
            m_pseudoYieldAdjustments[pseudoYieldIndex] =
                FixedPoint(-1) - m_pseudoYieldPriorityBoost[pseudoYieldIndex];
            continue;
        }

        if (!(m_pseudoYieldPriorityBoost[pseudoYieldIndex] > FixedPoint(0)) &&
            !(m_victoryManager.get().PseudoYieldBonus(static_cast<GameCore::PseudoYieldTypes>(pseudoYieldIndex)) >
              FixedPoint(0)))
            continue;

        const FixedPoint pointsEarnedThisTurn =
            m_pPlayer->GetGreatPeoplePoints().GetPointsEarnedThisTurn(greatPersonClass);
        int competitionNumber = GameCore::Player::Manager::GetInstance().GetAliveMajorsCount() / 3;
        for (const auto& major : GameCore::Player::Manager::GetInstance().GetAliveMajors()) {
            if (major->GetGreatPeoplePoints().GetPointsEarnedThisTurn(greatPersonClass) >
                pointsEarnedThisTurn) --competitionNumber;
        }
        if (competitionNumber >= 0) {
            const float MIN_GPP_BOOST = 0.1f;
            m_pseudoYieldAdjustments[pseudoYieldIndex] = std::max(
                m_pseudoYieldPriorityBoost[pseudoYieldIndex] +
                    m_victoryManager.get().PseudoYieldBonus(static_cast<GameCore::PseudoYieldTypes>(pseudoYieldIndex)),
                FixedPoint(MIN_GPP_BOOST));
        }
    }

    const auto logId = GameCore::Utilities::MakeHash("PLAYER_SETTLEMENT_ANALYSIS_LOG_ID");
    if (!Context::Globals::GetLogging()->GetTypeLevel(logId)) return;
    GameCore::Interfaces::ILogFile1* log = Context::Globals::GetLogging()->GetLogFile(logId);
    if (!log) return;

    const int turn = Context::Globals::GetGame()->GetCurrentGameTurn();
    String::Basic temp;
    for (const auto& region : m_settleCities.get()) {
        log->Message("%d, %d, REGION START %d", turn, m_pPlayer->GetID(), region.GetRegion());
        for (const auto& site : region) {
            log->Message(", , %d:%d, %3.2f", site.Location.x, site.Location.y,
                         static_cast<double>(site.Score.AsFloat()));
        }
    }
}

// Linux XP2 RVA 0x2123ba0
void GrandStrategic::GetBestSettleLocations(
    uint numSpots, GameCore::FixedPoint minScore,
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0>>& locations,
    ::Types::Vector<GameCore::AI::SettleScoreInformation, ::Types::LinearAlloc::Default<1, 0>>& scores) const {
    locations.clear();
    scores.clear();
    ::Types::Vector<FixedPoint, ::Types::LinearAlloc::Default<1, 0>> bestScores;
    FixedPoint lowestScore = minScore;
    const auto* map = Context::Globals::GetMap();
    ::Types::Vector<PlotCoord, ::Types::LinearAlloc::Default<1, 0>> chosen(numSpots);
    for (const auto& region : m_settleCities.get()) {
        if (!region.HasLocation()) continue;
        chosen.clear();
        for (const CitySettleSiteEvaluation& evaluation : region) {
            if (evaluation.Score <= minScore) break;
            if (bestScores.size() >= numSpots && evaluation.Score < lowestScore) break;
            bool isTooClose = false;
            for (const PlotCoord& location : chosen) {
                if (map->GetPlotDistance(location, evaluation.Location) < 3) {
                    isTooClose = true;
                    break;
                }
            }
            if (isTooClose) continue;
            chosen.push_back(evaluation.Location);
            if (bestScores.size() < numSpots) {
                lowestScore = bestScores.size() ? std::min(lowestScore, evaluation.Score) : evaluation.Score;
                locations.push_back(map->GetPlot(evaluation.Location)->GetIndex());
                bestScores.push_back(evaluation.Score);
            } else {
                const int index = std::min_element(bestScores.begin(), bestScores.end()) - bestScores.begin();
                locations[index] = map->GetPlot(evaluation.Location)->GetIndex();
                bestScores[index] = evaluation.Score;
                lowestScore = *std::min_element(bestScores.begin(), bestScores.end());
            }
        }
    }

    PlotEvaluation scratchpad;
    scratchpad.Initialize();
    CitySettleSiteEvaluation evaluation;
    for (int i = 0; bestScores.size() > i; ++i) {
        const Map::Plot::Instance* plot = map->GetPlot(locations[i]);
        if (!plot) continue;
        m_cityPlanner.get().EvaluateSettleLocation(plot, evaluation, scratchpad);
        SettleScoreInformation information;
        m_cityPlanner.get().ScorePlot(scratchpad, &information);
        scores.push_back(information);
    }
}

// Linux XP2 RVA 0x2123af0
GameCore::FixedPoint GrandStrategic::GetPlayerDiscount() const {
    return Context::Globals::GetGame()->GetGlobalAi().GetDefaultAiDiscount();
}

// Linux XP2 RVA 0x2121790
bool GrandStrategic::IsPursuingStrategy(int strategyIndex) const {
    return m_victoryManager.get().IsPursuingStrategy(strategyIndex);
}

// Linux XP2 RVA 0x21232e0
GameCore::FixedPoint GrandStrategic::DesiredYieldBonus(GameCore::YieldTypes) {
    return FixedPointT<8>(0);
}

// Linux XP2 RVA 0x2123270
void GrandStrategic::OnPopulationChanged(const GameCore::City::Instance* city, int) {
    if (city->GetOwner() == m_pPlayer->GetID()) {
        m_cityPlanner.edit().ChangeExpansionScore(
            -2 * m_settlementValues[static_cast<std::int64_t>(SETTLEMENT_DECAY_AMOUNT)]);
    }
}

// Linux XP2 RVA 0x21235f0
bool GrandStrategic::IsDoneOffTurn() const {
    bool doneOffTurn = true;
    for (const auto& siteEval : m_settleCities.get()) doneOffTurn &= siteEval.IsReady();
    return doneOffTurn && m_unitProduction.IsReady();
}

// Linux XP2 RVA 0x2122c30
void GrandStrategic::CommemorateEraChange() {
    struct CommemorationCompare {
        GameCore::CommemorationTypes Type;
        FixedPointT<8> Value;
        bool IsFavored;
    };

    eastl::vector<GameCore::CommemorationTypes, eastl::allocator> commemorationOptions;
    const auto& gameEras = GameCore::Game::Eras::Get();
    gameEras.GetPlayerCommemorateChoices(m_pPlayer->GetID(), commemorationOptions);
    const int numChoices = gameEras.GetPlayerNumAllowedCommemorations(m_pPlayer->GetID());
    bool isGoldenAge = gameEras.HasGoldenAge(m_pPlayer->GetID());
    if (!isGoldenAge) isGoldenAge = gameEras.HasHeroicGoldenAge(m_pPlayer->GetID());

    const auto& commemorationModifiers =
        Context::Globals::GetGame()->GetGlobalAi().GetCommemorationModifierAnalyzers();
    ::Types::Vector<CommemorationCompare, ::Types::LinearAlloc::Default<1, 0> >
        commemorationComparisons;
    for (const auto& option : commemorationOptions) {
        auto& comparison = commemorationComparisons.emplace_back();
        comparison.Type = option;
        comparison.IsFavored = m_favoredCommemorations[static_cast<std::int64_t>(option)] > 0;
        comparison.Value = ValueManager::Value(
            option, *m_pPlayer, &commemorationModifiers[static_cast<std::int64_t>(option)]);
    }

    ASL::StdLib::Sort::sort(
        commemorationComparisons.begin(), commemorationComparisons.end(),
        [](const CommemorationCompare& left, const CommemorationCompare& right) {
            if (left.IsFavored != right.IsFavored) return left.IsFavored;
            return left.Value > right.Value;
        });

    int choice = 1;
    for (auto commemoration = commemorationComparisons.begin();
         commemoration != commemorationComparisons.end() && choice <= numChoices;
         ++choice, ++commemoration) {
        Data::TypedVariantVectorMap momentData;
        momentData.SetVariant(0x6a475e64, static_cast<int>(commemoration->Type));
        GameCore::Player::Operations::Request request;
        if (GameCore::Player::Operations::Manager::MakeRequest(
                m_pPlayer->GetID(), GameCore::Player::Operations::Types::COMMEMORATE,
                momentData, &request) &&
            GameCore::Player::Operations::Manager::CanStart(
                m_pPlayer->GetID(), request, false, nullptr)) {
            GameCore::Messages::PlayerOperation momentOp(m_pPlayer->GetID(), request);
            momentOp.Execute();
        }
    }
}

// Linux XP2 RVA 0x2121260
void GrandStrategic::AddPlayerAgenda(GameCore::AgendaTypes agenda) {
    auto& agendaHandler = Context::Globals::GetGame()->GetGlobalAi().GetAgendaHandler();
    auto& commemorationsHandler = Context::Globals::GetGame()->GetGlobalAi().GetCommemorationsHandler();
    auto& citySettlementHandler = Context::Globals::GetGame()->GetGlobalAi().GetCitySettlementHandler();
    auto& unitPriorityHandler = Context::Globals::GetGame()->GetGlobalAi().GetUnitPriorityHandler();
    auto& yieldBonusHandler = Context::Globals::GetGame()->GetGlobalAi().GetYieldBonusHandler();
    auto& yieldSensitivityHandler = Context::Globals::GetGame()->GetGlobalAi().GetYieldSensitivityHandler();
    auto& pseudoYieldBonusHandler = Context::Globals::GetGame()->GetGlobalAi().GetPseudoYieldBonusHandler();
    auto& projectsHandler = Context::Globals::GetGame()->GetGlobalAi().GetProjectsHandler();
    agendaHandler.ExecuteAgendaQuery(m_favoredAgendas, agenda, m_pPlayer->GetHandicap());
    commemorationsHandler.ExecuteAgendaQuery(m_favoredCommemorations, agenda, m_pPlayer->GetHandicap());
    citySettlementHandler.ExecuteAgendaQuery(m_settlementValues, agenda, m_pPlayer->GetHandicap());
    unitPriorityHandler.ExecuteAgendaQuery(m_unitPriorityBoost, agenda, m_pPlayer->GetHandicap());
    yieldBonusHandler.ExecuteAgendaQuery(m_yieldPriorityBoost, agenda, m_pPlayer->GetHandicap());
    yieldSensitivityHandler.ExecuteAgendaQuery(m_yieldSensitivity.edit(), agenda, m_pPlayer->GetHandicap());
    pseudoYieldBonusHandler.ExecuteAgendaQuery(m_pseudoYieldPriorityBoost.edit(), agenda, m_pPlayer->GetHandicap());
    projectsHandler.ExecuteAgendaQuery(m_favoredProjects, agenda, m_pPlayer->GetHandicap());
    m_victoryManager.edit().AddPlayerAgenda(agenda);
    m_cityPlanner.edit().AddPlayerAgenda(agenda);
}

// Linux XP2 RVA 0x2123170
void GrandStrategic::OnEraChanged(GameCore::EraTypes, GameCore::EraTypes) {
    if (!m_pPlayer->IsHuman()) m_commemorateEra = true;
}

// Linux XP2 RVA 0x2123b20
void GrandStrategic::CreateTertiaryRegions(
    const std::MSVC2012::unordered_set<unsigned int, std::MSVC2012::hash<unsigned int>,
                                       std::equal_to<unsigned int>, std::allocator<unsigned int>>& knownRegions) {
    m_tertiaryRegions.edit().clear();
    for (const auto& regionId : knownRegions) m_tertiaryRegions.edit().push_back(regionId);
}

// Linux XP2 RVA 0x21232f0
void GrandStrategic::OnFoundCity(const GameCore::City::Instance* city) {
    m_cityPlanner.edit().ResetExpansionScore(
        m_settlementValues[static_cast<std::int64_t>(SETTLEMENT_MIN_VALUE_NEEDED)],
        m_settlementValues[static_cast<std::int64_t>(SETTLEMENT_ADDITIONAL_VALUE_PER_CITY)]);

    const auto* cityPlot = city->GetPlot();
    const auto* area = cityPlot->GetArea();
    (void)area;
    if (!cityPlot->GetRegion()) {
        AddPrimaryRegion(UINT32_MAX);
    } else {
        AddPrimaryRegion(cityPlot->GetRegion()->GetID());
        const int numCityPlots = static_cast<int>(GameCore::City::CityHexspace::GetNumPlots());
        for (int plotIndex = 0; plotIndex < numCityPlots; ++plotIndex) {
            const auto* plot = GameCore::City::CityHexspace::GetPlotFromCityIndex(city, plotIndex);
            if (plot) {
                if (plot->GetRegion() != cityPlot->GetRegion() && plot->GetRegion()) {
                    const GameCore::IDType plotRegion = plot->GetRegion()->GetID();
                    AddPrimaryRegion(plotRegion);
                }
            }
        }
    }
}

// Linux XP2 RVA 0x2123050
void GrandStrategic::OnCityConverted(GameCore::City::Instance* city, GameCore::ReligionTypes from,
                                     GameCore::ReligionTypes to) {
    const auto* config = Context::Globals::GetConfiguration();
    if (config && config->IsWorldBuilderEditor()) return;

    if (GameCore::Player::Manager::GetInstance().GetPlayer(city->GetOwner()).IsMajor() &&
        m_pPlayer->GetReligiousAI().GetFavoredReligion() != static_cast<GameCore::ReligionTypes>(-1)) {
        if (from == m_pPlayer->GetReligiousAI().GetFavoredReligion() && from != to) {
            GameModifierAnalysis treeTrigger;
            treeTrigger.CityId = city->GetComponentID();
            m_pPlayer->GetSignals().OnAiUnitEvent.Dispatch(AI_EVENT_RELIGIOUS_CITY_CONVERTED, &treeTrigger);
        }
    }
}

// Linux XP2 RVA 0x2123400
bool GrandStrategic::AddPrimaryRegion(GameCore::IDType regionId) {
    if (std::find(m_primaryRegions.get().begin(), m_primaryRegions.get().end(), regionId) != m_primaryRegions.get().end()) return true;

    m_primaryRegions.edit().push_back(regionId);
    m_expansionRegions.edit().erase(std::remove(m_expansionRegions.edit().begin(), m_expansionRegions.edit().end(), regionId), m_expansionRegions.edit().end());

    if (Context::Globals::GetMap()->GetRegions().Get(regionId)) {
        for (const auto& chokepointId : *Context::Globals::GetMap()->GetRegions().Get(regionId)) {
            const auto* chokepoint = Context::Globals::GetMap()->GetRegions().GetChokepoint(chokepointId);
            const GameCore::IDType expansionRegionId =
                chokepoint->GetFront() == regionId ? chokepoint->GetBack() : chokepoint->GetFront();
            const auto& currentSecondary = m_expansionRegions.get();
            if (std::find(currentSecondary.begin(), currentSecondary.end(), expansionRegionId) ==
                m_expansionRegions.get().end()) {
                m_expansionRegions.edit().push_back(expansionRegionId);
            }
        }
    }
    return true;
}

// XP2 defines this CityPlanner method in GrandStrategic.cpp at line 292.
// Linux XP2 RVA 0x211f060
void CityPlanner::InitializeCityPriorities(
    const ::Types::Vector<FixedPointT<8>, ::Types::LinearAlloc::Default<1, 0> >& yieldAdvantages,
    ::Types::Vector<FixedPointT<8>, ::Types::LinearAlloc::Default<1, 0> >& yieldPreferences) const {
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > yieldPriorityList;
    yieldPriorityList.reserve(yieldAdvantages.size());
    for (const FixedPointT<8>& curAdvantage : yieldAdvantages) {
        int& priority = yieldPriorityList.emplace_back();
        priority = 0;
        for (const FixedPointT<8>& compareAdvantage : yieldAdvantages) {
            if (compareAdvantage > curAdvantage) ++priority;
        }
    }

    yieldPreferences.assign(yieldAdvantages.size(), FixedPointT<8>(0));
    for (uint i = 0, n_end = yieldAdvantages.size(); i < n_end; ++i) {
        if (yieldPriorityList[i] == 0) {
            yieldPreferences[i] = 0.1f;
        } else if (yieldPriorityList[i] == yieldPriorityList.size() - 1) {
            yieldPreferences[i] = -0.1f;
        }
    }
}

} // namespace GameCore::AI

#include "Reconstruction/inc/AutoVariableBodies.hpp"

namespace GameCore::AI {
GrandStrategic::~GrandStrategic() = default;
}

// file-local operators declared elsewhere: leave them as external calls
#define C6_LENIENT
#include "Reconstruction/src/Serialization/GameContainers.inl"
namespace Data { class TypedVariantMap; class VariantMap; Serialization::IStream& operator>>(Serialization::IStream&, TypedVariantMap&); Serialization::OStream& operator<<(Serialization::OStream&, const TypedVariantMap&); Serialization::IStream& operator>>(Serialization::IStream&, VariantMap&); Serialization::OStream& operator<<(Serialization::OStream&, const VariantMap&); }
namespace Serialization { class IStream; class OStream; OStream& operator<<(OStream&, const GameCore::AI::Control::ControlPriority&); IStream& operator>>(IStream&, GameCore::AI::Control::ControlPriority&); }

namespace GameCore {
extern PseudoYieldTypes PSEUDOYIELD_GPP_GENERAL;
extern PseudoYieldTypes PSEUDOYIELD_GPP_MUSICIAN;
extern PseudoYieldTypes PSEUDOYIELD_GOLDENAGE_POINT;
extern PseudoYieldTypes PSEUDOYIELD_DISTRICT;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x2123770
GameCore::FixedPoint GrandStrategic::GetSettleScoreFor(const GameCore::PlotCoord& location) const {
    FixedPointT<8> plotScore(-1);
    for (const auto& settleRegions : m_settleCities.get()) {
        for (const auto& plotEval : settleRegions) {
            if (plotEval.Location == location) return plotEval.Score;
        }
    }
    return plotScore;
}

// Linux XP2 RVA 0x2122b50
int GrandStrategic::GetBestSettleLocation(GameCore::PlotCoord& location,
                                          GameCore::PlotCoord excludeLocation) const {
    FixedPointT<8> bestScore(0);
    for (const auto& settleCity : m_settleCities.get()) {
        if (settleCity.HasLocation() && settleCity.begin()->Score > bestScore &&
            excludeLocation != settleCity.begin()->Location) {
            bestScore = settleCity.begin()->Score;
            location = settleCity.begin()->Location;
        }
    }
    return bestScore.AsInt();
}

// Linux XP2 RVA 0x2123a00
GameCore::FixedPoint GrandStrategic::YieldBonus(GameCore::YieldTypes yield) const {
    return m_yieldPriorityBoost[static_cast<std::int64_t>(yield)] +
           m_victoryManager.get().YieldBonus(yield) +
           m_yieldSensitivityBoost.get()[static_cast<int>(yield)] +
           m_pPlayer->GetEconomicAI().YieldBonus(yield) +
           m_pPlayer->GetReligiousAI().YieldBonus(yield);
}

// Linux XP2 RVA 0x2123840
GameCore::FixedPoint GrandStrategic::PseudoYieldBonus(GameCore::PseudoYieldTypes yield) const {
    const int index = static_cast<int>(yield);
    FixedPointT<8> value = std::max(
        FixedPointT<8>(-1.0f),
        m_pseudoYieldPriorityBoost[index] + m_pseudoYieldAdjustments[index] +
            m_victoryManager.get().PseudoYieldBonus(yield) + m_pPlayer->GetMilitaryAI().PseudoYieldBonus(yield));

    if (yield >= PSEUDOYIELD_GPP_GENERAL && yield <= PSEUDOYIELD_GPP_MUSICIAN) {
        const int points = GameCore::Game::Eras::Get().GetPlayerEraScorePerGreatPersonEarned(m_pPlayer->GetID());
        value += ValueManager::NormalizePseudoYields(
            FixedPointT<8>(points), PSEUDOYIELD_GOLDENAGE_POINT, m_pPlayer, static_cast<GameCore::PlayerTypes>(-1));
    }
    if (yield == PSEUDOYIELD_DISTRICT) {
        const auto* era = Definitions::GetEraDefinitions().At(
            static_cast<uint32_t>(m_pPlayer->GetEra()));
        value += FixedPointT<8>(era->GetChronologyIndex() * 0.5f);
    }
    return value;
}

} // namespace GameCore::AI

// file-local operators declared elsewhere: leave them as external calls
#define C6_LENIENT
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableCopy.inl"
#include "CivTech/Libs/Platform/Common/Platform_Atomics.inl"
#include "CivTech/Libs/String/Common/String_Palette.inl"
#include "CivTech/Libs/Types/Types_List.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.parts/Instance.auto.inl"

// The XP2 analysis records can unwind through their last fixed-point copy.

namespace GameCore::AI {

// Linux XP2 RVA 0x211e180
void GrandStrategic::Write(Serialization::OStream& stream) const {
    uint version = 12;
    stream << version;
    stream << m_pPlayer->GetID();
    stream << m_cityPlanner;
    stream << m_primaryRegions;
    stream << m_expansionRegions;
    stream << m_tertiaryRegions;
    stream << m_settleCities;
    stream << m_doneIslandCheck;
    stream << m_isOnIsland;
    stream << m_commemorateEra;
    stream << m_victoryManager;
    stream << m_pseudoYieldPriorityBoost;
    stream << m_pseudoYieldAdjustments;
    stream << m_unitProduction;
    stream << m_yieldSensitivityBoost;
}

// Linux XP2 RVA 0x211e2b0
void GrandStrategic::Read(Serialization::IStream& stream) {
    uint version;
    int owner;
    stream >> version;
    stream >> owner;
    m_pPlayer = &Context::Globals::GetPlayer(static_cast<GameCore::PlayerTypes>(owner));

    stream >> m_cityPlanner;
    stream >> m_primaryRegions;
    stream >> m_expansionRegions;
    Serialization::ReadVersioned(stream, m_tertiaryRegions, version, 9, m_tertiaryRegions);

    if (version < 5) {
        ::Types::Vector<GameCore::AI::SiteEvaluationJob,
                        ::Types::LinearAlloc::Default<1, 0> > dummyVar;
        Serialization::ReadVersioned(stream, dummyVar, version, 3, dummyVar);
    }
    if (version < 3) {
        ::Types::Vector<GameCore::AI::SiteEvaluationJob,
                        ::Types::LinearAlloc::Default<1, 0> > dummyVar;
        GameCore::IdList regions;
        stream >> regions;
        for (unsigned int region : regions) {
            dummyVar.push_back();
            dummyVar.back().Initialize(static_cast<GameCore::PlayerTypes>(owner), region);
        }
    }

    Serialization::ReadVersioned(stream, m_settleCities, version, 5, m_settleCities);
    stream >> m_doneIslandCheck;
    Serialization::ReadVersioned(stream, m_isOnIsland, version, 6, false);
    Serialization::ReadVersioned(stream, m_commemorateEra, version, 11, false);

    auto& victoryManager = m_victoryManager.edit();
    Serialization::ReadVersioned(
        stream, victoryManager, version, 2, GameCore::AI::VictoryStrategy());

    if (version < 7) {
        Serialization::ReadVersioned(stream, m_pseudoYieldPriorityBoost,
                                     version, 4, m_pseudoYieldPriorityBoost);
    } else {
        stream >> m_pseudoYieldPriorityBoost;
    }
    m_pseudoYieldAdjustments.Reset(FixedPointT<8>(0));
    Serialization::ReadVersioned(stream, m_pseudoYieldAdjustments,
                                 version, 10, m_pseudoYieldAdjustments);
    Serialization::ReadVersioned(stream, m_unitProduction, version, 8, m_unitProduction);

    auto& yieldSensitivityBoost = m_yieldSensitivityBoost.edit();
    yieldSensitivityBoost.Reset(FixedPointT<8>(0));
    Serialization::ReadVersioned(stream, m_yieldSensitivityBoost,
                                 version, 12, m_yieldSensitivityBoost);

    if (m_pPlayer) {
        InitializeSignals();
        InitArchive();
        for (auto& settle : m_settleCities.edit()) {
            settle.InitializeFromLoad(
                // Linux XP2 RVA 0x2126320
                [this](const GameCore::Map::Plot::Instance* plot,
                       GameCore::AI::CitySettleSiteEvaluation& evaluation,
                       GameCore::AI::PlotEvaluation& scratchpad) {
                    return m_cityPlanner.get().EvaluateSettleLocation(
                        plot, evaluation, scratchpad);
                });
        }
    }
    m_unitProduction.Initialize(m_pPlayer);
}

// Linux XP2 RVA 0x21208b0
void GrandStrategic::InitArchive() {
    if (m_pPlayer->IsParticipant()) {
        m_syncArchive.SetID(GameCore::Player::ComponentID{
            m_pPlayer->GetID(), 0, GameCore::Player::ComponentID::AI_GRANDSTRATEGIC}.GetBits());
    } else {
        m_syncArchive.SetID(UINT32_MAX);
    }

    if (GlobalAi::HasAiPersonality(m_pPlayer)) {
        const GameCore::LeaderTypes type = GlobalAi::GetLeaderType(m_pPlayer);
        auto& agendaHandler = Context::Globals::GetGame()->GetGlobalAi().GetAgendaHandler();
        auto& commemorationHandler =
            Context::Globals::GetGame()->GetGlobalAi().GetCommemorationsHandler();
        auto& settlementHandler =
            Context::Globals::GetGame()->GetGlobalAi().GetCitySettlementHandler();
        auto& unitPriorityHandler =
            Context::Globals::GetGame()->GetGlobalAi().GetUnitPriorityHandler();
        auto& yieldBonusHandler =
            Context::Globals::GetGame()->GetGlobalAi().GetYieldBonusHandler();
        auto& yieldSensitivityHandler =
            Context::Globals::GetGame()->GetGlobalAi().GetYieldSensitivityHandler();
        auto& pseudoYieldBonusHandler =
            Context::Globals::GetGame()->GetGlobalAi().GetPseudoYieldBonusHandler();
        auto& projectHandler = Context::Globals::GetGame()->GetGlobalAi().GetProjectsHandler();

        if (type == static_cast<GameCore::LeaderTypes>(-1)) {
            m_favoredAgendas.assign(Definitions::GetAgendaDefinitions().GetCount(), 0);
            m_favoredCommemorations.assign(
                Definitions::GetCommemorationTypeDefinitions().GetCount(), 0);
            m_settlementValues.assign(Definitions::GetSettlementPreferenceDefinitions().GetCount(), 0);
            m_unitPriorityBoost.assign(Definitions::GetUnitDefinitions().GetCount(), 0);
            m_yieldPriorityBoost.assign(Definitions::GetYieldDefinitions().GetCount(), FixedPointT<8>(0));
            m_favoredProjects.assign(Definitions::GetProjectDefinitions().GetCount(), 0);
            m_yieldSensitivity.Reset(FixedPointT<8>(0));
        } else {
            const char* leaderName =
                Definitions::GetLeaderDefinitions().At(static_cast<unsigned int>(type))->GetLeaderType();
            agendaHandler.ExecuteLeaderQuery(
                m_favoredAgendas, leaderName,
                m_pPlayer->GetCivilizationType(), m_pPlayer->GetHandicap());
            commemorationHandler.ExecuteLeaderQuery(
                m_favoredCommemorations, leaderName,
                m_pPlayer->GetCivilizationType(), m_pPlayer->GetHandicap());
            settlementHandler.ExecuteLeaderQuery(
                m_settlementValues, leaderName,
                m_pPlayer->GetCivilizationType(), m_pPlayer->GetHandicap());
            unitPriorityHandler.ExecuteLeaderQuery(
                m_unitPriorityBoost, leaderName,
                m_pPlayer->GetCivilizationType(), m_pPlayer->GetHandicap());
            yieldBonusHandler.ExecuteLeaderQuery(
                m_yieldPriorityBoost, leaderName,
                m_pPlayer->GetCivilizationType(), m_pPlayer->GetHandicap());
            yieldSensitivityHandler.ExecuteLeaderQuery(
                m_yieldSensitivity.edit(), leaderName,
                m_pPlayer->GetCivilizationType(), m_pPlayer->GetHandicap());
            pseudoYieldBonusHandler.ExecuteLeaderQuery(
                m_pseudoYieldPriorityBoost.edit(), leaderName,
                m_pPlayer->GetCivilizationType(), m_pPlayer->GetHandicap());
            projectHandler.ExecuteLeaderQuery(
                m_favoredProjects, leaderName,
                m_pPlayer->GetCivilizationType(), m_pPlayer->GetHandicap());
        }
    }

    String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::ASCII> queryStr;
    queryStr = "SELECT scenario.CommandName, scenario.TargetHeuristic FROM ScenarioSpecificCommand scenario "
               "WHERE scenario.TraitName IN ( SELECT TraitType FROM CivilizationTraits "
               "WHERE CivilizationType = ? )";
    auto* connection = Context::Globals::GetContext()->GetGameplayDatabase();
    Database::QueryPtr query(connection->Query(queryStr.c_str(), -1));
    const auto* civilizationDef =
        Definitions::GetCivilizationDefinitions().Find(
            static_cast<unsigned int>(m_pPlayer->GetCivilizationType()));
    if (civilizationDef) {
        const char* civilizationName = civilizationDef->GetCivilizationType();
        query->Reset();
        query->BindText(1, civilizationName, -1);
        while (query->Step()) {
            m_scenarioSpecificCommands.push_back();
            m_scenarioSpecificCommands.back().first = query->GetText(0);
            m_scenarioSpecificCommands.back().second = query->GetText(1);
        }
    }
}

} // namespace GameCore::AI

#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/OStream.inl"

namespace Serialization {

// Linux XP2 RVA 0x211e160
OStream& operator<<(OStream& stream, const GameCore::AI::GrandStrategic& value) {
    value.Write(stream);
    return stream;
}

// Linux XP2 RVA 0x211e290
IStream& operator>>(IStream& stream, GameCore::AI::GrandStrategic& value) {
    value.Read(stream);
    return stream;
}

// Linux XP2 RVA 0x211e900
OStream& operator<<(OStream& stream, const GameCore::AI::CitySettleSiteEvaluation& value) {
    const unsigned int version = 1;
    stream << version;
    stream << value.Location;
    stream << value.Score;
    return stream;
}

// Linux XP2 RVA 0x211e950
IStream& operator>>(IStream& stream, GameCore::AI::CitySettleSiteEvaluation& value) {
    unsigned int version;
    stream >> version;
    stream >> value.Location;
    stream >> value.Score;
    return stream;
}

} // namespace Serialization

namespace GameCore::AI {

// Linux XP2 RVA 0x211edb0
AutoVariableString CitySettleSiteEvaluation::toString() const {
    AutoVariableString text;
    text.reserve(0x18);
    text.sprintf("Plot %d,%d, Score %d", Location.x, Location.y, Score.AsInt());
    return text;
}

// Linux XP2 RVA 0x211ee60
CityPlanner::CityPlanner()
    : m_player(nullptr) {}

// Linux XP2 RVA 0x211ef20
void CityPlanner::Uninitialize() {
    m_settlePreferences.clear();
}

// Linux XP2 RVA 0x211ef30
void CityPlanner::AddPlayerAgenda(GameCore::AgendaTypes agenda) {
    auto& wondersHandler = Context::Globals::GetGame()->GetGlobalAi().GetWondersHandler();
    auto& districtsHandler = Context::Globals::GetGame()->GetGlobalAi().GetDistrictsHandler();
    auto& citySpecializationHandler = Context::Globals::GetGame()->GetGlobalAi().GetCitySpecializationHandler();
    auto& citySiteHandler = Context::Globals::GetGame()->GetGlobalAi().GetCitySiteHandler();
    wondersHandler.ExecuteAgendaQuery(m_wonderPreferences, agenda, m_player->GetHandicap());
    districtsHandler.ExecuteAgendaQuery(m_districtPreferences, agenda, m_player->GetHandicap());
    citySpecializationHandler.ExecuteAgendaQuery(m_defaultCitySpecializationOffsets, agenda, m_player->GetHandicap());
    citySiteHandler.ExecuteAgendaQuery(m_settlePreferences, agenda, m_player->GetHandicap());
}

// Linux XP2 RVA 0x211f030
void CityPlanner::DoTurnActivate(int turnLimit, int settlementDecrement) {
    const int previous = m_turnsSinceCityFounding;
    m_turnsSinceCityFounding = int(unsigned(previous) + 1);
    if (previous >= turnLimit) {
        m_expansionScore = std::max(int(unsigned(m_expansionScore) - settlementDecrement), settlementDecrement);
        m_turnsSinceCityFounding = 0;
    }
}

// Linux XP2 RVA 0x211fdf0
void CityPlanner::ResetExpansionScore(int baseScore, int perCity) {
    m_expansionScore = m_player->GetCities().GetCount() * perCity + baseScore;
    m_turnsSinceCityFounding = 0;
}

} // namespace GameCore::AI
