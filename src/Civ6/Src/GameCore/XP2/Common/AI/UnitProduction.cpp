#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitProduction.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Operations_Types.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/BehaviorTreePriority.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Reconstruction/src/GameCore/Definition/TechGoalPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/Resource.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/ResourceDistrictValue.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "Reconstruction/src/String/Base.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/Buffer.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/DefaultInline.inl"
#include "CivTech/Libs/Types/Types_Array.parts/StaticArray.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitProduction.parts/UnitEfficiencyInfo.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/Resource.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.auto.inl"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/OldPromiseData_Do_Not_Use.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/PromiseData.auto.inl"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include "Reconstruction/auto/Serialization/Functions.inl"
#include "Reconstruction/auto/Serialization/IStream.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_XP2.parts/Unit_XP2Resources.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAiUnitEfficiency.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersUnitProduction.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/AliveIDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAiType.parts/UnitAiType.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PseudoYield.parts/PseudoYield.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceResources.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PseudoYield.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAiType.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParameters.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Reconstruction/inc/GameCore/Rules/Units/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Units.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.inl"
#include "Reconstruction/src/ASL/StdLib/Sort.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BoostSupport.parts/BoostSupport.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CivKnowledge.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CivArmyKnowledge.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAiCongressSupport.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAiProjectModifiers.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAi.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Utilities_ListManagement.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/TargetList.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/TargetsIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/TargetListAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/TradeKnowledge.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/AiTypes.parts/TriggeredTreeInfo.inl"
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
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Configuration.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EditGame.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_XP2.parts/Unit_XP2Disasters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/TradeParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/WaterDamageParameters.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/CostEscalation.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/OuterDefenseCooldown.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/CollectorOr.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/CollectorDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/Culture.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/ScoringAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceCultureAI.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceScratch.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/HeroesAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerTeams.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerLocalPlayer.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerMinorIDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.parts/ResourcesAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.parts/Units.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/ReligionInitiation.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/PlunderFaith.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/ReligionHealCharges.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/SightModifiers.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.inl"
#include "Reconstruction/src/MSVC2012.inl"
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/ConstHashTableForwardIterator.inl"
#include "CivTech/Libs/Types/Types_BitField.parts/DynamicBitField.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashTable.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashTableForwardIterator.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/ArmyKnowledge.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.parts/CitySiteEvaluation.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CityTradeInfo.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CivKnowledge.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/EspionageManager.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAi.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/MayhemTracker.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/ReligiousManager.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/TargetList.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/Targets.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitProduction.parts/UnitProduction.auto.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PseudoYield.parts/PseudoYield.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAiType.parts/UnitAiType.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_XP2.parts/Unit_XP2.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParameters.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/BuildingFavor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/CasusBelliData.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/CultureBombTrigger.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/Diplomacy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.parts/DiplomacyBlackboard.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/FeatureUnlock.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/GreatWorkObjectTourismModifier.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/PolicyFavor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.parts/Resources.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/TourismIntoFavor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.parts/Units.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Units_Shared.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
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
#include "Reconstruction/auto/Platform/Job.inl"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.inl"
#include <algorithm>
#include <functional>

namespace Serialization {

// Linux XP2 RVA 0x21bc9e0
OStream& operator<<(OStream& stream, const GameCore::AI::UnitEfficiencyInfo& value) {
    const int version = 4;
    stream << version;
    WriteIndexToHash(stream, static_cast<unsigned int>(value.UnitType),
                     GameCore::Definitions::GetUnitDefinitions());
    stream << value.MaxDamage;
    stream << value.IsObsolete;
    stream << value.IsRanged;
    stream << value.IsNaval;
    stream << value.HasZoneOfControl;
    stream << value.CivUnique;
    stream << value.ExcludeFromEfficiencyCalculation;
    stream << value.CanBuild;
    stream << value.Speed;
    stream << value.Range;
    stream << value.MainCombatStrength;
    stream << value.Defense;
    stream << value.NumInUse;
    stream << value.EfficiencyAgainstAllEnemies;
    stream << value.EfficiencyAgainstEveryone;
    stream << value.EfficiencyAgainstPlayer;
    stream << value.RawEfficiency;
    WriteIndexToHash(stream, static_cast<unsigned int>(value.MaintenainceResource),
                     GameCore::Definitions::GetResourceDefinitions());
    stream << value.NumResourceNeeded;
    return stream;
}

// Linux XP2 RVA 0x21bcb20
IStream& operator>>(IStream& stream, GameCore::AI::UnitEfficiencyInfo& value) {
    int version;
    stream >> version;
    value.UnitType = static_cast<GameCore::UnitTypes>(
        ReadHashToIndex(stream, GameCore::Definitions::GetUnitDefinitions()));
    stream >> value.MaxDamage;
    stream >> value.IsObsolete;
    stream >> value.IsRanged;
    stream >> value.IsNaval;
    stream >> value.HasZoneOfControl;
    stream >> value.CivUnique;
    ReadVersioned(stream, value.ExcludeFromEfficiencyCalculation, version, 2, false);
    stream >> value.CanBuild;
    stream >> value.Speed;
    stream >> value.Range;
    stream >> value.MainCombatStrength;
    stream >> value.Defense;
    stream >> value.NumInUse;
    stream >> value.EfficiencyAgainstAllEnemies;
    stream >> value.EfficiencyAgainstEveryone;
    value.EfficiencyAgainstPlayer.assign(64, GameCore::FixedPoint(0));
    ReadVersioned(stream, value.EfficiencyAgainstPlayer, version, 3, value.EfficiencyAgainstPlayer);
    stream >> value.RawEfficiency;
    value.MaintenainceResource = static_cast<GameCore::ResourceTypes>(
        ReadHashToIndexVersioned(stream, GameCore::Definitions::GetResourceDefinitions(), version, 4, -1));
    ReadVersioned(stream, value.NumResourceNeeded, version, 4, 0);
    return stream;
}

// Linux XP2 RVA 0x21bcce0
OStream& operator<<(OStream& stream, const GameCore::AI::UnitProduction& value) {
    const int version = 1;
    stream << version;
    stream << value.m_player->GetID();
    stream << value.m_offenseUnits;
    stream << value.m_hasTargets;
    return stream;
}

// Linux XP2 RVA 0x21bcd40
IStream& operator>>(IStream& stream, GameCore::AI::UnitProduction& value) {
    int version;
    stream >> version;
    int player;
    stream >> player;
    value.m_player = &GameCore::Player::Manager::GetInstance().GetPlayer(GameCore::PlayerTypes(player));
    stream >> value.m_offenseUnits;
    stream >> value.m_hasTargets;
    return stream;
}

} // namespace Serialization

#include "Civ6/Src/GameCore/XP2/Common/Combat_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAbility.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAbilityModifier.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAiInfo.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.h"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Player_Shared.h"
#include "Civ6/Src/GameCore/Shared/Tag_Repository.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/InitializationParameters.hpp"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_HarvestResource.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_GameEventHandler.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"

#include "CivTech/Libs/String/Common/String_Basic.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.parts/Member.inl"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.parts/MemberDamage.inl"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.parts/ResultsFinalDamage.inl"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.parts/AttackType.inl"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.parts/ResultsDamage.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAbility.parts/UnitAbilityPermanent.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAbility.parts/UnitAbility.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/ReligionData.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/ReligionCondemnFavor.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/OffMapSpy.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.parts/BaseHandler.inl"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.parts/Member.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.parts/Results.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAbility.parts/UnitAbility.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/ReligionData.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/CapturedSpy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/CityWithSources.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/Espionage.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/MissionHistoryRecord.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/InitializationParameters.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.parts/BaseHandler.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_DatabaseUtility.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_MetaDataProvider.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TextProvider.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InitializationParameters.auto.inl"

#include <algorithm>
#include <cmath>
#include <cstring>

// Find instantiates vector indexing before the efficiency loop calls units.At().
template const GameCore::Definition::Unit*
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::Find(uint32_t) const;

namespace GameCore::AI {

// Linux XP2 RVA 0x21bcda0
UnitEfficiencyManager::UnitEfficiencyManager()
    : m_numUnitTypes(0),
      m_efficiencies(nullptr),
      m_aiTypes(nullptr),
      m_aiTypesMem(nullptr) {}

// Linux XP2 RVA 0x21bcdd0
// Linux XP2 RVA 0x21bce40
UnitEfficiencyManager::~UnitEfficiencyManager() {
    Uninitialize();
}

// Linux XP2 RVA 0x21bcdf0
void UnitEfficiencyManager::Uninitialize() {
    if (m_efficiencies) delete[] m_efficiencies;
    m_efficiencies = nullptr;
    if (m_aiTypes) delete[] m_aiTypes;
    m_aiTypes = nullptr;
    if (m_aiTypesMem) delete[] m_aiTypesMem;
    m_aiTypesMem = nullptr;
}

// Linux XP2 RVA 0x21bce60
void UnitEfficiencyManager::Initialize() {
    if (!Context::Globals::GetGame()) return;

    const auto& units = Definitions::GetUnitDefinitions();
    m_numUnitTypes = units.GetCount();
    if (m_efficiencies) return;
    m_efficiencies = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/UnitProduction.cpp",
        0xa2, 0x33, 0) GameCore::FixedPoint[m_numUnitTypes * m_numUnitTypes];
    std::memset(m_efficiencies, 0,
        m_numUnitTypes * m_numUnitTypes * sizeof(GameCore::FixedPoint));

    if (m_aiTypes || m_aiTypesMem) return;

    m_aiTypes = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/UnitProduction.cpp",
        0xa6, 0x33, 0) UnitAiTypeTracker[m_numUnitTypes];
    const uint numAiTypes = Definitions::GetUnitAiInfoDefinitions().GetCount();
    const uint memSizeNeeded = UnitAiTypeTracker::GetMemSizeNeeded(numAiTypes);
    m_aiTypesMem = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/UnitProduction.cpp",
        0xa9, 0x33, 0) int32[m_numUnitTypes * memSizeNeeded];
    std::memset(m_aiTypesMem, 0,
        m_numUnitTypes * memSizeNeeded * sizeof(int32));
    Execute(0);
}

// Linux XP2 RVA 0x21bcfe0
void UnitEfficiencyManager::Execute(const uint32) {
    CalculateEfficiencies();
}

// Linux XP2 RVA 0x21bcff0
void UnitEfficiencyManager::CalculateEfficiencies() {
    const bool bPrevEventState = Reporting::Event::Enable(false);
    Context::Globals::GetLogging()->SetLogFileName(
        AI_UNIT_EFFICIENCIES, L"AI_UnitEfficiency.csv", 0, nullptr);
    Context::Globals::GetLogging()->SetTypeEnabled(
        AI_UNIT_EFFICIENCIES,
        Context::Globals::GetLogging()->IsEnabled(0x10b39140u));

    const auto& units = Definitions::GetUnitDefinitions();
    m_numUnitTypes = units.GetCount();
    const uint numAiTypes = Definitions::GetUnitAiInfoDefinitions().GetCount();
    const uint memSizeNeeded = UnitAiTypeTracker::GetMemSizeNeeded(numAiTypes);
    GameCore::Player::Instance* neutralPlayer =
        GameCore::Player::Manager::GetInstance().GetScratchPlayer(true);

    if (neutralPlayer) {
        for (const auto& unit : units) {
            m_aiTypes[unit->GetCollectionIndex()].Init(
                m_aiTypesMem + unit->GetCollectionIndex() * memSizeNeeded, numAiTypes);
            GameCore::Unit::InitializationParameters unitParams;
            unitParams.m_eUnitTypeHash = GameCore::Utilities::MakeHash(unit->GetUnitType());
            neutralPlayer->EditUnits().Create(unitParams);
        }

        for (uint i = 0; i < m_numUnitTypes; ++i) {
            const GameCore::Definition::UnitReference homeUnit = units.At(i);
            for (const auto* aiTypeRef : homeUnit->GetAiInfoCollection()) {
                m_aiTypes[i].SetBit(
                    aiTypeRef->GetUnitAiTypeReference()->GetCollectionIndex());
            }

            m_efficiencies[i * m_numUnitTypes + i] = 1.0f;

            const int homeAttack =
                homeUnit->GetCombat() >
                    (homeUnit->GetRangedCombat() > homeUnit->GetBombard()
                        ? homeUnit->GetRangedCombat()
                        : homeUnit->GetBombard())
                    ? homeUnit->GetCombat()
                    : (homeUnit->GetRangedCombat() > homeUnit->GetBombard()
                        ? homeUnit->GetRangedCombat()
                        : homeUnit->GetBombard());
            [[maybe_unused]] const int homeDefense = homeUnit->GetCombat();
            const int homeRange = homeUnit->GetRange();
            const int homeSpeed = homeUnit->GetBaseMoves();
            const bool homeIsAntiAir = homeUnit->GetAntiAirCombat() > 0;
            const bool homeIsCivilian = homeAttack == 0 && !homeIsAntiAir;
            const bool homeIsAir = GameCore::Definition::Utility::NameToDomainType(
                homeUnit->GetDomainHash()) == GameCore::DomainTypes::DOMAIN_AIR;

            GameCore::Combat::Results homeUnitOnAttack;
            homeUnitOnAttack.SetUnit(GameCore::Combat::MEMBER_ATTACKER,
                neutralPlayer->GetUnits().Find(static_cast<GameCore::UnitTypes>(i)));
            GameCore::Combat::Results homeUnitOnDefense;
            homeUnitOnDefense.SetUnit(GameCore::Combat::MEMBER_DEFENDER,
                neutralPlayer->GetUnits().Find(static_cast<GameCore::UnitTypes>(i)));

            for (uint j = i + 1; j < m_numUnitTypes; ++j) {
                const GameCore::Definition::UnitReference awayUnit = units.At(j);
                const int awayAttack =
                    awayUnit->GetCombat() >
                        (awayUnit->GetRangedCombat() > awayUnit->GetBombard()
                            ? awayUnit->GetRangedCombat()
                            : awayUnit->GetBombard())
                        ? awayUnit->GetCombat()
                        : (awayUnit->GetRangedCombat() > awayUnit->GetBombard()
                            ? awayUnit->GetRangedCombat()
                            : awayUnit->GetBombard());
                [[maybe_unused]] const int awayDefense = awayUnit->GetCombat();
                const int awayRange = awayUnit->GetRange();
                const int awaySpeed = awayUnit->GetBaseMoves();
                const bool awayIsAntiAir = awayUnit->GetAntiAirCombat() > 0;
                const bool awayIsCivilian = awayAttack == 0 && !awayIsAntiAir;
                const bool awayIsAir = GameCore::Definition::Utility::NameToDomainType(
                    awayUnit->GetDomainHash()) == GameCore::DomainTypes::DOMAIN_AIR;

                if (homeIsCivilian) {
                    if (awayIsCivilian) {
                        m_efficiencies[i * m_numUnitTypes + j] = 1.0f;
                        m_efficiencies[j * m_numUnitTypes + i] = 1.0f;
                    } else {
                        m_efficiencies[i * m_numUnitTypes + j] = 0.01f;
                        m_efficiencies[j * m_numUnitTypes + i] = 100.0f;
                    }
                    continue;
                } else if (awayIsCivilian) {
                    m_efficiencies[i * m_numUnitTypes + j] = 100.0f;
                    m_efficiencies[j * m_numUnitTypes + i] = 1.0f;
                    continue;
                }

                homeUnitOnAttack.SetUnit(GameCore::Combat::MEMBER_DEFENDER,
                    neutralPlayer->GetUnits().Find(static_cast<GameCore::UnitTypes>(j)));
                homeUnitOnDefense.SetUnit(GameCore::Combat::MEMBER_ATTACKER,
                    neutralPlayer->GetUnits().Find(static_cast<GameCore::UnitTypes>(j)));
                GameCore::Combat::Manager::SetCombatTypeFromMembers(&homeUnitOnAttack);
                GameCore::Combat::Manager::GenerateCombatResults(&homeUnitOnAttack, true, true);
                GameCore::Combat::Manager::SetCombatTypeFromMembers(&homeUnitOnDefense);
                GameCore::Combat::Manager::GenerateCombatResults(&homeUnitOnDefense, true, true);

                const GameCore::FixedPoint damageToHomeUnit(
                    homeUnitOnDefense.GetDamageTo(GameCore::Combat::MEMBER_DEFENDER));
                const GameCore::FixedPoint damageToHomeUnitWhenAttacking(
                    homeUnitOnAttack.GetDamageTo(GameCore::Combat::MEMBER_ATTACKER));
                const GameCore::FixedPoint damageToAwayUnit(
                    homeUnitOnAttack.GetDamageTo(GameCore::Combat::MEMBER_DEFENDER));
                const GameCore::FixedPoint damageToAwayUnitWhenAttacking(
                    homeUnitOnDefense.GetDamageTo(GameCore::Combat::MEMBER_ATTACKER));

                const bool isAntiAirCombat =
                    (homeIsAntiAir != awayIsAntiAir) && (homeIsAir != awayIsAir);
                const int freeTurnsForHomeUnit = homeRange > awayRange && !isAntiAirCombat && homeRange >= awaySpeed
                    ? static_cast<int>(std::ceil(
                        (static_cast<float>(homeRange) - 1.0f) /
                        static_cast<float>(awaySpeed))) : 0;
                const int freeTurnsForAwayUnit = !isAntiAirCombat && !freeTurnsForHomeUnit && awayRange >= homeSpeed
                    ? static_cast<int>(std::ceil(
                        (static_cast<float>(awayRange) - 1.0f) /
                        static_cast<float>(homeSpeed))) : 0;

                GameCore::FixedPoint maxdamageToAwayUnit =
                    damageToAwayUnit + damageToAwayUnitWhenAttacking;
                if (maxdamageToAwayUnit < 1) maxdamageToAwayUnit = 1;
                GameCore::FixedPoint maxdamageToHomeUnit =
                    damageToHomeUnit + damageToHomeUnitWhenAttacking;
                if (maxdamageToHomeUnit < 1) maxdamageToHomeUnit = 1;
                GameCore::FixedPoint turnsForHomeToKillAway =
                    GameCore::FixedPoint(freeTurnsForAwayUnit) +
                    GameCore::FixedPoint(100) / maxdamageToAwayUnit;
                GameCore::FixedPoint turnsToAwayToKillHome =
                    GameCore::FixedPoint(freeTurnsForHomeUnit) +
                    GameCore::FixedPoint(100) / maxdamageToHomeUnit;
                if (turnsToAwayToKillHome <= 0) turnsToAwayToKillHome.SetRaw(1);
                if (turnsForHomeToKillAway <= 0) turnsForHomeToKillAway.SetRaw(1);
                GameCore::FixedPoint awayEfficiency =
                    turnsForHomeToKillAway / turnsToAwayToKillHome;
                GameCore::FixedPoint homeEfficiency =
                    turnsToAwayToKillHome / turnsForHomeToKillAway;

                if (awayIsAir && homeIsAntiAir) {
                    awayEfficiency -= std::min(
                        awayEfficiency,
                        GameCore::FixedPoint(0.05f) *
                            GameCore::FixedPoint(homeUnit->GetAntiAirCombat()));
                    homeEfficiency += std::max(
                        homeEfficiency,
                        GameCore::FixedPoint(0.05f) *
                            GameCore::FixedPoint(homeUnit->GetAntiAirCombat()));
                } else if (homeIsAir && awayIsAntiAir) {
                    homeEfficiency -= std::min(
                        homeEfficiency,
                        GameCore::FixedPoint(0.05f) *
                            GameCore::FixedPoint(awayUnit->GetAntiAirCombat()));
                    awayEfficiency += std::max(
                        awayEfficiency,
                        GameCore::FixedPoint(0.05f) *
                            GameCore::FixedPoint(awayUnit->GetAntiAirCombat()));
                }

                m_efficiencies[i * m_numUnitTypes + j] = homeEfficiency;
                m_efficiencies[j * m_numUnitTypes + i] = awayEfficiency;
            }
        }

        if (GameCore::Interfaces::ILogFile1* log =
                Context::Globals::GetLogging()->GetLogFile(AI_UNIT_EFFICIENCIES)) {
            if (log->IsEnabled()) {
                String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::ASCII> header("");
                for (auto it = units.begin(); it != units.end(); ++it) {
                    header += ",";
                    header += (*it)->GetUnitType();
                }
                log->Message(header.c_str());
                for (uint i = 0; i < units.GetCount(); ++i) {
                    String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::ASCII> line(
                        units.At(i)->GetUnitType());
                    String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::ASCII> text;
                    for (uint j = 0; j < m_numUnitTypes; ++j) {
                        text.Format(", %3.2f",
                            m_efficiencies[i * m_numUnitTypes + j].AsFloat());
                        line += text;
                    }
                    log->Message(line.c_str());
                }
            }
        }

        GameCore::Player::Units& kNeutralPlayerUnits = neutralPlayer->EditUnits();
        for (auto unit = kNeutralPlayerUnits.Begin(); unit != kNeutralPlayerUnits.End(); ++unit) {
            neutralPlayer->EditUnits().Destroy(&*unit);
        }
        GameCore::Player::Manager::GetInstance().ReleaseScratchPlayer();
        // XP2 only restores reporting after releasing a scratch player.
        Reporting::Event::Enable(bPrevEventState);
    }
}

} // namespace GameCore::AI

// The Unit collection lookups at 0x21be496 and 0x21be4cd have no unwind edge.
// Instantiate the indexed vector access before At through the name lookup.
template const GameCore::Definition::Unit*
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::Find(const char*) const;

// The final FixedPoint copy in the generated analysis records can unwind in XP2.

// The efficiency iteration at 0x21bfedf has an unwind edge on begin().

namespace Types {
template<class T, unsigned int N, bool grow = true, unsigned int pool = 0>
using InlineVector = Vector<T, LinearAlloc::DefaultInline<T, N, grow, pool>>;
}

namespace GameCore {
extern PseudoYieldTypes PSEUDOYIELD_UNIT_COMBAT;
extern PseudoYieldTypes PSEUDOYIELD_UNIT_NAVAL_COMBAT;
extern PseudoYieldTypes PSEUDOYIELD_UNIT_AIR_COMBAT;
}

// Linux XP2 RVA 0x21bee70
void GameCore::AI::UnitProduction::Reset() {
    this->m_hasTargets = false;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x21bde90
UnitProduction::UnitProduction() : m_player(nullptr), m_hasTargets(false) {}

// Linux XP2 RVA 0x21bdee0
void UnitProduction::Initialize(GameCore::Player::Instance * player) {
    m_player = player;
}

// Linux XP2 RVA 0x21bdef0
void UnitProduction::Uninitialize() {
    m_player = nullptr;
}

// Linux XP2 RVA 0x21bee80
bool UnitProduction::IsReady() const {
    return m_hasTargets && m_offenseUnits.size() > 0;
}

// Linux XP2 RVA 0x21bedf0
bool UnitProduction::OffenseSort(const GameCore::AI::UnitEfficiencyInfo & a,
                                 const GameCore::AI::UnitEfficiencyInfo & b) {
    return a.CanBuild != b.CanBuild ? a.CanBuild : a.EfficiencyAgainstAllEnemies != b.EfficiencyAgainstAllEnemies ? a.EfficiencyAgainstAllEnemies > b.EfficiencyAgainstAllEnemies : a.EfficiencyAgainstEveryone != b.EfficiencyAgainstEveryone ? a.EfficiencyAgainstEveryone > b.EfficiencyAgainstEveryone : a.MainCombatStrength > b.MainCombatStrength;
}

// Linux XP2 RVA 0x21bdf00
void UnitProduction::CalculateBestUnits() {
    EfficiencyInfoList unitList;
    uint seaDomainHash = Utilities::MakeHash("DOMAIN_SEA");
    uint civilianFormation = Utilities::MakeHash("FORMATION_CLASS_CIVILIAN");
    (void)civilianFormation;
    m_hasTargets = true;
    if (m_player == nullptr) return;

    const GameCore::Definition::UnitCollection& units = Definitions::GetUnitDefinitions();
    const auto& units_XP2 = Definitions::GetUnit_XP2Definitions();
    for (auto it = units.begin(); it != units.end(); ++it) {
        const GameCore::Definition::UnitReference unit = *it;
        UnitEfficiencyInfo unitInfo;
        GameCore::UnitTypes unitType = UnitTypes(unit->GetCollectionIndex());
        const GameCore::Definition::Unit_XP2 * const& unitDef_XP2 = units_XP2.Find(unsigned(unitType));
        bool isObsoleteUnit = Rules::Units::Get().IsUnitObsolete(unitType, *m_player);
        bool hasPrereqs = m_player->GetTechs().HasTechFor(unitType) &&
            m_player->GetCulture().HasCivicsFor(unitType);
        if (!m_player->GetUnits().CanEverTrain(unitType)) continue;
        if (isObsoleteUnit && m_player->GetUnits().GetNumUnitsOfType(unitType) <= 0) continue;
        if (!hasPrereqs && !m_player->GetSignals().NeedsUnitEfficiency.Dispatch(unitType)) continue;

        unitInfo.UnitType = unitType;
        unitInfo.MaxDamage = Context::Globals::GetParameters()->COMBAT_MAX_HIT_POINTS();
        unitInfo.IsObsolete = isObsoleteUnit;
        unitInfo.IsRanged = unit->GetRangedCombat() > 0 || unit->GetBombard() > 0;
        unitInfo.IsNaval = unit->GetDomainHash() == seaDomainHash;
        unitInfo.HasZoneOfControl = unit->IsZoneOfControl();
        unitInfo.CivUnique = unit->GetTraitReference() != nullptr;
        unitInfo.ExcludeFromEfficiencyCalculation =
            unit->GetPseudoYieldReference() != nullptr &&
            PseudoYieldTypes(unit->GetPseudoYieldReference()->GetCollectionIndex()) != PSEUDOYIELD_UNIT_COMBAT;

        unitInfo.CanBuild = m_player->GetTechs().HasTechFor(unitType) &&
            m_player->GetCulture().HasCivicsFor(unitType) &&
            (unit->GetStrategicResourceReference() == nullptr ||
             m_player->GetResources().GetResourceAmount(
                 ResourceTypes(unit->GetStrategicResourceReference()->GetCollectionIndex()),
                 ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, true) > 0);
        unitInfo.Speed = unit->GetBaseMoves();
        unitInfo.Range = unit->GetRange();
        unitInfo.MainCombatStrength = unit->GetCombat() > unit->GetRangedCombat()
            ? unit->GetCombat() : unit->GetRangedCombat();
        unitInfo.Defense = unit->GetCombat();
        unitInfo.RawEfficiency = 0;
        unitInfo.EfficiencyAgainstEveryone = 0;
        unitInfo.EfficiencyAgainstAllEnemies = 0;
        unitInfo.EfficiencyAgainstPlayer.assign(64, FixedPoint(0));
        if (unitDef_XP2 != nullptr && unitDef_XP2->GetResourceReference() != nullptr) {
            unitInfo.MaintenainceResource = ResourceTypes(unitDef_XP2->GetResourceReference()->GetCollectionIndex());
            unitInfo.NumResourceNeeded = unitDef_XP2->GetResourceMaintenanceAmount();
        }
        unitList.push_back(unitInfo);
    }

    uint numUnits = Definitions::GetUnitDefinitions().GetCount();
    const auto& efficiencies = Context::Globals::GetGame()->GetGlobalAi().GetUnitEfficiencyManager();
    const auto& knowledge = m_player->GetTargets().GetKnowledgeBase();
    ::Types::InlineVector<int, 64> numUnitsPerPlayer;
    numUnitsPerPlayer.assign(64, 0);
    ::Types::InlineVector<int, 64> playerUnitsCounted;
    playerUnitsCounted.assign(64, 0);
    int unitsCounted = 0;
    int enemyUnitsCounted = 0;

    for (uint unit = 0; unit < numUnits; ++unit) {
        if (units.At(unit)->GetCombat() == 0 ||
            Rules::Units::Get().IsUnitObsolete(UnitTypes(unit), *m_player)) continue;

        PseudoYieldTypes pseudoYieldType = units.At(unit)->GetPseudoYieldReference() != nullptr
            ? PseudoYieldTypes(units.At(unit)->GetPseudoYieldReference()->GetCollectionIndex())
            : PSEUDOYIELD_UNIT_COMBAT;
        if (pseudoYieldType != PSEUDOYIELD_UNIT_COMBAT &&
            pseudoYieldType != PSEUDOYIELD_UNIT_NAVAL_COMBAT &&
            pseudoYieldType != PSEUDOYIELD_UNIT_AIR_COMBAT) continue;

        int numTotalUnits = 0;
        int numEnemyUnits = 0;
        for (GameCore::PlayerTypes ePlayer : Player::Manager::GetInstance().GetAliveIDs()) {
            bool isEnemy = m_player->IsAtWarWith(ePlayer);
            const int numUnits = knowledge.GetNumKnownUnits(ePlayer, UnitTypes(unit));
            numTotalUnits += numUnits;
            numUnitsPerPlayer[std::size_t(int(ePlayer))] = numUnits;
            if (isEnemy) numEnemyUnits += numUnits;
        }
        if (numTotalUnits <= 0) continue;

        std::transform(numUnitsPerPlayer.begin(), numUnitsPerPlayer.end(),
                       playerUnitsCounted.begin(), playerUnitsCounted.begin(), std::plus<int>());
        unitsCounted += numTotalUnits;
        enemyUnitsCounted += numEnemyUnits;
        for (auto it = unitList.begin(); it != unitList.end(); ++it) {
            FixedPoint curEfficiency = efficiencies.GetEfficiency(UnitTypes(unit), it->UnitType);
            it->EfficiencyAgainstEveryone += curEfficiency * FixedPoint(numTotalUnits);
            it->EfficiencyAgainstAllEnemies += curEfficiency * FixedPoint(numEnemyUnits);
            for (uint i = 0; i < numUnitsPerPlayer.size(); ++i) {
                if (numUnitsPerPlayer[i] > 0)
                    it->EfficiencyAgainstPlayer[i] += curEfficiency * FixedPoint(numUnitsPerPlayer[i]);
            }
        }
    }

    if (unitsCounted == 0) {
        // XP2 resets the counts per entry, leaving them alone on an empty list.
        for (auto& unitInfo : unitList) {
            unitInfo.EfficiencyAgainstEveryone = 1;
            unitInfo.EfficiencyAgainstAllEnemies = 1;
            unitInfo.EfficiencyAgainstPlayer.assign(64, FixedPoint(1));
            unitsCounted = 1;
            enemyUnitsCounted = 1;
            playerUnitsCounted.assign(64, 1);
        }
    }

    for (UnitEfficiencyInfo& unitInfo : unitList) {
        FixedPoint effectiveCost(m_player->GetUnits().GetCost(unitInfo.UnitType));
        effectiveCost /= m_player->GetUnits().GetUnitProductionMultiplier(unitInfo.UnitType) *
            FixedPoint(m_player->GetUnits().GetExtraUnitCopy(unitInfo.UnitType) + 1);
        if (!unitInfo.HasZoneOfControl)
            effectiveCost *= FixedPoint(1.0f + Context::Globals::GetParameters()->AI_ZONE_OF_CONTROL_DISCOUNT());

        if (unitInfo.EfficiencyAgainstEveryone > FixedPoint(0)) {
            unitInfo.RawEfficiency = FixedPoint(unitsCounted) / unitInfo.EfficiencyAgainstEveryone;
            unitInfo.EfficiencyAgainstEveryone = FixedPoint(unitsCounted) / unitInfo.EfficiencyAgainstEveryone;
            if (enemyUnitsCounted > 0 && unitInfo.EfficiencyAgainstAllEnemies > FixedPoint(0))
                unitInfo.EfficiencyAgainstAllEnemies = FixedPoint(enemyUnitsCounted) / unitInfo.EfficiencyAgainstAllEnemies;
            // Linux XP2 RVA 0x21c0140
            const auto perPlayer = [](const int& count, const FixedPoint& curEfficiency) {
                return FixedPoint(count) / std::max(curEfficiency, FixedPoint(1));
            };
            std::transform(playerUnitsCounted.begin(), playerUnitsCounted.end(),
                           unitInfo.EfficiencyAgainstPlayer.begin(), unitInfo.EfficiencyAgainstPlayer.begin(),
                           perPlayer);
        }
        if (unitInfo.CivUnique) {
            unitInfo.RawEfficiency *= FixedPoint(1.25f);
            unitInfo.EfficiencyAgainstEveryone *= FixedPoint(1.25f);
            unitInfo.EfficiencyAgainstAllEnemies *= FixedPoint(1.25f);
        }
        if (unitInfo.MaintenainceResource != static_cast<ResourceTypes>(-1)) {
            const auto& playerResources = m_player->GetResources();
            FixedPoint netResource = playerResources.GetResourceAccumulationPerTurn(unitInfo.MaintenainceResource) -
                playerResources.GetUnitResourceDemandPerTurn(unitInfo.MaintenainceResource);
            if (netResource < FixedPoint(unitInfo.NumResourceNeeded)) {
                FixedPoint divisor = -netResource + FixedPoint(unitInfo.NumResourceNeeded);
                if (divisor > FixedPoint(1)) {
                    unitInfo.RawEfficiency /= divisor;
                    unitInfo.EfficiencyAgainstEveryone /= divisor;
                    unitInfo.EfficiencyAgainstAllEnemies /= divisor;
                }
            }
        }
    }

    const auto& kPlayerUnits = m_player->GetUnits();
    for (auto it = kPlayerUnits.Begin(); it != kPlayerUnits.End(); ++it) {
        GameCore::UnitTypes type = it->GetType();
        for (auto infoIt = unitList.begin(); infoIt != unitList.end(); ++infoIt) {
            if (infoIt->UnitType == type) {
                ++infoIt->NumInUse;
                break;
            }
        }
    }
    std::stable_sort(unitList.begin(), unitList.end(), OffenseSort);
    m_offenseUnits = unitList;
}

// Linux XP2 RVA 0x21bf4a0
bool UnitProduction::HasUnitAiType(GameCore::UnitTypes unit, GameCore::UnitAITypes aiType) {
    if (unit == static_cast<UnitTypes>(-1) || aiType == static_cast<UnitAITypes>(-1)) return false;
    if (!GlobalAi::IsInstanced() || !GlobalAi::Get().IsInitialized()) return false;
    return Context::Globals::GetGame()->GetGlobalAi().GetUnitEfficiencyManager().HasAiType(unit, aiType);
}

// Linux XP2 RVA 0x21bfd00
bool UnitProduction::HasUnitTagHashes(
    GameCore::UnitTypes unit,
    ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> > desiredUnitTagHash,
    ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> > forbiddenUnitTagHash) {
    ::Types::Vector<GameCore::UnitAITypes, ::Types::LinearAlloc::Default<1, 0> > desiredTypes;
    ::Types::Vector<GameCore::UnitAITypes, ::Types::LinearAlloc::Default<1, 0> > forbiddenTypes;
    const auto & aiTypes = Definitions::GetUnitAiTypeDefinitions();
    for (const unsigned int & desiredHash : desiredUnitTagHash) {
        // Linux XP2 RVA 0x21c0ee0
        const auto aiTypeRef = std::find_if(aiTypes.begin(), aiTypes.end(), [desiredHash](
            const GameCore::Definition::UnitAiType * const & aiType) {
            return aiType->GetAiTypeHash() == desiredHash;
        });
        if (aiTypeRef != aiTypes.end())
            desiredTypes.push_back(GameCore::UnitAITypes((*aiTypeRef)->GetCollectionIndex()));
    }
    for (const unsigned int & forbiddenHash : forbiddenUnitTagHash) {
        // Linux XP2 RVA 0x21c0f00
        const auto aiTypeRef = std::find_if(aiTypes.begin(), aiTypes.end(), [forbiddenHash](
            const GameCore::Definition::UnitAiType * const & aiType) {
            return aiType->GetAiTypeHash() == forbiddenHash;
        });
        if (aiTypeRef != aiTypes.end())
            forbiddenTypes.push_back(GameCore::UnitAITypes((*aiTypeRef)->GetCollectionIndex()));
    }

    FixedPoint bestOverallEfficiency(-1);
    FixedPoint bestEnemyEfficiency(-1);
    for (const GameCore::AI::UnitEfficiencyInfo & unitInfo : m_offenseUnits) {
        if (unitInfo.UnitType != unit) continue;
        if (unitInfo.CanBuild && !unitInfo.IsObsolete) {
            bool hasDesiredType = false;
            bool hasForbiddenType = false;
            for (const GameCore::UnitAITypes & desiredType : desiredTypes) {
                if (HasUnitAiType(unitInfo.UnitType, desiredType)) {
                    hasDesiredType = true;
                    break;
                }
            }
            for (const GameCore::UnitAITypes & forbiddenType : forbiddenTypes) {
                if (HasUnitAiType(unitInfo.UnitType, forbiddenType)) {
                    hasForbiddenType = true;
                    break;
                }
            }
            if (hasDesiredType && !hasForbiddenType) return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x21bf500
GameCore::UnitTypes UnitProduction::GetBestUnitWith(unsigned int aiTypeHash) const {
    const auto& definitions = Definitions::GetUnitAiTypeDefinitions();
    const auto it = std::find_if(definitions.begin(), definitions.end(),
        [&aiTypeHash](const Definition::UnitAiType* const& definition) {
            return definition->GetAiTypeHash() == aiTypeHash;
        });
    if (it != definitions.end())
        return GetBestUnitWith(static_cast<UnitAITypes>((*it)->GetCollectionIndex()));
    return static_cast<UnitTypes>(-1);
}

// Linux XP2 RVA 0x21beea0
GameCore::UnitTypes UnitProduction::GetBestUnitWith(
    ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> > desiredUnitTagHash,
    ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> > forbiddenUnitTagHash,
    GameCore::PlayerTypes enemy) const {
    GameCore::UnitTypes bestType = static_cast<GameCore::UnitTypes>(-1);
    GameCore::Utilities::WeightedVector<GameCore::UnitTypes, 1> bestTypes;
    bestTypes.reserve(static_cast<unsigned int>(m_offenseUnits.size()));
    ::Types::Vector<GameCore::UnitAITypes, ::Types::LinearAlloc::Default<1, 0> > desiredTypes;
    ::Types::Vector<GameCore::UnitAITypes, ::Types::LinearAlloc::Default<1, 0> > forbiddenTypes;
    const auto & aiTypes = Definitions::GetUnitAiTypeDefinitions();
    for (const unsigned int & desiredHash : desiredUnitTagHash) {
        // Linux XP2 RVA 0x21c01a0
        const auto aiTypeRef = std::find_if(aiTypes.begin(), aiTypes.end(), [desiredHash](
            const GameCore::Definition::UnitAiType * const & aiType) {
            return aiType->GetAiTypeHash() == desiredHash;
        });
        if (aiTypeRef != aiTypes.end())
            desiredTypes.push_back(GameCore::UnitAITypes((*aiTypeRef)->GetCollectionIndex()));
    }
    for (const unsigned int & forbiddenHash : forbiddenUnitTagHash) {
        // Linux XP2 RVA 0x21c01c0
        const auto aiTypeRef = std::find_if(aiTypes.begin(), aiTypes.end(), [forbiddenHash](
            const GameCore::Definition::UnitAiType * const & aiType) {
            return aiType->GetAiTypeHash() == forbiddenHash;
        });
        if (aiTypeRef != aiTypes.end())
            forbiddenTypes.push_back(GameCore::UnitAITypes((*aiTypeRef)->GetCollectionIndex()));
    }

    EfficiencyInfoList curUnits = m_offenseUnits;
    // Linux XP2 RVA 0x21c0920
    ASL::StdLib::Sort::sort(curUnits.begin(), curUnits.end(), [enemy](
        const GameCore::AI::UnitEfficiencyInfo & a,
        const GameCore::AI::UnitEfficiencyInfo & b) {
        return OffenseSortAgainst(a, b, enemy);
    });
    FixedPoint bestOverallEfficiency(-1);
    FixedPoint bestEnemyEfficiency(-1);
    bool bestUnitIsPreferred = false;
    for (const GameCore::AI::UnitEfficiencyInfo & unitInfo : curUnits) {
        if (unitInfo.CanBuild && !unitInfo.IsObsolete) {
            bool hasDesiredType = false;
            bool hasForbiddenType = false;
            bool hasPreferredType = false;
            for (const GameCore::UnitAITypes & desiredType : desiredTypes) {
                if (HasUnitAiType(unitInfo.UnitType, desiredType)) {
                    if (Definitions::GetUnitAiTypeDefinitions()
                        .At(static_cast<unsigned int>(desiredType))->IsPriority().IsValid() &&
                        Definitions::GetUnitAiTypeDefinitions()
                        .At(static_cast<unsigned int>(desiredType))->IsPriority().Get()) {
                        hasPreferredType = true;
                    }
                    hasDesiredType = true;
                    break;
                }
            }
            for (const GameCore::UnitAITypes & forbiddenType : forbiddenTypes) {
                if (HasUnitAiType(unitInfo.UnitType, forbiddenType)) {
                    hasForbiddenType = true;
                    break;
                }
            }
            if (!hasDesiredType || hasForbiddenType || (bestUnitIsPreferred && !hasPreferredType)) continue;
            if (unitInfo.MaintenainceResource != static_cast<GameCore::ResourceTypes>(-1)) {
                const auto & playerResources = m_player->GetResources();
                if (playerResources.GetResourceAccumulationPerTurn(unitInfo.MaintenainceResource) <=
                    playerResources.GetUnitResourceDemandPerTurn(unitInfo.MaintenainceResource) +
                    playerResources.GetPowerResourceDemandPerTurn(unitInfo.MaintenainceResource)) continue;
            }
            FixedPoint efficiencyAgainstAll = unitInfo.EfficiencyAgainstEveryone;
            FixedPoint efficiencyAgainstEnemy = unitInfo.EfficiencyAgainstAllEnemies;
            if ((!bestUnitIsPreferred && hasPreferredType) ||
                (efficiencyAgainstAll > bestOverallEfficiency && efficiencyAgainstEnemy > bestEnemyEfficiency)) {
                bestType = unitInfo.UnitType;
                bestTypes.push_back(unitInfo.UnitType, 1);
                bestOverallEfficiency = efficiencyAgainstAll;
                bestEnemyEfficiency = efficiencyAgainstEnemy;
                bestUnitIsPreferred = hasPreferredType;
            }
        }
    }
    if (bestTypes.size() == 1) return bestType;
    if (bestTypes.size() > 1) return bestType;
    return static_cast<GameCore::UnitTypes>(-1);
}

// Linux XP2 RVA 0x21bf7b0
bool UnitProduction::IsUnitOfConcern(GameCore::UnitTypes unit, bool ignoreObsoleteUnits) const {
    const auto* row = std::find_if(m_offenseUnits.begin(), m_offenseUnits.end(),
        // Linux XP2 RVA 0x21c0ea0
        [unit](const UnitEfficiencyInfo& entry) { return entry.UnitType == unit; });
    return row != m_offenseUnits.end() && (!ignoreObsoleteUnits || !row->IsObsolete);
}

// Linux XP2 RVA 0x21bf840
bool UnitProduction::IsObsoleteUnitOfConcern(GameCore::UnitTypes unit) const {
    const auto* row = std::find_if(m_offenseUnits.begin(), m_offenseUnits.end(),
        // Linux XP2 RVA 0x21c0eb0
        [unit](const UnitEfficiencyInfo& entry) { return entry.UnitType == unit; });
    if (row != m_offenseUnits.end()) return row->IsObsolete;
    return false;
}

// Linux XP2 RVA 0x21bf970
GameCore::FixedPoint UnitProduction::GetUnitEfficiency(GameCore::UnitTypes unit) const {
    const auto* row = std::find_if(m_offenseUnits.begin(), m_offenseUnits.end(),
        // Linux XP2 RVA 0x21c0ed0
        [&unit](const UnitEfficiencyInfo& entry) { return entry.UnitType == unit; });
    return row != m_offenseUnits.end() ? row->RawEfficiency : FixedPoint{0.0f};
}

// Linux XP2 RVA 0x21bfa20
void UnitProduction::CalculateBestUnitsInCity(const GameCore::City::Instance * city,
                                               GameCore::AI::EfficiencyInfoList & efficiencies) const {
    if (!city) return;
    efficiencies = m_offenseUnits;
    const auto& buildQueue = city->GetBuildQueue();
    for (auto& unitInfo : efficiencies) {
        if (unitInfo.UnitType == static_cast<UnitTypes>(-1)) continue;
        unitInfo.EfficiencyAgainstEveryone *= FixedPoint(buildQueue.GetExtraUnitCopy(unitInfo.UnitType) + 1);
        unitInfo.EfficiencyAgainstAllEnemies *= FixedPoint(buildQueue.GetExtraUnitCopy(unitInfo.UnitType) + 1);
    }
    std::stable_sort(efficiencies.begin(), efficiencies.end(), OffenseSort);
}

// Linux XP2 RVA 0x21bfc80
GameCore::UnitAITypes UnitProduction::DefaultUnitAi(GameCore::UnitTypes unit) {
    if (!GlobalAi::IsInstanced() || !GlobalAi::Get().IsInitialized()) return static_cast<UnitAITypes>(-1);
    const auto& manager = Context::Globals::GetGame()->GetGlobalAi().GetUnitEfficiencyManager();
    for (uint role = 3; role >= 0; --role)
        if (manager.HasAiType(unit, UnitAITypes(role))) return UnitAITypes(role);
    return static_cast<UnitAITypes>(-1);
}

// Linux XP2 RVA 0x21bf5b0
GameCore::UnitTypes UnitProduction::GetBestUnitWith(GameCore::UnitAITypes aiType) const {
    GameCore::UnitTypes bestType = static_cast<GameCore::UnitTypes>(-1);
    GameCore::Utilities::WeightedVector<GameCore::UnitTypes, 1> bestTypes;
    bestTypes.reserve(static_cast<unsigned int>(m_offenseUnits.size()));
    FixedPoint bestOverallEfficiency(-1);
    FixedPoint bestEnemyEfficiency(-1);
    for (const GameCore::AI::UnitEfficiencyInfo & unitInfo : m_offenseUnits) {
        if (!unitInfo.CanBuild || !HasUnitAiType(unitInfo.UnitType, aiType)) continue;
        FixedPoint overallEfficiency = unitInfo.EfficiencyAgainstEveryone;
        FixedPoint enemyEfficiency = unitInfo.EfficiencyAgainstAllEnemies;
        // Scouts are worth more the faster they are.
        if (aiType == GameCore::UnitAITypes(2)) {
            overallEfficiency *= FixedPoint(unitInfo.Speed);
            enemyEfficiency *= FixedPoint(unitInfo.Speed);
        }
        if (overallEfficiency > bestOverallEfficiency && enemyEfficiency > bestEnemyEfficiency) {
            bestType = unitInfo.UnitType;
            bestTypes.push_back(unitInfo.UnitType, 1);
            bestOverallEfficiency = overallEfficiency;
            bestEnemyEfficiency = enemyEfficiency;
        }
    }
    if (bestTypes.size() == 1) return bestType;
    if (bestTypes.size() > 1) return bestType;
    return GameCore::UnitTypes(-1);
}

UnitProduction::~UnitProduction() = default;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x21bde50
GameCore::FixedPoint UnitEfficiencyManager::GetEfficiency(
    GameCore::UnitTypes aggressor, GameCore::UnitTypes defender) const {
    return m_efficiencies[unsigned(aggressor) * m_numUnitTypes + unsigned(defender)];
}

// Linux XP2 RVA 0x21bde70
bool UnitEfficiencyManager::HasAiType(GameCore::UnitTypes unit, GameCore::UnitAITypes aiType) const {
    return m_aiTypes[static_cast<int>(unit)].GetBit(unsigned(aiType)) != 0;
}

} // namespace GameCore::AI

// Linux XP2 RVA 0x21c0030
void GameCore::AI::UnitProduction::Init(int numFlavors) {
}

namespace GameCore::AI {

// Linux XP2 RVA 0x21c0040
bool UnitProduction::OffenseSortAgainst(const GameCore::AI::UnitEfficiencyInfo& a,
                                         const GameCore::AI::UnitEfficiencyInfo& b,
                                         GameCore::PlayerTypes enemy) {
    if (a.CanBuild != b.CanBuild) return a.CanBuild;
    if (int(enemy) != -1 &&
        a.EfficiencyAgainstPlayer[std::size_t(int(enemy))] !=
            b.EfficiencyAgainstPlayer[std::size_t(int(enemy))])
        return a.EfficiencyAgainstPlayer[std::size_t(int(enemy))] >
            b.EfficiencyAgainstPlayer[std::size_t(int(enemy))];
    if (a.EfficiencyAgainstAllEnemies != b.EfficiencyAgainstAllEnemies)
        return a.EfficiencyAgainstAllEnemies > b.EfficiencyAgainstAllEnemies;
    if (a.EfficiencyAgainstEveryone != b.EfficiencyAgainstEveryone)
        return a.EfficiencyAgainstEveryone > b.EfficiencyAgainstEveryone;
    return a.MainCombatStrength > b.MainCombatStrength;
}

} // namespace GameCore::AI
