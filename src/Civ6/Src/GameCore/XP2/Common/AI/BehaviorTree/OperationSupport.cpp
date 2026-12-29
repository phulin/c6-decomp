#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/SharedData.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/OperationSupport.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/NodeDataStructs.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::AI::Operation { class Operation; }
namespace GameCore::Unit { class Instance; }

#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Manager.h"
#include "CivTech/Libs/Types/Types_Vector.h"

namespace GameCore::AI::BehaviorTree {

class OpRecruitEvaluator : public GameCore::AI::Control::UnitEvaluator {
    GameCore::AI::Operation::Operation & m_operation;
    bool m_ongoingRecruitment;
    int m_range;
public:
    // XP2 declaration 0x2702b80
    OpRecruitEvaluator(GameCore::AI::Operation::Operation & op, bool ongoing, int range);
    // XP2 declaration 0x2702ee0
    virtual bool ChooseUnitsFrom(::Types::Vector<GameCore::Unit::Instance *, ::Types::LinearAlloc::Default<1, 0> > & availableUnits);
};

} // namespace GameCore::AI::BehaviorTree

#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Handle.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Factory.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Contracts.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitProduction.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_PlayerOperations.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Operations_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Operations_Types.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerOperations.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IDList.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.parts/BehaviorTree.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BoostSupport.parts/BoostSupport.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CivKnowledge.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CivArmyKnowledge.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.parts/CollectionIndexData.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Contract.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAiCongressSupport.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAiUnitEfficiency.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAiProjectModifiers.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAi.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Utilities_ListManagement.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.parts/Military.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/OperationTargetPoint.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/Operation.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/OperationEnemyPlayer.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/TradeKnowledge.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/AiTypes.parts/TriggeredTreeInfo.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Configuration.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EditGame.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Reconstruction/src/GameCore/Definition/DefinitionCollectionWithTypeIndexIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitCombatRange.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitSettlement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitMeleeStrength.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitEvangelize.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitMaintenance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitPseudoYield.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitProductionTraits.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitAiInfoCollection.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_BaseMessage.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.inl"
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
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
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
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate2.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/OStream.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/ConstHashTableForwardIterator.inl"
#include "CivTech/Libs/Types/Types_BitField.parts/DynamicBitField.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashTable.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashTableForwardIterator.inl"
#include "CivTech/Libs/Types/Types_Array.parts/StaticArray.inl"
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

namespace GameCore::AI::BehaviorTree {
inline OpRecruitEvaluator::OpRecruitEvaluator(GameCore::AI::Operation::Operation & op, bool ongoing, int range)
    : m_operation(op), m_ongoingRecruitment(ongoing), m_range(range) {}
}
namespace GameCore::AI::BehaviorTree {
inline bool OpRecruitEvaluator::ChooseUnitsFrom(
    ::Types::Vector<GameCore::Unit::Instance *, ::Types::LinearAlloc::Default<1, 0> > & availableUnits) {
    return m_operation.ChooseForRecruiting(availableUnits, m_ongoingRecruitment, m_range);
}
}

#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.h"
#include "CivTech/Libs/Serialization/Common/StreamOperators/Stream_TypesContainers.h"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.parts/CitySiteEvaluation.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CityTradeInfo.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CivKnowledge.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Contract.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Handle.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Contracts.parts/UnitRequestContract.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/EspionageManager.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAi.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/MayhemTracker.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.parts/Military.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/Operation.auto.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/ReligiousManager.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitProduction.parts/UnitProduction.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.auto.inl"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Player_Operations_Types.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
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
#include "Reconstruction/auto/Platform/Job.inl"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.inl"
#include "Reconstruction/src/ASL/StdLib/Sort.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/TPlotCoord2.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/GeographyAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.parts/Instance.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorEraseRange.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/OperationTeamMovement.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitPlanning_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAiType.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Movement.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/WaterDamageParameters.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.parts/CoordRange.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/UnitCommands/Unit_Commands_Paradrop.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Request.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_MoveTo.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/Math/Common/Math_Hex.parts/HEXVec_i.inl"
#include "CivTech/Libs/Math/Common/Math_Hex.parts/HEXVecConstructors.inl"
#include <algorithm>
#include <climits>
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/GrandStrategicUnitProduction.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/GrandStrategicRegions.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/OperationTeam.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/OperationTeamIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitPlanning_Manager.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAiType.parts/UnitAiType.inl"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Movement.parts/MovementAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/TradeParameters.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersCapture.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersTourism.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/CombatParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersUnitProduction.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/CostEscalation.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/OuterDefenseCooldown.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.parts/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.parts/Hexspace_Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstanceIsPlot.inl"
#include "Reconstruction/src/GameCore/Map/PlotIndex.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstancePlotXY.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/ContinentAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/FeatureAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/LandmassAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/RiverAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/ImprovementOwner.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/TerrainAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/UnitCount.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/RouteType.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.parts/UnitContainer.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Modifiers.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.parts/BaseHandler.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/Request.inl"
#include "CivTech/Libs/Types/Types_BlockAllocator.parts/BlockAllocator.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/CityPlanner.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/GrandStrategic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/OperationTeam.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitPlanning_Manager.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/VictoryStrategy.parts/VictoryStrategy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAiType.parts/UnitAiType.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Movement.parts/Movement.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParameters.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.parts/Boundaries.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.inl"
#include "Reconstruction/auto/GameCore/Map/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Location0.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_BaseHandler.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Request.parts/Command.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Request.parts/Request.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.parts/BaseHandler.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/Request.auto.inl"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include "CivTech/Libs/Math/Common/Math_Hex.parts/HEXVec_i.auto.inl"
#include "Reconstruction/inc/GameCore/Rules/Units/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Units.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_FormArmy.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_FormCorps.h"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Units_Shared.h"
#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitReplace.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/AliveIDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerTeams.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerLocalPlayer.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerMinorIDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Manager.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/DiplomacyPlayerAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/Diplomacy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/GrievanceDecay.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/CasusBelliData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/Diplomacy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.parts/DiplomacyBlackboard.auto.inl"

namespace GameCore::Unit { class Instance; }

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::AI::BehaviorTree {

class NavalEscortEvaluator : public GameCore::AI::Control::UnitEvaluator {
    uint m_escortsNeeded;
    GameCore::PlotCoord m_opCenter;
    int m_range;
public:
    // XP2 declaration 0x2702db0
    NavalEscortEvaluator(uint numNeeded, const GameCore::PlotCoord & center, int range);
    // XP2 declaration 0x2702f30
    virtual bool ChooseUnitsFrom(::Types::Vector<GameCore::Unit::Instance *, ::Types::LinearAlloc::Default<1, 0> > & availableUnits);
};

} // namespace GameCore::AI::BehaviorTree

#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_HarvestResource.h"

namespace GameCore::AI::BehaviorTree {
inline NavalEscortEvaluator::NavalEscortEvaluator(uint numNeeded, const GameCore::PlotCoord & center, int range)
    : m_escortsNeeded(numNeeded), m_opCenter(center), m_range(range) {}
}

#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_ExecuteScript.h"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26f9550
ACTION_STATE RecruitUnitsNode::Update(
    NodeData & data, ACTION_STATE currentState, bool,
    const GameCore::Player::Instance & owner, BehaviorTree & currentTree) {
    auto & myData = data.RecruitUnits;
    GameCore::AI::Operation::Operation * operation = currentTree.EditOperation();
    if (!operation) return ACTION_STATE::BT_ERROR;

    bool numUnitsChanged = false;
    if (currentState == ACTION_STATE::BT_READY) {
        GameCore::IdList myUnits;
        owner.GetAiControlManager().GetMyUnits(currentTree.GetControlId(), myUnits);
        if (int(myUnits.size()) != myData.LastNumUnits) {
            for (GameCore::IDType unitId : myUnits) {
                GameCore::Unit::Instance * unit = owner.GetUnits().Find(unitId);
                if (unit) operation->AssignToTeam(unit, 0);
            }
            numUnitsChanged = true;
            operation->UpdateUnits(false, false);
        }
        myData.LastNumUnits = int(myUnits.size());
        myData.UnitToMake = GameCore::UnitTypes(-1);
    }

    bool allowStealing = myData.AllowStealing.Get() ? *myData.AllowStealing.Get() : false;
    bool ongoing = myData.OperationInProgress.Get() ? *myData.OperationInProgress.Get() : false;
    bool allowCreation = myData.AllowCreation.Get() ? *myData.AllowCreation.Get() : true;
    int range = myData.AllowedRange.Get() ? *myData.AllowedRange.Get() : -1;

    GameCore::AI::BehaviorTree::OpRecruitEvaluator evaluator(*operation, ongoing, range);
    owner.GetAiControlManager().RecruitUnits(
        currentTree.GetRecruitPriority(), currentTree.GetControlId(), &evaluator,
        currentTree.GetPresentValue().AsInt(), allowStealing);

    GameCore::IdList myUnits;
    owner.GetAiControlManager().GetMyUnits(currentTree.GetControlId(), myUnits);
    myData.CurNumUnits = int(myUnits.size());
    for (GameCore::IDType unitId : myUnits) {
        GameCore::Unit::Instance * unit = owner.GetUnits().Find(unitId);
        if (unit) {
            unit->SetAIType(GameCore::AI::UnitProduction::DefaultUnitAi(
                static_cast<GameCore::UnitTypes>(unit->GetType())));
        }
    }

    if (numUnitsChanged || myData.CurNumUnits > myData.LastNumUnits) {
        operation->UpdateUnits(true, false);
    }

    GameCore::Interfaces::ILogFile1 * log =
        GameCore::Context::Globals::GetLogging()->GetLogFile(0x52137a3fu);
    if (log) {
        log->Message("%d, %d, %s, Operation Recruit, %d units, Recruited %d, Contract for: %s",
                     GameCore::Context::Globals::GetGame()->GetCurrentGameTurn(), owner.GetID(), operation->GetOpDef().OpName.c_str(),
                     myData.CurNumUnits, myData.CurNumUnits - myData.LastNumUnits,
                     operation->GetNeededUnit() != GameCore::UnitTypes(-1)
                         ? GameCore::Definitions::GetUnitDefinitions()
                               .At(static_cast<unsigned int>(operation->GetNeededUnit()))->GetUnitType()
                         : "NONE");
    }

    if (myData.RecruitedToReady) {
        if (myUnits.size() == 0) {
            if (myUnits.size() == 0) return ACTION_STATE::BT_FAILURE;
            if (!ongoing && !operation->IsReady()) myData.RecruitedToReady = false;
        }
    }

    bool hasContract = false;
    if (myData.UnitContract.Get()) {
        const GameCore::AI::Control::Handle contract =
            currentTree.GetContract(static_cast<unsigned int>(*myData.UnitContract.Get()));
        if (contract.get()) {
            if (contract->GetProgress() ==
                GameCore::AI::Control::Contract::ContractProgress::CP_FAILED) {
                return ACTION_STATE::BT_FAILURE;
            }
            hasContract = true;
            if (contract->GetProgress() ==
                GameCore::AI::Control::Contract::ContractProgress::CP_COMPLETED) {
                currentTree.RemoveContract(static_cast<unsigned int>(*myData.UnitContract.Get()));
            }
        }
    }

    if (allowCreation && operation->GetNeededUnit() != GameCore::UnitTypes(-1)) {
        myData.UnitToMake = operation->GetNeededUnit();
    }
    if (myData.RecruitedToReady || operation->IsReady() || ongoing) {
        myData.RecruitedToReady = true;
        return ACTION_STATE::BT_SUCCESS;
    } else if (!hasContract && (!allowCreation || myData.UnitToMake == GameCore::UnitTypes(-1))) {
        return ACTION_STATE::BT_FAILURE;
    }
    return ACTION_STATE::BT_RUNNING;
}

// Linux XP2 RVA 0x26f9ba0
void RecruitUnitsNode::Execute(
    NodeData & data, BehaviorTree & currentTree, Manager &, GameCore::Player::Instance & player) {
    auto & myData = data.RecruitUnits;

    if (!player.IsHuman() && myData.UnitToMake != GameCore::UnitTypes(-1) &&
        myData.UnitContract.Get()) {
        auto * unitContract = currentTree.GetContract(static_cast<unsigned int>(*myData.UnitContract.Get()))
                                 .As<GameCore::AI::Control::UnitRequestContract>();
        if (unitContract) {
            if (unitContract->GetProgress() !=
                    GameCore::AI::Control::Contract::ContractProgress::CP_ACCEPTED &&
                unitContract->GetProgress() !=
                    GameCore::AI::Control::Contract::ContractProgress::CP_IN_PROGRESS) {
                currentTree.RemoveContract(unitContract->GetId());
                unitContract = nullptr;
            } else if (unitContract->GetUnit() != myData.UnitToMake) {
                unitContract->CancelContract();
                currentTree.RemoveContract(unitContract->GetId());
                unitContract = nullptr;
            }
        }

        if (!unitContract) {
            int value = myData.RecruitValue.Get() ? *myData.RecruitValue.Get() : 0;
            GameCore::AI::Control::Handle contract =
                GameCore::Context::Globals::GetGame()->GetGlobalAi().GetControlFactory()
                    .CreateContract(GameCore::AI::Control::ContractType::CreateUnit);
            unitContract = contract.As<GameCore::AI::Control::UnitRequestContract>();
            if (!unitContract) return;
            const GameCore::UnitTypes unit = myData.UnitToMake;
            if (GameCore::Definitions::GetUnitDefinitions().At(static_cast<unsigned int>(unit))->GetBombard() > 0)
                value = int(3u * unsigned(value));

            contract = unitContract->Initialize(
                unit, player.GetID(), currentTree.GetControlId(),
                currentTree.GetRequestPriority(), value, GameCore::IDType(-1), true);
            int timeLimit;
            if (myData.TimeLimit.Get()) {
                timeLimit = *myData.TimeLimit.Get();
            } else {
                timeLimit = -1;
            }
            unitContract->SetTimeLimit(timeLimit);
            currentTree.ManageContract(contract);
            player.GetAiControlManager().SubmitContract(contract);
            *myData.UnitContract.Get() = int(contract->GetId());
        }
    }

    if (!player.IsHuman()) {
        bool allowLevying = myData.AllowLevying.Get() ? *myData.AllowLevying.Get() : false;
        GameCore::AI::Operation::Operation * operation = currentTree.EditOperation();
        if (allowLevying && !operation->IsFullStrength()) {
            const GameCore::AI::Military & military = player.GetMilitaryAI();
            const auto & costs = military.GetLevyCosts();
            const auto & values = military.GetLevyValues();
            const GameCore::Player::Influence & playerInfluence = player.GetInfluence();
            for (unsigned int i = 0; i < costs.size(); ++i) {
                if (values[i] > GameCore::FixedPoint(0) &&
                    values[i] + currentTree.GetPresentValue() > costs[i] &&
                    playerInfluence.CanLevyMilitary(GameCore::PlayerTypes(i))) {
                    GameCore::Player::Operations::Request request;
                    GameCore::Player::Operations::ParameterMap parameters;
                    parameters.SetVariant(
                        GameCore::Player::Operations::Parameters::PARAM_PLAYER_ONE, i);
                    GameCore::Player::Operations::Manager::MakeRequest(
                        player.GetID(), GameCore::Player::Operations::Types::LEVY_MILITARY,
                        parameters, &request);
                    if (GameCore::Player::Operations::Manager::CanStart(
                            player.GetID(), request, false, nullptr)) {
                        GameCore::Messages::PlayerOperation levyOperation(player.GetID(), request);
                        levyOperation.Execute();
                    }

                    for (GameCore::Unit::Instance & unit : player.EditUnits()) {
                        if (unit.IsLevied() && unit.GetOriginalOwner() == GameCore::PlayerTypes(i)) {
                            unit.SetAiController(currentTree.GetControlId());
                        }
                    }

                    GameCore::Interfaces::ILogFile1 * log =
                        GameCore::Context::Globals::GetLogging()->GetLogFile(0x52137a3fu);
                    if (log) {
                        log->Message("%d, %d, %s, Operation Recruit, LEVIED FROM %d",
                                     GameCore::Context::Globals::GetGame()->GetCurrentGameTurn(),
                                     player.GetID(), operation->GetOpDef().OpName.c_str(), i);
                    }
                    break;
                }
            }
        }
    }

    myData.UnitToMake = GameCore::UnitTypes(-1);
}

} // namespace GameCore::AI::BehaviorTree

// The equality operation is visible when XP2 instantiates inequality.
template bool GameCore::TPlotCoord2<int>::operator==(const GameCore::TPlotCoord2<int>&) const;

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26fa1d0
ACTION_STATE OperationMoveNode::Update(NodeData & data, const Player::Instance & owner, BehaviorTree & currentTree) {
    OperationMoveData & myData = data.OperationMove;
    myData.GoodPosition = false;
    Operation::Operation * op = currentTree.EditOperation();
    const Map::Instance * map = Context::Globals::GetMap();

    int groupingDistance = myData.InterUnitDistance.Get() ? *myData.InterUnitDistance.Get() : 1;
    int goalDistance = myData.NearestUnit.Get() ? *myData.NearestUnit.Get() : 0;
    if (goalDistance < 0) return ACTION_STATE::BT_ERROR;

    if (myData.LeaderAiType == static_cast<UnitAITypes>(0)) {
        myData.LeaderAiType = static_cast<UnitAITypes>(-1);
        if (myData.LeaderUnitTag.Get()) {
            uint leaderHash = myData.LeaderUnitTag.Get()
                ? Utilities::MakeHash(myData.LeaderUnitTag.Get()->c_str()) : static_cast<uint>(-1);
            const auto & aiTypes = Definitions::GetUnitAiTypeDefinitions();
            auto aiTypeRef = std::find_if(aiTypes.begin(), aiTypes.end(),
                [&leaderHash](const Definition::UnitAiType * const & aiType) {
                    return aiType->GetAiTypeHash() == leaderHash;
                });
            if (aiTypeRef != aiTypes.end())
                myData.LeaderAiType = static_cast<UnitAITypes>((*aiTypeRef)->GetCollectionIndex());
        }
    }

    bool nonverifyingLeader = false;
    if (!myData.VerifyRequestId) {
        for (auto & team : *op) myData.VerifyRequestId = team.AddUnitList();
    }
    if (!myData.RequestId) {
        for (auto & team : *op) myData.RequestId = team.AddUnitList();
    }

    bool isFirstTeam = true;
    for (auto & team : *op) {
        if (team.IsReady(&owner, op->IsEmergencyOperation()) && !team.size()) continue;

        // XP2 assumes that a supplied position indexes the operation points for this team.
        PlotCoord goal = team.GetOpPosition(myData.MovePosition.Get()
            ? static_cast<Operation::OPERATION_POINTS>(*myData.MovePosition.Get()) : Operation::OP_TARGET_POSITION);
        if (!goal.IsValid()) {
            return myData.MovePosition.Get() && *myData.MovePosition.Get() == Operation::OP_RALLY_POSITION
                ? ACTION_STATE::BT_SUCCESS : ACTION_STATE::BT_FAILURE;
        }

        IdList nonVerifyingUnits;
        if (myData.VerifyRequestId && team.HasUnitList(static_cast<uint>(myData.VerifyRequestId))) {
            nonVerifyingUnits = team.GetUnitList(static_cast<uint>(myData.VerifyRequestId));
            if (team.GetUnitListLocation(static_cast<uint>(myData.VerifyRequestId)) != goal)
                nonVerifyingUnits.clear();
        } else {
            for (unsigned int unitId : team) nonVerifyingUnits.push_back(unitId);
        }
        if (!myData.IgnoreNewRecruits.Get() || !*myData.IgnoreNewRecruits.Get()) {
            nonVerifyingUnits.push_back(team.GetNewUnits().data(), static_cast<unsigned int>(team.GetNewUnits().size()));
        }

        bool hasLeader = myData.LeaderAiType == UnitAITypes::NO_UNIT_AI;
        using UnitVector = ::Types::Vector<const Unit::Instance *, ::Types::LinearAlloc::Default<1, 0>>;
        UnitVector units;
        units.reserve(team.size());
        for (unsigned int unitId : team) {
            const Unit::Instance * unit = owner.GetUnits().Find(unitId);
            if (unit && !unit->GetMovementModifiers().CanParadrop()) {
                if (std::find(nonVerifyingUnits.begin(), nonVerifyingUnits.end(), unitId) != nonVerifyingUnits.end()) {
                    if (myData.LeaderAiType != UnitAITypes::NO_UNIT_AI &&
                        UnitProduction::HasUnitAiType(unit->GetType(), myData.LeaderAiType)) {
                        nonVerifyingUnits.erase(
                            std::remove(nonVerifyingUnits.begin(), nonVerifyingUnits.end(), unit->GetID()),
                            nonVerifyingUnits.end());
                        nonverifyingLeader = true;
                    }
                } else {
                    units.push_back(unit);
                }

                if (myData.LeaderAiType != UnitAITypes::NO_UNIT_AI &&
                    UnitProduction::HasUnitAiType(unit->GetType(), myData.LeaderAiType)) {
                    if (unit->GetLocation() != goal &&
                        Formation::Movement::TestMoveTo(unit->GetFormation(), goal, 0x14) == 0) {
                        if (myData.MovePosition.Get() && *myData.MovePosition.Get() != Operation::OP_TARGET_POSITION)
                            return ACTION_STATE::BT_SUCCESS;
                        bool hasGoodTarget = false;
                        if (op->HasBackupTarget()) {
                            op->SwitchToBackupTarget();
                            goal = op->GetTargetPoint();
                            hasGoodTarget = Formation::Movement::TestMoveTo(unit->GetFormation(), goal, 0) != 0;
                        }
                        if (!hasGoodTarget && myData.LeaderAiType == UnitAITypes::UNITAI_SETTLE && unit->GetPlot()) {
                            // XP2 expects the settler plot to have an area.
                            int currentArea = unit->GetPlot()->GetArea()->GetID();
                            if (owner.GetGrandStrategicAI().GetBestSettleLocationInArea(goal, currentArea) > 0 &&
                                Formation::Movement::TestMoveTo(unit->GetFormation(), goal, 0) != 0) {
                                op->SetTargetAndRallyPoints(goal, goal);
                                hasGoodTarget = true;
                            }
                        }
                        if (!hasGoodTarget) return ACTION_STATE::BT_FAILURE;
                    } else if (myData.MovePosition.Get() && *myData.MovePosition.Get() == Operation::OP_RALLY_POSITION) {
                        const PlotCoord targetPos = team.GetOpPosition(Operation::OP_TARGET_POSITION);
                        const HEXVec_i unitPosHex(Map::Hexspace::PlotXToX(unit->GetLocation()), unit->GetLocation().y);
                        const HEXVec_i goalPosHex(Map::Hexspace::PlotXToX(goal), goal.y);
                        const HEXVec_i targetPosHex(Map::Hexspace::PlotXToX(targetPos), targetPos.y);
                        if ((unitPosHex - goalPosHex).dot(goalPosHex - targetPosHex) < 0)
                            return ACTION_STATE::BT_SUCCESS;
                    }
                    hasLeader = true;
                }
            }
        }
        if (!currentTree.CanRecruit() && !hasLeader) return ACTION_STATE::BT_FAILURE;

        std::stable_sort(units.begin(), units.end(),
            [&map, &goal](const Unit::Instance * a, const Unit::Instance * b) {
                return map->GetPlotDistance(a->GetLocation(), goal) <
                       map->GetPlotDistance(b->GetLocation(), goal);
            });
        bool willReachThisTurn = false;
        if (units.size() && isFirstTeam) {
            myData.GoodPosition = map->GetPlotDistance(units[0]->GetLocation(), goal) <= goalDistance;
            willReachThisTurn = myData.GoodPosition;
            if (!myData.GoodPosition) {
                const Unit::Instance * unit = units[0];
                if (hasLeader) {
                    auto leader = std::find_if(units.begin(), units.end(), [&myData](const Unit::Instance * unit) {
                        return UnitProduction::HasUnitAiType(unit->GetType(), myData.LeaderAiType);
                    });
                    if (leader != units.end()) unit = *leader;
                }
                if (unit->GetAiPlanner() &&
                    unit->GetAiPlanner()->CanReach(goal, 1, true, static_cast<uint>(goalDistance), nullptr)) {
                    willReachThisTurn = true;
                }
            }
            if (!myData.GoodPosition && nonVerifyingUnits.size()) {
                IdList deadUnits;
                for (const unsigned int & unitId : nonVerifyingUnits) {
                    Unit::Instance * const nonVerifyingUnit = owner.GetUnits().Find(unitId);
                    if (!nonVerifyingUnit || nonVerifyingUnit->IsDelayedDeath()) {
                        deadUnits.push_back(unitId);
                    } else if (map->GetPlotDistance(nonVerifyingUnit->GetLocation(), goal) <= goalDistance) {
                        willReachThisTurn = myData.GoodPosition = true;
                        units.push_back(nonVerifyingUnit);
                    }
                }
                auto removePt = std::remove_if(nonVerifyingUnits.begin(), nonVerifyingUnits.end(),
                    [&](unsigned int unitId) {
                        return std::find(deadUnits.begin(), deadUnits.end(), unitId) != deadUnits.end();
                    });
                nonVerifyingUnits.erase(removePt, nonVerifyingUnits.end());
                if (myData.GoodPosition) {
                    std::stable_sort(units.begin(), units.end(),
                        [&map, &goal](const Unit::Instance * a, const Unit::Instance * b) {
                            return map->GetPlotDistance(a->GetLocation(), goal) <
                                   map->GetPlotDistance(b->GetLocation(), goal);
                        });
                    auto removePt = std::remove_if(nonVerifyingUnits.begin(), nonVerifyingUnits.end(),
                        [&](unsigned int unitId) {
                            return std::find_if(units.begin(), units.end(), [unitId](const Unit::Instance * unit) {
                                return unit->GetID() == unitId;
                            }) != units.end();
                        });
                    nonVerifyingUnits.erase(removePt, nonVerifyingUnits.end());
                }
            }
        } else if (nonVerifyingUnits.size()) {
            ::Types::Vector<Unit::Instance *, ::Types::LinearAlloc::Default<1, 0>> nonVerUnits;
            for (auto it = nonVerifyingUnits.begin(); it != nonVerifyingUnits.end(); ++it) {
                Unit::Instance * unit = owner.GetUnits().Find(*it);
                if (unit) nonVerUnits.push_back(unit);
            }
            if (nonVerUnits.size()) {
                std::stable_sort(nonVerUnits.begin(), nonVerUnits.end(),
                    [&map, &goal](const Unit::Instance * a, const Unit::Instance * b) {
                        return map->GetPlotDistance(a->GetLocation(), goal) <
                               map->GetPlotDistance(b->GetLocation(), goal);
                    });
                units.push_back(*nonVerUnits.begin());
                IDType promotedId = (*nonVerUnits.begin())->GetID();
                nonVerifyingUnits.erase(std::find_if(nonVerifyingUnits.begin(), nonVerifyingUnits.end(),
                    [promotedId](unsigned int id) { return id == promotedId; }));
                willReachThisTurn = myData.GoodPosition = map->GetPlotDistance(units[0]->GetLocation(), goal) <= goalDistance;
            }
        }

        if (myData.AlwaysRunning.Get() && *myData.AlwaysRunning.Get()) {
            myData.GoodPosition = false;
            return ACTION_STATE::BT_RUNNING;
        }
        if (!nonverifyingLeader && (willReachThisTurn || myData.GoodPosition) &&
            (!myData.MovePosition.Get() || *myData.MovePosition.Get() == Operation::OP_TARGET_POSITION))
            return ACTION_STATE::BT_SUCCESS;

        auto start = units.begin();
        auto connected = std::find_if_not(units.begin(), units.end(), [groupingDistance, goal, &map](const Unit::Instance * unit) {
            return map->GetPlotDistance(unit->GetLocation(), goal) <= groupingDistance;
        });
        const auto coherenceSort = [&start, &connected, &map](const Unit::Instance * a, const Unit::Instance * b) {
            int bestA = -1;
            for (auto it = start; it != connected; ++it) {
                const int distance = map->GetPlotDistance(a->GetLocation(), (*it)->GetLocation());
                if (bestA < 0 || distance <= bestA) bestA = distance;
            }
            int bestB = -1;
            for (auto it = start; it != connected; ++it) {
                const int distance = map->GetPlotDistance(b->GetLocation(), (*it)->GetLocation());
                if (bestB < 0 || distance <= bestB) bestB = distance;
            }
            return bestA < bestB;
        };
        const auto inFlock = [&start, &connected, &groupingDistance, &map](const Unit::Instance * unit) {
            for (auto it = start; it != connected; ++it) {
                if (map->GetPlotDistance(unit->GetLocation(), (*it)->GetLocation()) <= groupingDistance)
                    return true;
            }
            return false;
        };
        if (isFirstTeam && groupingDistance > 0) {
            while (start != connected) {
                const auto endIndex = std::distance(start, connected);
                ASL::StdLib::Sort::sort(connected, units.end(), coherenceSort);
                connected = start + endIndex;
                auto next = std::find_if_not(start, units.end(), inFlock);
                start = connected;
                connected = next;
            }
        }
        const uint numOutsideFlock = static_cast<uint>(std::distance(connected, units.end()));
        myData.GoodPosition &= !isFirstTeam || !groupingDistance || 2 * numOutsideFlock < units.size();
        if (team.HasUnitList(static_cast<uint>(myData.RequestId)))
            team.GetUnitList(static_cast<uint>(myData.RequestId)).clear();
        nonverifyingLeader = false;
        if (groupingDistance > 0 && nonVerifyingUnits.size()) {
            start = units.begin();
            auto nonVerifyingSort =
                [&start, &connected, &groupingDistance, &map, &owner](const unsigned int & unitId) {
                    const Unit::Instance * unit = owner.GetUnits().Find(unitId);
                    if (!unit) return true;
                    for (auto member = start; member != connected; ++member) {
                        if (*member && map->GetPlotDistance(unit->GetLocation(), (*member)->GetLocation()) <= groupingDistance)
                            return true;
                    }
                    return false;
                };
            auto removePt = std::remove_if(nonVerifyingUnits.begin(), nonVerifyingUnits.end(), nonVerifyingSort);
            for (auto it = removePt; it != nonVerifyingUnits.end(); ++it) {
                Unit::Instance * unit = owner.GetUnits().Find(*it);
                if (unit && map->GetPlotDistance(unit->GetLocation(), goal) <= goalDistance) {
                    myData.GoodPosition = true;
                    break;
                }
            }
            nonVerifyingUnits.erase(removePt, nonVerifyingUnits.end());
            if (myData.LeaderAiType != UnitAITypes::NO_UNIT_AI) {
                for (unsigned int & unitId : nonVerifyingUnits) {
                    Unit::Instance * unit = owner.GetUnits().Find(unitId);
                    if (unit && UnitProduction::HasUnitAiType(unit->GetType(), myData.LeaderAiType))
                        nonverifyingLeader = true;
                }
            }
            if (team.HasUnitList(static_cast<uint>(myData.VerifyRequestId)))
                team.GetUnitList(static_cast<uint>(myData.VerifyRequestId)) = nonVerifyingUnits;
            if (team.HasUnitListLocation(static_cast<uint>(myData.VerifyRequestId)))
                team.GetUnitListLocation(static_cast<uint>(myData.VerifyRequestId)) = goal;
        }
        isFirstTeam = false;
    }
    return !nonverifyingLeader && myData.GoodPosition ? ACTION_STATE::BT_SUCCESS : ACTION_STATE::BT_RUNNING;
}

// Linux XP2 RVA 0x26fbae0
void OperationMoveNode::Execute(NodeData & data, BehaviorTree & currentTree, Manager &, Player::Instance & player) {
    OperationMoveData & myData = data.OperationMove;
    Operation::OPERATION_POINTS movePoint = myData.MovePosition.Get()
        ? static_cast<Operation::OPERATION_POINTS>(*myData.MovePosition.Get()) : Operation::OP_RALLY_POSITION;
    const Map::Instance * map = Context::Globals::GetMap();
    const Operation::Operation * op = currentTree.GetOperation();

    for (const auto & team : *op) {
        for (unsigned int unitId : team) {
            Unit::Instance * unit = player.GetUnits().Find(unitId);
            if (unit && unit->HasPendingOperations()) Unit::Operations::Manager::Edit().Clear(unit);
        }
    }
    if ((op->IsReady() && myData.GoodPosition && myData.LeaderAiType == UnitAITypes::NO_UNIT_AI) ||
        player.IsHuman()) return;

    const bool moveThroughDanger = op->GetCombatStrength() >= op->GetTargetStrength();
    int groupingDistance = myData.InterUnitDistance.Get() ? *myData.InterUnitDistance.Get() : 1;
    for (const auto & team : *op) {
        const PlotCoord & point = team.GetOpPosition(movePoint);
        if (!point.IsValid()) continue;
        Interfaces::ILogFile1 * log = Context::Globals::GetLogging()->GetLogFile(0x52137a3f);

        IdList nonMovingUnits;
        if (myData.RequestId)
            nonMovingUnits = team.GetUnitList(static_cast<uint>(myData.RequestId));
        using UnitVector = ::Types::Vector<Unit::Instance *, ::Types::LinearAlloc::Default<1, 0>>;
        UnitVector mobileUnits;
        for (unsigned int unitId : team) {
            Unit::Instance * unit = player.GetUnits().Find(unitId);
            if (!unit || unit->IsDelayedDeath() || unit->GetMovesRemaining() == FixedPoint(0)) continue;
            if (std::find(nonMovingUnits.begin(), nonMovingUnits.end(), unitId) != nonMovingUnits.end()) {
                unit->FinishMoves();
                unit->SetProcessedTurn(true);
                if (!log) continue;
                log->Message("%d, %d, %s, Operation Move Nonmoving unit, %s, %d:%d",
                             Context::Globals::GetGame()->GetCurrentGameTurn(), player.GetID(),
                             op->GetOpDef().OpName.c_str(),
                             Definitions::GetUnitDefinitions().At(static_cast<unsigned int>(unit->GetType()))->GetUnitType(),
                             unit->GetLocation().x, unit->GetLocation().y);
            } else {
                mobileUnits.push_back(unit);
            }
        }
        std::stable_sort(mobileUnits.begin(), mobileUnits.end(), [&](const Unit::Instance * a, const Unit::Instance * b) {
            return map->GetPlotDistance(a->GetLocation(), point) < map->GetPlotDistance(b->GetLocation(), point);
        });
        for (Unit::Instance * unit : mobileUnits) {
            const AI::Planning::Instance * unitPlanning = unit->GetAiPlanner();
            const int pointX = point.x;
            const int pointY = point.y;
            const int mapWidth = map->GetGridWidth();
            const int mapHeight = map->GetGridHeight();
            const bool wrapX = map->IsWrapX();
            const bool wrapY = map->IsWrapY();
            const int goalX = Map::CoordRange(pointX, mapWidth, wrapX);
            const int goalY = Map::CoordRange(pointY, mapHeight, wrapY);
            PlotCoord goalPos = goalX >= 0 && goalY < mapHeight && goalX < mapWidth && goalY >= 0
                ? PlotCoord(goalX, goalY) : PlotCoord();
            int flags = 0x1000;
            if (!myData.CanExplore.Get() || !*myData.CanExplore.Get() || player.IsBarbarian())
                flags |= 1;
            if (Context::Globals::GetParameters()->PLOT_WATER_DAMAGE_BASE() > 0) flags |= 0x80;
            if (unit != nullptr && !unit->IsDelayedDeath()) {
                const Map::ComponentIDFixedVector & plotUnits = map->GetUnits().GetUnits(
                    point, unit->GetLocationLayer());
                if (!moveThroughDanger && (!unit->GetCombat(false) ||
                    unit->GetFormation()->IncludesUnitOfClass(FormationClassTypes::FORMATION_CLASS_CIVILIAN)))
                    flags |= 8;
                else if (!unit->GetCombat(false) && unit->GetFormation()->GetUnitCount() == 1) flags |= 8;
                if (unit->GetDomain() == DomainTypes::DOMAIN_LAND &&
                    !unit->GetFormation()->IncludesUnitOfClass(FormationClassTypes::FORMATION_CLASS_NAVAL)) flags |= 0x8000;
                int range = unit->GetFormation()->GetUnitCount() > 1 ||
                    UnitProduction::HasUnitAiType(unit->GetType(), myData.LeaderAiType) ? 0 : unit->GetRange();
                range = std::min(range, groupingDistance);
                if (unit->GetLocation() != goalPos &&
                    (!Unit::Placement::IsValidLocation(unit, goalPos, 0x40, nullptr, INT_MAX, {}) ||
                     Unit::Placement::HasVisibleEnemyUnit(player.GetID(), plotUnits) ||
                     Unit::Placement::GetFriendlyUnitsOfTypeCount(unit->GetFormation(), plotUnits, false))) {
                    range = std::max(range, 1);
                } else if (groupingDistance > 0 && myData.LeaderAiType != static_cast<UnitAITypes>(-1) &&
                           unit->GetFormation()->GetUnitCount() == 1 &&
                           !UnitProduction::HasUnitAiType(unit->GetType(), myData.LeaderAiType)) {
                    range = std::max(range, 1);
                }

                const PlotCoord originalGoalPos = goalPos;
                if (!unitPlanning || !unitPlanning->CanReach(point, 2, false, static_cast<uint>(range), &goalPos) ||
                    (map->GetPlot(goalPos)->GetRegion() && map->GetPlot(point)->GetRegion() &&
                     map->GetPlot(goalPos)->GetRegion()->GetID() != map->GetPlot(point)->GetRegion()->GetID())) {
                    if (range > 0) {
                        goalPos = originalGoalPos;
                        int closestValidDistance = -1;
                        const IDType goalRegion = map->GetPlot(goalPos)->GetRegion() ?
                            map->GetPlot(goalPos)->GetRegion()->GetID() : static_cast<IDType>(-1);
                        bool hasGoalInRegion = false;
                        // Linux XP2 RVA 0x2702910
                        const auto validLocationFcn = [&closestValidDistance, &hasGoalInRegion, &map, &goalPos,
                                                   goalRegion, unit](const Map::Plot::Instance * candidate) {
                            const bool candidateInRegion =
                                candidate->GetRegion() && candidate->GetRegion()->GetID() == goalRegion;
                            if (closestValidDistance != -1 &&
                                !(candidateInRegion == hasGoalInRegion &&
                                  map->GetPlotDistance(unit->GetLocation(), candidate->GetLocation()) < closestValidDistance) &&
                                !(candidateInRegion && !hasGoalInRegion)) return;
                            if (unit->GetPlot() != candidate) {
                                const Map::ComponentIDFixedVector & candidateUnits =
                                    map->GetUnits().GetUnits(candidate->GetLocation(), unit->GetLocationLayer());
                                for (Player::ComponentID other : candidateUnits) {
                                    if (other.GetPlayer() == unit->GetOwner() &&
                                    !unit->GetFormation()->CanAddUnit(other.GetID())) return;
                                }
                            }
                            if (!Unit::Placement::IsValidLocation(unit, candidate->GetLocation(), 0, nullptr, INT_MAX, {})) return;
                            closestValidDistance = map->GetPlotDistance(unit->GetLocation(), candidate->GetLocation());
                            goalPos = candidate->GetLocation();
                            hasGoalInRegion = candidateInRegion;
                        };
                        map->IterateNeighbors(goalPos, static_cast<uint>(range), validLocationFcn);
                        if (!goalPos.IsValid()) {
                            goalPos = point;
                            flags |= 0x10;
                        }
                    }
                }

                const PlotCoord startPosition = unit->GetLocation();
                unit->SetProcessedTurn(true);
                if (unit->GetMovementModifiers().CanParadrop() && unit->GetFormation()->GetUnitCount() == 1 && unitPlanning &&
                    !unitPlanning->CanReach(point, 2, false, static_cast<uint>(range), nullptr)) {
                    Unit::Commands::Request paradropRequest;
                    Unit::Commands::ResultsType results;
                    Unit::Commands::Paradrop::MakeRequests(PlotCoord(), &paradropRequest);
                    if (Unit::Commands::Manager::Edit().CanStart(unit, paradropRequest, false, &results)) {
                        const uint targetArrayId = 0x7341ab55;
                        const int * const & targetPlots = results.GetVariant(targetArrayId).GetAs<int>();
                        int numTargetPlots = results.GetVariant(targetArrayId).GetElementCount();
                        int goalIndex = map->GetPlot(goalPos) ? map->GetPlot(goalPos)->GetIndex() : -1;
                        int bestRange = -1;
                        int bestPlot = -1;
                        for (int i = 0; i < numTargetPlots; ++i) {
                            const int & currentTarget = targetPlots[i];
                            int distToGoal = map->GetPlotDistance(goalIndex, currentTarget);
                            if (bestRange < 0 || distToGoal < bestRange) {
                                bestPlot = currentTarget;
                                bestRange = distToGoal;
                            }
                        }
                        if (bestPlot >= 0) {
                            PlotCoord setLocation = map->GetPlot(bestPlot)->GetLocation();
                            Unit::Commands::Paradrop::MakeRequests(setLocation, &paradropRequest);
                            Unit::Commands::Manager::Edit().Execute(unit, paradropRequest);
                        }
                    }
                } else {
                    Unit::Operations::Manager::Edit().Add(
                        unit, Unit::Operations::MoveTo::MakeRequest(goalPos.x, goalPos.y, flags),
                        Unit::Operations::USE_REQUEST);
                }
                if (log) {
                    log->Message("%d, %d, %s, Operation Move, %s, %d:%d, %d:%d, %d:%d",
                                 Context::Globals::GetGame()->GetCurrentGameTurn(), player.GetID(),
                                 op->GetOpDef().OpName.c_str(),
                                 Definitions::GetUnitDefinitions().At(static_cast<unsigned int>(unit->GetType()))->GetUnitType(),
                                 startPosition.x, startPosition.y, goalPos.x, goalPos.y,
                                 unit->GetLocation().x, unit->GetLocation().y);
                }
            }
        }
    }
}

// Linux XP2 RVA 0x26fc9a0
ACTION_STATE OperationMakeFormation::Update(NodeData &, const Player::Instance &, BehaviorTree & currentTree) {
    if (!currentTree.GetOperation()) return ACTION_STATE::BT_ERROR;
    return ACTION_STATE::BT_SUCCESS;
}

// Linux XP2 RVA 0x26fc9d0
void OperationMakeFormation::Execute(NodeData &, BehaviorTree & currentTree, Manager &, Player::Instance & player) {
    const Map::Instance * map = Context::Globals::GetMap();
    const Operation::Operation * op = currentTree.GetOperation();
    Interfaces::ILogFile1 * log = Context::Globals::GetLogging()->GetLogFile(0x52137a3fu);

    for (const Operation::OperationTeam & team : *op) {
        for (const unsigned int & unitId : team) {
            Unit::Instance * unit = player.GetUnits().Find(unitId);
            if (!unit || unit->IsDelayedDeath() || !unit->IsCombat()) continue;
            if (!(unit->GetMovesRemaining() > FixedPoint(0))) continue;
            if (unit->GetMilitaryFormation() == MilitaryFormationTypes::ARMY_MILITARY_FORMATION) continue;
            if (!Rules::Units::Get().CanFormMilitaryFormation(
                    player.GetID(), unit->GetDomain(),
                    unit->GetMilitaryFormation() == MilitaryFormationTypes::STANDARD_MILITARY_FORMATION
                        ? MilitaryFormationTypes::CORPS_MILITARY_FORMATION
                        : MilitaryFormationTypes::ARMY_MILITARY_FORMATION,
                    nullptr)) continue;

            PlotCoord bestLocation;
            int bestDistance = -1;
            for (const unsigned int & otherId : team) {
                if (otherId != unitId) {
                    const Unit::Instance * other = player.GetUnits().Find(otherId);
                    if (other && other->GetType() == unit->GetType() &&
                        other->GetMilitaryFormation() <= unit->GetMilitaryFormation()) {
                        const int distance = map->GetPlotDistance(unit->GetLocation(), other->GetLocation());
                        if (bestDistance < 0 || distance < bestDistance) {
                            bestLocation = other->GetLocation();
                            bestDistance = distance;
                        }
                    }
                }
            }
            if (!bestLocation.IsValid()) continue;

            if (bestDistance >= 2) {
                PlotCoord goal;
                PlotCoord startPos = unit->GetLocation();
                if (unit->GetAiPlanner()->CanReach(bestLocation, 2, false, 1, &goal) && goal.IsValid()) {
                    Unit::Operations::Request request = Unit::Operations::MoveTo::MakeRequest(goal.x, goal.y, 0);
                    Unit::Operations::Manager::Edit().Add(unit, request, Unit::Operations::USE_REQUEST);
                    log->Message("%d, %d, %s, Operation Make Formation MOVE, %d %d, %d %d",
                                 Context::Globals::GetGame()->GetCurrentGameTurn(), player.GetID(),
                                 op->GetOpDef().OpName.c_str(), startPos.x, startPos.y,
                                 unit->GetLocation().x, unit->GetLocation().y);
                }
                if (map->GetPlotDistance(unit->GetLocation(), bestLocation) == 1) {
                    Unit::Commands::Request request;
                    if (unit->GetMilitaryFormation() == MilitaryFormationTypes::STANDARD_MILITARY_FORMATION) {
                        Unit::Commands::FormCorps::MakeRequests(player.GetID(), unit->GetID(), &request);
                        log->Message("%d, %d, %s, Operation Make Formation FORM CORPS",
                                     Context::Globals::GetGame()->GetCurrentGameTurn(), player.GetID(),
                                     op->GetOpDef().OpName.c_str());
                    } else {
                        Unit::Commands::FormArmy::MakeRequests(player.GetID(), unit->GetID(), &request);
                        log->Message("%d, %d, %s, Operation Make Formation FORM ARMY",
                                     Context::Globals::GetGame()->GetCurrentGameTurn(), player.GetID(),
                                     op->GetOpDef().OpName.c_str());
                    }
                    if (Unit::Commands::Manager::Edit().CanStart(unit, request, false, nullptr))
                        Unit::Commands::Manager::Edit().Start(unit, request);
                }
            }
            unit->SetProcessedTurn(true);
        }
    }
}

} // namespace GameCore::AI::BehaviorTree

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Formation.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Containers.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/UnitID.auto.inl"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26fcfa0
ACTION_STATE OperationNavalEscort::Update(NodeData & data, const Player::Instance & owner, BehaviorTree & currentTree) {
    OperationNavalEscortData & myData = data.OperationNavalEscort;
    Operation::Operation * op = currentTree.EditOperation();
    if (!op) return ACTION_STATE::BT_FAILURE;

    myData.EscortsNeeded = 0;
    myData.EscortsRecruited = 0;
    int extraLandUnits = 0;
    Unit::InstanceArray formationUnits;
    for (const Operation::OperationTeam & team : *op) {
        for (const unsigned int & unitId : team) {
            const Unit::Instance * unit = owner.GetUnits().Find(unitId);
            if (!unit || unit->IsDelayedDeath()) continue;
            if (unit->GetDomain() == DomainTypes::DOMAIN_LAND && unit->IsEmbarked()) {
                unit->GetFormation()->GetUnits(&formationUnits);
                int landUnits = 0;
                int seaUnits = 0;
                for (const Unit::Instance * member : formationUnits) {
                    if (member->GetDomain() == DomainTypes::DOMAIN_LAND) ++landUnits;
                    else if (member->GetDomain() == DomainTypes::DOMAIN_SEA) ++seaUnits;
                }
                if (seaUnits == 0) {
                    ++myData.EscortsNeeded;
                    if (landUnits > 1) extraLandUnits += landUnits - 1;
                }
            } else if (unit->GetDomain() == DomainTypes::DOMAIN_SEA && unit->GetFormation()->GetUnitCount() == 1) {
                --myData.EscortsNeeded;
            }
        }
    }

    myData.EscortsNeeded -= extraLandUnits;
    if (myData.EscortsNeeded > 0) {
        IdList myUnits;
        owner.GetAiControlManager().GetMyUnits(currentTree.GetControlId(), myUnits);
        const int unitsBefore = myUnits.size();
        NavalEscortEvaluator evaluator(myData.EscortsNeeded, op->GetTargetPoint(), -1);
        owner.GetAiControlManager().RecruitUnits(currentTree.GetRecruitPriority(), currentTree.GetControlId(), &evaluator,
                                                 currentTree.GetPresentValue().AsInt(), false);
        owner.GetAiControlManager().GetMyUnits(currentTree.GetControlId(), myUnits);
        myData.EscortsRecruited = myUnits.size() - unitsBefore;
    }
    return ACTION_STATE::BT_SUCCESS;
}

// Linux XP2 RVA 0x26fd370
void OperationNavalEscort::Execute(NodeData & data, BehaviorTree & currentTree, Manager &, Player::Instance & player) {
    OperationNavalEscortData & myData = data.OperationNavalEscort;
    const Operation::OPERATION_POINTS movePoint = myData.MovePosition.Get()
        ? static_cast<Operation::OPERATION_POINTS>(*myData.MovePosition.Get()) : Operation::OP_TARGET_POSITION;
    const Map::Instance * map = Context::Globals::GetMap();
    const Operation::Operation * op = currentTree.GetOperation();
    if (player.IsHuman()) return;

    const PlotCoord & target = op->begin()->GetOpPosition(movePoint);
    IdList myUnits;
    player.GetAiControlManager().GetMyUnits(currentTree.GetControlId(), myUnits);
    ::Types::Vector<Unit::Instance *, ::Types::LinearAlloc::Default<1, 0>> freeEscorts;
    freeEscorts.reserve(myUnits.size());
    ::Types::Vector<Unit::Instance *, ::Types::LinearAlloc::Default<1, 0>> busyEscorts;
    busyEscorts.reserve(myUnits.size());
    ::Types::Vector<Unit::Instance *, ::Types::LinearAlloc::Default<1, 0>> unescorted;
    unescorted.reserve(myUnits.size());

    bool needsEscort = false;
    for (const unsigned int & unitId : myUnits) {
        Unit::Instance * unit = player.GetUnits().Find(unitId);
        if (!unit || unit->IsDelayedDeath()) continue;
        if (unit->GetDomain() == DomainTypes::DOMAIN_SEA) {
            if (unit->GetFormation()->GetUnitCount() > 1) busyEscorts.push_back(unit);
            else freeEscorts.push_back(unit);
        } else if (unit->GetDomain() == DomainTypes::DOMAIN_LAND && unit->IsEmbarked()) {
            if (unit->GetFormation()->GetDomain() != DomainTypes::DOMAIN_SEA) {
                needsEscort = true;
                if (unit->GetFormation()->GetDomain() != DomainTypes::DOMAIN_SEA) unescorted.push_back(unit);
            }
        }
    }
    if (!needsEscort) {
        for (const auto & unit : freeEscorts) unit->SetAiController(UINT32_MAX);
    }

    for (const auto & unit : busyEscorts) {
        if (unit->GetMovesRemaining() > FixedPoint(0)) {
            Unit::Operations::Request request = Unit::Operations::MoveTo::MakeRequest(target.x, target.y, 0);
            Unit::Operations::Manager::Edit().Add(unit, request, Unit::Operations::USE_REQUEST);
            if (unit->GetFormation()->GetUnitCount() == 1 && unit->GetMovesRemaining() > FixedPoint(0))
                freeEscorts.push_back(unit);
        }
    }

    for (const auto & unit : unescorted) {
        int escortDistance = 0;
        Unit::Instance * escort = nullptr;
        for (const auto & candidate : freeEscorts) {
            const int distance = map->GetPlotDistance(unit->GetLocation(), candidate->GetLocation());
            if (!escort || distance < escortDistance) {
                escort = candidate;
                escortDistance = distance;
            }
        }
        if (escort) {
            Unit::Operations::Request request =
                Unit::Operations::MoveTo::MakeRequest(unit->GetLocation().x, unit->GetLocation().y, 0);
            Unit::Operations::Manager::Edit().Add(escort, request, Unit::Operations::USE_REQUEST);
            if (escort->GetLocation() == unit->GetLocation()) {
                Unit::Commands::Request enterFormation;
                Unit::Commands::EnterFormation::MakeRequests(escort->GetComponentID(), &enterFormation);
                if (Unit::Commands::Manager::Edit().CanStart(escort, enterFormation, false, nullptr))
                    Unit::Commands::Manager::Edit().Execute(escort, enterFormation);
            }
            if (unit->GetFormation()->GetMovesRemaining() > FixedPoint(0)) {
                if (unit->GetLocation() != escort->GetLocation()) {
                    request = Unit::Operations::MoveTo::MakeRequest(escort->GetLocation().x, escort->GetLocation().y, 8);
                    Unit::Operations::Manager::Edit().Add(unit, request, Unit::Operations::USE_REQUEST);
                    if (escort->GetLocation() == unit->GetLocation()) {
                        Unit::Commands::Request enterFormation;
                        Unit::Commands::EnterFormation::MakeRequests(unit->GetComponentID(), &enterFormation);
                        if (Unit::Commands::Manager::Edit().CanStart(unit, enterFormation, false, nullptr))
                            Unit::Commands::Manager::Edit().Execute(unit, enterFormation);
                    }
                }
                request = Unit::Operations::MoveTo::MakeRequest(
                    target.x, target.y, unit->GetFormation()->GetDomain() == DomainTypes::DOMAIN_SEA ? 0 : 8);
                Unit::Operations::Manager::Edit().Add(unit, request, Unit::Operations::USE_REQUEST);
            }
        }
    }
}

// Linux XP2 RVA 0x26fdac0
GameCore::AI::BehaviorTree::ACTION_STATE OperationChangeTarget::Update(
    GameCore::AI::BehaviorTree::NodeData & data,
    const GameCore::Player::Instance & owner,
    GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
    auto & myData = data.OperationChangeTarget;
    myData.Fighting = myData.SwapTarget = false;

    auto * op = currentTree.EditOperation();
    auto * log = GameCore::Context::Globals::GetLogging()->GetLogFile(0x52137a3fu);

    if (!op->IsTargetValid(false) ||
        (myData.AlwaysSwap.Get() && *myData.AlwaysSwap.Get() && op->HasBackupTarget())) {
        myData.SwapTarget = op->HasBackupTarget();
        if (log) {
            log->Message("%d, %d, %s, Operation Change Target INVALID, %s",
                         GameCore::Context::Globals::GetGame()->GetCurrentGameTurn(),
                         owner.GetID(), op->GetOpDef().OpName.c_str(),
                         myData.SwapTarget ? "Changing to backup" : "No backup");
        }
        if (myData.SwapTarget) {
            op->SwitchToBackupTarget();
            return ACTION_STATE::BT_SUCCESS;
        }
        return ACTION_STATE::BT_FAILURE;
    }

    if (myData.FailOnInvalid.Get() && *myData.FailOnInvalid.Get() &&
        !op->MeetsMinimumRequirements()) {
        if (log) {
            log->Message("%d, %d, %s, Operation Change Target INVALID TEAM",
                         GameCore::Context::Globals::GetGame()->GetCurrentGameTurn(),
                         owner.GetID(), op->GetOpDef().OpName.c_str());
        }
        return ACTION_STATE::BT_FAILURE;
    }

    if (myData.RequiredAiTag.Get()) {
        unsigned int leaderHash;
        if (myData.RequiredAiTag.Get()) {
            leaderHash = GameCore::Utilities::MakeHash(myData.RequiredAiTag.Get()->c_str());
        } else {
            leaderHash = UINT32_MAX;
        }
        GameCore::UnitAITypes requiredType = static_cast<GameCore::UnitAITypes>(-1);
        const auto & aiTypes = GameCore::Definitions::GetUnitAiTypeDefinitions();
        const auto aiTypeRef = std::find_if(aiTypes.begin(), aiTypes.end(),
            [&leaderHash](const GameCore::Definition::UnitAiType * const & type) {
                return type->GetAiTypeHash() == leaderHash;
            });
        if (aiTypeRef != aiTypes.end())
            requiredType = GameCore::UnitAITypes((*aiTypeRef)->GetCollectionIndex());

        bool hasRequiredUnit = false;
        for (const auto & team : *op) {
            for (const auto & unitId : team) {
                auto * unit = owner.GetUnits().Find(unitId);
                if (!unit) continue;
                if (!owner.GetGrandStrategicAI().GetUnitProduction().HasUnitAiType(
                        unit->GetType(), requiredType)) continue;
                hasRequiredUnit = true;
                if (unit->GetAiPlanner() &&
                    unit->GetAiPlanner()->CanReach(op->GetTargetPoint(), 1, true, 0, nullptr))
                    return ACTION_STATE::BT_SUCCESS;
            }
        }
        if (!hasRequiredUnit) {
            if (log) {
                log->Message("%d, %d, %s, Operation Change Target MISSING REQURED UNIT",
                             GameCore::Context::Globals::GetGame()->GetCurrentGameTurn(),
                             owner.GetID(), op->GetOpDef().OpName.c_str());
            }
            return ACTION_STATE::BT_FAILURE;
        }
    }

    const GameCore::Player::Instance * const enemyPlayer =
        op->GetEnemyPlayer() == GameCore::PlayerTypes(-1) ? nullptr :
        &GameCore::Player::Manager::GetInstance().GetPlayer(op->GetEnemyPlayer());

    const auto swapAdvantage = owner.GetMilitaryAI().GetOperationAdvantage(
        myData.StrengthWithBackup.Get() ? *myData.StrengthWithBackup.Get() : GameCore::FixedPoint(0),
        enemyPlayer, GameCore::FixedPoint(op->GetTargetStrength()));
    const auto failAdvantage = owner.GetMilitaryAI().GetOperationAdvantage(
        myData.StrengthForFailure.Get() ? *myData.StrengthForFailure.Get() : GameCore::FixedPoint(-1),
        enemyPlayer, GameCore::FixedPoint(op->GetTargetStrength()));

    if (op->GetTargetStrength() <= 0) return ACTION_STATE::BT_SUCCESS;

    const int combatStrength = op->GetCombatStrength();
    const int swapAdjustment = swapAdvantage.AsInt();
    if (combatStrength < op->GetTargetStrength() + swapAdjustment && op->HasBackupTarget()) {
        myData.SwapTarget = true;
        if (log) {
            log->Message("%d, %d, %s, Operation Change Target WEAK, %s",
                         GameCore::Context::Globals::GetGame()->GetCurrentGameTurn(),
                         owner.GetID(), op->GetOpDef().OpName.c_str(),
                         myData.SwapTarget ? "Changing to backup" : "No backup");
        }
        op->SwitchToBackupTarget();
        return ACTION_STATE::BT_SUCCESS;
    }

    if (!op->HasBackupTarget()) {
        const int failedCombatStrength = op->GetCombatStrength();
        const int failAdjustment = failAdvantage.AsInt();
        if (failedCombatStrength < op->GetTargetStrength() + failAdjustment) {
            if (log) {
                log->Message("%d, %d, %s, Operation Change Target TOO WEAK",
                             GameCore::Context::Globals::GetGame()->GetCurrentGameTurn(),
                             owner.GetID(), op->GetOpDef().OpName.c_str());
            }
            return ACTION_STATE::BT_FAILURE;
        }
    }
    return ACTION_STATE::BT_SUCCESS;
}

// Linux XP2 RVA 0x26fe1f0
void OperationChangeTarget::Execute(GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::BehaviorTree & currentTree, GameCore::AI::BehaviorTree::Manager &, GameCore::Player::Instance &) {
    currentTree.GetOperation();
}

// Linux XP2 RVA 0x26fe440
GameCore::AI::BehaviorTree::ACTION_STATE OperationIsReadyNode::Update(GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::ACTION_STATE, bool, const GameCore::Player::Instance &, GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
    auto* operation = currentTree.EditOperation();
    if (!operation) return ACTION_STATE::BT_ERROR;
    return operation->IsReady() ? ACTION_STATE::BT_SUCCESS : ACTION_STATE::BT_FAILURE;
}

// Linux XP2 RVA 0x26fe4b0
void OperationIsReadyNode::Execute(GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::BehaviorTree & currentTree, GameCore::AI::BehaviorTree::Manager &, GameCore::Player::Instance &) {
    currentTree.GetOperation();
}

} // namespace GameCore::AI::BehaviorTree

namespace GameCore::AI {
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_SURPRISE_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DENOUNCE;
}

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26fe4c0
ACTION_STATE OperationDiplomacy::Update(NodeData & data, const Player::Instance & owner, BehaviorTree & currentTree) {
    DiplomacyData & myData = data.Diplomacy;
    const Operation::Operation * op = currentTree.EditOperation();
    if (!op) return ACTION_STATE::BT_ERROR;
    if (!myData.DesiresDenouncement.Get() && !myData.HasDenounced.Get() &&
        !myData.DesiresWarDeclaration.Get() && !myData.IsAtWar.Get())
        return ACTION_STATE::BT_ERROR;

    const PlayerTypes enemy = op->GetEnemyPlayer();
    if (enemy == PlayerTypes::NO_PLAYER) return ACTION_STATE::BT_ERROR;

    // XP2 succeeds here when the enemy has not been denounced yet.
    if (myData.HasDenounced.Get() && *myData.HasDenounced.Get() && !owner.GetDiplomacy().HasDenounced(enemy))
        return ACTION_STATE::BT_SUCCESS;
    if (myData.IsAtWar.Get() && *myData.IsAtWar.Get() && !owner.GetDiplomacy().IsAtWarWith(enemy))
        return ACTION_STATE::BT_FAILURE;
    if (!myData.Contract.Get()) return ACTION_STATE::BT_SUCCESS;

    if (myData.DesiresDenouncement.Get() && *myData.DesiresDenouncement.Get()) {
        if (owner.GetDiplomacy().HasDenounced(enemy) || owner.IsAtWarWith(enemy)) return ACTION_STATE::BT_SUCCESS;
        return ACTION_STATE::BT_SUCCESS;
    }
    if (myData.DesiresWarDeclaration.Get() && *myData.DesiresWarDeclaration.Get())
        return owner.IsAtWarWith(enemy) ? ACTION_STATE::BT_SUCCESS : ACTION_STATE::BT_RUNNING;
    return ACTION_STATE::BT_SUCCESS;
}

// Linux XP2 RVA 0x26fe750
void OperationDiplomacy::Execute(NodeData & data, BehaviorTree & currentTree, Manager &, Player::Instance & player) {
    DiplomacyData & myData = data.Diplomacy;
    const PlayerTypes enemy = currentTree.EditOperation()->GetEnemyPlayer();
    if (player.IsHuman()) return;

    DiplomaticActions action = DiplomaticActions(-1);
    if (myData.DesiresDenouncement.Get() && *myData.DesiresDenouncement.Get()) {
        if (player.GetDiplomacy().HasDenounced(enemy) || player.GetDiplomacy().IsAtWarWith(enemy)) return;
        action = INDEX_DIPLOACTION_DENOUNCE;
    }
    if (myData.DesiresWarDeclaration.Get() && *myData.DesiresWarDeclaration.Get()) {
        currentTree.EditOperation()->SetWarReady(true);
        if (player.GetDiplomacy().IsAtWarWith(enemy)) return;
        action = INDEX_DIPLOACTION_DECLARE_SURPRISE_WAR;
    }
    if (action == DiplomaticActions(-1)) return;
    if (!myData.Contract.Get() &&
        currentTree.GetContract(*myData.Contract.Get()).As<Control::DiplomaticActionContract>()) {
        auto contract = Context::Globals::GetGame()->GetGlobalAi().GetControlFactory().CreateContract(
            Control::ContractType::DiplomaticAction);
        if (!contract.As<Control::DiplomaticActionContract>()) return;

        const int priority = myData.PresentValue.Get() ? *myData.PresentValue.Get() : 0;
        contract = contract.As<Control::DiplomaticActionContract>()->Initialize(player.GetID(), currentTree.EditOperation()->GetEnemyPlayer(), action,
                                                  currentTree.GetControlId(), priority);
        player.GetAiControlManager().SubmitContract(contract);
        currentTree.ManageContract(contract);
        if (myData.Contract.Get()) *myData.Contract.Get() = contract.As<Control::DiplomaticActionContract>()->GetId();
    }
}

// Linux XP2 RVA 0x2702f30
bool NavalEscortEvaluator::ChooseUnitsFrom(
    ::Types::Vector<GameCore::Unit::Instance *,
                    ::Types::LinearAlloc::Default<1, 0> > & availableUnits) {
    const GameCore::Map::Instance *const map =
        GameCore::Context::Globals::GetMap();
    ::Types::Vector<GameCore::Unit::Instance *,
                    ::Types::LinearAlloc::Default<1, 0> > desiredUnits;
    desiredUnits.reserve(availableUnits.size());

    int furthestRange = 0;
    for (GameCore::Unit::Instance *const unit : availableUnits) {
        if (unit->GetDomain() == GameCore::DomainTypes::DOMAIN_SEA &&
            unit->GetFormation()->GetUnitCount() == 1 &&
            unit->GetFormationClass() == GameCore::FormationClassTypes::FORMATION_CLASS_NAVAL) {
            int range = map->GetPlotDistance(unit->GetLocation(), m_opCenter);
            if ((m_range < 0 || range < m_range) &&
                (desiredUnits.size() < m_escortsNeeded || range < furthestRange)) {
                desiredUnits.push_back(unit);
                furthestRange = std::max(range, furthestRange);
            }
        }
    }

    // XP2 queries the selected count before copying, even though the result is unused.
    (void)desiredUnits.size();
    availableUnits = desiredUnits;
    return availableUnits.size() != 0;
}

// Linux XP2 RVA 0x26fe220
void UseScriptedCommand::Execute(NodeData &, BehaviorTree & currentTree, Manager &, Player::Instance & player) {
    for (const auto & command : player.GetGrandStrategicAI().GetScriptedUnitCommands()) {
        IdList myUnits;
        player.GetAiControlManager().GetMyUnits(currentTree.GetControlId(), myUnits);
        Unit::Commands::Request request;
        for (unsigned int unitId : myUnits) {
            Unit::Instance * unit = player.GetUnits().Find(unitId);
            if (!unit || unit->IsDelayedDeath()) continue;
            Unit::Commands::ExecuteScript::MakeRequests(player.GetID(), unit->GetID(), &request);
            Unit::Commands::ExecuteScript::EditParameters(request.pkParameters)->sFunctionName = command.first.c_str();
            if (Unit::Commands::Manager::Edit().CanStart(unit, request, false, nullptr))
                Unit::Commands::Manager::Edit().Start(unit, request);
        }
    }
}

} // namespace GameCore::AI::BehaviorTree

#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NodeDefinition.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAiInfo.h"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26f9b10
const char* RecruitUnitsNode::Log(const NodeData& data, ACTION_STATE result, const BehaviorTree&, ::String::Basic& output) {
    const auto& myData = data.RecruitUnits;
    output.Format("Recruited: %d; Recruiting: %s Total: %d. Ready: %s", myData.CurNumUnits - myData.LastNumUnits,
                  myData.UnitToMake != UnitTypes::NO_UNIT
                      ? Definitions::GetUnitAiInfoDefinitions().At(uint(myData.UnitToMake))->GetUnitType()
                      : "NONE",
                  myData.CurNumUnits, result == ACTION_STATE::BT_SUCCESS ? "YES" : "NO");
    return output.c_str();
}

// Linux XP2 RVA 0x26fb920
const char* OperationMoveNode::Log(const NodeData& data, ACTION_STATE result, const BehaviorTree& currentTree, ::String::Basic& output) {
    const auto& myData = data.OperationMove;
    const auto position = static_cast<Operation::OPERATION_POINTS>(myData.MovePosition.Get() ? *myData.MovePosition.Get() : 0);
    const auto* operation = currentTree.GetOperation();
    if (!operation) return "No operation";
    if (result == ACTION_STATE::BT_READY || result == ACTION_STATE::BT_DEFERRED) return "Inactive";
    if (myData.GoodPosition)
        output = "Finished moving to ";
    else
        output = "Moving to ";
    ::String::Basic text;
    for (const auto& team : *operation) {
        const auto& location = team.GetOpPosition(position);
        switch (position) {
            case Operation::OP_RALLY_POSITION: text.Format("rally position %d: %d", location.x, location.y); break;
            case Operation::OP_TARGET_POSITION: text.Format("target position %d: %d", location.x, location.y); break;
            case Operation::OP_RETREAT_POSITION: text.Format("retreat position %d: %d", location.x, location.y); break;
            case Operation::OP_NONWAR_TARGET_POSITION:
                text.Format("no-war target position %d: %d", location.x, location.y);
                break;
        }
        output += text;
    }
    return output.c_str();
}

// Linux XP2 RVA 0x26fc9c0
const char* OperationMakeFormation::Log(const NodeData&, ACTION_STATE, const BehaviorTree&, ::String::Basic& output) {
    return output.c_str();
}

// Linux XP2 RVA 0x26fd340
const char* OperationNavalEscort::Log(const NodeData& data, ACTION_STATE, const BehaviorTree&, ::String::Basic& output) {
    output.Format("%d unescorted formations, %d escorts recruited", data.OperationNavalEscort.EscortsNeeded,
                  data.OperationNavalEscort.EscortsRecruited);
    return output.c_str();
}

// Linux XP2 RVA 0x26fe1a0
const char* OperationChangeTarget::Log(const NodeData& data, ACTION_STATE result, const BehaviorTree&, ::String::Basic& output) {
    if (data.OperationChangeTarget.Fighting)
        output = "Fighting - swap ignored";
    else if (data.OperationChangeTarget.SwapTarget)
        output = "Swapping Target";
    else if (result == ACTION_STATE::BT_FAILURE)
        output = "Too weak or invalid target";
    else
        output = "OK";
    return output.c_str();
}

// Linux XP2 RVA 0x26fe210
const char* UseScriptedCommand::Log(const NodeData&, ACTION_STATE, const BehaviorTree&, ::String::Basic& output) {
    return output.c_str();
}

// Linux XP2 RVA 0x26fe470
const char* OperationIsReadyNode::Log(const NodeData&, ACTION_STATE result, const BehaviorTree&, ::String::Basic& output) {
    output.Format("Ready: %s", result == ACTION_STATE::BT_SUCCESS ? "YES" : "NO");
    return output.c_str();
}

// Linux XP2 RVA 0x26fe650
const char* OperationDiplomacy::Log(const NodeData&, ACTION_STATE result, const BehaviorTree& currentTree, ::String::Basic& output) {
    const auto* operation = currentTree.GetOperation();
    if (result == ACTION_STATE::BT_ERROR || !operation) return "";
    const PlayerTypes enemy = operation->GetEnemyPlayer();
    const auto* owner = operation->GetOwner();
    if (enemy == PlayerTypes::NO_PLAYER) {
        output = "No enemy player noted";
    } else {
        output.Format("Enemy %d: %s denounced %s at war", enemy,
                      owner->GetDiplomacy().HasDenounced(enemy) || owner->GetDiplomacy().HasBeenDenouncedBy(enemy) ? "Has" : "Not",
                      owner->GetDiplomacy().IsAtWarWith(enemy) ? "Is" : "Not");
    }
    return output.c_str();
}

// Linux XP2 RVA 0x26fe200
ACTION_STATE UseScriptedCommand::Update(NodeData &, const Player::Instance &, BehaviorTree &) {
    return ACTION_STATE::BT_SUCCESS;
}

} // namespace GameCore::AI::BehaviorTree
