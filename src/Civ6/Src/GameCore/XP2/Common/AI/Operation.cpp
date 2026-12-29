#include "Civ6/Src/GameCore/Core/Common/Map_Utility.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.parts/Hexspace_Functions.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/BehaviorTreePriority.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "Reconstruction/src/String/Base.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/Buffer.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_Array.parts/StaticArray.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/TeamRequirement.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/OldPromiseData_Do_Not_Use.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/PromiseData.auto.inl"
#include "Reconstruction/auto/Serialization/Functions.inl"
#include "Reconstruction/auto/Serialization/IStream.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"
#include "Reconstruction/src/GameCore/InvalidID.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/TeamDefinition.auto.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/Enum.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorSize.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/OperationTeam.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/OperationTeamMovement.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/OperationTeamIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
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
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/OperationTeam.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.auto.inl"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BoostSupport.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Homeland.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/OperationEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.parts/BehaviorTree.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.parts/Blackboard.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CivKnowledge.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CivArmyKnowledge.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.parts/CollectionIndexData.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/OperationTargetPoint.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/Operation.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/OperationEnemyPlayer.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/TradeKnowledge.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Configuration.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EditGame.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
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
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/ArmyKnowledge.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.parts/BehaviorTree.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.h"
#include "CivTech/Libs/Serialization/Common/StreamOperators/Stream_TypesContainers.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CityTradeInfo.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CivKnowledge.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/Operation.auto.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/OperationsListReader.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_InheritedList.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TargetType.parts/TargetType.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GarrisonParameters.inl"
#include "Reconstruction/inc/c6elems.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Reconstruction/src/FAutoVariableArithmetic.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/AliveIDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/FreeCities_Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/UrbanDefenses.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/BarbarianKnowledge.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate1.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CityKnowledge.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CityKnowledgeOwner.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Reconstruction/src/ASL/StdLib/Sort.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "Reconstruction/inc/FAutoVariableBase.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.h"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IDList.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TargetType.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAiType.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Player_Shared.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/FreeCities_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/FreeCities_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/WallAttack.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiScoutUse.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/ActionEvalVector.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BoostSupport.parts/BoostSupport.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.parts/CityPlotEvaluation.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/CivicAnalysis.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/GrandStrategic.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Homeland.parts/HomelandUnit.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Utilities_ListManagement.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.parts/Military.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitPlanning_Manager.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.parts/RegionEvaluator.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.parts/Research.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/ResolutionBestOption.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/StateVector.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Tactical.parts/TacticalUnit.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/City_Power.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/ReligionCombatBonus.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.parts/Resources.inl"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.parts/Member.inl"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.parts/MemberDamage.inl"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.parts/ResultsFinalDamage.inl"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.parts/AttackType.inl"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.parts/ResultsDamage.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/GameValues.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/PlayerAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/MapAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.parts/PlayerID.inl"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.parts/Discussion.inl"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.parts/Policy.inl"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress_Resolutions.parts/Resolution.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Boost.parts/Boost.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/CivicCosts.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/Civic.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/CivicReferences.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.parts/DiplomaticAction.inl"
#include "Reconstruction/src/GameCore/Definition/GrievanceEra.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.parts/EraReferences.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.parts/Era.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GoodyHut.parts/GoodyHut.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClass.parts/HeroClass.inl"
#include "Reconstruction/src/GameCore/Definition/TechGoalPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/Resource.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/ResourceDistrictValue.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.parts/InstanceState.inl"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.parts/Instance.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributesWonder.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributesAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributesWorking.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributes.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/ContinentAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/GeographyAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/FeatureAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/LandmassAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/RiverAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/ImprovementOwner.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/TerrainAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/UnitCount.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/RouteType.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.parts/InstanceDistrictValue.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Sparse_Plot_Vector.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_StartRegion.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.parts/CoastalLowlandDataHandler.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.parts/UnitContainer.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/CollectorDefault.inl"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_BaseMessage.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.parts/OneOffID.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.parts/ScratchPointers.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.parts/Coordinates.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_NodeVector.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/CitiesOwner.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Congress.parts/Congress.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/Culture.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/DiplomacyPlayerAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/Diplomacy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/GrievanceDecay.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/Districts.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/IncursionData.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerTeams.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerLocalPlayer.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerMinorIDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/OffMapSpy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.parts/ResourceSource.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.parts/ResourceSourceSummary.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.parts/ResourcesAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.parts/Treasury.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.parts/TreasuryUnitMaintenance.inl"
#include "Civ6/Src/GameCore/Shared/Base/Quests_Manager.parts/ManagerAccess.inl"
#include "Civ6/Src/GameCore/Shared/Base/Quests_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/Shared/Random.inl"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Player.parts/PlayerNotifications.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Modifiers.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/EnvironmentalResistance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/ConductRaid.inl"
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
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ChangedObjectEntry.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ValueChangeHandler.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ValueChangedEntry.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Modifiers_DynamicModifier.parts/DynamicModifierArchive.inl"
#include "CivTech/Libs/Math/Common/Math_Hex.parts/HEXVecConstructors.inl"
#include "CivTech/Libs/Math/Common/Math_Hex.parts/HEXVec_i.inl"
#include "Reconstruction/src/MSVC2012.inl"
#include "CivTech/Libs/FileSystem/Common/Path_Buffer.inl"
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.inl"
#include "CivTech/Libs/Platform/Common/Platform_Atomics.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValueLoad.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValueShrinkToFit.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate3.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate4.inl"
#include "CivTech/Libs/String/Common/String_Palette.inl"
#include "CivTech/Libs/Types/Types_BlockAllocator.parts/BlockAllocator.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/ConstHashTableForwardIterator.inl"
#include "CivTech/Libs/Types/Types_List.inl"
#include "CivTech/Libs/Types/Types_BitField.parts/DynamicBitField.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashTable.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashTableForwardIterator.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/ActionEvalVector.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/AiTarget.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/BarbarianKnowledge.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.parts/DataEntry.auto.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/AI/EspionageManager.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/ExplorationInfo.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAi.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/GrandStrategic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/GreatWorkCollectionAnalysis.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Homeland.parts/HomelandUnit.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/InfluenceMap.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/MayhemTracker.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.parts/Military.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.parts/MilitaryDefense.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Moves.parts/Move.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/OperationEvaluator.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitProduction.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Combat_Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.parts/Member.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.parts/Results.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Map.inl"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.parts/Policy.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Boost.parts/Boost.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/Civic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.parts/DiplomaticAction.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.parts/Era.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GoodyHut.parts/GoodyHut.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government.parts/Government.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClass.parts/HeroClass.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/Resource.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ScoringLineItem.parts/ScoringLineItem.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TurnPhase.parts/TurnPhase.auto.inl"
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
#include "CivTech/Libs/Types/Types_FastDelegate.parts/MakeDelegate.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Gossip_Occurrence.parts/Occurrence.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GossipManager.parts/RegistrationEntry.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GossipManager.parts/TurnVisibility.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.parts/GreatWork.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_NationalParks.parts/ParkData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/ReligionData.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP1/Game_SecretSocietyManager.parts/SecretSociety.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP1/Game_SecretSocietyManager.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Game_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotionCondition.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_SecretSociety.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributes.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.inl"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Region_Builder.parts/ContinentMarking.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/MapAnalysis.parts/RegionCell.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.parts/IRiverDataModel.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedRiver.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.h"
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
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/DistrictID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictUnlockCivic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictUnlockTech.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/Districts.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/Espionage.auto.inl"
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
#include "Reconstruction/auto/Platform/Job.inl"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.parts/UnitContainer.auto.inl"
#include <algorithm>
#include <cstring>
#include "Reconstruction/src/AutoVariable/ToString.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/Instance.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorEraseRange.inl"
#include "CivTech/Libs/Math/Common/Math_Hex.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/InfluenceMap.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitPlanning_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/CityCommands/City_Commands_RangeAttack.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAiInfo.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_HeroesManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Reconstruction/inc/GameCore/Rules/Units/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Units.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Combat.h"
#include "Reconstruction/inc/GameCore/Rules/Combat/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_HarvestResource.h"
#include "CivTech/Libs/Math/Common/Math_Hex.parts/HEXVec.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_XP2.parts/District_XP2Value.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.parts/Functions.inl"
#include "CivTech/Libs/Math/Common/Math_HexGrid.parts/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_XP2.parts/District_XP2.auto.inl"
#include "Reconstruction/auto/GameCore/Map/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/MapAnalysis.parts/MapAnalysis.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Combat.inl"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Units_Shared.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitReplace.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Location0.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_CombatProposals.parts/CombatProposals.auto.inl"
#include "CivTech/Libs/Math/Common/Math_Hex.parts/HEXVec.auto.inl"
#include "Reconstruction/auto/Hex/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.parts/Coordinates.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Repository.h"
#include "Reconstruction/auto/Math/Functions.inl"

namespace Serialization {

// Linux XP2 RVA 0x215bca0
IStream& operator>>(IStream& stream, GameCore::AI::Operation::TeamRequirement& value) {
    unsigned int version;
    stream >> version;
    stream >> value.UnitTagHash;
    ReadVersioned(stream, value.UnitRequirementHash, version, 2, -1);
    stream >> value.MinUnits;
    stream >> value.MaxUnits;
    stream >> value.MinPercentage;
    stream >> value.MaxPercentage;
    stream >> value.ReconsiderUntilReady;
    return stream;
}

// Linux XP2 RVA 0x215bd40
OStream& operator<<(OStream& stream, const GameCore::AI::Operation::TeamDefinition& value) {
    const unsigned int version = 2;
    stream << version;
    stream << value.MinUnits;
    stream << value.MaxUnits;
    stream << value.StrengthAdvantage;
    stream << value.OngoingStrengthAdvantage;
    stream << value.SafeRallyPoint;
    stream << value.ConditionHash;
    stream << value.Requirements;
    return stream;
}

// Linux XP2 RVA 0x215bdc0
IStream& operator>>(IStream& stream, GameCore::AI::Operation::TeamDefinition& value) {
    unsigned int version;
    stream >> version;
    stream >> value.MinUnits;
    stream >> value.MaxUnits;
    stream >> value.StrengthAdvantage;
    stream >> value.OngoingStrengthAdvantage;
    stream >> value.SafeRallyPoint;
    ReadVersioned(stream, value.ConditionHash, version, 2, GameCore::INVALID_ID);
    stream >> value.Requirements;
    return stream;
}

// Linux XP2 RVA 0x215be50
OStream& operator<<(OStream& stream, const GameCore::AI::Operation::OperationDef& value) {
    const unsigned int version = 7;
    stream << version;
    stream << value.OpName;
    stream << value.NameHash;
    EnumToStream(stream, value.TargetType);
    stream << value.TargetParameter;
    stream << value.UpdateTeamPoints;
    stream << value.OpType;
    stream << value.BehaviorTreeName;
    EnumToStream(stream, value.Priority);
    stream << value.Teams;
    stream << value.MaxDistInRegion;
    stream << value.MaxDistInArea;
    stream << value.MaxDistInWorld;
    stream << value.MaxTargetStrength;
    stream << value.MaxTargetDefense;
    stream << value.MinOddsOfSuccess;
    stream << value.SelfStart;
    stream << value.MustBeAtWar;
    stream << value.MustHaveNukes;
    stream << value.MustHaveMinUnits;
    stream << value.EnemyType;
    stream << value.TargetLuaScript;
    stream << value.ActiveEmergency;
    return stream;
}

// Linux XP2 RVA 0x215bf90
IStream& operator>>(IStream& stream, GameCore::AI::Operation::OperationDef& value) {
    unsigned int version;
    stream >> version;
    stream >> value.OpName;
    stream >> value.NameHash;
    EnumFromStream(stream, value.TargetType);
    stream >> value.TargetParameter;
    ReadVersioned(stream, value.UpdateTeamPoints, version, 2, true);
    stream >> value.OpType;
    stream >> value.BehaviorTreeName;
    EnumFromStream(stream, value.Priority);
    stream >> value.Teams;
    stream >> value.MaxDistInRegion;
    stream >> value.MaxDistInArea;
    stream >> value.MaxDistInWorld;
    stream >> value.MaxTargetStrength;
    stream >> value.MaxTargetDefense;
    stream >> value.MinOddsOfSuccess;
    stream >> value.SelfStart;
    ReadVersioned(stream, value.MustBeAtWar, version, 3, false);
    ReadVersioned(stream, value.MustHaveNukes, version, 3, false);
    ReadVersioned(stream, value.MustHaveMinUnits, version, 5, -1);
    ReadVersioned(stream, value.EnemyType, version, 4, "NONE");
    ReadVersioned(stream, value.TargetLuaScript, version, 6, "");
    ReadVersioned(stream, value.ActiveEmergency, version, 7, "");
    return stream;
}

// Linux XP2 RVA 0x215c180
OStream& operator<<(OStream& stream, const GameCore::AI::Operation::OperationTarget& value) {
    const unsigned int version = 1;
    stream << version;
    stream << value.Enemy;
    EnumToStream(stream, value.TargetType);
    stream << value.Location;
    stream << value.Rally;
    stream << value.TargetId;
    return stream;
}

// Linux XP2 RVA 0x215c1f0
IStream& operator>>(IStream& stream, GameCore::AI::Operation::OperationTarget& value) {
    unsigned int version;
    stream >> version;
    stream >> value.Enemy;
    EnumFromStream(stream, value.TargetType);
    stream >> value.Location;
    stream >> value.Rally;
    stream >> value.TargetId;
    return stream;
}

// Linux XP2 RVA 0x215c250
OStream& operator<<(OStream& stream, const GameCore::AI::Operation::OperationTeam& value) {
    const unsigned int version = 3;
    stream << version;
    stream << value.m_isAtMinimums;
    stream << value.m_isReady;
    stream << value.m_isFullStrength;
    WriteIndexToHash(stream, static_cast<unsigned int>(value.m_neededUnit),
                     GameCore::Definitions::GetUnitDefinitions());
    stream << value.m_teamMembers;
    stream << value.m_newTeamMembers;
    stream << value.m_memberStorage;
    stream << value.m_memberStorageLocation;
    stream << value.m_endangeredMembers;
    stream << value.m_hasEnemiesNear;
    WriteArray(stream, value.m_opPositions, 6);
    stream << value.m_localEnemyStrength;
    stream << value.m_localTeamStrength;
    return stream;
}

// Linux XP2 RVA 0x215c340
IStream& operator>>(IStream& stream, GameCore::AI::Operation::OperationTeam& value) {
    unsigned int version;
    stream >> version;
    stream >> value.m_isAtMinimums;
    stream >> value.m_isReady;
    ReadVersioned(stream, value.m_isFullStrength, version, 3, false);
    value.m_neededUnit = static_cast<GameCore::UnitTypes>(
        ReadHashToIndex(stream, GameCore::Definitions::GetUnitDefinitions()));
    stream >> value.m_teamMembers;
    stream >> value.m_newTeamMembers;
    stream >> value.m_memberStorage;
    ReadVersioned(stream, value.m_memberStorageLocation, version, 2,
                  decltype(value.m_memberStorageLocation)(value.m_memberStorage.size()));
    stream >> value.m_endangeredMembers;
    stream >> value.m_hasEnemiesNear;
    ReadArray(stream, value.m_opPositions, 6);
    stream >> value.m_localEnemyStrength;
    stream >> value.m_localTeamStrength;
    return stream;
}

// Linux XP2 RVA 0x215c490
OStream& operator<<(OStream& stream, const GameCore::AI::Operation::Operation& value) {
    const unsigned int version = 6;
    stream << version;
    const int player = value.m_player ? static_cast<int>(value.m_player->GetID()) : -1;
    stream << player;
    stream << value.m_opDefinition;
    stream << value.m_teams;
    stream << value.m_target;
    stream << value.m_rallyPoint;
    stream << value.m_blockedTurns;
    stream << value.m_treeControlId;
    stream << value.m_treeManagerId;
    stream << value.m_backupTarget;
    stream << value.m_forceTargetSwitch;
    stream << value.m_opStrength;
    stream << value.m_targetStrength;
    stream << value.m_currentCombatStrength;
    stream << value.m_forceReady;
    stream << value.m_warReady;
    stream << value.m_isEmergency;
    stream << value.m_controlId;
    return stream;
}

// Linux XP2 RVA 0x215c5d0
IStream& operator>>(IStream& stream, GameCore::AI::Operation::Operation& value) {
    unsigned int version;
    stream >> version;
    int playerId;
    stream >> playerId;
    stream >> value.m_opDefinition;
    stream >> value.m_teams;
    stream >> value.m_target;
    stream >> value.m_rallyPoint;
    ReadVersioned(stream, value.m_blockedTurns, version, 4, 0);
    stream >> value.m_treeControlId;
    stream >> value.m_treeManagerId;
    stream >> value.m_backupTarget;
    stream >> value.m_forceTargetSwitch;
    stream >> value.m_opStrength;
    stream >> value.m_targetStrength;
    stream >> value.m_currentCombatStrength;
    ReadVersioned(stream, value.m_forceReady, version, 5, false);
    ReadVersioned(stream, value.m_warReady, version, 2, false);
    ReadVersioned(stream, value.m_isEmergency, version, 6, false);
    ReadVersioned(stream, value.m_controlId, version, 3, GameCore::INVALID_ID);
    value.m_player = playerId >= 0
        ? &GameCore::Context::Globals::GetPlayer(static_cast<GameCore::PlayerTypes>(playerId)) : nullptr;
    if (value.m_player) {
        for (unsigned int i = 0; i < value.m_teams.get().size(); ++i) {
            value.m_teams.edit()[i].Initialize(value.m_player, value.m_opDefinition.get().Teams[i]);
        }
    }
    if (value.m_treeManagerId != GameCore::INVALID_ID && value.m_player) {
        auto* behaviorTree = value.m_player->GetBehaviorTreeManager().FindById(value.m_treeManagerId.get());
        if (behaviorTree) {
            behaviorTree->AssignOperation(&value);
        }
    }
    value.InitArchive();
    return stream;
}

} // namespace Serialization

namespace GameCore::AI::Operation {

// Linux XP2 RVA 0x215cec0
OperationDef::OperationDef()
    : OpName(nullptr), NameHash(0), OpType(-1), TargetType(static_cast<decltype(TargetType)>(-1)), TargetParameter(0), UpdateTeamPoints(true),
      BehaviorTreeName(nullptr), Priority(static_cast<decltype(Priority)>(3)), MaxDistInRegion(0), MaxDistInArea(0), MaxDistInWorld(0),
      MaxTargetStrength(0), MaxTargetDefense(0), MinOddsOfSuccess(0), SelfStart(false) {}

// Linux XP2 RVA 0x215cf90
OperationDef::OperationDef(const char * opName, int nameHash, GameCore::AI::AiTargetType targetType, const char * treeName)
    : OpName(opName), NameHash(nameHash), OpType(-1), TargetType(targetType),
      TargetParameter(0), UpdateTeamPoints(true), BehaviorTreeName(treeName),
      Priority(static_cast<decltype(Priority)>(3)), MaxDistInRegion(0), MaxDistInArea(0), MaxDistInWorld(0),
      MaxTargetStrength(0), MaxTargetDefense(0), MinOddsOfSuccess(0), SelfStart(false) {}

// Linux XP2 RVA 0x215d080
OperationDef::OperationDef(const GameCore::AI::Operation::OperationDef & rhs)
    : OpName(rhs.OpName), NameHash(rhs.NameHash), OpType(rhs.OpType), TargetType(rhs.TargetType),
      TargetParameter(rhs.TargetParameter), UpdateTeamPoints(rhs.UpdateTeamPoints),
      BehaviorTreeName(rhs.BehaviorTreeName), Priority(rhs.Priority), Teams(rhs.Teams),
      MaxDistInRegion(rhs.MaxDistInRegion), MaxDistInArea(rhs.MaxDistInArea),
      MaxDistInWorld(rhs.MaxDistInWorld), MaxTargetStrength(rhs.MaxTargetStrength),
      MaxTargetDefense(rhs.MaxTargetDefense), MinOddsOfSuccess(rhs.MinOddsOfSuccess), SelfStart(rhs.SelfStart) {}

} // namespace GameCore::AI::Operation

// Linux XP2 RVA 0x215cb70
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::Operation::OperationDef & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

namespace GameCore::AI::Operation {

// Linux XP2 RVA 0x215d1a0
int Operation::InitializeDefinitionList(const char * listName, OperationDefList & list) {
    list.clear();
    const int count = Utilities::LoadSortedList<OperationDefList, OperationsListReader>(list, listName);
    FillInList(list);
    return count;
}

// Linux XP2 RVA 0x215d580
int Operation::ModifyDefinitionList(const char * listName, OperationDefList & list) {
    const int count = Utilities::ModifySortedList<OperationDefList, OperationsListReader>(list, listName);
    FillInList(list);
    return count;
}

} // namespace GameCore::AI::Operation

template GameCore::AI::Operation::OperationTeam *
::Types::Vector<GameCore::AI::Operation::OperationTeam, ::Types::LinearAlloc::Default<1, 0>>::begin();

namespace GameCore::AI {
extern AiTargetType TARGET_MY_CITY;
extern AiTargetType TARGET_NAVAL_SUPERIORITY;
extern AiTargetType TARGET_ENEMY_COMBAT_DISTRICT;
extern AiTargetType TARGET_ENEMY_PASSIVE_DISTRICT;
extern AiTargetType TARGET_BARBARIAN_CAMP;
extern AiTargetType TARGET_SETTLE_LOCATION;
extern AiTargetType TARGET_ALLY_SUPPORT;
extern AiTargetType TARGET_SCRIPT_SUPPLIED;
extern AiTargetType TARGET_DISASTER_CAPABLE;
}

namespace GameCore::AI::Operation {

// Linux XP2 RVA 0x2162060
Operation::~Operation() {
    Uninitialize();
}

// Linux XP2 RVA 0x2162240
void Operation::Uninitialize() {
    m_teams.edit().clear();
    m_knownEnemies.clear();
    m_knownEnemyDistricts.clear();

    if (m_treeManagerId != GameCore::INVALID_ID) {
        m_player->GetBehaviorTreeManager().RemoveTree(m_treeManagerId.get());
        m_treeManagerId = GameCore::INVALID_ID;
        m_treeControlId = GameCore::INVALID_ID;

        auto * log = Context::Globals::GetLogging()->GetLogFile(AI_OPERATION_LOGGING);
        if (!log || Context::Globals::GetGame()->IsUninitializing()) return;

        log->Message("%d, %d, %s, %s",
                     Context::Globals::GetGame()->GetCurrentGameTurn(), m_player->GetID(),
                     m_opDefinition.get().OpName.c_str(), "Operation complete");
    }
}

// Linux XP2 RVA 0x2163cf0
void Operation::LogStatus() const {
    Interfaces::ILogFile1* log = Context::Globals::GetLogging()->GetLogFile(0x52137a3fu);
    if (!log || !log->IsEnabled()) return;
    for (uint i = 0; i < m_teams.get().size(); ++i)
        m_teams.get()[i].LogStatus(Context::Globals::GetGame()->GetCurrentGameTurn(), m_player->GetID(), m_opDefinition.get().OpName.c_str(), static_cast<uint>(i));
}

// Linux XP2 RVA 0x2162f10
bool Operation::IsActive() const {
    if (m_treeControlId != GameCore::INVALID_ID)
        return m_player->GetAiControlManager().Find(m_treeControlId.get());
    return false;
}

// Linux XP2 RVA 0x2162f60
bool Operation::MeetsMinimumRequirements() const {
    bool isReady = true;
    for (const auto & team : m_teams.get())
        isReady &= team.MeetsMinimumRequirements();
    return isReady;
}

// Linux XP2 RVA 0x215dd70
bool Operation::DoesUnitNeedFormation(GameCore::IDType unit, GameCore::IDType & partner,
                                     GameCore::PlotCoord & location) const {
    for (const auto & team : m_teams.get())
        if (team.DoesUnitNeedFormation(unit, partner, location)) return true;
    return false;
}

// Linux XP2 RVA 0x2162fb0
bool Operation::IsReady() const {
    const auto * behaviorTree = m_player->GetBehaviorTreeManager().FindById(m_treeManagerId.get());
    if (m_forceReady.get() || (behaviorTree && !behaviorTree->CanRecruit())) return true;
    bool isReady = true;
    for (const auto & team : m_teams.get())
        isReady &= team.IsReady(m_player, m_isEmergency.get());
    return isReady;
}

// Linux XP2 RVA 0x2163060
bool Operation::IsFullStrength() const {
    bool isReady = true;
    const auto * behaviorTree = m_player->GetBehaviorTreeManager().FindById(m_treeManagerId.get());
    if (m_forceReady.get() || (behaviorTree && !behaviorTree->CanRecruit())) return isReady;
    for (const auto & team : m_teams.get())
        isReady &= team.IsFullStrengfth(m_player, false);
    return isReady;
}

// Linux XP2 RVA 0x2164160
void Operation::RemoveUnit(GameCore::Unit::Instance * unit) {
    unit->SetAiController(GameCore::INVALID_ID);
    for (auto team : m_teams.edit())
        team.RemoveUnit(unit->GetID());
}

// Linux XP2 RVA 0x2163380
void Operation::SetBackupTarget(const OperationEvaluator & evaluator) {
    if (evaluator.IsValid()) {
        m_backupTarget.edit().Enemy = evaluator.GetEnemy();
        m_backupTarget.edit().Location = evaluator.GetTarget();
        m_backupTarget.edit().Rally = evaluator.GetRally();
        m_backupTarget.edit().TargetType = evaluator.GetOp()->TargetType;
    }
    if (IsTargetValid(true))
        m_blockedTurns = 0;
    else
        ++m_blockedTurns;
}

// Linux XP2 RVA 0x2164060
bool Operation::AssignToTeam(GameCore::Unit::Instance * unit, uint teamNumber) {
    if (m_treeControlId != GameCore::INVALID_ID && teamNumber < m_teams.get().size()) {
        bool alreadyInOp = false;
        if (teamNumber == 0) {
            for (const auto & team : m_teams.get()) {
                if (team.HasUnit(unit)) {
                    alreadyInOp = true;
                    break;
                }
            }
        }
        if (alreadyInOp) return true;
        unit->SetAiController(m_treeControlId.get());
        m_teams.edit()[teamNumber].AssignToTeam(unit);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x215dec0
void Operation::InitializeTeamDefs() {
    m_teams.edit().clear();
    m_teams.edit().reserve(static_cast<unsigned>(m_opDefinition.get().Teams.size()));
    auto & conditionFunctions = Context::Globals::GetGame()->GetGlobalAi().GetOperationsSupport();
    for (uint i = 0; i < m_opDefinition.get().Teams.size(); ++i) {
        const auto & teamDef = m_opDefinition.get().Teams[i];
        if (teamDef.ConditionHash != UINT32_MAX && !conditionFunctions.MeetsCondition(teamDef.ConditionHash, this)) continue;
        m_teams.edit().emplace_back().Initialize(m_player, m_opDefinition.get().Teams[i]);
    }
}

// Linux XP2 RVA 0x21630f0
bool Operation::IsFinished() const {
    const auto & knowledge = m_player->GetTargets().GetKnowledgeBase();
    if (m_target.get().TargetType == TARGET_BARBARIAN_CAMP) {
        for (const auto & camp : knowledge.GetKnownBarbCamps())
            if (camp.GetLocation() == m_target.get().Location) return false;
        return true;
    }
    if (m_target.get().TargetType == TARGET_ENEMY_COMBAT_DISTRICT ||
        m_target.get().TargetType == TARGET_ENEMY_PASSIVE_DISTRICT) {
        for (const auto & city : knowledge.GetKnownCities())
            if (city.GetLocation() == m_target.get().Location) return false;
        return true;
    }
    if (m_target.get().TargetType == TARGET_MY_CITY ||
        m_target.get().TargetType == TARGET_SETTLE_LOCATION) return false;
    return true;
}

// Linux XP2 RVA 0x2163230
void Operation::SwitchToBackupTarget() {
    if (!m_backupTarget.get().Location.IsValid()) return;
    const GameCore::PlayerTypes enemy = m_target.get().Enemy;
    m_target = m_backupTarget.get();
    m_target.edit().Enemy = enemy;
    if (m_target.get().TargetType == TARGET_ENEMY_COMBAT_DISTRICT ||
        m_target.get().TargetType == TARGET_ENEMY_PASSIVE_DISTRICT) {
        const auto * map = Context::Globals::GetMap();
        const auto * plot = map->GetPlot(m_backupTarget.get().Location);
        m_target.edit().TargetId = plot->GetCityAttributes().GetDistrict();
    }
    for (auto & team : m_teams.edit()) {
        team.SetTargetPoint(m_target.get().Location);
        if (m_target.get().Rally.IsValid()) team.SetRallyPoint(m_target.get().Rally);
    }
    m_forceTargetSwitch = false;
}

// XP2 helper 0x2165720, called at 0x2163f73, writes the sorted difference over its first input.
// Merge forward since std::set_difference requires disjoint output.
template<class T, class Less>
static T** RemoveRecruitedUnits(T** possible, T** possibleEnd,
                                T** desired, T** desiredEnd, T** remaining, Less less) {
    while (possible != possibleEnd) {
        if (desired == desiredEnd) {
            const auto count = possibleEnd - possible;
            if (count) std::memmove(remaining, possible, count * sizeof(*possible));
            return remaining + count;
        }
        if (less(*possible, *desired)) {
            *remaining = *possible;
            ++remaining;
            ++possible;
        } else {
            if (!less(*desired, *possible)) ++possible;
            ++desired;
        }
    }
    return remaining;
}

// Linux XP2 RVA 0x2163db0
bool Operation::ChooseForRecruiting(
    ::Types::Vector<GameCore::Unit::Instance *, ::Types::LinearAlloc::Default<1, 0> > & possibleUnits,
    bool ongoingRecruitment, int range) {
    ::Types::Vector<GameCore::Unit::Instance *, ::Types::LinearAlloc::Default<1, 0> > desiredUnits(possibleUnits);
    ::Types::Vector<GameCore::Unit::Instance *, ::Types::LinearAlloc::Default<1, 0> > allDesiredUnits;
    allDesiredUnits.reserve(possibleUnits.size());
    ASL::StdLib::Sort::sort(possibleUnits.begin(), possibleUnits.end(),
        [](const GameCore::Unit::Instance * left, const GameCore::Unit::Instance * right) {
            return left->GetID() < right->GetID();
        });
    for (auto & team : m_teams.edit()) {
        team.ChooseForRecruiting(desiredUnits, GameCore::FixedPoint{m_targetStrength.get()}, (m_target.get().Enemy == static_cast<GameCore::PlayerTypes>(-1)
        ? nullptr : &GameCore::Player::Manager::GetInstance().GetPlayer(m_target.get().Enemy)),
                                 ongoingRecruitment, range, m_opDefinition.get().OpName);
        ASL::StdLib::Sort::sort(desiredUnits.begin(), desiredUnits.end(),
            [](const GameCore::Unit::Instance * left, const GameCore::Unit::Instance * right) {
                return left->GetID() < right->GetID();
            });
        std::copy(desiredUnits.begin(), desiredUnits.end(), std::back_inserter(allDesiredUnits));
        possibleUnits.erase(RemoveRecruitedUnits(
            possibleUnits.begin(), possibleUnits.end(), desiredUnits.begin(), desiredUnits.end(),
            possibleUnits.begin(), [](const GameCore::Unit::Instance * left, const GameCore::Unit::Instance * right) {
                const auto leftId = left->GetID();
                return leftId < right->GetID();
            }), possibleUnits.end());
        desiredUnits = possibleUnits;
    }
    possibleUnits = allDesiredUnits;
    return possibleUnits.size() != 0;
}

// Linux XP2 RVA 0x2162370
bool Operation::Initialize(GameCore::Player::Instance * player, GameCore::IDType id,
                           const OperationDef & definition, GameCore::PlayerTypes enemy,
                           const GameCore::PlotCoord & target, const GameCore::PlotCoord & rally) {
    if (player->IsHuman()) return false;
    m_player = player;
    m_blockedTurns = 0;
    SetControlId(id);
    const auto * map = Context::Globals::GetMap();
    m_teams.edit().clear();
    auto * log = Context::Globals::GetLogging()->GetLogFile(AI_OPERATION_LOGGING);
    m_opDefinition = definition;
    m_target.edit().Enemy = enemy;
    m_target.edit().TargetType = definition.TargetType;
    if (target.IsValid() && (m_target.get().TargetType == TARGET_ENEMY_COMBAT_DISTRICT ||
                             m_target.get().TargetType == TARGET_ENEMY_PASSIVE_DISTRICT)) {
        m_target.edit().TargetId = map->GetPlot(target)->GetCityAttributes().GetDistrict();
    }
    m_target.edit().Location = target;
    InitializeTeamDefs();
    SetTargetAndRallyPoints(target, rally);
    if (definition.BehaviorTreeName.GetLength() > 0) {
        GameCore::AI::BehaviorTree::BehaviorTree * tree;
        {
            const ::String::Basic ownerName("Operation");
            tree = m_player->GetBehaviorTreeManager().CreateOneUseBehaviorTree(definition.BehaviorTreeName, ownerName);
        }
        if (tree) {
            tree->AddToAiControl(*m_player, definition.Priority);
            tree->AssignOperation(this);
            m_treeControlId = tree->GetControlId();
            m_treeManagerId = tree->GetTreeId();
        }
    }
    UpdateEnemyInfo();
    UpdateUnits(true, true);
    if (log) {
        log->Message("%d, %d, %s, %s",
                     Context::Globals::GetGame()->GetCurrentGameTurn(), m_player->GetID(),
                     definition.OpName.c_str(), "Started");
    }
    return true;
}

// Linux XP2 RVA 0x215d620
bool Operation::MatchUnitsForFormation(int teamIndex, uint combatTag, uint civilianTag,
                                       uint supportTag, uint navalTag) {
    const auto & aiTypes = GameCore::Definitions::GetUnitAiTypeDefinitions();
    GameCore::UnitAITypes combatType = static_cast<GameCore::UnitAITypes>(-1);
    if (combatTag != UINT32_MAX) {
        const auto aiTypeRef = std::find_if(aiTypes.begin(), aiTypes.end(), [&combatTag](
            const GameCore::Definition::UnitAiType * const & type) {
            return type->GetAiTypeHash() == combatTag;
        });
        if (aiTypeRef != aiTypes.end()) combatType = GameCore::UnitAITypes((*aiTypeRef)->GetCollectionIndex());
    }
    GameCore::UnitAITypes civilianType = static_cast<GameCore::UnitAITypes>(-1);
    if (civilianTag != UINT32_MAX) {
        const auto aiTypeRef = std::find_if(aiTypes.begin(), aiTypes.end(), [&civilianTag](
            const GameCore::Definition::UnitAiType * const & type) {
            return type->GetAiTypeHash() == civilianTag;
        });
        if (aiTypeRef != aiTypes.end()) civilianType = GameCore::UnitAITypes((*aiTypeRef)->GetCollectionIndex());
    }
    GameCore::UnitAITypes supportType = static_cast<GameCore::UnitAITypes>(-1);
    if (supportTag != UINT32_MAX) {
        const auto aiTypeRef = std::find_if(aiTypes.begin(), aiTypes.end(), [&supportTag](
            const GameCore::Definition::UnitAiType * const & type) {
            return type->GetAiTypeHash() == supportTag;
        });
        if (aiTypeRef != aiTypes.end()) supportType = GameCore::UnitAITypes((*aiTypeRef)->GetCollectionIndex());
    }
    GameCore::UnitAITypes navalType = static_cast<GameCore::UnitAITypes>(-1);
    if (navalTag != UINT32_MAX) {
        const auto aiTypeRef = std::find_if(aiTypes.begin(), aiTypes.end(), [&navalTag](
            const GameCore::Definition::UnitAiType * const & type) {
            return type->GetAiTypeHash() == navalTag;
        });
        if (aiTypeRef != aiTypes.end()) navalType = GameCore::UnitAITypes((*aiTypeRef)->GetCollectionIndex());
    }
    bool completeThisTurn = true;
    if (teamIndex < 0) {
        for (auto & team : m_teams.edit())
            completeThisTurn &= team.MatchUnitsForFormation(combatType, civilianType, supportType, navalType);
    } else if (teamIndex < static_cast<int>(m_teams.get().size())) {
        completeThisTurn = m_teams.edit()[teamIndex].MatchUnitsForFormation(
            combatType, civilianType, supportType, navalType);
    }
    return completeThisTurn;
}

// Linux XP2 RVA 0x2163470
bool Operation::IsTargetValid(bool checkForBlocked) const {
    if (m_target.get().TargetType == TARGET_ENEMY_COMBAT_DISTRICT) {
        auto * district = GameCore::City::CManager::EditDistrict(m_target.get().TargetId);
        if (!district) return false;
        const GameCore::Player::ComponentID cityId = district->GetCity()->GetComponentID();
        const auto & knowledge = m_player->GetTargets().GetKnowledgeBase();
        for (const auto & knownCity : knowledge.GetKnownCities()) {
            if (!(knownCity.GetId() == cityId)) continue;
            if (knownCity.GetNumDefenses() <= knownCity.GetNumDefensiveDistricts()) return true;
            if (m_opDefinition.get().TargetParameter == 1) return true;
            const int damageCutoff = Context::Globals::GetParameters()->COMBAT_HEAL_CITY_GARRISON();
            int numAtHalfDamage = 0;
            int totalDamageToWalls = 0;
            int totalDamageToGarrison = 0;
            GameCore::Combat::Results simulatedAttack;
            simulatedAttack.SetDistrict(GameCore::Combat::MEMBER_DEFENDER, district);
            const auto owner = district->GetOwner();
            [[maybe_unused]] const auto & enemyCities = Context::Globals::GetPlayer(owner).GetCities();
            bool hasUrbanDefenses = false;
            if (owner != static_cast<GameCore::PlayerTypes>(-1)) {
                const auto & enemyPlayer = Context::Globals::GetPlayer(owner);
                if (enemyPlayer.IsFreeCities()) {
                    if (district->IsDefensible()) {
                        const auto * city = district->GetCity();
                        const auto & manager = GameCore::FreeCities::Manager::Get();
                        const auto * freeCity = manager.GetFreeCityAt(city->GetLocation());
                        if (freeCity) hasUrbanDefenses = freeCity->GetUrbanDefenses() > 0;
                    }
                } else {
                    hasUrbanDefenses = enemyPlayer.GetCities().GetCityUrbanDefenses() > 0;
                }
            }
            for (const auto & team : m_teams.get()) {
                for (const auto & unitId : team) {
                    auto * unit = m_player->GetUnits().Find(unitId);
                    if (!unit || unit->IsDelayedDeath()) continue;
                    if (!hasUrbanDefenses &&
                        (unit->GetCombatModifiers().IsBypassWalls() ||
                         unit->GetCombatModifiers().IsEnableWallAttack() ||
                         unit->HasAnyBypassWallsPromotionClass() ||
                         unit->HasAnyEnableWallAttackPromotionClass())) return true;
                    simulatedAttack.SetUnit(GameCore::Combat::MEMBER_ATTACKER, unit);
                    GameCore::Combat::Manager::SetCombatTypeFromMembers(&simulatedAttack);
                    GameCore::Combat::Manager::AddSupportMembers(&simulatedAttack, 0x40);
                    GameCore::Combat::Manager::GenerateCombatResults(&simulatedAttack, true, true);
                    const int damageToGarrison = simulatedAttack.GetDamageTo(GameCore::Combat::MEMBER_DEFENDER);
                    const int damageToWalls = simulatedAttack.GetDefenseDamageTo(GameCore::Combat::MEMBER_DEFENDER);
                    if (damageToGarrison >= damageCutoff || damageToWalls >= damageCutoff) return true;
                    totalDamageToGarrison += damageToGarrison;
                    totalDamageToWalls += damageToWalls;
                    if (damageToGarrison >= (damageCutoff >> 1) || damageToWalls >= (damageCutoff >> 1)) {
                        if (++numAtHalfDamage > 1) return true;
                    } else if (totalDamageToWalls > damageCutoff * 2 || totalDamageToGarrison > damageCutoff) {
                        return true;
                    }
                }
            }
            return false;
        }
        return false;
    } else if (m_target.get().TargetType == TARGET_ALLY_SUPPORT) {
        if (!m_target.get().Location.IsValid()) return false;
        const int searchDistance = 6;
        const auto & knowledge = m_player->GetTargets().GetKnowledgeBase();
        GameCore::AI::CivKnowledge::ArmyInfo army;
        if (knowledge.GetArmyAt(m_target.get().Enemy, m_target.get().Location, searchDistance, army, 10, 2, false) <= 0)
            return false;
        if (m_player->GetDiplomacy().HasAllied(m_target.get().Enemy)) {
            for (const auto & other : GameCore::Player::Manager::GetInstance().GetAliveMajorIDs()) {
                if (m_player->GetDiplomacy().IsAtWarWith(other) &&
                    knowledge.GetArmyAt(other, m_target.get().Location, searchDistance, army, 10, 2, false) > 0) return true;
            }
        } else if (m_player->GetDiplomacy().IsFightingAnyJointWarWith(m_target.get().Enemy)) {
            const auto target = GameCore::Game::DiplomaticRelations::Get().GetJointWarTarget(
                m_player->GetID(), m_target.get().Enemy);
            if (knowledge.GetArmyAt(target, m_target.get().Location, searchDistance, army, 10, 2, false) > 0) return true;
        }
        return false;
    } else if (m_target.get().TargetType == TARGET_SETTLE_LOCATION) {
        const auto & visibility = Context::Globals::GetPlayerVisibility(m_player->GetID());
        if (!m_target.get().Location.IsValid()) return false;
        const auto * plot = Context::Globals::GetMap()->GetPlot(m_target.get().Location);
        if (plot) {
            if (!GameCore::City::Placement::IsValidFoundLocation(m_player->GetID(), plot->GetLocation())) return false;
        }
        if (visibility.IsVisible(m_target.get().Location) && plot) {
            const auto & mapUnits = Context::Globals::GetMap()->GetUnits();
            const int blockedTurnsForInvalid = 2;
            if (mapUnits.GetUnitCount(m_target.get().Location) > 0) {
                for (const auto unitId : mapUnits.GetUnits(m_target.get().Location, uint{0})) {
                    if (m_player->GetID() != GameCore::Unit::CManager::GetUnit(unitId)->GetOwner() && !m_player->IsAtWarWith(GameCore::Unit::CManager::GetUnit(unitId)->GetOwner())) {
                        if (m_blockedTurns.get() > blockedTurnsForInvalid || checkForBlocked) return false;
                        break;
                    }
                }
            }
        }
        return true;
    } else if (m_target.get().TargetType == TARGET_BARBARIAN_CAMP) {
        for (const auto & camp : m_player->GetTargets().GetKnowledgeBase().GetKnownBarbCamps())
            if (camp.GetLocation() == m_target.get().Location) return true;
        return false;
    }
    return m_target.get().TargetType == TARGET_SCRIPT_SUPPLIED ||
        m_target.get().TargetType == TARGET_DISASTER_CAPABLE ? true : false;
}

// Linux XP2 RVA 0x215d5b0
GameCore::UnitTypes Operation::GetNeededUnit() const {
    for (const auto & team : m_teams.get()) {
        const GameCore::UnitTypes neededUnit = team.GetNeededUnit();
        if (neededUnit != static_cast<GameCore::UnitTypes>(-1)) return neededUnit;
    }
    return static_cast<GameCore::UnitTypes>(-1);
}

// Linux XP2 RVA 0x2163c80
void Operation::ClearBackupTarget() {
    m_backupTarget.edit().Enemy = static_cast<PlayerTypes>(-1);
    m_backupTarget.edit().Location = PlotCoord{};
    m_backupTarget.edit().Rally = PlotCoord{};
    m_backupTarget.edit().TargetType = static_cast<AiTargetType>(-1);
}

// Linux XP2 RVA 0x2162610
void Operation::SetTargetAndRallyPoints(const GameCore::PlotCoord & target, const GameCore::PlotCoord & rally) {
    m_target.edit().Location = target;
    m_rallyPoint = rally;
    for (auto& team : m_teams.edit()) {
        team.SetRallyPoint(m_rallyPoint.get());
        team.SetTargetPoint(m_target.get().Location);
    }
}

// Linux XP2 RVA 0x215d1d0
void Operation::FillInList(GameCore::AI::Operation::OperationDefList & list) {
    auto * connection = Context::Globals::GetContext()->GetGameplayDatabase();
    std::unique_ptr<Database::IDatabaseQuery1> teams(connection->Query(
        "SELECT TEAM.TeamName, TEAM.MinUnits, TEAM.MaxUnits, TEAM.InitialStrengthAdvantage, "
        "TEAM.OngoingStrengthAdvantage, Team.SafeRallyPoint, TEAM.Condition "
        "FROM AiOperationTeams TEAM WHERE TEAM.OperationName = ?", -1));
    std::unique_ptr<Database::IDatabaseQuery1> requirements(connection->Query(
        "SELECT REQ.AiType, REQ.MinNumber, REQ.MaxNumber, REQ.MinPercentage, REQ.MaxPercentage, "
        "REQ.ReconsiderWhilePreparing, REQ.AiTypeDependence FROM OpTeamRequirements REQ WHERE REQ.TeamName = ?", -1));
    if (!teams || !requirements) return;

    for (auto & definition : list) {
        definition.Teams.clear();
        teams->BindText(1, definition.OpName.c_str(), -1);
        while (teams->Step()) {
            definition.Teams.push_back();
            auto & team = definition.Teams.back();
            team.MinUnits = teams->GetInt(1);
            team.MaxUnits = teams->GetInt(2);
            team.StrengthAdvantage = static_cast<float>(teams->GetReal(3));
            team.OngoingStrengthAdvantage = static_cast<float>(teams->GetReal(4));
            team.SafeRallyPoint = teams->GetBool(5);
            team.ConditionHash = teams->GetText(6)
                ? Utilities::MakeHash(teams->GetText(6)) : UINT32_MAX;
            team.Requirements.clear();

            requirements->BindText(1, teams->GetText(0), -1);
            while (requirements->Step()) {
                team.Requirements.push_back();
                auto & requirement = team.Requirements.back();
                requirement.UnitTagHash = static_cast<int>(Utilities::MakeHash(requirements->GetText(0)));
                requirement.UnitRequirementHash = requirements->GetText(6)
                    ? static_cast<int>(Utilities::MakeHash(requirements->GetText(6))) : -1;
                if (requirements->ColumnType(1) != Database::ColumnTypes::COLTYPE_NULL)
                    requirement.MinUnits = requirements->GetInt(1);
                if (requirements->ColumnType(2) != Database::ColumnTypes::COLTYPE_NULL)
                    requirement.MaxUnits = requirements->GetInt(2);
                requirement.MinPercentage = static_cast<float>(requirements->GetReal(3));
                requirement.MaxPercentage = static_cast<float>(requirements->GetReal(4));
                requirement.ReconsiderUntilReady = requirements->GetBool(5);
            }
            requirements->Reset();
        }
        teams->Reset();
    }
}

// Linux XP2 RVA 0x215de60
void Operation::SyncTeamDefs(FAutoVariableBase * teams) {
    const std::uint64_t ownerId = teams->GetOwnerID();
    const GameCore::Player::ComponentID componentId(ownerId);
    const GameCore::PlayerTypes owningPlayer = componentId.GetPlayer();
    GameCore::AI::Operation::Operation * operation =
        GameCore::Player::Manager::GetInstance()
        .GetPlayer(owningPlayer).GetMilitaryAI().EditOperation(componentId.GetID());
    operation->InitializeTeamDefs();
}

// Linux XP2 RVA 0x21626b0
void Operation::UpdateEnemyInfo() {
    if (m_forceTargetSwitch.get() && m_backupTarget.get().Location.IsValid()) {
        SwitchToBackupTarget();
        m_forceTargetSwitch = false;
    }

    const int rangeOfConcern = 3;
    const auto & knowledge = m_player->GetTargets().GetKnowledgeBase();
    const auto * map = Context::Globals::GetMap();
    m_knownEnemyDistricts.clear();
    m_targetStrength = 0;
    int enemyTargetStrength = 0;
    m_knownEnemies.clear();
    GameCore::AI::CivKnowledge::ArmyInfo tempEnemies;
    for (const auto & playerId : GameCore::Player::Manager::GetInstance().GetAliveIDs()) {
        if (playerId == m_target.get().Enemy ||
            (m_target.get().Enemy == static_cast<GameCore::PlayerTypes>(-1) && m_player->IsAtWarWith(playerId))) {
            if (playerId == m_target.get().Enemy) {
                enemyTargetStrength = knowledge.GetArmyAt(
                    playerId, m_target.get().Location, rangeOfConcern, tempEnemies, 0, 2, false);
                m_targetStrength += enemyTargetStrength;
            } else {
                m_targetStrength += knowledge.GetArmyAt(
                    playerId, m_target.get().Location, rangeOfConcern, tempEnemies, 0, 2, false);
            }

            for (uint i = 0; i < knowledge.NumKnownCities(); ++i) {
                const auto & city = knowledge.GetKnownCity(i);
                if (city.OwnedBy(playerId) &&
                    map->GetPlotDistance(city.GetLocation(), m_target.get().Location) <= rangeOfConcern)
                    m_knownEnemyDistricts.push_back(city);
            }

            for (const auto & unitInfo : tempEnemies) {
                bool addedOn = false;
                for (auto & fullUnitInfo : m_knownEnemies) {
                    if (fullUnitInfo.UnitType == unitInfo.UnitType) {
                        fullUnitInfo.Num += unitInfo.Num;
                        addedOn = true;
                        break;
                    }
                }
                if (!addedOn) m_knownEnemies.push_back(unitInfo);
            }
        }
    }

    bool isAttackingCity = m_target.get().Enemy != static_cast<GameCore::PlayerTypes>(-1) &&
        !GameCore::Player::Manager::GetInstance().IsMajor(m_target.get().Enemy);

    for (auto & cityInfo : m_knownEnemyDistricts) {
        m_targetStrength.edit() += cityInfo.GetDefense(false);
        if (cityInfo.GetDefense(false) > 0 && !isAttackingCity) {
            if (enemyTargetStrength < GameCore::Player::Manager::GetInstance()
                    .GetPlayer(cityInfo.GetId().GetOwner())
                    .GetStats().GetMaxMeleeStrengthTrained()) {
                m_targetStrength += GameCore::Player::Manager::GetInstance()
                    .GetPlayer(cityInfo.GetId().GetOwner())
                    .GetStats().GetMaxMeleeStrengthTrained() - enemyTargetStrength;
            }
            isAttackingCity = true;
        }
    }
}

// Linux XP2 RVA 0x2162b20
void Operation::UpdateUnits(bool lockTeamUnits, bool clearNewUnits) {
    m_opStrength = 0;
    if (GetOpDef().TargetType == TARGET_NAVAL_SUPERIORITY) {
        if (auto * tree =
                m_player->GetBehaviorTreeManager().FindById(m_treeManagerId.get())) {
            const GameCore::EraTypes gameEra = m_player->GetEra();
            if (gameEra != static_cast<GameCore::EraTypes>(-1)) {
                tree->SetPresentValue(FixedPointT<8>(
                    GameCore::Definitions::GetEraDefinitions()
                        .At(static_cast<uint>(gameEra))->GetChronologyIndex() * 100));
            }
        }
    }

    GameCore::IdList myUnits;
    m_player->GetAiControlManager().GetMyUnits(m_treeControlId.get(), myUnits);
    bool addedNewUnit = false;
    for (auto & ownedUnit : myUnits) {
        bool hasUnitOnTeam = false;
        for (const auto & team : m_teams.get()) {
            if (std::find(team.begin(), team.end(), ownedUnit) != team.end())
                hasUnitOnTeam = true;
        }
        if (!hasUnitOnTeam) {
            auto * unit = m_player->GetUnits().Find(ownedUnit);
            if (unit && !unit->IsDelayedDeath()) {
                addedNewUnit = true;
                m_teams.edit()[0].AssignToTeam(unit);
            }
        }
    }

    for (auto & team : m_teams.edit()) {
        auto * const enemy = m_target.get().Enemy == static_cast<GameCore::PlayerTypes>(-1)
            ? nullptr
            : &GameCore::Player::Manager::GetInstance().GetPlayer(m_target.get().Enemy);
        m_opStrength += team.UpdateUnits(
            m_treeControlId.get(), FixedPointT<8>(m_targetStrength.get()), enemy,
            lockTeamUnits, clearNewUnits && !addedNewUnit);
        if (m_opDefinition.get().UpdateTeamPoints) team.UpdateMovePoints();
    }

    m_currentCombatStrength = 0;
    for (auto & team : m_teams.edit()) {
        m_currentCombatStrength += team.FindBattleLinesAgainst(
            m_target.get().Enemy, m_opDefinition.get().OpName.c_str());
    }
}

// Linux XP2 RVA 0x21618e0
Operation::Operation()
    : m_syncArchive(*this, "AI::Operation", AutoVariable::GetSyncManager()),
      m_player(nullptr),
      m_opDefinition("m_opDefinition", m_syncArchive),
      m_controlId("m_controlId", m_syncArchive, GameCore::INVALID_ID, false),
      m_teams("m_teams", m_syncArchive),
      m_target("m_target", m_syncArchive),
      m_rallyPoint("m_rallyPoint", m_syncArchive),
      m_blockedTurns("m_blockedTurns", m_syncArchive, 0, false),
      m_backupTarget("m_backupTarget", m_syncArchive),
      m_forceTargetSwitch("m_forceTargetSwitch", m_syncArchive, false, false),
      m_opStrength("m_opStrength", m_syncArchive, 0, false),
      m_targetStrength("m_targetStrength", m_syncArchive, 0, false),
      m_currentCombatStrength("m_currentCombatStrength", m_syncArchive, 0, false),
      m_forceReady("m_forceReady", m_syncArchive, false, false),
      m_warReady("m_warReady", m_syncArchive, false, false),
      m_isEmergency("m_isEmergency", m_syncArchive, false, false),
      m_treeControlId("m_treeControlId", m_syncArchive, GameCore::INVALID_ID, false),
      m_treeManagerId("m_treeManagerId", m_syncArchive, GameCore::INVALID_ID, false) {
    m_teams.SetDeltaDesyncCallback(
        fastdelegate::FastDelegate1<FAutoVariableBase *, void>(&Operation::SyncTeamDefs));
    Context::Globals::GetLogging()->SetLogFileName(
        AI_OPERATION_LOGGING, L"AI_Operation.csv", 0,
        "Game Turn, Player, Operation, Notes, Team, Team Notes, Team Members, Terrain");
    Context::Globals::GetLogging()->SetTypeEnabled(
        AI_OPERATION_LOGGING, Context::Globals::GetLogging()->IsEnabled(0x10b39140));
}

} // namespace GameCore::AI::Operation

#include "Reconstruction/inc/AutoVariableBodies.hpp"

// Operation.cpp:913,926 and the recruiting calls use the out-of-line copy.

// XP2 sees the underlying accessors before checking the team requirements
// and unit definitions. The dependency flags are indexed before the first
// implicit instantiation of their pointer conversion.
// (conversion instantiation removed)
template GameCore::Definition::Unit* const& std::vector<GameCore::Definition::Unit*>::operator[](size_type) const;

namespace GameCore::AI {
extern AiTargetType TARGET_CIVILIAN;
extern AiTargetType TARGET_HIGH_PRIORITY_UNIT;
extern AiTargetType TARGET_ENEMY_COMBAT_DISTRICT;
extern AiTargetType TARGET_ENEMY_PASSIVE_DISTRICT;
}

namespace GameCore::AI::Operation {

// Linux XP2 RVA 0x2161360
GameCore::IdList & OperationTeam::GetUnitList(uint list) {
    return m_memberStorage[list < m_memberStorage.size() ? list : 0];
}

// Linux XP2 RVA 0x2161390
const GameCore::IdList & OperationTeam::GetUnitList(uint list) const {
    return m_memberStorage[list < m_memberStorage.size() ? list : 0];
}

namespace {
using RecruitVector = ::Types::Vector<GameCore::Unit::Instance *, ::Types::LinearAlloc::Default<1, 0> >;
using RecruitChoices = ::Types::Vector<const GameCore::Unit::Instance *, ::Types::LinearAlloc::Default<1, 0> >;

} // namespace

// Linux XP2 RVA 0x215d910
bool OperationTeam::MatchUnitsForFormation(GameCore::UnitAITypes combatTag, GameCore::UnitAITypes civilianTag,
                                           GameCore::UnitAITypes supportTag, GameCore::UnitAITypes) {
    m_formationPairs.clear();
    bool ready = true;
    RecruitChoices possibleUnits[4];
    if (combatTag != static_cast<GameCore::UnitAITypes>(-1)) {
        for (auto & id : m_teamMembers) {
            auto * unit = m_player->GetUnits().Find(id);
            if (!unit || unit->IsDelayedDeath() || unit->GetFormationClass() != static_cast<GameCore::FormationClassTypes>(0) ||
                !GameCore::AI::UnitProduction::HasUnitAiType(unit->GetType(), combatTag) ||
                (civilianTag == static_cast<GameCore::UnitAITypes>(-1) && supportTag == static_cast<GameCore::UnitAITypes>(-1)))
                continue;
            if (!unit->GetFormation()->IncludesUnitOfClass(static_cast<GameCore::FormationClassTypes>(2)) &&
                !unit->GetFormation()->IncludesUnitOfClass(static_cast<GameCore::FormationClassTypes>(1)))
                possibleUnits[0].push_back(unit);
        }
    }
    if (civilianTag != static_cast<GameCore::UnitAITypes>(-1) || supportTag != static_cast<GameCore::UnitAITypes>(-1)) {
        for (auto & id : m_teamMembers) {
            auto * unit = m_player->GetUnits().Find(id);
            if (unit && !unit->IsDelayedDeath()) {
                const bool eligible = GameCore::AI::UnitProduction::HasUnitAiType(unit->GetType(), civilianTag) ||
                                      GameCore::AI::UnitProduction::HasUnitAiType(unit->GetType(), supportTag);
                const bool noncombat = unit->GetFormationClass() == static_cast<GameCore::FormationClassTypes>(2) ||
                                       unit->GetFormationClass() == static_cast<GameCore::FormationClassTypes>(1);
                if (!unit->IsDelayedDeath() && noncombat && eligible && combatTag != static_cast<GameCore::UnitAITypes>(-1)) {
                    if (unit->GetFormation()->IncludesUnitOfClass(static_cast<GameCore::FormationClassTypes>(0))) continue;

                    unsigned int bestTurns = 4;
                    GameCore::FixedPoint bestMoves(0);
                    const GameCore::Unit::Instance * best = nullptr;
                    for (auto & escort : possibleUnits[0]) {
                        unsigned int turns;
                        GameCore::FixedPoint moves;
                        if (escort->GetAiPlanner() && escort->GetAiPlanner()->TurnsTo(unit->GetLocation(), turns, moves)) {
                            if (turns < bestTurns || (turns == bestTurns && moves < bestMoves)) {
                                bestTurns = turns;
                                bestMoves = moves;
                                best = escort;
                            }
                        }
                    }
                    if (!best) {
                        possibleUnits[1].push_back(unit);
                        continue;
                    }
                    FormationPairs meetup;
                    meetup.FirstUnit = unit->GetID();
                    meetup.SecondUnit = best->GetID();
                    meetup.Location = unit->GetLocation();
                    m_formationPairs.push_back(meetup);
                    if (bestTurns > 1) ready = false;
                }
            }
        }
    }
    return ready;
}

// Linux XP2 RVA 0x2160330
void OperationTeam::LogStatus(int gameTurn, PlayerTypes playerId, const char* opName, unsigned int teamNumber) const {
    const Player::Instance& player = Context::Globals::GetPlayer(playerId);
    Interfaces::ILogFile1* log = Context::Globals::GetLogging()->GetLogFile(0x52137a3fu);
    if (!log) return;
    ::String::Basic members("");
    for (const auto member : m_teamMembers) {
        const Unit::Instance* unit = player.GetUnits().Find(member);
        if (!unit) continue;
        members += Definitions::GetUnitDefinitions().At(static_cast<uint>(unit->GetType()))->GetUnitType();
        members += "; ";
    }
    log->Message("%d, %d, %s, ,%d, %s, %s", gameTurn, playerId, opName, teamNumber,
                 m_isReady ? "Ready" : "Not Ready", members.c_str());
}

// Linux XP2 RVA 0x2161420
void OperationTeam::UpdateMovePoints() {
    if (!m_player) return;
    const auto * map = GameCore::Context::Globals::GetMap();
    const int width = map->GetGridWidth();
    const int height = map->GetGridHeight();
    const bool wrapX = map->IsWrapX();
    const bool wrapY = map->IsWrapY();
    auto & rally = m_opPositions[0];
    const auto & target = m_opPositions[1];
    if (!rally.IsValid()) rally = target;
    const auto axis = GameCore::Map::GetPlotDelta(target, rally, width, height, wrapX, wrapY);
    const double magnitude = GameCore::Map::HexMagnitudeSq(axis);
    GameCore::PlotCoord origin(rally);
    origin.x = GameCore::Map::Hexspace::PlotXToX(rally.x, rally.y);
    GameCore::PlotCoord candidate(origin);
    double best = 0.0;
    bool naval = false;
    for (auto id : m_teamMembers) {
        const auto * unit = m_player->GetUnits().Find(id);
        if (!unit || unit->IsDelayedDeath()) continue;
        naval |= unit->GetDomain() == static_cast<GameCore::DomainTypes>(0);
        const auto fromRally = GameCore::Map::GetPlotDelta(rally, unit->GetLocation(), width, height, wrapX, wrapY);
        const double along = GameCore::Map::HexDotProduct(fromRally, axis);
        if (along > 0.0) continue;
        const auto fromTarget = GameCore::Map::GetPlotDelta(target, unit->GetLocation(), width, height, wrapX, wrapY);
        const double remaining = GameCore::Map::HexDotProduct(fromTarget, axis);
        if (remaining * along > 0.0) continue;
        if (best > along) {
            candidate.x = origin.x - int(axis.x * along / magnitude);
            candidate.y = origin.y - int(axis.y * along / magnitude);
            best = along;
        }
    }
    candidate = GameCore::PlotCoord(GameCore::Map::Hexspace::XToPlotX(candidate.x, candidate.y), candidate.y);
    const auto * plot = map->GetPlot(candidate);
    if (candidate.IsValid() && plot && !plot->IsImpassable() &&
        (plot->GetOwner() == static_cast<GameCore::PlayerTypes>(-1) || plot->GetOwner() == m_player->GetID()) &&
        (!m_teamDef->SafeRallyPoint || plot->GetOwner() == m_player->GetID()))
        rally = candidate;
    if (naval && plot && !plot->IsWater()) {
        candidate.SetInvalid();
        auto nearestWaterPoint = [&candidate](const GameCore::Map::Plot::Instance * neighbor) {
            if (!candidate.IsValid() && neighbor->IsWater()) candidate = neighbor->GetLocation();
        };
        const auto * targetPlot = map->GetPlot(target);
        map->IterateNeighbors(targetPlot, 3, nearestWaterPoint);
        if (candidate.IsValid()) rally = candidate;
    }
    if (rally.IsValid() && map->GetPlot(rally)) rally = map->GetPlot(rally)->GetLocation();
}

// Linux XP2 RVA 0x215ef50
bool OperationTeam::ChooseForRecruiting(RecruitVector & possibleUnits, GameCore::FixedPoint enemyStrength,
                                        const GameCore::Player::Instance * enemy, bool ongoingRecruitment,
                                        int range, const ::String::Basic & opName) {
    if (!m_teamDef) return false;
    (void)m_teamMembers.size();
    RecruitVector desired;
    desired.reserve(possibleUnits.size());
    if (range > 0) {
        const GameCore::PlotCoord from(ongoingRecruitment ? m_opPositions[1] : m_opPositions[0]);
        const auto & map = GameCore::Context::Globals::GetMap();
        possibleUnits.erase(std::remove_if(possibleUnits.begin(), possibleUnits.end(),
            [from, &map, range](GameCore::Unit::Instance * unit) {
                return map->GetPlotDistance(unit->GetLocation(), from) > range;
            }), possibleUnits.end());
    }
    if (m_player) {
        const GameCore::Player::Instance & player = *m_player;
        possibleUnits.erase(std::remove_if(possibleUnits.begin(), possibleUnits.end(), [&player](const GameCore::Unit::Instance * unit) {
            return GameCore::Rules::Units::Get().IsUnitObsolete(unit->GetType(), player);
        }), possibleUnits.end());
    }
    if (m_player && (RecruitToMinimums(possibleUnits, desired, opName) || ongoingRecruitment)) {
        GameCore::FixedPoint advantage = m_player->GetMilitaryAI().GetOperationAdvantage(
            GameCore::FixedPoint(ongoingRecruitment ? m_teamDef->OngoingStrengthAdvantage : m_teamDef->StrengthAdvantage),
            enemy, GameCore::FixedPoint(0));
        RecruitToStrength(possibleUnits, desired, enemyStrength.AsInt(), advantage, opName);
    }
    possibleUnits = desired;
    for (auto * unit : desired) AssignToTeam(unit);
    if (desired.size()) UpdateUnits(GameCore::IDType{0xffffffffu}, enemyStrength, enemy, true, false);
    if (desired.size() != 0) return true;
    return false;
}

// Linux XP2 RVA 0x215f340
bool OperationTeam::RecruitToMinimums(RecruitVector & recruitFrom, RecruitVector & desiredUnits,
                                     const ::String::Basic & opName) {
    if (recruitFrom.size() == 0) return m_isAtMinimums;
    auto * log = GameCore::Context::Globals::GetLogging()->GetLogFile(Operation::AI_OPERATION_LOGGING);
    const auto * map = GameCore::Context::Globals::GetMap();
    const int members = static_cast<int>(m_teamMembers.size());
    desiredUnits.reserve(desiredUnits.size() + recruitFrom.size());
    bool enough = true;
    if (m_perRequirement.size() != m_teamDef->Requirements.size())
        m_perRequirement.assign(m_teamDef->Requirements.size(), 0);
    for (unsigned int i = 0, n_end = m_teamDef->Requirements.size(); i < n_end; ++i) {
        const auto & requirement = m_teamDef->Requirements[i];
        const int have = m_perRequirement[i];
        int minimum = requirement.MinUnits;
        if (minimum <= have) {
            if (!(float(have) < float(members + desiredUnits.size()) * requirement.MinPercentage))
                continue;
            minimum = int(requirement.MinPercentage * float(members));
        }
        const unsigned int needed = static_cast<unsigned int>(minimum) - static_cast<unsigned int>(have);
        RecruitVector choices;
        choices.reserve(recruitFrom.size());
        for (const auto & unit : recruitFrom) {
            const auto * definition = GameCore::Definitions::GetUnitDefinitions().At(unsigned(unit->GetType()));
            const auto & roles = definition->GetAiInfoCollection();
            const auto matchingTypes = std::count_if(
                roles.begin(), roles.end(), [&requirement](const GameCore::Definition::UnitAiInfo * const & role) {
                    return role->GetAiTypeHash() == requirement.UnitTagHash;
                });
            bool possibleUnit = matchingTypes != 0;
            if (!possibleUnit) continue;
            for (unsigned int j = 0; j < m_teamDef->Requirements.size(); ++j) {
                if (i == j) continue;
                const auto & secondRequirement = m_teamDef->Requirements[j];
                const auto matchingRequirement = std::count_if(
                    roles.begin(), roles.end(), [&secondRequirement](
                        const GameCore::Definition::UnitAiInfo * const & role) {
                        return role->GetAiTypeHash() == secondRequirement.UnitTagHash;
                    });
                if (matchingRequirement != 0) {
                    if (secondRequirement.MaxUnits >= 0 && m_perRequirement[j] >= secondRequirement.MaxUnits) {
                        possibleUnit = false;
                        break;
                    }
                    if (secondRequirement.MaxPercentage >= 0.0f) {
                        const unsigned int next = static_cast<unsigned int>(m_perRequirement[j]) + needed;
                        const float projected = static_cast<float>(next);
                        if (projected > secondRequirement.MaxPercentage * static_cast<float>(members + needed)) {
                            possibleUnit = false;
                            break;
                        }
                    }
                } else if (secondRequirement.MinPercentage > 0.0f && secondRequirement.MinPercentage == 1.0f) {
                    possibleUnit = false;
                    break;
                }
            }
            if (possibleUnit) choices.push_back(unit);
        }
        if (choices.size() <= needed) {
            if (choices.size() < needed) enough = false;
            desiredUnits.push_back(choices.begin(), static_cast<unsigned int>(choices.size()));
        } else {
            for (unsigned int j = 0; j < needed; ++j) {
                int bestDistance = -1;
                auto best = choices.begin();
                for (auto it = choices.begin(); it != choices.end(); ++it) {
                    const int distance = map->GetPlotDistance((*it)->GetLocation(), m_opPositions[0]);
                    if (bestDistance < 0 || distance < bestDistance) {
                        bestDistance = distance;
                        best = it;
                    }
                }
                desiredUnits.push_back(*best);
                choices.erase(best);
            }
        }
    }
    if (desiredUnits.size() == 0 && log) {
        log->Message("%d, %d, %s, No recruits to reach minimum, , , ",
                     GameCore::Context::Globals::GetGame()->GetCurrentGameTurn(), m_player->GetID(),
                     opName.c_str());
    }
    for (const auto & unit : desiredUnits) {
        for (auto it = recruitFrom.begin(); it != recruitFrom.end(); ++it) {
            if (*it == unit) {
                recruitFrom.erase(it);
                break;
            }
        }
        if (log) {
            log->Message("%d, %d, %s, Recruiting minimums, , , %s",
                         GameCore::Context::Globals::GetGame()->GetCurrentGameTurn(), m_player->GetID(),
                         opName.c_str(),
                         GameCore::Definitions::GetUnitDefinitions().At(unsigned(unit->GetType()))->GetUnitType());
        }
    }
    return enough;
}

// Linux XP2 RVA 0x215fa40
bool OperationTeam::RecruitToStrength(RecruitVector & recruitFrom, RecruitVector & desiredUnits, int enemyStrength,
                                      GameCore::FixedPoint advantageNeeded, const ::String::Basic & opName) {
    if (advantageNeeded + GameCore::FixedPoint(enemyStrength) <= GameCore::FixedPoint(0.0f) ||
        recruitFrom.size() == 0)
        return true;
    auto * log = GameCore::Context::Globals::GetLogging()->GetLogFile(Operation::AI_OPERATION_LOGGING);
    const auto * map = GameCore::Context::Globals::GetMap();
    const unsigned int members = static_cast<unsigned int>(m_teamMembers.size() + desiredUnits.size());
    int strength = 0;
    for (auto id : m_teamMembers) {
        const auto * unit = m_player->GetUnits().Find(id);
        if (unit) {
            strength += std::max(unit->GetCombat(false), unit->GetRangedCombat());
        }
    }
    for (const auto & unit : desiredUnits) {
        strength += std::max(unit->GetCombat(false), unit->GetRangedCombat());
    }
    RecruitVector choices;
    choices.reserve(recruitFrom.size());
    for (const auto & unit : recruitFrom) {
        const auto * definition = GameCore::Definitions::GetUnitDefinitions().At(unsigned(unit->GetType()));
        const auto & roles = definition->GetAiInfoCollection();
        bool possibleUnit = false;
        if (unit && !unit->IsDelayedDeath()) {
            for (unsigned int i = 0; i < m_teamDef->Requirements.size(); ++i) {
                const auto & requirement = m_teamDef->Requirements[i];
                const auto matchingTypes = std::count_if(
                    roles.begin(), roles.end(), [&requirement](const GameCore::Definition::UnitAiInfo * const & role) {
                        return role->GetAiTypeHash() == requirement.UnitTagHash;
                    });
                if (matchingTypes != 0) {
                    if (requirement.MaxUnits >= 0 && m_perRequirement[i] >= requirement.MaxUnits) {
                        possibleUnit = false;
                        break;
                    }
                    if (requirement.MaxPercentage >= 0.0f) {
                        const float projected = static_cast<float>(m_perRequirement[i] + 1);
                        if (projected > requirement.MaxPercentage * static_cast<float>(members + 1)) {
                            possibleUnit = false;
                            break;
                        }
                    }
                    possibleUnit = true;
                } else if (requirement.MinPercentage > 0.0f && requirement.MinPercentage == 1.0f) {
                    possibleUnit = false;
                    break;
                }
            }
        }
        if (possibleUnit) choices.push_back(unit);
    }
    const auto & heroManager = GameCore::Game::HeroesManager::Get();
    while (strength < (advantageNeeded + GameCore::FixedPoint(enemyStrength)).AsInt() && choices.size() != 0) {
        int bestDistance = -1;
        bool hasHero = false;
        auto best = choices.begin();
        for (auto it = choices.begin(); it != choices.end(); ++it) {
            const bool isHero = heroManager.GetUnitHeroClassType((*it)->GetType()) != static_cast<GameCore::HeroClassTypes>(-1);
            const int distance = map->GetPlotDistance((*it)->GetLocation(), m_opPositions[0]);
            if (isHero || (!hasHero && (bestDistance < 0 || distance < bestDistance))) {
                bestDistance = distance;
                hasHero = isHero;
                best = it;
            }
        }
        strength += std::max((*best)->GetCombat(false), (*best)->GetRangedCombat());
        desiredUnits.push_back(*best);
        choices.erase(best);
    }
    if (desiredUnits.size() == 0 && log) {
        log->Message("%d, %d, %s, No recruits to match strength, , Enemy Str: %d / %3.1f, ",
                     GameCore::Context::Globals::GetGame()->GetCurrentGameTurn(), m_player->GetID(),
                     opName.c_str(), enemyStrength, advantageNeeded.AsFloat());
    }
    for (const auto & unit : desiredUnits) {
        for (auto it = recruitFrom.begin(); it != recruitFrom.end(); ++it) {
            if (*it == unit) {
                recruitFrom.erase(it);
                break;
            }
        }
        if (log) {
            log->Message("%d, %d, %s, Recruiting strength, , Enemy Str: %d / %3.1f, %s",
                         GameCore::Context::Globals::GetGame()->GetCurrentGameTurn(), m_player->GetID(),
                         opName.c_str(), enemyStrength, advantageNeeded.AsFloat(),
                         GameCore::Definitions::GetUnitDefinitions().At(unsigned(unit->GetType()))->GetUnitType());
        }
    }
    return strength >= (advantageNeeded + GameCore::FixedPoint(enemyStrength)).AsInt();
}

// Linux XP2 RVA 0x215e420
int OperationTeam::UpdateUnits(GameCore::IDType controllingTree, GameCore::FixedPoint enemyStrength,
                               const GameCore::Player::Instance * enemy, bool lockTeams, bool clearNewUnits) {
    if (!m_player) return 0;
    if (controllingTree != GameCore::IDType(-1)) {
        auto newEnd = std::remove_if(m_teamMembers.begin(), m_teamMembers.end(),
            [this, &controllingTree](const GameCore::IDType & id) {
                return !m_player->GetUnits().Find(id) || m_player->GetUnits().Find(id)->IsDelayedDeath() ||
                       m_player->GetUnits().Find(id)->GetAiController() != controllingTree;
            });
        m_teamMembers.resize(static_cast<unsigned int>(newEnd - m_teamMembers.begin()));
        if (clearNewUnits) m_newTeamMembers.clear();
    }
    m_perRequirement.assign(m_teamDef->Requirements.size(), 0);
    ::Types::Vector<bool, ::Types::LinearAlloc::Default<1, 0> > active;
    active.assign(m_teamDef->Requirements.size(), true);
    const bool wasReady = m_isReady;
    m_isReady = false;
    m_isAtMinimums = true;
    unsigned int strength = 0;
    for (auto id : m_teamMembers) {
        auto * unit = m_player->GetUnits().Find(id);
        if (unit) {
            strength += unit->GetCombat(false) > unit->GetRangedCombat()
                ? unit->GetCombat(false) : unit->GetRangedCombat();
            strength -= static_cast<unsigned int>(int(float(unit->GetDamage()) * 0.1f));
            const auto & roles = GameCore::Definitions::GetUnitDefinitions().At(unsigned(unit->GetType()))->GetAiInfoCollection();
            for (unsigned int i = 0; i < m_teamDef->Requirements.size(); ++i) {
                const auto & requirement = m_teamDef->Requirements[i];
                const auto matches = std::count_if(
                    roles.begin(), roles.end(), [&requirement](const GameCore::Definition::UnitAiInfo * const & role) {
                        return role->GetAiTypeHash() == static_cast<unsigned int>(requirement.UnitTagHash);
                    });
                if (matches != 0) {
                    if (requirement.ReconsiderUntilReady && !lockTeams && unit->GetFormation()->GetUnitCount() == 1) {
                        unit->SetAiController(GameCore::IDType(-1));
                    } else {
                        ++m_perRequirement[i];
                    }
                }
                if (requirement.UnitRequirementHash != -1) {
                    active[i] = false;
                    for (auto otherId : m_teamMembers) {
                        auto * member = m_player->GetUnits().Find(otherId);
                        if (!member) continue;
                        const auto & memberRoles = GameCore::Definitions::GetUnitDefinitions()
                            .At(unsigned(member->GetType()))->GetAiInfoCollection();
                        const auto dependencyMatches = std::count_if(
                            memberRoles.begin(), memberRoles.end(), [&requirement](
                                const GameCore::Definition::UnitAiInfo * const & role) {
                                return role->GetAiTypeHash() == static_cast<unsigned int>(requirement.UnitRequirementHash);
                            });
                        if (dependencyMatches != 0) {
                            active[i] = true;
                            break;
                        }
                    }
                }
            }
        }
    }

    const GameCore::UnitTypes previous = m_neededUnit;
    m_neededUnit = GameCore::UnitTypes(-1);
    const unsigned int memberCount = m_teamMembers.size();
    ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> > satisfied;
    ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> > missing;
    ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> > forbidden;
    for (unsigned int i = 0; i < m_teamDef->Requirements.size(); ++i) {
        const auto & requirement = m_teamDef->Requirements[i];
        if (!active[i]) continue;
        const int have = m_perRequirement[i];
        if (requirement.MinUnits >= 0) {
            m_isAtMinimums &= have >= requirement.MinUnits;
            if (have < requirement.MinUnits) missing.push_back(static_cast<unsigned int>(requirement.UnitTagHash));
            else satisfied.push_back(static_cast<unsigned int>(requirement.UnitTagHash));
        } else {
            m_isAtMinimums &= have >= int(requirement.MinPercentage * memberCount);
            if (static_cast<float>(have) < requirement.MinPercentage * memberCount)
                missing.push_back(static_cast<unsigned int>(requirement.UnitTagHash));
            else satisfied.push_back(static_cast<unsigned int>(requirement.UnitTagHash));
        }
        if (requirement.MaxUnits >= 0) {
            if (have >= requirement.MaxUnits) forbidden.push_back(static_cast<unsigned int>(requirement.UnitTagHash));
        } else if (static_cast<float>(have + 1) >
                   requirement.MaxPercentage * static_cast<float>(memberCount + 1)) {
            forbidden.push_back(static_cast<unsigned int>(requirement.UnitTagHash));
        }
    }
    if (m_isAtMinimums && m_teamDef->StrengthAdvantage != 0.0f) {
        const auto advantage = m_player->GetMilitaryAI().GetOperationAdvantage(
            GameCore::FixedPoint(m_teamDef->StrengthAdvantage), enemy, enemyStrength);
        if (static_cast<int>(strength) >= (advantage + enemyStrength).AsInt()) m_isReady = true;
    } else {
        m_isReady = m_isAtMinimums;
    }
    m_isFullStrength = m_isReady;
    if (m_isReady && m_teamDef->OngoingStrengthAdvantage != 0.0f) {
        const auto advantage = m_player->GetMilitaryAI().GetOperationAdvantage(
            GameCore::FixedPoint(m_teamDef->OngoingStrengthAdvantage), enemy, enemyStrength);
        m_isFullStrength = static_cast<int>(strength) >= (advantage + enemyStrength).AsInt();
    }
    if (previous != GameCore::UnitTypes(-1) && wasReady == m_isReady) {
        const auto desired = missing.size() ? missing : satisfied;
        if (m_player->GetGrandStrategicAI().GetUnitProduction().HasUnitTagHashes(previous, desired, forbidden))
            m_neededUnit = previous;
    }
    if (m_neededUnit == GameCore::UnitTypes(-1) || wasReady != m_isReady) {
        m_neededUnit = m_player->GetGrandStrategicAI().GetUnitProduction().GetBestUnitWith(
            missing.size() ? missing : satisfied, forbidden, enemy ? enemy->GetID() : GameCore::PlayerTypes(-1));
    }
    return static_cast<int>(strength);
}

// XP2 reevaluates the selected operand, including the combat getters.
#define OPERATION_MAX(a, b) ((a) > (b) ? (a) : (b))

// Linux XP2 RVA 0x21604b0
int OperationTeam::FindBattleLinesAgainst(GameCore::PlayerTypes enemyPlayer, const char * operationName) {
    if (!m_player) return 0;
    GameCore::Interfaces::ILogFile1 * log = GameCore::Context::Globals::GetLogging()->GetLogFile(
        GameCore::AI::Operation::Operation::AI_OPERATION_LOGGING);
    m_hasEnemiesNear = false;
    m_teamTargets.clear();
    m_endangeredMembers.clear();
    GameCore::AI::CivKnowledge::ArmyInfo enemyUnits;
    const auto & visibility = GameCore::Context::Globals::GetPlayerVisibility(m_player->GetID());
    const auto * map = GameCore::Context::Globals::GetMap();
    const auto & influence = m_player->GetInfluenceMap();
    const auto & targets = m_player->GetTargets();
    ::Types::Vector<GameCore::PlotCoord, ::Types::LinearAlloc::Default<1, 0> > enemyPositions;
    enemyPositions.reserve(m_teamMembers.size());
    m_localEnemyStrength = 0;
    m_localTeamStrength = 0;
    int sumX = 0;
    int sumY = 0;
    // XP2 records sumXTimesY at Operation.cpp:1068 and calls GetLocation again at line 1084.
    [[maybe_unused]] unsigned int sumXTimesY = 0;
    int memberCount = 0;
    for (auto id : m_teamMembers) {
        auto * unit = m_player->GetUnits().Find(id);
        bool countedForTeamStrength = false;
        if (!unit || unit->IsDelayedDeath()) continue;
        ++memberCount;
        const int hexX = GameCore::Map::Hexspace::PlotXToX(unit->GetLocation());
        sumX += hexX;
        sumY += unit->GetLocation().y;
        sumXTimesY += unsigned(hexX) * unsigned(unit->GetLocation().y);
        int incomingDamage = 0;
        for (const auto & target : targets) {
            const bool combatTarget = (target.TargetType >= GameCore::AI::TARGET_CIVILIAN &&
                                       target.TargetType <= GameCore::AI::TARGET_HIGH_PRIORITY_UNIT) ||
                                      target.TargetType == GameCore::AI::TARGET_ENEMY_COMBAT_DISTRICT ||
                                      target.TargetType == GameCore::AI::TARGET_ENEMY_PASSIVE_DISTRICT;
            if (combatTarget &&
                map->GetPlotDistance(unit->GetLocation(), target.Location) <=
                    int(2u * unsigned(unit->GetBaseMoves(GameCore::DomainTypes(-1))))) {
                if (!countedForTeamStrength) {
                    const auto * planner = unit->GetAiPlanner();
                    if (planner && planner->CanReach(target.Location, 1, unit->GetRange() > 0,
                                                      unsigned(unit->GetRange()), nullptr)) {
                        m_localTeamStrength +=
                            OPERATION_MAX(unit->GetCombat(false), unit->GetRangedCombat());
                        countedForTeamStrength = true;
                    }
                }
                const GameCore::Unit::Instance * targetUnit = nullptr;
                GameCore::District::Instance * district = nullptr;
                const auto owner = unit->GetOwner();
                bool supported = false;
                const unsigned int layer = unit->GetLocationLayer();
                // Linux XP2 RVA 0x21644b0
                auto hasNeighbors = [owner, &supported, map, layer](const GameCore::Map::Plot::Instance * plot) {
                    if (supported) return;
                    for (const auto & other : map->GetUnits().GetUnits(plot->GetLocation(), layer))
                        supported |= other.GetPlayer() == owner;
                };
                map->IterateRing(unit->GetPlot(), 1, hasNeighbors);

                if (target.TargetId.GetType() == GameCore::Player::ComponentID::UNIT) {
                    targetUnit = GameCore::Unit::CManager::GetUnit(target.TargetId);
                    if (targetUnit) {
                        const int distance = map->GetPlotDistance(targetUnit->GetLocation(), unit->GetLocation());
                        if (targetUnit->IsCombat() && !supported &&
                            (influence.GetInfluence(unit->GetLocation()) > 0 ||
                             target.TargetType == GameCore::AI::TARGET_HIGH_PRIORITY_UNIT) &&
                            (distance <= targetUnit->GetMaxMoves() || distance <= targetUnit->GetRange())) {
                            incomingDamage += GameCore::Rules::Combat::Get().CalculateUnitVsUnitDamage(
                                GameCore::FixedPoint(unit->GetCombat(false)), GameCore::FixedPoint(0),
                                GameCore::FixedPoint(OPERATION_MAX(targetUnit->GetCombat(false), targetUnit->GetRangedCombat())),
                                GameCore::FixedPoint(0), true);
                        }
                    }
                } else if (target.TargetId.GetType() == GameCore::Player::ComponentID::DISTRICT) {
                    district = GameCore::Context::Globals::GetPlayer(target.TargetId.GetOwner())
                                   .GetDistricts().Find(target.TargetId.GetID());
                    if (district && district->CanAttack() &&
                        map->GetPlotDistance(unit->GetLocation(), district->GetLocation()) <= district->GetAttackRange()) {
                        incomingDamage += GameCore::Rules::Combat::Get().CalculateDamage(
                            district, district->GetAttackStrength(false), unit, GameCore::FixedPoint(unit->GetCombat(false)),
                            GameCore::CombatTypes(0x2ec4ce4d), true);
                    }
                }

                if (std::find_if(m_teamTargets.begin(), m_teamTargets.end(),
                    [&target](const GameCore::AI::AiTarget & other) {
                        return other.TargetId == target.TargetId;
                    }) == m_teamTargets.end()) {
                    m_teamTargets.push_back(target);
                    enemyPositions.push_back(target.Location);
                    m_localEnemyStrength += targetUnit
                        ? OPERATION_MAX(targetUnit->GetCombat(false), targetUnit->GetRangedCombat())
                        : district ? district->GetAttackStrength(false).AsInt() : 0;
                }
            }
            if (std::find(m_endangeredMembers.begin(), m_endangeredMembers.end(), unit->GetID()) !=
                m_endangeredMembers.end()) continue;
            if (incomingDamage > 0 && !unit->IsCombat()) {
                if (unit->GetFormation()->GetUnitCount() == 1 && unit->GetPlot()->GetUnitCount() == 1)
                    m_endangeredMembers.push_back(unit->GetID());
            } else if (unit->GetDamage() + incomingDamage > unit->GetMaxDamage()) {
                m_endangeredMembers.push_back(unit->GetID());
            }
        }
    }
    if (memberCount == 0) return 0;
    const GameCore::PlotCoord teamCenter(sumX / memberCount, sumY / memberCount);
    m_opPositions[3] = GameCore::PlotCoord(GameCore::Map::Hexspace::XToPlotX(teamCenter.x, teamCenter.y), teamCenter.y);
    if (int(enemyPlayer) == -1 || m_player->IsAtWarWith(enemyPlayer)) {
        m_opPositions[5] = m_opPositions[1];
    } else {
        HEXVec cur(float(GameCore::Map::Hexspace::PlotXToX(m_opPositions[1])), float(m_opPositions[1].y));
        const HEXVec rally(float(GameCore::Map::Hexspace::PlotXToX(m_opPositions[0])), float(m_opPositions[0].y));
        HEXVec delta = cur - rally;
        const int steps = int(OPERATION_MAX(std::fabs(delta.x),
            OPERATION_MAX(std::fabs(delta.y), std::fabs(delta.x + delta.y))));
        // XP2 divides even for a coincident rally point. The loop below then skips movement.
        delta /= float(steps);
        auto rounded = Hex::RoundToInt(cur);
        const auto * plot = map->GetPlot(GameCore::Map::Hexspace::XToPlotX(rounded.i, rounded.j), rounded.j);
        m_opPositions[5] = m_opPositions[0];
        while (cur != rally && plot) {
            if (plot->GetOwner() == m_player->GetID() || plot->GetOwner() == static_cast<GameCore::PlayerTypes>(-1) ||
                m_player->GetDiplomacy().HasOpenBordersFrom(plot->GetOwner()) ||
                !GameCore::Context::Globals::GetPlayer(plot->GetOwner()).GetDiplomacy().CanEnforceBorders()) {
                m_opPositions[5] = plot->GetLocation();
                break;
            }
            cur -= delta;
            rounded = Hex::RoundToInt(cur);
            plot = map->GetPlot(GameCore::Map::Hexspace::XToPlotX(rounded.i, rounded.j), rounded.j);
        }
    }
    if (enemyPositions.size() == 0) return 0;
    m_hasEnemiesNear = true;
    sumX = 0;
    sumY = 0;
    for (auto position : enemyPositions) {
        sumX += unsigned(GameCore::Map::Hexspace::PlotXToX(position));
        sumY += unsigned(position.y);
    }
    const GameCore::PlotCoord enemyCenter(sumX / enemyPositions.size(), sumY / enemyPositions.size());
    m_opPositions[4] = GameCore::PlotCoord((teamCenter.x + enemyCenter.x) / 2, (teamCenter.y + enemyCenter.y) / 2);
    m_opPositions[4].x = GameCore::Map::Hexspace::XToPlotX(m_opPositions[4].x, m_opPositions[4].y);
    if (log) {
        log->Message("%d, %s, %d, , Battle line, %d:%d, %d endangered",
                     GameCore::Context::Globals::GetGame()->GetCurrentGameTurn(), operationName,
                     m_player->GetID(), m_opPositions[4].x, m_opPositions[4].y,
                     static_cast<int>(m_endangeredMembers.size()));
    }
    (void)enemyUnits;
    (void)visibility;
    return m_localEnemyStrength;
}

#undef OPERATION_MAX

// Linux XP2 RVA 0x21613c0
GameCore::PlotCoord & OperationTeam::GetUnitListLocation(uint list) {
    return m_memberStorageLocation[list < m_memberStorageLocation.size() ? list : 0];
}

// Linux XP2 RVA 0x21601c0
void OperationTeam::AssignToTeam(GameCore::Unit::Instance * unit) {
    if (std::find(m_teamMembers.begin(), m_teamMembers.end(), unit->GetID()) != m_teamMembers.end())
        return;
    m_teamMembers.push_back(unit->GetID());
    m_newTeamMembers.push_back(unit->GetID());
}

// Linux XP2 RVA 0x215e180
OperationTeam::OperationTeam()
    : m_player(nullptr), m_teamDef(nullptr), m_isAtMinimums(false), m_isReady(false),
      m_isFullStrength(false), m_neededUnit(UnitTypes::NO_UNIT), m_hasEnemiesNear(false) {}

// Linux XP2 RVA 0x215e350
bool OperationTeam::IsReady(const GameCore::Player::Instance * player, bool isEmergency) const {
    if (!isEmergency) return m_isReady;
    if (m_isReady) return m_isReady;
    const auto target = m_opPositions[OP_TARGET_POSITION];
    const auto& units = player->GetUnits();
    const auto& map = *Context::Globals::GetMap();
    for (auto id : m_teamMembers) {
        const auto* unit = units.Find(id);
        if (unit && map.GetPlotDistance(target, unit->GetLocation()) <= 3) return true;
    }
    return m_isReady;
}

// Linux XP2 RVA 0x2161310
int OperationTeam::AddUnitList() {
    // Slot zero is the fallback for out-of-range requests.
    if (!m_memberStorage.size()) {
        m_memberStorage.push_back();
        m_memberStorageLocation.push_back();
    }
    m_memberStorage.push_back();
    m_memberStorageLocation.push_back();
    return int(m_memberStorage.size() - 1);
}

// Linux XP2 RVA 0x215cd50
AutoVariableString OperationTeam::toString() const {
    AutoVariableString text;
    text.reserve(0x40);
    text.sprintf("%s ready, %s at mins, need %d, %s enemies near, %d enemy Str, %d my Str,  ",
        (m_isReady ? "is" : "not"), (m_isAtMinimums ? "is" : "not"), m_neededUnit,
        (m_hasEnemiesNear ? "are" : "no"), m_localEnemyStrength, m_localTeamStrength);
    for (int i = 0; i < 6; ++i) text.append_sprintf("pos %d=%d,%d, ", static_cast<int>(i), m_opPositions[i].x, m_opPositions[i].y);
    text.append_sprintf("%d team members: ", m_teamMembers.size());
    text << m_teamMembers;
    text.append_sprintf("Endangered: ");
    text << m_endangeredMembers;
    return text;
}

} // namespace GameCore::AI::Operation

// Linux XP2 RVA 0x215cd00
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::Operation::OperationTeam & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

namespace GameCore::AI::Operation {
OperationTeam::~OperationTeam() = default;
}

namespace GameCore::AI::Operation {

// Linux XP2 RVA 0x215dfc0
bool OperationConditionFunctions::MeetsCondition(uint conditionHash, const GameCore::AI::Operation::Operation * operation) {
    if (m_operationConditionFunctions.end() != m_operationConditionFunctions.find(conditionHash))
        return m_operationConditionFunctions[conditionHash](operation);
    return false;
}

// Linux XP2 RVA 0x215e170
void OperationConditionFunctions::Uninitialize() {
    m_operationConditionFunctions.clear();
}

// Linux XP2 RVA 0x215e0a0
void OperationConditionFunctions::Initialize() {
    auto slot = Message::Slot(this, &OperationConditionFunctions::IsCoastalTarget);
    const uint hash = Utilities::MakeHash("IsCoastalTarget");
    m_operationConditionFunctions[hash] = std::move(slot);
}

// Linux XP2 RVA 0x215e110
bool OperationConditionFunctions::IsCoastalTarget(const GameCore::AI::Operation::Operation* op) {
    if (op) {
        const GameCore::PlotCoord target = op->GetTargetPoint();
        const GameCore::Map::Plot::Instance* targetPlot = GameCore::Context::Globals::GetMap()->GetPlot(target);
        if (targetPlot && targetPlot->IsCoastalLand(-1)) return true;
    }
    return false;
}

OperationConditionFunctions::OperationConditionFunctions() = default;
}

// Linux XP2 RVA 0x215cc20
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::Operation::OperationTarget & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/OStream.inl"

namespace Serialization {

// Linux XP2 RVA 0x215bc20
OStream& operator<<(OStream& stream, const GameCore::AI::Operation::TeamRequirement& value) {
    const unsigned int version = 2;
    stream << version;
    stream << value.UnitTagHash;
    stream << value.UnitRequirementHash;
    stream << value.MinUnits;
    stream << value.MaxUnits;
    stream << value.MinPercentage;
    stream << value.MaxPercentage;
    stream << value.ReconsiderUntilReady;
    return stream;
}

} // namespace Serialization

namespace GameCore::AI::Operation {

// Linux XP2 RVA 0x215c8b0
void OperationTeam::Initialize(GameCore::Player::Instance * player, const GameCore::AI::Operation::TeamDefinition & def) {
    m_player = player;
    m_teamDef = &def;
}

// Linux XP2 RVA 0x215c8c0
void Operation::InitArchive() {
    const Player::ComponentID key{m_player ? m_player->GetID() : PlayerTypes::NO_PLAYER, m_controlId.get(), Player::ComponentID::AI_OPERATION};
    m_syncArchive.SetID(key.GetBits());
}

// Linux XP2 RVA 0x215cbc0
AutoVariableString OperationDef::toString() const {
    AutoVariableString text;
    text.reserve(0x40);
    text.sprintf("op %s", OpName.c_str());
    return text;
}

// Linux XP2 RVA 0x215cc70
AutoVariableString OperationTarget::toString() const {
    AutoVariableString text;
    text.reserve(0x40);
    text.sprintf("Enemy %d, Target %d, Loc %d,%d, ID %d",
        Enemy, TargetType, Location.x, Location.y, TargetId.GetID());
    return text;
}

// Linux XP2 RVA 0x215d610
GameCore::UnitTypes OperationTeam::GetNeededUnit() const {
    return m_neededUnit;
}

// Linux XP2 RVA 0x215dde0
bool OperationTeam::DoesUnitNeedFormation(GameCore::IDType unit, GameCore::IDType & partner, GameCore::PlotCoord & location) const {
    for (const FormationPairs & formation : m_formationPairs) {
        if (formation.FirstUnit == unit) {
            partner = formation.SecondUnit;
            location = formation.Location;
            return true;
        }
        if (formation.SecondUnit == unit) {
            partner = formation.FirstUnit;
            location = formation.Location;
            return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x215e040
OperationTarget::OperationTarget()
    : Enemy(PlayerTypes::NO_PLAYER), TargetType(AiTargetType::NO_AI_TARGET) {}

// Linux XP2 RVA 0x215e410
bool OperationTeam::IsFullStrengfth(const GameCore::Player::Instance *, bool) const {
    return m_isFullStrength;
}

// Linux XP2 RVA 0x2160260
bool OperationTeam::HasUnit(const GameCore::Unit::Instance * unit) const {
    return std::find(m_teamMembers.begin(), m_teamMembers.end(), unit->GetID()) != m_teamMembers.end();
}

// Linux XP2 RVA 0x21602d0
void OperationTeam::RemoveUnit(GameCore::IDType unitId) {
    m_teamMembers.erase(std::remove(m_teamMembers.begin(), m_teamMembers.end(), unitId), m_teamMembers.end());
}

} // namespace GameCore::AI::Operation
