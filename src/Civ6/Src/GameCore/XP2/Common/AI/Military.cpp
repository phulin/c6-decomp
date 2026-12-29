#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/Enum.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BoostSupport.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Homeland.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/OperationEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/BehaviorTreePriority.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Configuration.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EditGame.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Reconstruction/src/GameCore/Definition/DefinitionCollectionWithTypeIndexIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.parts/MilitaryDefense.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/OldPromiseData_Do_Not_Use.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/PromiseData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
#include "Reconstruction/auto/Platform/Job.inl"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.inl"
#include "Reconstruction/auto/Serialization/Functions.inl"
#include "Reconstruction/auto/Serialization/IStream.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableCopy.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiOperationType.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiScoutUse.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PseudoYield.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionClass.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDStreams.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CivKnowledge.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CivArmyKnowledge.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.parts/Military.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/OperationTargetPoint.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/Operation.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/OperationEnemyPlayer.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/OperationTeam.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/OperationTeamMovement.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/OperationTeamIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/TradeKnowledge.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiOperationType.parts/AiOperationType.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PseudoYield.parts/PseudoYield.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/TechnologyCosts.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/TechnologyReferences.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/Technology.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitAiInfoCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionClass.parts/UnitPromotionClass.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/DefaultInline.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/ArmyKnowledge.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CityTradeInfo.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CivKnowledge.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.parts/Military.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/Operation.auto.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/OperationTeam.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiOperationType.parts/AiOperationType.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiScoutUse.parts/AiScoutUse.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PseudoYield.parts/PseudoYield.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/Technology.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionClass.parts/UnitPromotionClass.auto.inl"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Player/Functions.hpp"
#include "Reconstruction/inc/GameCore/AI/Control/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.parts/BehaviorTree.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.inl"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_Base.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "Reconstruction/inc/Platform/Functions.hpp"
#include "CivTech/Libs/String/Common/String_Encoding.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IDType.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Reconstruction/inc/c6elems.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Operations_Types.h"
#include "Reconstruction/src/FAutoVariableArithmetic.inl"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Economic.h"
#include "Reconstruction/inc/GameCore/AI/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitProduction.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Agenda.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance.parts/EmergencyAlliance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAiType.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_NameManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Region_Container.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_WMDs.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/MakeDelegate.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Fortify.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Upgrade_Manager.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/GrandStrategic.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.inl"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/ActionEvalVector.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.parts/Blackboard.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BoostSupport.parts/BoostSupport.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.parts/CityPlotEvaluation.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/CivicAnalysis.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.parts/CollectionIndexData.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Tactical.parts/CombatOrders.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Contract.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Handle.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/CultureAiAnalyzers.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/CultureAi.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.parts/DiplomaticEvaluators.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.parts/Diplomatic.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/DiplomaticActionHandler.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/DiplomaticState.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Espionage.parts/EspionageCityAnalysis.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.parts/GameEffectAnalysis.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.parts/GameRequirementAnalysis.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAiCongressSupport.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAiUnitEfficiency.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAiProjectModifiers.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAi.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/GrandStrategicUnitProduction.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/GrandStrategicRegions.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Homeland.parts/HomelandUnit.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Utilities_ListManagement.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitPlanning_Manager.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.parts/Research.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/ResolutionBestOption.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/StateVector.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Tactical.parts/TacticalUnit.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/TargetList.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/TargetsIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/TargetListAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.parts/TechTreeAnalysis.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Trade.parts/City.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.parts/TradeItem.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/AiTypes.parts/TriggeredTreeInfo.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Ability.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.parts/InstanceID.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.parts/InstanceOwner.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.parts/PlayerID.inl"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.parts/Discussion.inl"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.parts/Policy.inl"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress_Resolutions.parts/Resolution.inl"
#include "Reconstruction/src/GameCore/Definition/AgendaAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Boost.parts/Boost.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/CivicCosts.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/Civic.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/CivicReferences.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.parts/DiplomaticAction.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance.parts/EmergencyAllianceText.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GoodyHut.parts/GoodyHut.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClass.parts/HeroClass.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.parts/LeaderCivilizations.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.parts/LeaderTraits.inl"
#include "Reconstruction/src/GameCore/Definition/TechGoalPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/Resource.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/ResourceDistrictValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitCombatRange.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitSettlement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitMeleeStrength.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitEvangelize.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitMaintenance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitPseudoYield.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitProductionTraits.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAiType.parts/UnitAiType.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.parts/Yield.inl"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.parts/InstanceProposal.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/InstanceLocation.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.parts/DroughtID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.parts/InstanceData.inl"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.parts/InstanceState.inl"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/FreeCities_Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/Drought.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/NotificationData.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/OneOff.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersCapture.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersTourism.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/CombatParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersUnitProduction.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/CostEscalation.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/OuterDefenseCooldown.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GossipManager.parts/TurnVisibility.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_HeroesManager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.parts/PossibleEvent.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/ReligionData.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/ReligionCondemnFavor.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.parts/Volcano.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstanceIsPlot.inl"
#include "Reconstruction/src/GameCore/Map/PlotIndex.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstancePlotXY.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributesWonder.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributesAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributesWorking.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributes.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/FeatureAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/TerrainAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/UnitCount.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.parts/InstanceDistrictValue.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_StartRegion.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.parts/CoastalLowlandDataHandler.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.parts/UnitContainer.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/CollectorOr.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/CollectorDefault.inl"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_BaseMessage.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.parts/OneOffID.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.parts/ScratchPointers.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.parts/Coordinates.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_NodeVector.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/UrbanDefenses.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/CitiesOwner.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Congress.parts/Congress.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/Culture.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/DiplomacyPlayerAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/Diplomacy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/GrievanceDecay.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/Districts.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/IncursionData.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/AliveIDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerTeams.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerLocalPlayer.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerMinorIDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/OffMapSpy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.parts/ResourceSource.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.parts/ResourceSourceSummary.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.parts/ResourcesAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.parts/Treasury.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.parts/TreasuryUnitMaintenance.inl"
#include "Civ6/Src/GameCore/Shared/Base/Quests_Manager.parts/ManagerAccess.inl"
#include "Civ6/Src/GameCore/Shared/Base/Quests_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/Shared/Random.inl"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Player.parts/PlayerNotifications.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/SightModifiers.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ChangedObjectEntry.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ValueChangeHandler.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ValueChangedEntry.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.parts/EmergencyReference.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Modifiers_DynamicModifier.parts/DynamicModifierArchive.inl"
#include "CivTech/Libs/Math/Common/Math_Hex.parts/HEXVecConstructors.inl"
#include "CivTech/Libs/Math/Common/Math_Hex.parts/HEXVec_i.inl"
#include "Reconstruction/src/MSVC2012.inl"
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValueLoad.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValueShrinkToFit.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate3.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate4.inl"
#include "CivTech/Libs/Types/Types_BlockAllocator.parts/BlockAllocator.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/BufferVector.inl"
#include "CivTech/Libs/Types/Types_BitField.parts/DynamicBitField.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/FixedBuffer.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/ActionEvalVector.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/AiTarget.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/BarbarianKnowledge.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.parts/DataEntry.auto.inl"
#include "CivTech/Libs/Serialization/Common/StreamOperators/Stream_TypesContainers.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.parts/BeliefAnalysis.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.parts/BeliefAnalysisJob.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.parts/CityBuild.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.parts/CityEvaluationJob.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CityKnowledge.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/CityPlanner.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.parts/CityPlotEvaluation.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.parts/CityPlotInfo.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.parts/CityPlotReservationInfo.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/CitySettleSiteEvaluation.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.parts/CitySiteEvaluation.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/CivicAnalysis.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/CivicAnalyzer.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Contract.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Handle.auto.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/AI/EspionageManager.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/ExplorationInfo.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAi.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/GrandStrategic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/GreatWorkCollectionAnalysis.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Homeland.parts/HomelandUnit.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/InfluenceMap.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/MayhemTracker.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Moves.parts/Move.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/OperationEvaluator.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/TeamDefinition.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/TeamRequirement.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitPlanning_Manager.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/PlayerKnowledge.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/PolicyAnalysis.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/PolicyAnalyzer.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.parts/Religious.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/ReligiousManager.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.parts/Research.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/ResolutionAnalysis.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/ResolutionAnalyzer.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/RockBandAnalysis.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/RockBandAnalyzer.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/StateVector.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Tactical.parts/TacticalUnit.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/TargetList.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/Targets.auto.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.parts/Instance.auto.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueueNode.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueueType.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.parts/Buildings.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/City_CInstance.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.parts/CityIdentityPressure.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/CityReligiousPressure.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Combat.inl"
#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_BaseHandler.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.parts/CulturalIdentity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.parts/Districts.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.parts/GreatWorkBuilding.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.parts/Growth.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.inl"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.parts/Placement.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/ReligionInCity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.parts/Resources.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.parts/Policy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Agenda.parts/Agenda.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Boost.parts/Boost.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/Civic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.parts/DiplomaticAction.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance.parts/EmergencyAlliance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GoodyHut.parts/GoodyHut.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government.parts/Government.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClass.parts/HeroClass.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.parts/Leader.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/Resource.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ScoringLineItem.parts/ScoringLineItem.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TurnPhase.parts/TurnPhase.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAiType.parts/UnitAiType.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.parts/Yield.auto.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/ClimateData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/Drought.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/OneOff.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/Storm.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.parts/DiplomaticRelations.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.parts/PlayerIndustry.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.parts/ResourceMonopolySummary.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.parts/NuclearReactors.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParameters.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GossipManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Gossip.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_NameManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Gossip_Occurrence.parts/Occurrence.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GossipManager.parts/RegistrationEntry.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GossipManager.parts/TurnVisibility.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.parts/GreatWork.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_NationalParks.parts/ParkData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/ReligionData.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP1/Game_SecretSocietyManager.parts/SecretSociety.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP1/Game_SecretSocietyManager.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Game_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotionCondition.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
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
#include "Civ6/Src/GameCore/Shared/GameSummary_NewRepository.parts/InternedString.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/HashID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.parts/Boundaries.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.parts/Eruption.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.parts/Ice.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/MapAnalysis.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/TPlotCoord2.inl"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/MapAnalysis.parts/CircumCircleFuncPtr.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributes.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Region_Container.inl"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Region_Builder.parts/ContinentMarking.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/MapAnalysis.parts/RegionCell.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.parts/IRiverDataModel.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedRiver.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Sparse_Plot_Vector.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/CasusBelliData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/CityWithSources.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Congress.parts/Congress.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/CultureBombTrigger.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/Diplomacy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.parts/DiplomacyBlackboard.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.parts/DiplomaticModifierTracker.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictAndBuildingsCreateUnitWithAbilityByClass.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictCreateUnit.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictCreateYield.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictUnlockCivic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictUnlockTech.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/Districts.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/Espionage.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaForCivic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Visibility.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Initializer.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/FeatureUnlock.auto.inl"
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
#include "Civ6/Src/GameCore/Interfaces/GameCore_Player_Reflection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/ReligionBuildingYieldModifier.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.parts/Resources.auto.inl"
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
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Modifier.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierDefinition.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Requirement.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementDefinition.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.parts/IRequirementFactory.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementSet.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementSetDefinition.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Modifiers_DynamicModifier.parts/DynamicModifierComparator.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.parts/TypeInfoArgument.auto.inl"
#include "CivTech/Libs/Math/Common/Math_Hex.parts/HEXVec_i.auto.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.auto.inl"

namespace Serialization {

// Linux XP2 RVA 0x2145270
OStream& operator<<(OStream& stream, const GameCore::AI::MilitaryDefense::Assignment& value) {
    const unsigned int version = 1;
    stream << version;
    stream << value.AssignedUnit;
    stream << value.Location;
    return stream;
}

// Linux XP2 RVA 0x21452b0
IStream& operator>>(IStream& stream, GameCore::AI::MilitaryDefense::Assignment& value) {
    unsigned int version;
    stream >> version;
    stream >> value.AssignedUnit;
    stream >> value.Location;
    return stream;
}

// Linux XP2 RVA 0x21452f0
OStream& operator<<(OStream& stream, const GameCore::AI::MilitaryDefense& value) {
    const unsigned int version = 1;
    stream << version;
    EnumToStream(stream, value.m_player->GetID());
    EnumToStream(stream, value.m_type);
    stream << value.m_subject;
    stream << value.m_desiredNumUnits;
    stream << value.m_currentNumUnits;
    stream << value.m_assignments;
    return stream;
}

// Linux XP2 RVA 0x2145370
IStream& operator>>(IStream& stream, GameCore::AI::MilitaryDefense& value) {
    unsigned int version;
    stream >> version;
    GameCore::PlayerTypes player;
    EnumFromStream(stream, player);
    value.m_player = &GameCore::Context::Globals::GetPlayer(player);
    EnumFromStream(stream, value.m_type);
    stream >> value.m_subject;
    stream >> value.m_desiredNumUnits;
    stream >> value.m_currentNumUnits;
    stream >> value.m_assignments;
    return stream;
}

// Linux XP2 RVA 0x21453f0
OStream& operator<<(OStream& stream, const GameCore::AI::Military& value) {
    const unsigned int version = 14;
    stream << version;
    stream << value.m_player->GetID();
    stream << value.m_regionalCombatStrength;
    stream << value.m_regionalEnemyStrength;
    stream << value.m_regionalOtherStrength;
    stream << value.m_onWarFooting;
    stream << value.m_turnsCitiesTaken;
    stream << value.m_desiredNumExplorers;
    stream << value.m_desiredNumNavalExplorers;
    stream << value.m_currentExplorers;
    stream << value.m_currentNavalExplorers;
    stream << value.m_allowUnitConstruction;
    WriteIndexToHash(stream, static_cast<unsigned int>(value.m_mostDesiredTech.get()),
                     GameCore::Definitions::GetTechnologyDefinitions());
    stream << value.m_prepareForWarWith;
    stream << value.m_playerRivals;
    if (value.m_allowedOperationTypes.get().size()) {
        WriteIndexHashArray(stream, value.m_allowedOperationTypes.get().data(),
                            GameCore::Definitions::GetAiOperationTypeDefinitions());
        WriteIndexHashArray(stream, value.m_perWarOperationTypes.get().data(),
                            GameCore::Definitions::GetAiOperationTypeDefinitions());
        WriteIndexHashArray(stream, value.m_currentOperationTypes.get().data(),
                            GameCore::Definitions::GetAiOperationTypeDefinitions());
    }
    stream << value.m_activeOperations;
    WriteArray(stream, value.m_regionalMilitaryStrength.get().data(), 64);
    WriteIndexHashArray(stream, value.m_modifiedUnitPreferences.get().data(),
                        GameCore::Definitions::GetUnitPromotionClassDefinitions());
    WriteIndexHashArray(stream, value.m_pseudoYieldPreferences.get().data(),
                        GameCore::Definitions::GetPseudoYieldDefinitions());
    stream << value.m_civDefense;
    stream << value.m_levyMilitaryCost;
    stream << value.m_levyMilitaryValue;
    return stream;
}

// Linux XP2 RVA 0x2145620
IStream& operator>>(IStream& stream, GameCore::AI::Military& value) {
    unsigned int version;
    stream >> version;
    int owner;
    stream >> owner;
    value.m_player = &GameCore::Context::Globals::GetPlayer(static_cast<GameCore::PlayerTypes>(owner));
    value.InitializeLists(value.m_player);
    stream >> value.m_regionalCombatStrength;
    stream >> value.m_regionalEnemyStrength;
    stream >> value.m_regionalOtherStrength;
    ReadVersioned(stream, value.m_onWarFooting, version, 13, false);
    ReadVersioned(stream, value.m_turnsCitiesTaken, version, 13, value.m_turnsCitiesTaken);
    stream >> value.m_desiredNumExplorers;
    ReadVersioned(stream, value.m_desiredNumNavalExplorers, version, 6, 1);
    stream >> value.m_currentExplorers;
    stream >> value.m_currentNavalExplorers;
    ReadVersioned(stream, value.m_allowUnitConstruction, version, 7, true);
    value.m_mostDesiredTech = static_cast<GameCore::TechTypes>(
        ReadHashToIndex(stream, GameCore::Definitions::GetTechnologyDefinitions()));
    stream >> value.m_prepareForWarWith;
    ReadVersioned(stream, value.m_playerRivals, version, 11, value.m_playerRivals);
    if (value.m_allowedOperationTypes.get().size()) {
        Types::Vector<int, Types::LinearAlloc::Default<1, 0>> dummyOpVector;
        dummyOpVector.assign(GameCore::Definitions::GetAiOperationTypeDefinitions().GetCount(), 0);
        ReadIndexHashArray(stream, dummyOpVector.data(), GameCore::Definitions::GetAiOperationTypeDefinitions());
        ReadIndexHashArrayVersioned(stream, dummyOpVector.data(),
                                    GameCore::Definitions::GetAiOperationTypeDefinitions(), version, 8, 0);
        ReadIndexHashArray(stream, value.m_currentOperationTypes.edit().data(),
                           GameCore::Definitions::GetAiOperationTypeDefinitions());
    }
    if (version < 5) {
        GameCore::AI::Operation::Operation dummyVector[5];
        if (version < 3) {
            ReadArray(stream, dummyVector, 5);
        } else {
            int count;
            stream >> count;
            for (int i = 0; i < count; ++i) {
                stream >> dummyVector[i];
            }
        }
    }
    ReadVersioned(stream, value.m_activeOperations, version, 5, value.m_activeOperations);
    value.m_regionalMilitaryStrength.edit().assign(64, 0);
    ReadArray(stream, value.m_regionalMilitaryStrength.edit().data(), 64);
    ReadIndexHashArrayVersioned(stream, value.m_modifiedUnitPreferences.edit().data(),
                                GameCore::Definitions::GetPseudoYieldDefinitions(), version, 2, GameCore::FixedPoint(0));
    ReadIndexHashArrayVersioned(stream, value.m_pseudoYieldPreferences.edit().data(),
                                GameCore::Definitions::GetPseudoYieldDefinitions(), version, 4, GameCore::FixedPoint(0));
    if (version >= 10 && version < 12) {
        GameCore::IndexList<GameCore::FixedPoint,
                            GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiScoutUse>,
                            &GameCore::Definitions::GetAiScoutUseDefinitions, void> dummyList;
        stream >> dummyList;
    }
    if (version < 9) {
        GameCore::AI::Operation::Operation dummyOp;
        stream >> dummyOp;
    }
    stream >> value.m_civDefense;
    ReadVersioned(stream, value.m_levyMilitaryCost, version, 14, value.m_levyMilitaryCost);
    ReadVersioned(stream, value.m_levyMilitaryValue, version, 14, value.m_levyMilitaryValue);
    value.InitArchive();
    return stream;
}

} // namespace Serialization

// Military.cpp copies the fixed-point member through the external constructor (0x215975c).

// (conversion instantiation removed)
// (conversion instantiation removed)

// XP2 can read the archived alive flag without unwinding in AnalyzeForces.
template const bool& FAutoVariable<bool,GameCore::Player::Instance>::get() const;

namespace GameCore {
extern PseudoYieldTypes PSEUDOYIELD_UNIT_EXPLORER;
extern PseudoYieldTypes PSEUDOYIELD_UNIT_NAVAL_COMBAT;
extern PseudoYieldTypes PSEUDOYIELD_UNIT_COMBAT;
extern PseudoYieldTypes PSEUDOYIELD_STANDING_ARMY_VALUE;
extern PseudoYieldTypes PSEUDOYIELD_NUCLEAR_WEAPON;
}

namespace GameCore::AI {
extern AiScoutUseType DEFAULT_LAND_SCOUTS;
extern AiScoutUseType LAND_SCOUTS_PER_PRIMARY_REGION;
extern AiScoutUseType LAND_SCOUTS_PER_SECONDARY_REGION;
extern AiScoutUseType DEFAULT_NAVAL_SCOUTS;
extern AiScoutUseType NAVAL_SCOUTS_FOR_WORLD_EXPLORATION;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x214c940
void Military::SetRival(GameCore::PlayerTypes rival) {
    if (rival == static_cast<GameCore::PlayerTypes>(-1)) return;
    m_playerRivals.edit()[static_cast<std::uint64_t>(rival)] = true;
}

// Linux XP2 RVA 0x214c710
void Military::PrepareForWarWith(GameCore::PlayerTypes player, bool prepare) {
    if (prepare && !m_prepareForWarWith.get().at(static_cast<std::uint64_t>(player)))
        Context::Globals::GetGame()->GetSignals().OnAiBeginWarPreparation.Dispatch(*m_player, player);
    m_prepareForWarWith.edit()[static_cast<std::uint64_t>(player)] = prepare;
}

// Linux XP2 RVA 0x214d200
bool Military::DestroyOperation(FAutoArchiveHeader& destroyArchive) {
    const GameCore::Player::ComponentID operationId{destroyArchive.GetID()};
    GameCore::Player::Instance& player = Context::Globals::GetPlayer(operationId.GetPlayer());
    GameCore::AI::Military& military = player.GetMilitaryAI();
    GameCore::AI::Operation::Operation* op =
        military.m_activeOperations.Find(operationId.GetID());
    if (!op) return false;
    military.m_activeOperations.Remove(operationId.GetID());
    return true;
}

// Linux XP2 RVA 0x214d170
FAutoArchive* Military::CreateOperation(FAutoArchiveHeader& archiveHeader,
                                        Serialization::IStream& archiveData) {
    const GameCore::Player::ComponentID operationId{archiveHeader.GetID()};
    GameCore::Player::Instance& player = Context::Globals::GetPlayer(operationId.GetPlayer());
    GameCore::AI::Military& military = player.GetMilitaryAI();
    GameCore::AI::Operation::Operation* op =
        military.m_activeOperations.AddAt(operationId.GetID());
    if (op) {
        op->GetAutoArchive().load(archiveData);
        op->InitializeTeamDefs();
        return &op->GetAutoArchive();
    }
    return nullptr;
}

// Linux XP2 RVA 0x21486f0
void Military::EndOperation(unsigned int id) {
    GameCore::AI::Operation::Operation* op = m_activeOperations.Find(id);
    if (op && op->GetControlId() == id) {
        const int opType = op->GetOpDef().OpType;
        if (opType >= 0) --m_currentOperationTypes.edit()[opType];
        m_activeOperations.Remove(id);
    }
}

// Linux XP2 RVA 0x2148540
void Military::EndOperationsAgainst(GameCore::PlayerTypes player) {
    for (auto& operation : m_activeOperations) {
        if (operation.IsActive() && operation.GetEnemyPlayer() == player)
            operation.Uninitialize();
    }
    m_prepareForWarWith.edit()[static_cast<std::uint64_t>(player)] = false;
}

// Linux XP2 RVA 0x2148600
void Military::EndNonwarOperations() {
    for (auto& operation : m_activeOperations) {
        if (!operation.IsActive()) continue;
        if (operation.GetEnemyPlayer() == static_cast<GameCore::PlayerTypes>(-1)) continue;
        if (operation.IsReady()) continue;
        if (m_player->GetDiplomacy().IsAtWarWith(operation.GetEnemyPlayer())) continue;
        if (static_cast<int>(operation.GetOpDef().Priority) >= 4) continue;
        operation.Uninitialize();
    }
}

// Linux XP2 RVA 0x2148ff0
void Military::OnPlayerConnectionChanged(GameCore::PlayerTypes player) {
    if (player != m_player->GetID()) return;
    if (!m_player->IsHuman()) return;
    for (auto& operation : m_activeOperations) operation.Uninitialize();
    m_activeOperations.Clear();
}

// Linux XP2 RVA 0x21490f0
void Military::WarUpdateOps() {
    for (auto& operation : m_activeOperations) {
        if (!operation.IsActive()) continue;
        operation.UpdateEnemyInfo();
        operation.UpdateUnits(false, true);
    }
}

// Linux XP2 RVA 0x214c670
GameCore::AI::Operation::Operation * Military::GetOperationForTree(GameCore::IDType treeId) {
    if (treeId != UINT32_MAX)
        for (auto& operation : m_activeOperations)
            if (operation.GetTreeControlId() == treeId) return &operation;
    return nullptr;
}

// Linux XP2 RVA 0x2148450
GameCore::AI::Operation::Operation* Military::EditOperation(GameCore::IDType id) {
    GameCore::AI::Operation::Operation* op = m_activeOperations.Find(id);
    if (op && op->GetControlId() != id) return nullptr;
    return op;
}

// Linux XP2 RVA 0x2148410
const GameCore::AI::Operation::Operation* Military::GetOperation(GameCore::IDType id) const {
    const GameCore::AI::Operation::Operation* op = m_activeOperations.Find(id);
    if (op && op->GetControlId() != id) return nullptr;
    return op;
}

// Linux XP2 RVA 0x2148490
bool Military::IsActivelyTargeting(const GameCore::PlotCoord& location) const {
    for (const auto& op : m_activeOperations) {
        if (op.IsActive() && op.GetTargetPoint() == location) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2148880
GameCore::FixedPoint Military::GetUnitPreference(GameCore::UnitPromotionClassTypes unitClass) const {
    GameCore::FixedPoint unitPreference(1);
    if (unitClass != static_cast<GameCore::UnitPromotionClassTypes>(-1) &&
        m_defaultUnitPreferences.get().size() > static_cast<unsigned int>(unitClass)) {
        if (m_defaultUnitPreferences.get().at(static_cast<unsigned int>(unitClass)) ==
            GameCore::FixedPoint(0)) return GameCore::FixedPoint(0);
        unitPreference = m_defaultUnitPreferences.get().at(static_cast<unsigned int>(unitClass)) +
            m_modifiedUnitPreferences.get().at(static_cast<unsigned int>(unitClass));
    }
    const GameCore::FixedPoint minimum(0.1f);
    return unitPreference < minimum ? minimum : unitPreference;
}

// Linux XP2 RVA 0x2148770
GameCore::FixedPoint Military::GetOperationAdvantage(
    GameCore::FixedPoint multiplier, const GameCore::Player::Instance* enemy,
    GameCore::FixedPoint enemyStrength) const {
    const int MAGIC_VALUE_NEGATIVE_STRENGTH = -5;
    if (multiplier <= GameCore::FixedPoint(MAGIC_VALUE_NEGATIVE_STRENGTH))
        return -enemyStrength;

    GameCore::FixedPoint highestMilitaryStrength(
        m_player->GetStats().GetMaxMeleeStrengthTrained());
    GameCore::FixedPoint highestEnemyStrength = enemy
        ? GameCore::FixedPoint(enemy->GetStats().GetMaxMeleeStrengthTrained())
        : highestMilitaryStrength;
    const GameCore::FixedPoint& highestStrength =
        highestEnemyStrength < highestMilitaryStrength ? highestEnemyStrength : highestMilitaryStrength;
    GameCore::FixedPoint baseStrength(highestStrength);
    const GameCore::FixedPoint zero(0);
    (void)(multiplier > zero);
    return multiplier * baseStrength;
}

// Linux XP2 RVA 0x2147a50
GameCore::AI::Operation::Operation* Military::StartMilitaryOperation(
    unsigned int opHash, GameCore::PlotCoord target, bool allowInvalidStart) {
    if (m_player->IsHuman()) return nullptr;

    const int numCurrentWars = m_player->GetDiplomacy().NumMajorCivWars();
    const GameCore::Map::Plot::Instance* targetPlot = Context::Globals::GetMap()->GetPlot(target);
    const GameCore::PlayerTypes presumedEnemy = targetPlot
        ? targetPlot->GetOwner()
        : static_cast<GameCore::PlayerTypes>(-1);

    for (auto& opEval : m_opEvaluators) {
        GameCore::AI::Operation::Operation* runningOperation =
            m_activeOperations.Find(opEval.GetRunningOperation());
        if (!runningOperation && opEval.GetRunningOperation() != UINT32_MAX) continue;
        if (!opEval.GetOp()) continue;
        if (static_cast<unsigned int>(opEval.GetOp()->NameHash) != opHash) continue;
        if (opEval.GetEnemy() == static_cast<GameCore::PlayerTypes>(-1)) {
            if (runningOperation) continue;
        } else {
            if (opEval.GetEnemy() != presumedEnemy) continue;
            if (runningOperation) continue;
        }
        if (!allowInvalidStart && !opEval.IsValid()) continue;

        const int opType = opEval.GetOp()->OpType;
        if (opType >= 0 && m_currentOperationTypes.get()[opType] >=
                m_allowedOperationTypes.get()[opType] +
                    numCurrentWars * m_perWarOperationTypes.get()[opType]) return nullptr;

        GameCore::AI::Operation::Operation* newOp = nullptr;
        const unsigned int id = m_activeOperations.Add(&newOp);
        if (!newOp || !newOp->Initialize(m_player, id, *opEval.GetOp(),
                static_cast<GameCore::PlayerTypes>(-1), target.IsValid() ? target : opEval.GetTarget(),
                opEval.GetRally())) {
            m_activeOperations.Remove(id);
            return nullptr;
        }

        if (opType >= 0) ++m_currentOperationTypes.edit()[static_cast<std::uint64_t>(opType)];
        if (allowInvalidStart && !newOp->GetTargetPoint().IsValid()) {
            GameCore::AI::Operation::Operation& operation = *newOp;
            opEval.SetBackupTargetSearch(operation.GetTargetPoint(), operation.GetCombatStrength(), &operation);
            opEval.Execute(0);
            operation.SetBackupTarget(opEval);
            operation.SwitchToBackupTarget();
        }
        return newOp;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2147d40
GameCore::AI::Operation::Operation* Military::StartMilitaryOperation(
    const GameCore::AI::Operation::OperationDef& op, GameCore::PlayerTypes enemy,
    const GameCore::PlotCoord& target, const GameCore::PlotCoord& rally) {
    if (m_player->IsHuman()) return nullptr;

    const int numCurrentWars = m_player->GetDiplomacy().NumMajorCivWars();
    if (op.OpType >= 0 && m_currentOperationTypes.get()[op.OpType] >=
            m_allowedOperationTypes.get()[op.OpType] +
                numCurrentWars * m_perWarOperationTypes.get()[op.OpType]) return nullptr;

    GameCore::AI::Operation::Operation* newOp = nullptr;
    const unsigned int id = m_activeOperations.Add(&newOp);
    if (newOp) {
        newOp->Initialize(m_player, id, op, enemy, target, rally);
        if (op.OpType >= 0) ++m_currentOperationTypes.edit()[op.OpType];
    }
    return newOp;
}

// Linux XP2 RVA 0x2147e70
GameCore::AI::Operation::Operation* Military::StartEmergencyOperation(
    unsigned int operationTypeHash, const String::Basic& targetType,
    GameCore::PlayerTypes enemy, const GameCore::PlotCoord& target,
    const GameCore::PlotCoord& rally) {
    if (m_player->IsHuman()) return nullptr;

    if (HasActiveOperationAgainst(enemy, false, target, 0)) {
        for (auto& operation : m_activeOperations) {
            if (!operation.IsActive() || operation.GetEnemyPlayer() != enemy) continue;
            if (operation.GetTargetPoint() == target) {
                operation.SetIsEmergency(true);
                GameCore::AI::BehaviorTree::BehaviorTree* tree =
                    m_player->GetBehaviorTreeManager().FindById(operation.GetTreeManagerId());
                if (!tree) continue;
                tree->ChangeOwnerName("Emergency Op");
                tree->SetRecruitPriority(
                    GameCore::AI::Control::ControlPriority::CP_STRATEGIC_PRIORITY);

            }
            return nullptr;
        }
    }

    const int curNumUnits = m_player->GetUnits().GetCount();
    const GameCore::City::Instance* const city = GameCore::City::CManager::GetCityAt(target);
    const GameCore::AI::Operation::OperationDef* bestOpDef = nullptr;
    int smallestNumUnitsNeeded = -1;

    for (const GameCore::AI::Operation::OperationDef& opDef : m_allowedOperations) {
        if (opDef.OpType != static_cast<int>(operationTypeHash)) continue;
        if (!(opDef.EnemyType == targetType)) continue;
        if (opDef.MustBeAtWar && !m_player->GetDiplomacy().IsAtWarWith(enemy)) continue;
        if (opDef.MustHaveNukes && m_player->GetWMDs().GetAllWMDCounts() <= 0) continue;
        if (city && city->GetDistrict().HasWalls() != (opDef.TargetParameter != 0)) continue;

        if (!bestOpDef ||
            (curNumUnits >= opDef.MustHaveMinUnits && opDef.MustHaveMinUnits > bestOpDef->MustHaveMinUnits) ||
            (smallestNumUnitsNeeded >= 0 && curNumUnits < opDef.MustHaveMinUnits &&
             opDef.MustHaveMinUnits < bestOpDef->MustHaveMinUnits)) {
            smallestNumUnitsNeeded = curNumUnits >= opDef.MustHaveMinUnits ? -1 : opDef.MustHaveMinUnits;
            bestOpDef = &opDef;
        }
    }

    GameCore::AI::Operation::Operation* newOp = nullptr;
    if (bestOpDef) {
        const unsigned int id = m_activeOperations.Add(&newOp);
        if (newOp) {
            newOp->Initialize(m_player, id, *bestOpDef, enemy, target, rally);
            newOp->SetIsEmergency(true);

            GameCore::AI::BehaviorTree::BehaviorTree* tree =
                m_player->GetBehaviorTreeManager().FindById(newOp->GetTreeManagerId());
            if (tree) {
                GameCore::AI::GameModifierAnalysis trigger;
                trigger.Count = 1000;
                tree->AssignTrigger(trigger);
                tree->ChangeOwnerName("Emergency Op");
                tree->SetRecruitPriority((static_cast<GameCore::AI::Control::ControlPriority>(
                        static_cast<int>(tree->GetRecruitPriority()) + 1) > GameCore::AI::Control::ControlPriority::CP_STRATEGIC_PRIORITY ? GameCore::AI::Control::ControlPriority::CP_STRATEGIC_PRIORITY : static_cast<GameCore::AI::Control::ControlPriority>(
                        static_cast<int>(tree->GetRecruitPriority()) + 1)));
            }

            if (bestOpDef->OpType >= 0)
                ++m_currentOperationTypes.edit()[
                    static_cast<std::uint64_t>(bestOpDef->OpType)];
        }
    }
    return newOp;
}

// Linux XP2 RVA 0x2148300
bool Military::HasActiveOperationAgainst(GameCore::PlayerTypes player, bool mustBeReady,
                                         GameCore::PlotCoord location, int range) const {
    for (const auto& op : m_activeOperations) {
        if (op.IsActive() && op.GetEnemyPlayer() == player && (!mustBeReady || op.IsReady())) {
            if (!location.IsValid()) return true;
            if (Context::Globals::GetMap()->GetPlotDistance(location, op.GetTargetPoint()) <= range)
                return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x214c780
bool Military::HasOperationAgainst(GameCore::PlayerTypes player, bool mustBeReady,
                                   int unitRange,
                                   GameCore::AI::Operation::OPERATION_POINTS position) const {
    const GameCore::Map::Instance* const map = Context::Globals::GetMap();
    for (const auto& op : m_activeOperations) {
        if (op.IsActive() && op.GetEnemyPlayer() == player &&
            (!mustBeReady || (op.IsReady() && op.IsWarReady()))) {
            if (position != -1) {
                for (const auto& team : op) {
                    const GameCore::PlotCoord desiredLocation(team.GetOpPosition(position));
                    for (const unsigned int& unitId : team) {
                        GameCore::Unit::Instance* const unit = m_player->GetUnits().Find(unitId);
                        if (unit && !unit->IsDelayedDeath() &&
                            map->GetPlotDistance(desiredLocation, unit->GetLocation()) <= unitRange)
                            return true;
                    }
                }
                return false;
            }
            return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x2147700
void Military::Initialize(GameCore::Player::Instance* player) {
    m_player = player;
    InitArchive();
    InitializeLists(m_player);
    m_activeOperations.Clear();
    m_opEvaluators.clear();
    m_regionalMilitaryStrength.edit().assign(64, 0);
    m_turnsCitiesTaken.edit().clear();
    m_regionalCombatStrength = 0;
    m_regionalEnemyStrength = 0;
    m_regionalOtherStrength = 0;
    m_onWarFooting = false;
    m_genericUnitPreference = FixedPoint{0};
    m_desiredNumExplorers = 0;
    m_desiredNumNavalExplorers = m_player->IsMajor();
    m_currentExplorers = 0;
    m_currentNavalExplorers = 0;
    m_allowUnitConstruction = true;
    m_mostDesiredTech = static_cast<GameCore::TechTypes>(-1);
}

// Linux XP2 RVA 0x214bcd0
void Military::AnalyzeExplorers() {
    const GameCore::Definition::UnitAiTypeCollection& aiTypes =
        Definitions::GetUnitAiTypeDefinitions();
    const uint navalTypeHash = Utilities::MakeHash("UNITTYPE_NAVAL");
    const auto aiTypeRef = std::find_if(
        aiTypes.begin(), aiTypes.end(),
        // Linux XP2 RVA 0x214d410
        [&navalTypeHash](const GameCore::Definition::UnitAiType* const& aiType) {
            return aiType->GetAiTypeHash() == navalTypeHash;
        });
    const GameCore::UnitAITypes navalType =
        static_cast<GameCore::UnitAITypes>((*aiTypeRef)->GetCollectionIndex());

    m_currentExplorers = 0;
    m_currentNavalExplorers = 0;
    for (auto unit = m_player->GetUnits().Begin(); unit != m_player->GetUnits().End(); ++unit) {
        if (unit->GetAIType() != GameCore::UnitAITypes::UNITAI_EXPLORE) continue;
        if (UnitProduction::HasUnitAiType(unit->GetType(), navalType))
            ++m_currentNavalExplorers;
        else
            ++m_currentExplorers;
    }

    for (auto city = m_player->GetCities().Begin(); city != m_player->GetCities().End(); ++city) {
        const GameCore::City::BuildQueue& buildQueue = city->GetBuildQueue();
        if (!buildQueue.Front() ||
            buildQueue.Front()->eDirective != GameCore::OrderTypes::ORDER_TRAIN) continue;
        const GameCore::UnitTypes buildingUnit = buildQueue.Front()->GetUnitType();
        if (!UnitProduction::HasUnitAiType(
                buildingUnit, GameCore::UnitAITypes::UNITAI_EXPLORE)) continue;
        if (UnitProduction::HasUnitAiType(buildingUnit, navalType))
            ++m_currentNavalExplorers;
        else
            ++m_currentExplorers;
    }

    GameCore::Player::Units& kPlayerUnits = m_player->EditUnits();
    Definitions::GetUnitDefinitions();

    if (m_currentExplorers.get() < m_desiredNumExplorers.get()) {
        for (auto unit = kPlayerUnits.Begin(); unit != kPlayerUnits.End(); ++unit) {
            if (unit->GetAiController() != -1) continue;
            if (unit->GetAIType() == GameCore::UnitAITypes::UNITAI_EXPLORE) continue;
            if (unit->GetAIType() == GameCore::UnitAITypes::UNITAI_DEFENDER) continue;
            if (!m_player->GetGrandStrategicAI().GetUnitProduction().HasUnitAiType(
                    unit->GetType(), GameCore::UnitAITypes::UNITAI_EXPLORE)) continue;
            unit->SetAIType(GameCore::UnitAITypes::UNITAI_EXPLORE);
            ++m_currentExplorers;
            if (m_currentExplorers.get() >= m_desiredNumExplorers.get()) break;
        }
        if (m_currentExplorers.get() < m_desiredNumExplorers.get()) {
            for (auto unit = kPlayerUnits.Begin(); unit != kPlayerUnits.End(); ++unit) {
                if (unit->GetAiController() != -1) continue;
                if (unit->GetAIType() == GameCore::UnitAITypes::UNITAI_EXPLORE) continue;
                if (!m_player->GetGrandStrategicAI().GetUnitProduction().HasUnitAiType(
                        unit->GetType(), GameCore::UnitAITypes::UNITAI_COMBAT)) continue;
                unit->SetAIType(GameCore::UnitAITypes::UNITAI_EXPLORE);
                ++m_currentExplorers;
                if (m_currentExplorers.get() >= m_desiredNumExplorers.get()) break;
            }
        }
    } else if (m_currentExplorers.get() > m_desiredNumExplorers.get()) {
        for (auto unit = kPlayerUnits.Begin(); unit != kPlayerUnits.End(); ++unit) {
            if (unit->GetAiController() != -1) continue;
            if (unit->GetAIType() != GameCore::UnitAITypes::UNITAI_EXPLORE) continue;
            if (!UnitProduction::HasUnitAiType(
                    unit->GetType(), GameCore::UnitAITypes::UNITAI_COMBAT)) continue;
            unit->SetAIType(GameCore::UnitAITypes::UNITAI_COMBAT);
            --m_currentExplorers;
            if (m_currentExplorers.get() <= m_desiredNumExplorers.get()) break;
        }
    }

    if (m_currentNavalExplorers.get() < m_desiredNumNavalExplorers.get()) {
        for (auto unit = kPlayerUnits.Begin(); unit != kPlayerUnits.End(); ++unit) {
            if (unit->GetAiController() != -1) continue;
            if (unit->GetAIType() == GameCore::UnitAITypes::UNITAI_EXPLORE) continue;
            if (!UnitProduction::HasUnitAiType(
                    unit->GetType(), GameCore::UnitAITypes::UNITAI_EXPLORE)) continue;
            if (!UnitProduction::HasUnitAiType(unit->GetType(), navalType)) continue;
            unit->SetAIType(GameCore::UnitAITypes::UNITAI_EXPLORE);
            ++m_currentNavalExplorers;
            if (m_currentNavalExplorers.get() >= m_desiredNumNavalExplorers.get()) break;
        }
    } else if (m_currentNavalExplorers.get() > m_desiredNumNavalExplorers.get()) {
        for (auto unit = kPlayerUnits.Begin(); unit != kPlayerUnits.End(); ++unit) {
            if (unit->GetAiController() != -1) continue;
            if (unit->GetAIType() != GameCore::UnitAITypes::UNITAI_EXPLORE) continue;
            if (!UnitProduction::HasUnitAiType(
                    unit->GetType(), GameCore::UnitAITypes::UNITAI_COMBAT)) continue;
            if (!UnitProduction::HasUnitAiType(unit->GetType(), navalType)) continue;
            unit->SetAIType(GameCore::UnitAITypes::UNITAI_COMBAT);
            --m_currentNavalExplorers;
            if (m_currentNavalExplorers.get() <= m_desiredNumNavalExplorers.get()) break;
        }
    }
}

// Linux XP2 RVA 0x214b9a0
void Military::AnalyzeDefenses() {
    using Type = MilitaryDefense::DefenseType;
    for (auto cityIt = m_player->GetCities().Begin();
         cityIt != m_player->GetCities().End(); ++cityIt) {
        int numDefenders = !cityIt->IsCapital() || cityIt->GetPopulation() > 4;
        if (cityIt->GetDistricts().GetNumDistricts(false, false, false, false, false) > 3)
            ++numDefenders;
        if (!numDefenders) continue;
        const GameCore::IDType cityId = cityIt->GetID();
        // Linux XP2 RVA 0x214d430
        const auto matchesCity = [cityId](const MilitaryDefense& row) {
            return row.IsType(Type::CITY) && row.GetId() == cityId;
        };
        auto defIt = std::find_if(m_civDefense.begin(), m_civDefense.end(), matchesCity);
        if (defIt == m_civDefense.end()) {
            auto& cityDefense = m_civDefense.emplace_back();
            cityDefense.Initialize(&*cityIt);
            cityDefense.SetNeededDefenders(numDefenders);
        } else {
            defIt->SetNeededDefenders(numDefenders);
        }
    }

    const GameCore::Map::Region::Container& regions = Context::Globals::GetMap()->GetRegions();
    for (const unsigned int regionId : m_player->GetGrandStrategicAI().GetPrimaryRegions()) {
        const GameCore::Map::Region::Instance* region = regions.Get(static_cast<int>(regionId));
        if (!region) continue;
        for (const unsigned int chokepointId : *region) {
            // Linux XP2 RVA 0x214d470
            const auto matchesLink = [chokepointId](const MilitaryDefense& row) {
                return row.IsType(Type::CHOKE) && row.GetId() == chokepointId;
            };
            auto defIt = std::find_if(m_civDefense.begin(), m_civDefense.end(), matchesLink);
            if (defIt != m_civDefense.end()) continue;
            auto& chokeDef = m_civDefense.emplace_back();
            chokeDef.Initialize(m_player, chokepointId);
            chokeDef.SetNeededDefenders(0);
        }
    }
}

// Linux XP2 RVA 0x2145be0
void Military::InitializeLists(const GameCore::Player::Instance* player) {
    m_doneOffTurn = false;
    if (GlobalAi::HasAiPersonality(player)) {
        const GameCore::LeaderTypes type = GlobalAi::GetLeaderType(player);
        auto& globalAi = Context::Globals::GetGame()->GetGlobalAi();
        const char* operationsList = "Default_List";
        if (type != static_cast<GameCore::LeaderTypes>(-1)) {
            const GameCore::Definition::Leader* leader =
                Definitions::GetLeaderDefinitions().At(static_cast<unsigned int>(type));
            const char* leaderName = leader->GetLeaderType();
            globalAi.GetOperationsHandler().ExecuteLeaderQuery(
                m_allowedOperationTypes.edit(), leaderName,
                player->GetCivilizationType(), player->GetHandicap());
            globalAi.GetPerWarOperationsHandler().ExecuteLeaderQuery(
                m_perWarOperationTypes.edit(), leaderName,
                player->GetCivilizationType(), player->GetHandicap());
            globalAi.GetUnitPreferenceHandler().ExecuteLeaderQuery(
                m_defaultUnitPreferences.edit(), leaderName,
                player->GetCivilizationType(), player->GetHandicap());
            globalAi.GetScoutUseHandler().ExecuteLeaderQuery(
                m_scoutUsePreferences.edit().edit(), leaderName,
                player->GetCivilizationType(), player->GetHandicap());

            while (leader && !leader->GetOperationList()) {
                leader = leader->GetInheritLeaderReference();
            }
            if (leader) operationsList = leader->GetOperationList();
        } else {
            m_allowedOperationTypes.edit().assign(
                Definitions::GetAiOperationTypeDefinitions().GetCount(), 0);
            m_perWarOperationTypes.edit().assign(
                Definitions::GetAiOperationTypeDefinitions().GetCount(), 0);
            m_defaultUnitPreferences.edit().assign(
                Definitions::GetUnitPromotionClassDefinitions().GetCount(), FixedPoint{0});
            m_scoutUsePreferences.edit().Reset(FixedPoint{0});
        }

        Operation::Operation::InitializeDefinitionList(operationsList, m_allowedOperations);
        m_currentOperationTypes.edit().assign(m_allowedOperationTypes.get().size(), 0);
        m_modifiedUnitPreferences.edit().assign(
            m_defaultUnitPreferences.get().size(), FixedPoint{0});
        m_pseudoYieldPreferences.edit().assign(
            Definitions::GetPseudoYieldDefinitions().GetCount(), FixedPoint{0});
        m_playerRivals.edit().assign(64, false);
        m_prepareForWarWith.edit().assign(64, false);
        m_levyMilitaryCost.edit().assign(64, FixedPoint{0});
        m_levyMilitaryValue.edit().assign(64, FixedPoint{0});
    }

    m_turnActivateSignal = m_player->GetSignals().OnTurnActivate.Subscribe(
        Message::Slot(this, &Military::DoTurnActivate));
    m_startNewTurnSignal = m_player->GetSignals().OnStartNewTurn.Subscribe(
        // Linux XP2 RVA 0x214d580
        [this](const GameCore::AI::Control::ControlPriority&) {
            m_doneOffTurn = false;
            return true;
        });
    m_offturnProcessingSignal = m_player->GetSignals().OnOffTurnProcessing.Subscribe(
        Message::Slot(this, &Military::UpdateOffTurn));

    m_playerDiedSignal = Context::Globals::GetGame()->GetSignals().OnPlayerDestroyed.Subscribe(
        // Linux XP2 RVA 0x214d660
        [this](const GameCore::Player::Instance* player) {
            EndOperationsAgainst(player->GetID());
        });
    m_cityConqueredSignal = Context::Globals::GetGame()->GetSignals().OnCityConquered.Subscribe(
        Message::Slot(this, &Military::OnCityConquered));
    m_connectionSignal = Context::Globals::GetGame()->GetSignals().OnPlayerConnected.Subscribe(
        Message::Slot(this, &Military::OnPlayerConnectionChanged));
    m_disconnectionSignal = Context::Globals::GetGame()->GetSignals().OnPlayerDisconnected.Subscribe(
        Message::Slot(this, &Military::OnPlayerConnectionChanged));
}

// Linux XP2 RVA 0x214d2b0
void Military::AddPlayerAgenda(GameCore::AgendaTypes agenda) {
    auto& ai = Context::Globals::GetGame()->GetGlobalAi();
    ai.GetOperationsHandler().ExecuteAgendaQuery(m_allowedOperationTypes.edit(), agenda, m_player->GetHandicap());
    ai.GetPerWarOperationsHandler().ExecuteAgendaQuery(m_perWarOperationTypes.edit(), agenda, m_player->GetHandicap());
    ai.GetUnitPreferenceHandler().ExecuteAgendaQuery(m_defaultUnitPreferences.edit(), agenda, m_player->GetHandicap());
    ai.GetScoutUseHandler().ExecuteAgendaQuery(m_scoutUsePreferences.edit().edit(), agenda, m_player->GetHandicap());
    if (agenda == static_cast<AgendaTypes>(-1)) return;
    const auto* row = Definitions::GetAgendaDefinitions().At(static_cast<unsigned>(agenda));
    (void)row->GetAgendaType();
    if (const char* list = row->GetOperationList())
        Operation::Operation::ModifyDefinitionList(list, m_allowedOperations);
}

// Linux XP2 RVA 0x2146360
void Military::InitArchive() {
    m_syncArchive.SetID(m_player->IsParticipant()
        ? Player::ComponentID{m_player->GetID(), 0, Player::ComponentID::AI_MILITARY}.GetBits()
        : UINT32_MAX);
    m_syncArchive.getHeader().SetPriority(4);
    Context::Globals::GetLogging()->SetLogFileName(
        0xad8594ccu, L"AI_Military.csv", 0,
        "Game Turn, Player, Regional Strength, Enemy Strength, Other Strength, Current Explorers, Desired Explorers, Fav Tech, Combat Desire");
    Context::Globals::GetLogging()->SetTypeEnabled(
        0xad8594ccu, Context::Globals::GetLogging()->IsEnabled(0x10b39140u));
    Context::Globals::GetLogging()->SetLogFileName(
        0x54e4b54bu, L"AI_Operation_Eval.csv", 0,
        "Game Turn, Player, Enemy, Operation Name, Value");
    Context::Globals::GetLogging()->SetTypeEnabled(
        0x54e4b54bu, Context::Globals::GetLogging()->IsEnabled(0x54e4b54bu));
}

// Linux XP2 RVA 0x21490a0
void Military::OnCityConquered(GameCore::PlayerTypes previousOwner, const GameCore::City::Instance *) {
    if (previousOwner == m_player->GetID())
        m_turnsCitiesTaken.edit().push_back(Context::Globals::GetGame()->GetCurrentGameTurn());
}

// Linux XP2 RVA 0x2146900
Military::Military()
    : m_syncArchive(*this, AutoVariableString("AI::Military"),
                    AutoVariable::GetSyncManager()),
      m_player(nullptr),
      m_priority(AutoVariableString("m_priority"), m_syncArchive,
                 static_cast<Control::ControlPriority>(2), false),
      m_doneOffTurn(false),
      m_allowedOperationTypes(AutoVariableString("m_allowedOperationTypes"), m_syncArchive),
      m_perWarOperationTypes(AutoVariableString("m_perWarOperationTypes"), m_syncArchive),
      m_currentOperationTypes(AutoVariableString("m_currentOperationTypes"), m_syncArchive),
      m_regionalCombatStrength(AutoVariableString("m_regionalCombatStrength"), m_syncArchive,
                               0, false),
      m_regionalEnemyStrength(AutoVariableString("m_regionalEnemyStrength"), m_syncArchive,
                              0, false),
      m_regionalOtherStrength(AutoVariableString("m_regionalOtherStrength"), m_syncArchive,
                              0, false),
      m_onWarFooting(AutoVariableString("m_onWarFooting"), m_syncArchive, false, false),
      m_turnsCitiesTaken(AutoVariableString("m_turnsCitiesTaken"), m_syncArchive),
      m_regionalMilitaryStrength(AutoVariableString("m_regionalMilitaryStrength"), m_syncArchive),
      m_defaultUnitPreferences(AutoVariableString("m_defaultUnitPreferences"), m_syncArchive),
      m_modifiedUnitPreferences(AutoVariableString("m_modifiedUnitPreferences"), m_syncArchive),
      m_pseudoYieldPreferences(AutoVariableString("m_pseudoYieldPreferences"), m_syncArchive),
      m_scoutUsePreferences(AutoVariableString("m_scoutUsePreferences"), m_syncArchive),
      m_genericUnitPreference(AutoVariableString("m_genericUnitPreference"), m_syncArchive,
                              FixedPoint(0), false),
      m_desiredNumExplorers(AutoVariableString("m_desiredNumExplorers"), m_syncArchive,
                            0, false),
      m_desiredNumNavalExplorers(AutoVariableString("m_desiredNumNavalExplorers"), m_syncArchive,
                                 1, false),
      m_currentExplorers(AutoVariableString("m_currentExplorers"), m_syncArchive, 0, false),
      m_currentNavalExplorers(AutoVariableString("m_currentNavalExplorers"), m_syncArchive,
                              0, false),
      m_levyMilitaryCost(AutoVariableString("m_levyMilitaryCost"), m_syncArchive),
      m_levyMilitaryValue(AutoVariableString("m_levyMilitaryValue"), m_syncArchive),
      m_allowUnitConstruction(AutoVariableString("m_allowUnitConstruction"), m_syncArchive,
                              true, false),
      m_prepareForWarWith(AutoVariableString("m_prepareForWarWith"), m_syncArchive),
      m_playerRivals(AutoVariableString("m_playerRivals"), m_syncArchive),
      m_mostDesiredTech(AutoVariableString("m_mostDesiredTech"), m_syncArchive,
                        static_cast<GameCore::TechTypes>(-1), false) {}

// Linux XP2 RVA 0x2147880
void Military::Uninitialize() {
    m_syncArchive.SetID(UINT32_MAX);
    for (auto& operation : m_activeOperations) operation.Uninitialize();
    m_activeOperations.Clear();
    m_opEvaluators.clear();
    m_allowedOperationTypes.edit().clear();
    m_perWarOperationTypes.edit().clear();
    m_currentOperationTypes.edit().clear();
    if (!m_player) return;
    m_player->GetSignals().OnTurnActivate.Unsubscribe(m_turnActivateSignal);
    m_player->GetSignals().OnStartNewTurn.Unsubscribe(m_startNewTurnSignal);
    m_player->GetSignals().OnOffTurnProcessing.Unsubscribe(m_offturnProcessingSignal);
    Context::Globals::GetGame()->GetSignals().OnPlayerDestroyed.Unsubscribe(m_playerDiedSignal);
    Context::Globals::GetGame()->GetSignals().OnCityConquered.Unsubscribe(m_cityConqueredSignal);
    Context::Globals::GetGame()->GetSignals().OnPlayerConnected.Unsubscribe(m_connectionSignal);
    Context::Globals::GetGame()->GetSignals().OnPlayerDisconnected.Unsubscribe(m_disconnectionSignal);
}

// Linux XP2 RVA 0x2149ac0
void Military::UpgradeUnits() {
    FixedPoint bestGain(0);
    Unit::Instance* bestUpgrade = nullptr;
    const Economic& economicAi = m_player->GetEconomicAI();
    const UnitProduction& efficiencies = m_player->GetGrandStrategicAI().GetUnitProduction();
    GameCore::Player::Units& units = m_player->EditUnits();
    for (auto& unit : units) {
        if (unit.IsDelayedDeath() || !unit.GetLocation().IsValid()) continue;
        const GameCore::UnitTypes eUpgradeUnitType =
            Unit::Upgrade::Manager::Get().GetUpgradeUnitType(&unit);
        if (eUpgradeUnitType == static_cast<GameCore::UnitTypes>(-1)) continue;
        const FixedPoint efficiencyGain = efficiencies.GetUnitEfficiency(eUpgradeUnitType) -
            efficiencies.GetUnitEfficiency(unit.GetType());
        if (!(efficiencyGain > bestGain)) continue;
        if (!Unit::Upgrade::Manager::Get().CanUpgrade(&unit, false, nullptr)) continue;
        if (!economicAi.CanAfford(
                FixedPoint(Unit::Upgrade::Manager::Get().GetUpgradeCost(&unit)),
                Economic::SAVINGS_TYPE::PURCHASE_SAVING,
                                  FixedPoint(0.5f))) continue;
        bestGain = efficiencyGain;
        bestUpgrade = &unit;
    }
    if (bestUpgrade && !m_player->IsHuman())
        m_player->GetEconomicAI().TryUpgradeUnit(bestUpgrade);
}

// Linux XP2 RVA 0x214a100
GameCore::AI::OffTurnProcessingStatus Military::UpdateOffTurn(
    GameCore::AI::ShouldContinueFunction shouldContinue) {
    if (m_doneOffTurn || !m_player->GetGrandStrategicAI().IsDoneOffTurn() || !m_player->GetCultureAI().HasAnalyzedPolicyTree() && !m_player->IsBarbarian()) return OffTurnProcessingStatus::NOT_PROCESSED;
    if (!m_player->IsBarbarian()) {
        AnalyzeForces();
        AnalyzeDefenses();
    }
    EvaluateNewOps();

    m_levyMilitaryValue.edit().assign(64, FixedPoint(0));
    const FixedPointT<8> discountRate = m_player->GetGrandStrategicAI().GetPlayerDiscount();
    const int levyTurns = GameCore::Rules::Economic::Get().AdjustForGameSpeed(
        Context::Globals::GetParameters()->LEVY_MILITARY_TURN_DURATION());
    for (const GameCore::PlayerTypes& minorCivId :
         GameCore::Player::Manager::GetInstance().GetAliveMinorIDs()) {
        m_levyMilitaryCost.edit()[static_cast<std::uint64_t>(minorCivId)] =
            ValueManager::NormalizeYields(
                FixedPoint(m_player->GetInfluence().GetLevyMilitaryCost(minorCivId)),
                static_cast<GameCore::YieldTypes>(2), m_player);
        m_levyMilitaryValue.edit()[static_cast<std::uint64_t>(minorCivId)] = ValueManager::LevyValue(
            *m_player, minorCivId, discountRate, 0, levyTurns);
    }
    m_doneOffTurn = true;
    return shouldContinue();
}

// Linux XP2 RVA 0x2149d00
void Military::DoTurnActivate(GameCore::AI::Control::ControlPriority priority,
                              bool firstActivation) {
    if (!(m_priority == priority) || !firstActivation) return;
    UpdateOps();
    UpgradeUnits();

    const GameCore::Emergency::Manager& emergencyManager =
        GameCore::Emergency::Manager::Get();
    ::Types::Vector<const GameCore::Emergency::Instance*,
                    ::Types::LinearAlloc::Default<1, 0>> myEmergencies;
    emergencyManager.GetPlayersEmergencies(myEmergencies, m_player->GetID());
    for (const GameCore::Emergency::Instance* emergency : myEmergencies) {
        if (!emergency->IsActive() || emergency->GetTarget() == m_player->GetID() ||
            !Definitions::GetEmergencyAllianceDefinitions().At(
                static_cast<unsigned int>(emergency->GetType()))->IsWarOnTarget())
            continue;
        const auto cityTarget = emergency->GetData(GameCore::Emergency::Instance::CITY_ID);
        if (!cityTarget) continue;
        const GameCore::City::Instance* city = GameCore::City::CManager::GetCityAt(*cityTarget);
        if (!city || city->GetOwner() != emergency->GetTarget() ||
            HasActiveOperationAgainst(emergency->GetTarget(), false, city->GetLocation(), 0))
            continue;

        const GameCore::Definition::AiOperationType* operationType =
            Definitions::GetAiOperationTypeDefinitions().Find(
                Utilities::MakeHash("CITY_ASSAULT"));
        if (!operationType) continue;
        StartEmergencyOperation(operationType->GetValue(), "WAR", emergency->GetTarget(),
                                city->GetLocation(), city->GetLocation());
    }

    if (m_player->IsHuman()) return;
    GameCore::Player::Units& units = m_player->EditUnits();
    for (auto& unit : units) {
        if (!unit.IsCombat()) continue;
        if (unit.GetExperience().GetLevel() <= 2) continue;
        if (!(unit.GetExperience().GetVeteranName() ==
              String::Base<String::UTF8>::EmptyString)) continue;

        GameCore::LocalizationString unitName;
        GameCore::Random::RandomNumberDelegate randFcn = fastdelegate::MakeDelegate(
            Context::Globals::GetGame(), &GameCore::Game::Instance::GetRandNum);
        if (GameCore::Game::NameManager::Edit().GenerateUnitName(unit, unitName, randFcn)) {
            unit.EditExperience().SetVeteranName(
                GameCore::Unit::Experience::NameString(unitName.c_str()));
        }
    }
}

// Linux XP2 RVA 0x21489c0
void Military::EvaluateNewOps() {
    m_opEvaluators.clear();
    if (m_currentOperationTypes.get().size() == 0) {
        const unsigned int numOpTypes =
            Definitions::GetAiOperationTypeDefinitions().GetCount();
        m_currentOperationTypes.edit().assign(numOpTypes, 0);
    }

    for (auto& op : m_activeOperations) {
        if (!op.IsActive()) continue;
        op.ClearBackupTarget();
        m_opEvaluators.push_back(
            GameCore::AI::Operation::OperationEvaluator(m_player));
        m_opEvaluators.back().Initialize(op.GetOpDef(), op.GetEnemyPlayer());
        m_opEvaluators.back().SetBackupTargetSearch(op.GetTargetPoint(), op.GetCombatStrength(), &op);
    }

    const auto& alivePlayers = GameCore::Player::Manager::GetInstance().GetAliveIDs();
    for (const GameCore::PlayerTypes player : alivePlayers) {
        if (m_player->GetID() == player) continue;
        if (m_player->IsAtWarWith(player) ||
            m_prepareForWarWith.get()[static_cast<std::uint64_t>(player)] ||
            m_playerRivals.get()[static_cast<std::uint64_t>(player)]) {
            const int startIndex = static_cast<int>(m_opEvaluators.size());
            m_opEvaluators.push_back_copy(
                GameCore::AI::Operation::OperationEvaluator(m_player),
                m_allowedOperations.size());
            for (unsigned int j = 0; j < m_allowedOperations.size(); ++j) {
                if ("WAR" == m_allowedOperations[j].EnemyType)
                    m_opEvaluators[static_cast<unsigned int>(startIndex) + j].Initialize(m_allowedOperations[j], player);
            }
        } else if (m_player->GetDiplomacy().HasAllied(player) ||
                   m_player->GetDiplomacy().IsFightingAnyJointWarWith(player)) {
            const int startIndex = static_cast<int>(m_opEvaluators.size());
            m_opEvaluators.push_back_copy(
                GameCore::AI::Operation::OperationEvaluator(m_player),
                m_allowedOperations.size());
            for (unsigned int j = 0; j < m_allowedOperations.size(); ++j) {
                if ("ALLY" == m_allowedOperations[j].EnemyType)
                    m_opEvaluators[static_cast<unsigned int>(startIndex) + j].Initialize(m_allowedOperations[j], player);
            }
        }
    }

    const int startIndex = static_cast<int>(m_opEvaluators.size());
    m_opEvaluators.push_back_copy(
        GameCore::AI::Operation::OperationEvaluator(m_player),
        m_allowedOperations.size());
    for (unsigned int j = 0; j < m_allowedOperations.size(); ++j) {
        bool applicable = false;
        if (m_allowedOperations[j].ActiveEmergency.GetLength() != 0) {
            const GameCore::Definition::EmergencyAlliance* emergencyDefinition =
                Definitions::GetEmergencyAllianceDefinitions().Find(
                    m_allowedOperations[j].ActiveEmergency.c_str());
            if (emergencyDefinition) {
                const GameCore::EmergencyTypes emergency =
                    static_cast<GameCore::EmergencyTypes>(
                        emergencyDefinition->GetCollectionIndex());
                const ::Types::Vector<const GameCore::Emergency::Instance*,
                                      ::Types::LinearAlloc::Default<1, 0>> emergencies =
                    GameCore::Emergency::Manager::Get().GetPlayersEmergencies(
                        m_player->GetID(), emergency);
                applicable = emergencies.size() != 0;
            }
        } else {
            applicable = m_allowedOperations[j].EnemyType == "NONE";
        }
        if (applicable)
            m_opEvaluators[static_cast<unsigned int>(startIndex) + j].Initialize(
                m_allowedOperations[j], static_cast<GameCore::PlayerTypes>(-1));
    }

    for (unsigned int i = 0; i < m_opEvaluators.size(); ++i)
        Context::Globals::GetGame()->GetGlobalAi().SubmitJob(
            m_opEvaluators[i], "Op Evaluation");
    Context::Globals::GetGame()->GetGlobalAi().RunJobs();
}

// Linux XP2 RVA 0x2149190
void Military::UpdateOps() {
    GameCore::Interfaces::ILogFile1* log =
        Context::Globals::GetLogging()->GetLogFile(0x52137a3fu);
    const int numCurrentWars = m_player->GetDiplomacy().NumMajorCivWars();
    GameCore::Interfaces::ILogFile1* evalLog =
        Context::Globals::GetLogging()->GetLogFile(0x54e4b54bu);
    const int gameTurn = Context::Globals::GetGame()->GetCurrentGameTurn();
    const GameCore::PlayerTypes playerId = m_player->GetID();
    const GameCore::AI::Operation::OperationEvaluator* bestEval = nullptr;

    for (const GameCore::AI::Operation::OperationEvaluator& evaluator : m_opEvaluators) {
        if (!evaluator.IsValid()) continue;
        const int opType = evaluator.GetOp()->OpType;
        GameCore::AI::Operation::Operation* runningOperation =
            m_activeOperations.Find(evaluator.GetRunningOperation());
        if (runningOperation) {
            runningOperation->SetBackupTarget(evaluator);
        } else if (evaluator.GetOp()->SelfStart &&
                   (!bestEval || evaluator.GetOp()->Priority > bestEval->GetOp()->Priority ||
                    (evaluator.GetOp()->Priority == bestEval->GetOp()->Priority &&
                     evaluator.GetOdds() > bestEval->GetOdds())) &&
                   (numCurrentWars == 0 || evaluator.GetEnemy() == static_cast<GameCore::PlayerTypes>(-1) ||
                    m_player->GetDiplomacy().IsAtWarWith(evaluator.GetEnemy()) ||
                    m_playerRivals.get()[static_cast<std::uint64_t>(evaluator.GetEnemy())] ||
                    !GameCore::Player::Manager::GetInstance().GetPlayer(evaluator.GetEnemy()).IsMajor()) &&
                   (opType < 0 || m_currentOperationTypes.get().at(opType) <
                    m_allowedOperationTypes.get().at(opType) + numCurrentWars * m_perWarOperationTypes.get().at(opType))) {
            bestEval = &evaluator;
        }

        if (evalLog && evalLog->IsEnabled()) {
            evalLog->Message("%d, %d, %d, %s, %3.1f", gameTurn, playerId,
                             evaluator.GetEnemy(), evaluator.GetOp()->OpName.c_str(),
                             evaluator.Value().AsFloat());
        }
    }

    if (evalLog && evalLog->IsEnabled()) {
        const GameCore::AI::CivKnowledge::CityKnowledgeList& cityKnowledge =
            m_player->GetTargets().GetKnowledgeBase().GetKnownCities();
        const FixedPointT<8> discountRate = m_player->GetGrandStrategicAI().GetPlayerDiscount();
        for (const GameCore::AI::CityKnowledge& knownCity : cityKnowledge) {
            if (knownCity.GetOwner() == playerId) continue;
            const GameCore::City::Instance* actualCity =
                GameCore::City::CManager::GetCity(knownCity.GetId());
            evalLog->Message("%d, %d, -1, CITY VALUES, %3.1f, %s", gameTurn, playerId,
                             ValueManager::CityCaptureValue(
                                 knownCity.GetId(), discountRate, *m_player, false, true).AsFloat(),
                             actualCity ? actualCity->GetName() : "UNKNOWN CITY");
        }
        for (const GameCore::PlayerTypes& minorCiv :
             GameCore::Player::Manager::GetInstance().GetAliveMinorIDs()) {
            if (!(m_levyMilitaryValue.get().at(static_cast<std::uint64_t>(minorCiv)) > FixedPoint(0)))
                continue;
            evalLog->Message("%d, %d, %d, MINOR CIV LEVY, %3.1f, %3.1f", gameTurn,
                             playerId, minorCiv,
                             m_levyMilitaryCost.get().at(static_cast<std::uint64_t>(minorCiv)).AsFloat(),
                             m_levyMilitaryValue.get().at(static_cast<std::uint64_t>(minorCiv)).AsFloat());
        }
    }

    std::fill(m_currentOperationTypes.edit().begin(), m_currentOperationTypes.edit().end(), 0);
    auto it = m_activeOperations.begin();
    while (it != m_activeOperations.end()) {
        if (!it->IsActive()) {
            const auto id = it->GetControlId();
            ++it;
            m_activeOperations.Remove(id);
        } else {
            ++it;
        }
    }
    for (GameCore::AI::Operation::Operation& operation : m_activeOperations) {
        if (log) {
            log->Message("%d, %d, %s running, TARGET %d:%d",
                         Context::Globals::GetGame()->GetCurrentGameTurn(), m_player->GetID(),
                         operation.GetOpDef().OpName.c_str(),
                         operation.GetTargetPoint().x, operation.GetTargetPoint().y);
        }
        const int opType = operation.GetOpDef().OpType;
        if (opType >= 0)
            ++m_currentOperationTypes.edit()[static_cast<std::uint64_t>(opType)];
        operation.UpdateEnemyInfo();
        operation.UpdateUnits(false, true);
        operation.LogStatus();
    }

    if (!bestEval || m_player->IsHuman()) return;
    GameCore::AI::Operation::Operation* operation = StartMilitaryOperation(
        *bestEval->GetOp(), bestEval->GetEnemy(), bestEval->GetTarget(), bestEval->GetRally());
    if (!operation) return;
    GameCore::AI::BehaviorTree::BehaviorTree* tree =
        m_player->GetBehaviorTreeManager().FindById(operation->GetTreeManagerId());
    if (!tree) return;
    GameModifierAnalysis trigger;
    trigger.Count = bestEval->Value().AsInt();
    tree->AssignTrigger(trigger);
    tree->ChangeOwnerName("Military Op");
}

// Linux XP2 RVA 0x214a360
void Military::AnalyzeForces() {
    using Definitions::GetUnitDefinitions;

    const GameCore::Map::Instance* map = Context::Globals::GetMap();
    const ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0>>& primaryRegions =
        m_player->GetGrandStrategicAI().GetPrimaryRegions();
    const GameCore::AI::Targets& targets = m_player->GetTargets();

    if (m_player->IsMajor()) {
        m_desiredNumExplorers =
            m_scoutUsePreferences.get()[static_cast<int>(DEFAULT_LAND_SCOUTS)].AsInt();
        int underExploredPrimaryRegions = 0;
        bool isAreaUnderexplored = false;
        for (const unsigned int& regionId : primaryRegions) {
            if (targets.GetRegionPercentRevealed(regionId) <= 0.5f)
                ++underExploredPrimaryRegions;
            if (!isAreaUnderexplored) {
                if (map->GetRegions().Get(static_cast<int>(regionId)) &&
                    targets.GetAreaPercentRevealed(
                        map->GetRegions().Get(static_cast<int>(regionId))->GetArea()) <= 0.25f)
                    isAreaUnderexplored = true;
            }
        }
        m_desiredNumExplorers +=
            (m_scoutUsePreferences.get()[static_cast<int>(LAND_SCOUTS_PER_PRIMARY_REGION)] *
             FixedPoint(underExploredPrimaryRegions)).AsInt();
        if (isAreaUnderexplored) ++m_desiredNumExplorers;

        const ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0>>& secondaryRegions =
            m_player->GetGrandStrategicAI().GetSecondaryRegions();
        int underExploredSecondaryRegions = 0;
        for (const unsigned int& regionId : secondaryRegions) {
            if (targets.GetRegionPercentRevealed(regionId) <= 0.5f)
                ++underExploredSecondaryRegions;
        }
        m_desiredNumExplorers +=
            (m_scoutUsePreferences.get()[static_cast<int>(LAND_SCOUTS_PER_SECONDARY_REGION)] *
             FixedPoint(underExploredSecondaryRegions)).AsInt();

        m_desiredNumNavalExplorers =
            m_scoutUsePreferences.get()[static_cast<int>(DEFAULT_NAVAL_SCOUTS)].AsInt();
        int homeArea = m_player->GetCities().GetCapitalCity()
            ? static_cast<int>(m_player->GetCities().GetCapitalCity()->GetPlot()->GetArea()->GetID())
            : -1;
        if (homeArea != -1 && m_player->GetTargets().GetAreaPercentRevealed(homeArea) > 0.5f) {
            m_desiredNumNavalExplorers += m_scoutUsePreferences.get()[
                static_cast<int>(NAVAL_SCOUTS_FOR_WORLD_EXPLORATION)].AsInt();
        }

        const GameCore::Game::Eras& gameEras = GameCore::Game::Eras::Get();
        m_desiredNumExplorers += gameEras.GetPlayerEraScorePerContinentDiscovered(m_player->GetID()) +
            gameEras.GetPlayerEraScorePerNaturalWonderDiscovered(m_player->GetID());
        m_desiredNumNavalExplorers +=
            (gameEras.GetPlayerEraScorePerContinentDiscovered(m_player->GetID()) +
             gameEras.GetPlayerEraScorePerNaturalWonderDiscovered(m_player->GetID())) >> 1;

        AnalyzeExplorers();
        int maxNumExplorers = std::min(
            3, static_cast<int>(m_player->GetUnits().GetCount()) + 1 - m_currentExplorers.get());
        if (m_player->GetCities().GetList().Size() == 0) {
            m_desiredNumExplorers += 2;
            maxNumExplorers = m_desiredNumExplorers.get();
        }
        m_desiredNumExplorers = std::min(m_desiredNumExplorers.get(), maxNumExplorers);
        m_desiredNumNavalExplorers = std::min(m_desiredNumNavalExplorers.get(), maxNumExplorers);
    }

    m_pseudoYieldPreferences.edit()[static_cast<size_t>(PSEUDOYIELD_UNIT_EXPLORER)] =
        m_desiredNumExplorers - 1 - m_currentExplorers.get();
    m_pseudoYieldPreferences.edit()[static_cast<size_t>(PSEUDOYIELD_UNIT_NAVAL_COMBAT)] =
        m_desiredNumNavalExplorers - 1 - m_currentNavalExplorers.get();

    const GameCore::AI::CivKnowledge& knowledge = m_player->GetTargets().GetKnowledgeBase();
    GameCore::AI::CivKnowledge::ArmyInfo playerArmy;
    m_regionalEnemyStrength = m_regionalCombatStrength = m_regionalOtherStrength = 0;

    int numUnitTypes = GetUnitDefinitions().GetCount();
    ::Types::Vector<float, ::Types::LinearAlloc::Default<1, 0>> unitEfficiencies;
    m_mostDesiredTech = static_cast<GameCore::TechTypes>(-1);
    FixedPoint bestEfficiency(0);
    const GameCore::AI::UnitProduction& efficiencies =
        m_player->GetGrandStrategicAI().GetUnitProduction();

    const int OBSOLETE_STRENGTH_DELTA = 20;
    int referenceMilitaryStrength = std::max(m_player->GetStats().GetMaxMeleeStrengthTrained(),
                                             m_player->GetStats().GetMaxRangedStrengthTrained());
    referenceMilitaryStrength = std::max(referenceMilitaryStrength, 1);
    unsigned int desiredMilitaryStrength = referenceMilitaryStrength * m_player->GetCities().GetCount();
    FixedPoint minMilitaryPreference(-0.5f);

    for (GameCore::Player::Instance* const& livingPlayer :
         GameCore::Player::Manager::GetInstance().GetAlive()) {
        if (!livingPlayer->IsAlive()) continue;

        GameCore::PlayerTypes player = livingPlayer->GetID();
        playerArmy.clear();
        unitEfficiencies.clear();
        unitEfficiencies.assign(static_cast<unsigned>(numUnitTypes), 0.0f);
        m_regionalMilitaryStrength.edit()[static_cast<size_t>(player)] = 0;
        for (unsigned int regionId : primaryRegions) {
            const auto* mapRegion = map->GetRegions().Get(static_cast<int>(regionId));
            knowledge.GetFullArmyIn(player, nullptr, mapRegion, playerArmy, 2);
            for (const GameCore::AI::CivKnowledge::ArmyUnitInfo& unitInfo : playerArmy) {
                // XP2 reads the selected combat stat again after the comparison.
                int unitCombatStrength =
                    GetUnitDefinitions().At(static_cast<unsigned>(unitInfo.UnitType))->GetCombat() >
                    GetUnitDefinitions().At(static_cast<unsigned>(unitInfo.UnitType))->GetRangedCombat()
                        ? GetUnitDefinitions().At(static_cast<unsigned>(unitInfo.UnitType))->GetCombat()
                        : GetUnitDefinitions().At(static_cast<unsigned>(unitInfo.UnitType))->GetRangedCombat();
                if (unitCombatStrength + OBSOLETE_STRENGTH_DELTA > referenceMilitaryStrength)
                    m_regionalMilitaryStrength.edit()[static_cast<size_t>(player)] +=
                        unitInfo.Num * unitCombatStrength;
            }
        }

        if (m_player->IsAtWarWith(player) || m_playerRivals.get().at(static_cast<size_t>(player))) {
            if (!livingPlayer->IsBarbarian()) minMilitaryPreference += FixedPoint(0.5f);
            m_regionalEnemyStrength =
                m_regionalEnemyStrength.get() > m_regionalMilitaryStrength.get()[static_cast<size_t>(player)]
                    ? m_regionalEnemyStrength.get()
                    : m_regionalMilitaryStrength.get()[static_cast<size_t>(player)];
        } else if (m_player->GetID() == player) {
            m_regionalCombatStrength = m_regionalMilitaryStrength.get()[static_cast<size_t>(player)];
            for (const GameCore::City::Instance& city : m_player->GetCities().GetList()) {
                GameCore::UnitTypes buildingUnit = city.GetBuildQueue().GetCurrentProductionUnit();
                if (buildingUnit != static_cast<GameCore::UnitTypes>(-1)) {
                    int unitCombatStrength =
                        GetUnitDefinitions().At(static_cast<unsigned>(buildingUnit))->GetCombat() >
                        GetUnitDefinitions().At(static_cast<unsigned>(buildingUnit))->GetRangedCombat()
                            ? GetUnitDefinitions().At(static_cast<unsigned>(buildingUnit))->GetCombat()
                            : GetUnitDefinitions().At(static_cast<unsigned>(buildingUnit))->GetRangedCombat();
                    if (unitCombatStrength + OBSOLETE_STRENGTH_DELTA > referenceMilitaryStrength) {
                        m_regionalCombatStrength +=
                            (GetUnitDefinitions().At(static_cast<unsigned>(buildingUnit))->GetCombat() >
                             GetUnitDefinitions().At(static_cast<unsigned>(buildingUnit))->GetRangedCombat()
                                 ? GetUnitDefinitions().At(static_cast<unsigned>(buildingUnit))->GetCombat()
                                 : GetUnitDefinitions().At(static_cast<unsigned>(buildingUnit))->GetRangedCombat());
                    }
                }
            }
        } else {
            if (m_prepareForWarWith.get()[static_cast<size_t>(player)])
                minMilitaryPreference += FixedPoint(0.25f);
            m_regionalOtherStrength =
                m_regionalOtherStrength.get() > m_regionalMilitaryStrength.get()[static_cast<size_t>(player)]
                    ? m_regionalOtherStrength.get()
                    : m_regionalMilitaryStrength.get()[static_cast<size_t>(player)];
        }
    }

    bool hasCityUnderThreat = false;
    for (const GameCore::City::Instance& city : m_player->GetCities())
        hasCityUnderThreat |= city.GetCityBuildAI().IsUnderThreat();

    const int CITY_LOSS_TURNS = 15;
    m_onWarFooting = false;
    if (m_turnsCitiesTaken.get().size() > 0 && m_player->IsMajor()) {
        int currentGameTurn = Context::Globals::GetGame()->GetCurrentGameTurn();
        int scaledCityLoss = Rules::Economic::Get().AdjustForGameSpeed(CITY_LOSS_TURNS);
        int numCitiesLost = 0;
        int currentScale = scaledCityLoss;
        const int* lastCityLost = m_turnsCitiesTaken.get().end();
        while (lastCityLost != m_turnsCitiesTaken.get().begin()) {
            --lastCityLost;
            if (*lastCityLost + currentScale > currentGameTurn) {
                ++numCitiesLost;
                currentScale += scaledCityLoss;
            }
        }
        const auto& playerDiplo = m_player->GetDiplomacy();
        const int referenceStrength = m_player->GetStats().GetMaxMeleeStrengthTrained();
        int regionalStrengthNeeded = m_regionalCombatStrength.get() -
            referenceStrength * (numCitiesLost * numCitiesLost + 1);
        if (numCitiesLost > 0 && playerDiplo.NumMajorCivWars() > 0) {
            for (GameCore::Player::Instance* const& majorCiv :
                 GameCore::Player::Manager::GetInstance().GetAliveMajors()) {
                if (playerDiplo.IsAtWarWith(majorCiv->GetID()) &&
                    m_regionalMilitaryStrength.get()[static_cast<size_t>(majorCiv->GetID())] >=
                        regionalStrengthNeeded) {
                    m_onWarFooting = true;
                    break;
                }
            }
        }
    }

    m_genericUnitPreference = FixedPoint(0);
    m_pseudoYieldPreferences.edit()[static_cast<size_t>(PSEUDOYIELD_UNIT_COMBAT)] = 0;

    if (m_regionalCombatStrength.get() < m_regionalEnemyStrength.get()) {
        m_pseudoYieldPreferences.edit()[static_cast<size_t>(PSEUDOYIELD_UNIT_COMBAT)] =
            0.05f * (m_regionalEnemyStrength.get() - m_regionalCombatStrength.get());
    } else if (m_regionalCombatStrength.get() < static_cast<int>(desiredMilitaryStrength)) {
        m_pseudoYieldPreferences.edit()[static_cast<size_t>(PSEUDOYIELD_UNIT_COMBAT)] =
            FixedPoint((static_cast<int>(desiredMilitaryStrength) - m_regionalCombatStrength.get()) /
                       referenceMilitaryStrength);
    } else if (m_regionalCombatStrength - 20 > m_regionalEnemyStrength.get()) {
        if (m_regionalCombatStrength + 60 < m_regionalOtherStrength.get()) {
            m_pseudoYieldPreferences.edit()[static_cast<size_t>(PSEUDOYIELD_UNIT_COMBAT)] =
                std::min(2.0f, (m_regionalOtherStrength.get() - m_regionalCombatStrength.get() - 60) * 0.025f);
        } else {
            int baseline = m_regionalCombatStrength.get() > m_regionalOtherStrength - 60
                ? m_regionalCombatStrength.get() : m_regionalOtherStrength - 60;
            m_pseudoYieldPreferences.edit()[static_cast<size_t>(PSEUDOYIELD_UNIT_COMBAT)] =
                std::min(3.0f, (m_regionalEnemyStrength.get() - baseline) * 0.025f);
        }
    }
    if (m_pseudoYieldPreferences.get()[static_cast<size_t>(PSEUDOYIELD_UNIT_COMBAT)] <
        -minMilitaryPreference) {
        m_pseudoYieldPreferences.edit()[static_cast<size_t>(PSEUDOYIELD_UNIT_COMBAT)] = 0;
    } else {
        m_pseudoYieldPreferences.edit()[static_cast<size_t>(PSEUDOYIELD_UNIT_COMBAT)] = std::max(
            m_pseudoYieldPreferences.get()[static_cast<size_t>(PSEUDOYIELD_UNIT_COMBAT)],
            minMilitaryPreference);
    }
    if (!hasCityUnderThreat && !m_onWarFooting.get()) {
        m_pseudoYieldPreferences.edit()[static_cast<size_t>(PSEUDOYIELD_UNIT_COMBAT)] = std::min(
            m_pseudoYieldPreferences.get()[static_cast<size_t>(PSEUDOYIELD_UNIT_COMBAT)], FixedPoint(2));
    }

    int cityDefendersNeeded = 0;
    for (const GameCore::City::Instance& city : m_player->GetCities())
        cityDefendersNeeded += city.GetCityBuildAI().DefendersNeeded();
    const FixedPointT<8> standingArmyValue = ValueManager::NormalizePseudoYields(
        FixedPoint(1), GameCore::PSEUDOYIELD_STANDING_ARMY_VALUE, m_player,
        static_cast<GameCore::PlayerTypes>(-1));
    m_pseudoYieldPreferences.edit()[static_cast<size_t>(PSEUDOYIELD_UNIT_COMBAT)] +=
        standingArmyValue * FixedPoint(cityDefendersNeeded);
    m_pseudoYieldPreferences.edit()[static_cast<size_t>(PSEUDOYIELD_NUCLEAR_WEAPON)] =
        0.5f * m_player->GetDiplomacy().NumMajorCivWars();

    m_mostDesiredTech = static_cast<GameCore::TechTypes>(-1);
    for (const GameCore::AI::UnitEfficiencyInfo& unitEfficiency : efficiencies) {
        if (!unitEfficiency.CanBuild) {
            FixedPoint eff = unitEfficiency.EfficiencyAgainstAllEnemies;
            if (eff > bestEfficiency && !unitEfficiency.IsNaval) {
                const auto& prereqTech = GetUnitDefinitions().At(
                    static_cast<unsigned>(unitEfficiency.UnitType))->GetPrereqTechReference();
                if (prereqTech && m_player->GetTechs().CanResearch(
                        GameCore::TechTypes(prereqTech->GetCollectionIndex()))) {
                    m_mostDesiredTech = GameCore::TechTypes(GetUnitDefinitions().At(
                        static_cast<unsigned>(unitEfficiency.UnitType))->GetPrereqTechReference()->GetCollectionIndex());
                    bestEfficiency = eff;
                }
            }
        }
    }

    GameCore::Interfaces::ILogFile1* log =
        Context::Globals::GetLogging()->GetLogFile(0xad8594ccu);
    if (log && log->IsEnabled()) {
        log->Message("%d, %d, %d, %d, %d, %d:%d, %d:%d, %s, %3.1f",
                     Context::Globals::GetGame()->GetCurrentGameTurn(), m_player->GetID(),
                     m_regionalCombatStrength.get(), m_regionalEnemyStrength.get(),
                     m_regionalOtherStrength.get(), m_currentExplorers.get(),
                     m_currentNavalExplorers.get(), m_desiredNumExplorers.get(),
                     m_desiredNumNavalExplorers.get(),
                     m_mostDesiredTech != static_cast<GameCore::TechTypes>(-1)
                         ? Definitions::GetTechnologyDefinitions().At(
                               static_cast<unsigned>(m_mostDesiredTech.get()))->GetTechnologyType()
                         : "NO_TECH",
                     m_pseudoYieldPreferences.get()[static_cast<size_t>(PSEUDOYIELD_UNIT_COMBAT)].AsFloat());
        if (m_onWarFooting.get())
            log->Message("%d, %d, WAR FOOTING",
                         Context::Globals::GetGame()->GetCurrentGameTurn(), m_player->GetID());
    }
}

} // namespace GameCore::AI

#include "Reconstruction/inc/AutoVariableBodies.hpp"

namespace GameCore::AI {
Military::~Military() = default;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x214d150
void Military::ScriptForceUpdateTargets() {
    m_player->EditTargets().CollectTargets();
}

// Linux XP2 RVA 0x214d100
void Military::AddUnitToScriptedOperation(GameCore::IDType operationId, GameCore::IDType unitId) {
    auto* value = m_activeOperations.Find(operationId);
    auto* value2 = m_player->GetUnits().Find(unitId);
    if (value && value2) value->AssignToTeam(value2, 0);
}

// Linux XP2 RVA 0x214d0e0
void Military::SetScriptedOperationReady(GameCore::IDType operationId) {
    auto* value = m_activeOperations.Find(operationId);
    if (value) value->ForceReadiness();
}

// Linux XP2 RVA 0x214ce70
void Military::SetScriptedTargetAndRally(GameCore::IDType operationId, int targetPlotIndex, int rallyPlotIndex) {
    auto* plot = GameCore::Context::Globals::GetMap()->GetPlot(targetPlotIndex);
    if (plot) {
        plot->GetLocation();
    } else {
        GameCore::PlotCoord plotCoord;
    }
    auto* plot2 = GameCore::Context::Globals::GetMap()->GetPlot(rallyPlotIndex);
    if (plot2) {
        plot2->GetLocation();
    } else {
        GameCore::PlotCoord plotCoord2;
    }
    auto& visibility = m_player->GetVisibility();
    if (visibility.IsRevealed(targetPlotIndex)) {
        if (!visibility.IsRevealed(rallyPlotIndex)) {
            auto& playerVisibility = GameCore::Context::Globals::GetGame()->EditMap().EditPlayerVisibility();
            playerVisibility.ChangeVisibilityCount(m_player->GetID(), targetPlotIndex, 1, static_cast<GameCore::HiddenVisibilityTypes>(-1), false, false, -1, 1, GameCore::Player::ComponentID());
            playerVisibility.ChangeVisibilityCount(m_player->GetID(), rallyPlotIndex, 1, static_cast<GameCore::HiddenVisibilityTypes>(-1), false, false, -1, 1, GameCore::Player::ComponentID());
            m_player->EditTargets().UpdateKnowledgeBase(static_cast<GameCore::AI::Control::ControlPriority>(4));
            playerVisibility.ChangeVisibilityCount(m_player->GetID(), targetPlotIndex, -1, static_cast<GameCore::HiddenVisibilityTypes>(-1), false, false, -1, 1, GameCore::Player::ComponentID());
            playerVisibility.ChangeVisibilityCount(m_player->GetID(), rallyPlotIndex, -1, static_cast<GameCore::HiddenVisibilityTypes>(-1), false, false, -1, 1, GameCore::Player::ComponentID());
        }
    } else {
        auto& playerVisibility2 = GameCore::Context::Globals::GetGame()->EditMap().EditPlayerVisibility();
        playerVisibility2.ChangeVisibilityCount(m_player->GetID(), targetPlotIndex, 1, static_cast<GameCore::HiddenVisibilityTypes>(-1), false, false, -1, 1, GameCore::Player::ComponentID());
        playerVisibility2.ChangeVisibilityCount(m_player->GetID(), rallyPlotIndex, 1, static_cast<GameCore::HiddenVisibilityTypes>(-1), false, false, -1, 1, GameCore::Player::ComponentID());
        m_player->EditTargets().UpdateKnowledgeBase(static_cast<GameCore::AI::Control::ControlPriority>(4));
        playerVisibility2.ChangeVisibilityCount(m_player->GetID(), targetPlotIndex, -1, static_cast<GameCore::HiddenVisibilityTypes>(-1), false, false, -1, 1, GameCore::Player::ComponentID());
        playerVisibility2.ChangeVisibilityCount(m_player->GetID(), rallyPlotIndex, -1, static_cast<GameCore::HiddenVisibilityTypes>(-1), false, false, -1, 1, GameCore::Player::ComponentID());
    }
    auto* value = m_activeOperations.Find(operationId);
    if (value) {
        GameCore::PlotCoord plotCoord3;
        GameCore::PlotCoord plotCoord4;
        value->SetTargetAndRallyPoints(plotCoord3, plotCoord4);
        if (value->GetEnemyPlayer() == static_cast<GameCore::PlayerTypes>(-1)) value->SetEnemyPlayer((plot ? plot->GetOwner() : static_cast<GameCore::PlayerTypes>(-1)));
    }
}

// Linux XP2 RVA 0x214cd10
GameCore::IDType Military::StartScriptedOperation(const char * operationName, GameCore::PlayerTypes enemy) {
    auto* startMilitaryOperation = StartMilitaryOperation(GameCore::Utilities::MakeHash(operationName), GameCore::PlotCoord(), true);
    if (!startMilitaryOperation) {
        EvaluateNewOps();
        GameCore::Context::Globals::GetGame()->GetGlobalAi().WaitForJobs();
        auto* startMilitaryOperation2 = StartMilitaryOperation(GameCore::Utilities::MakeHash(operationName), GameCore::PlotCoord(), true);
        if (startMilitaryOperation2) {
            startMilitaryOperation2->ForceReadiness();
            auto& behaviorTreeManager = m_player->GetBehaviorTreeManager();
            auto* byId = behaviorTreeManager.FindById(static_cast<unsigned int>(startMilitaryOperation2->GetTreeManagerId()));
            if (byId) {
                GameCore::AI::GameModifierAnalysis gameModifierAnalysis;
                gameModifierAnalysis.Count = 1000;
                byId->AssignTrigger(gameModifierAnalysis);
                byId->ChangeOwnerName(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>("Scripted Op"));
            }
            return startMilitaryOperation2->GetControlId();
        }
        return static_cast<GameCore::IDType>(-1);
    }
    startMilitaryOperation->ForceReadiness();
    auto& behaviorTreeManager2 = m_player->GetBehaviorTreeManager();
    auto* byId2 = behaviorTreeManager2.FindById(static_cast<unsigned int>(startMilitaryOperation->GetTreeManagerId()));
    if (byId2) {
        GameCore::AI::GameModifierAnalysis gameModifierAnalysis2;
        gameModifierAnalysis2.Count = 1000;
        byId2->AssignTrigger(gameModifierAnalysis2);
        byId2->ChangeOwnerName(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>("Scripted Op"));
    }
    return startMilitaryOperation->GetControlId();
}

// Linux XP2 RVA 0x214c970
GameCore::IDType Military::StartScriptedOperationWithTargetAndRally(const char * operationName, GameCore::PlayerTypes enemy, int targetPlotIndex, int rallyPlotIndex) {
    auto* plot = GameCore::Context::Globals::GetMap()->GetPlot(targetPlotIndex);
    if (plot) {
        plot->GetLocation();
    } else {
        GameCore::PlotCoord plotCoord;
    }
    auto* plot2 = GameCore::Context::Globals::GetMap()->GetPlot(rallyPlotIndex);
    if (plot2) {
        plot2->GetLocation();
    } else {
        GameCore::PlotCoord plotCoord2;
    }
    auto& visibility = m_player->GetVisibility();
    if (visibility.IsRevealed(targetPlotIndex)) {
        if (!visibility.IsRevealed(rallyPlotIndex)) {
            auto& playerVisibility = GameCore::Context::Globals::GetGame()->EditMap().EditPlayerVisibility();
            playerVisibility.ChangeVisibilityCount(m_player->GetID(), targetPlotIndex, 1, static_cast<GameCore::HiddenVisibilityTypes>(-1), false, false, -1, 1, GameCore::Player::ComponentID());
            playerVisibility.ChangeVisibilityCount(m_player->GetID(), rallyPlotIndex, 1, static_cast<GameCore::HiddenVisibilityTypes>(-1), false, false, -1, 1, GameCore::Player::ComponentID());
            m_player->EditTargets().UpdateKnowledgeBase(static_cast<GameCore::AI::Control::ControlPriority>(4));
            playerVisibility.ChangeVisibilityCount(m_player->GetID(), targetPlotIndex, -1, static_cast<GameCore::HiddenVisibilityTypes>(-1), false, false, -1, 1, GameCore::Player::ComponentID());
            playerVisibility.ChangeVisibilityCount(m_player->GetID(), rallyPlotIndex, -1, static_cast<GameCore::HiddenVisibilityTypes>(-1), false, false, -1, 1, GameCore::Player::ComponentID());
        }
    } else {
        auto& playerVisibility2 = GameCore::Context::Globals::GetGame()->EditMap().EditPlayerVisibility();
        playerVisibility2.ChangeVisibilityCount(m_player->GetID(), targetPlotIndex, 1, static_cast<GameCore::HiddenVisibilityTypes>(-1), false, false, -1, 1, GameCore::Player::ComponentID());
        playerVisibility2.ChangeVisibilityCount(m_player->GetID(), rallyPlotIndex, 1, static_cast<GameCore::HiddenVisibilityTypes>(-1), false, false, -1, 1, GameCore::Player::ComponentID());
        m_player->EditTargets().UpdateKnowledgeBase(static_cast<GameCore::AI::Control::ControlPriority>(4));
        playerVisibility2.ChangeVisibilityCount(m_player->GetID(), targetPlotIndex, -1, static_cast<GameCore::HiddenVisibilityTypes>(-1), false, false, -1, 1, GameCore::Player::ComponentID());
        playerVisibility2.ChangeVisibilityCount(m_player->GetID(), rallyPlotIndex, -1, static_cast<GameCore::HiddenVisibilityTypes>(-1), false, false, -1, 1, GameCore::Player::ComponentID());
    }
    const auto makeHash = GameCore::Utilities::MakeHash(operationName);
    GameCore::PlotCoord plotCoord3;
    auto* startMilitaryOperation = StartMilitaryOperation(makeHash, plotCoord3, true);
    if (!startMilitaryOperation) {
        EvaluateNewOps();
        GameCore::Context::Globals::GetGame()->GetGlobalAi().WaitForJobs();
        auto* startMilitaryOperation2 = StartMilitaryOperation(GameCore::Utilities::MakeHash(operationName), plotCoord3, true);
        if (startMilitaryOperation2) {
            GameCore::PlotCoord plotCoord4;
            startMilitaryOperation2->SetTargetAndRallyPoints(plotCoord3, plotCoord4);
            if (startMilitaryOperation2->GetEnemyPlayer() == static_cast<GameCore::PlayerTypes>(-1)) startMilitaryOperation2->SetEnemyPlayer((plot ? plot->GetOwner() : static_cast<GameCore::PlayerTypes>(-1)));
            startMilitaryOperation2->ForceReadiness();
            auto& behaviorTreeManager = m_player->GetBehaviorTreeManager();
            auto* byId = behaviorTreeManager.FindById(static_cast<unsigned int>(startMilitaryOperation2->GetTreeManagerId()));
            if (byId) {
                GameCore::AI::GameModifierAnalysis gameModifierAnalysis;
                gameModifierAnalysis.Count = 1000;
                byId->AssignTrigger(gameModifierAnalysis);
                byId->ChangeOwnerName(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>("Scripted Op"));
            }
            return startMilitaryOperation2->GetControlId();
        }
        return static_cast<GameCore::IDType>(-1);
    }
    GameCore::PlotCoord plotCoord5;
    startMilitaryOperation->SetTargetAndRallyPoints(plotCoord3, plotCoord5);
    if (startMilitaryOperation->GetEnemyPlayer() == static_cast<GameCore::PlayerTypes>(-1)) startMilitaryOperation->SetEnemyPlayer((plot ? plot->GetOwner() : static_cast<GameCore::PlayerTypes>(-1)));
    startMilitaryOperation->ForceReadiness();
    auto& behaviorTreeManager2 = m_player->GetBehaviorTreeManager();
    auto* byId2 = behaviorTreeManager2.FindById(static_cast<unsigned int>(startMilitaryOperation->GetTreeManagerId()));
    if (byId2) {
        GameCore::AI::GameModifierAnalysis gameModifierAnalysis2;
        gameModifierAnalysis2.Count = 1000;
        byId2->AssignTrigger(gameModifierAnalysis2);
        byId2->ChangeOwnerName(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>("Scripted Op"));
    }
    return startMilitaryOperation->GetControlId();
}

} // namespace GameCore::AI

#include <utility>

namespace GameCore::AI {

// Linux XP2 RVA 0x214fe20
MilitaryDefense::Assignment::Assignment() : AssignedUnit(UINT32_MAX) {}

} // namespace GameCore::AI

namespace GameCore::AI {

// Linux XP2 RVA 0x21466c0
void MilitaryDefense::Execute(const uint threadId) {
    m_currentNumUnits = 0;

    if (m_type == DefenseType::CITY) {
        const GameCore::City::Instance * city = m_player->GetCities().Find(m_subject);
        if (city == nullptr) {
            return;
        }

        if (m_assignments.size() != m_desiredNumUnits) {
            m_assignments.resize(m_desiredNumUnits);
        }

        for (Assignment & assignment : m_assignments) {
            if (!assignment.Location.IsValid()) {
                assignment.Location = city->GetLocation();
            }

            if (assignment.AssignedUnit != UINT32_MAX) {
                const GameCore::Unit::Instance * unit =
                    m_player->GetUnits().Find(assignment.AssignedUnit);
                if (unit != nullptr) {
                    ++m_currentNumUnits;
                    Context::Globals::GetMap()->GetPlotDistance(unit->GetLocation(), city->GetLocation());
                } else {
                    assignment.Location = city->GetLocation();
                }
            }
        }
        return;
    }

    if (m_type != DefenseType::CHOKE) {
        return;
    }

    bool unitsInPosition = true;
    for (Assignment & assignment : m_assignments) {
        const GameCore::Unit::Instance * unit =
            m_player->GetUnits().Find(assignment.AssignedUnit);
        if (unit == nullptr) {
            return;
        }

        unitsInPosition = !(unit->GetLocation() != assignment.Location);
        if (!unitsInPosition) {
            ++m_currentNumUnits;
            return;
        }
    }

    const GameCore::Map::Instance *const map = Context::Globals::GetMap();
    const GameCore::Map::Player::Visibility::Instance & visibility =
        Context::Globals::GetPlayerVisibility(m_player->GetID());
    for (int i = 0; i < map->GetPlotCount(); ++i) {
        const GameCore::Map::Plot::Instance * plot = map->GetPlotUnchecked(i);
        if (plot->GetRegion() == nullptr) {
            continue;
        }
        if (plot->GetRegion()->GetID() != m_subject) {
            continue;
        }
        if (visibility.IsVisible(i)) {
            continue;
        }

        ++m_desiredNumUnits;
        Assignment & assignment = m_assignments.emplace_back();
        assignment.Location = plot->GetLocation();
        return;
    }
}

// Linux XP2 RVA 0x2148990
bool Military::NeedsMoreMilitary() const {
    if (!m_player) return false;
    const int own = m_regionalCombatStrength.get();
    return own + 20 < m_regionalEnemyStrength.get() || own + 60 < m_regionalOtherStrength.get();
}

} // namespace GameCore::AI
