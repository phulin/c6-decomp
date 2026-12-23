#include <algorithm>
#include <cstring>
#include "FixedPointT.inl"
#include "Types/Vector.inl"
#include "String/BasicT.inl"
#include "AutoVariable/Functions.hpp"
#include "FAutoVariableConstructor.inl"
#include "FAutoVariableDestructor.inl"
#include "FAutoArchiveClassContainer.inl"
#include "FAutoVariableAccess.inl"
#include "GameCore/AI/BehaviorTree/BehaviorTree.hpp"
#include "AutoVariableString.hpp"
#include "FAutoArchive.hpp"
#include "FAutoVariableBase.hpp"
#include "GameCore/AI/BehaviorTree/AddGoalTechNode.hpp"
#include "GameCore/AI/BehaviorTree/ArchaeologistDonateNode.hpp"
#include "GameCore/AI/BehaviorTree/ArcheologistDigNode.hpp"
#include "GameCore/AI/BehaviorTree/BarbarianRaidingScoreNode.hpp"
#include "GameCore/AI/BehaviorTree/BarbarianRecruitNode.hpp"
#include "GameCore/AI/BehaviorTree/BarbarianSpawnRateNode.hpp"
#include "GameCore/AI/BehaviorTree/Blackboard.hpp"
#include "GameCore/AI/BehaviorTree/BuildFromCityNode.hpp"
#include "GameCore/AI/BehaviorTree/BuildImprovementNode.hpp"
#include "GameCore/AI/BehaviorTree/BuildMilitaryImprovementNode.hpp"
#include "GameCore/AI/BehaviorTree/BuildProductionNode.hpp"
#include "GameCore/AI/BehaviorTree/CanAlphaStrikeCityNode.hpp"
#include "GameCore/AI/BehaviorTree/CancelContractNode.hpp"
#include "GameCore/AI/BehaviorTree/CheckPlotNode.hpp"
#include "GameCore/AI/BehaviorTree/ChooseCityForBuildingNode.hpp"
#include "GameCore/AI/BehaviorTree/ChooseImprovementNode.hpp"
#include "GameCore/AI/BehaviorTree/ChooseRailroadTarget.hpp"
#include "GameCore/AI/BehaviorTree/CityAttackUnitsNode.hpp"
#include "GameCore/AI/BehaviorTree/ClearPlotNode.hpp"
#include "GameCore/AI/BehaviorTree/ConcurrentNode.hpp"
#include "GameCore/AI/BehaviorTree/ContractManagerDecorator.hpp"
#include "GameCore/AI/BehaviorTree/DecisionState.hpp"
#include "GameCore/AI/BehaviorTree/DecodeTriggerNode.hpp"
#include "GameCore/AI/BehaviorTree/DifficultyDecorator.hpp"
#include "GameCore/AI/BehaviorTree/FindAvailableUnitNode.hpp"
#include "GameCore/AI/BehaviorTree/FindTargetsNode.hpp"
#include "GameCore/AI/BehaviorTree/HasGreatPersonNode.hpp"
#include "GameCore/AI/BehaviorTree/HasInquisitionNode.hpp"
#include "GameCore/AI/BehaviorTree/HasPlayerAbilityDecorator.hpp"
#include "GameCore/AI/BehaviorTree/HasValidTargetNode.hpp"
#include "GameCore/AI/BehaviorTree/IntervalDecorator.hpp"
#include "GameCore/AI/BehaviorTree/IsAtWarNode.hpp"
#include "GameCore/AI/BehaviorTree/IsCityThreatenedNode.hpp"
#include "GameCore/AI/BehaviorTree/IsNearFalloutNode.hpp"
#include "GameCore/AI/BehaviorTree/LaunchInquisitionNode.hpp"
#include "GameCore/AI/BehaviorTree/LaunchNukesNode.hpp"
#include "GameCore/AI/BehaviorTree/LockUnitsNode.hpp"
#include "GameCore/AI/BehaviorTree/LuaScriptNode.hpp"
#include "GameCore/AI/BehaviorTree/MakeFormationNode.hpp"
#include "GameCore/AI/BehaviorTree/Manager.inl"
#include "GameCore/AI/BehaviorTree/MoveUnitNode.hpp"
#include "GameCore/AI/BehaviorTree/NavalChooseTargetDecorator.hpp"
#include "GameCore/AI/BehaviorTree/NavalPatrolNode.hpp"
#include "GameCore/AI/BehaviorTree/NavalPillageNode.hpp"
#include "GameCore/AI/BehaviorTree/NodeData.hpp"
#include "GameCore/AI/BehaviorTree/NodeDefinition.hpp"
#include "GameCore/AI/BehaviorTree/NotNode.hpp"
#include "GameCore/AI/BehaviorTree/NotifyOwnerNode.hpp"
#include "GameCore/AI/BehaviorTree/OperationAirstrikeCityNode.hpp"
#include "GameCore/AI/BehaviorTree/OperationAttackCityNode.hpp"
#include "GameCore/AI/BehaviorTree/OperationAttackTarget.hpp"
#include "GameCore/AI/BehaviorTree/OperationAttackUnits.hpp"
#include "GameCore/AI/BehaviorTree/OperationChangeTarget.hpp"
#include "GameCore/AI/BehaviorTree/OperationDiplomacy.hpp"
#include "GameCore/AI/BehaviorTree/OperationGarrisonCityNode.hpp"
#include "GameCore/AI/BehaviorTree/OperationIsReadyNode.hpp"
#include "GameCore/AI/BehaviorTree/OperationMakeFormation.hpp"
#include "GameCore/AI/BehaviorTree/OperationMoveNode.hpp"
#include "GameCore/AI/BehaviorTree/OperationNavalEscort.hpp"
#include "GameCore/AI/BehaviorTree/OperationPillageCityNode.hpp"
#include "GameCore/AI/BehaviorTree/OperationProtectUnits.hpp"
#include "GameCore/AI/BehaviorTree/OperationSiegeCityNode.hpp"
#include "GameCore/AI/BehaviorTree/PriorityNode.hpp"
#include "GameCore/AI/BehaviorTree/ProtectUnitNode.hpp"
#include "GameCore/AI/BehaviorTree/PurchasePlotNode.hpp"
#include "GameCore/AI/BehaviorTree/RecruitUnitsNode.hpp"
#include "GameCore/AI/BehaviorTree/ReservePlotNode.hpp"
#include "GameCore/AI/BehaviorTree/RunBehaviorTreeNode.hpp"
#include "GameCore/AI/BehaviorTree/SequenceNode.hpp"
#include "GameCore/AI/BehaviorTree/SettleActionNode.hpp"
#include "GameCore/AI/BehaviorTree/SpyChooseMissionNode.hpp"
#include "GameCore/AI/BehaviorTree/SpyDoOperationNode.hpp"
#include "GameCore/AI/BehaviorTree/SpyMoveToCityNode.hpp"
#include "GameCore/AI/BehaviorTree/TurnLimitDecorator.hpp"
#include "GameCore/AI/BehaviorTree/UpgradeUnitsNode.hpp"
#include "GameCore/AI/BehaviorTree/UseGreatPersonNode.hpp"
#include "GameCore/AI/BehaviorTree/UseScriptedCommand.hpp"
#include "GameCore/AI/BehaviorTree/WillUseNukesNode.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/Control/Contract.hpp"
#include "GameCore/AI/Control/Handle.inl"
#include "GameCore/AI/Control/Instance.hpp"
#include "GameCore/AI/Control/Manager.hpp"
#include "GameCore/AI/Military.hpp"
#include "GameCore/AI/Operation/Operation.hpp"
#include "GameCore/InvalidID.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Interfaces/ILoggingManager1.hpp"
#include "GameCore/Message/Functions.inl"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/NodeDefinition.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/Instance.inl"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Signals.hpp"
#include "GameCore/Player/Units.hpp"
#include "RecycledIDContainer.hpp"
#include "Serialization/FieldStreams.inl"
#include "Serialization/Enum.inl"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "fastdelegate/FastDelegate1.inl"
#include "fastdelegate/FastDelegate2.inl"

#include "GameCore/AI/BehaviorTree/NodeTypes.hpp"
#include "GameCore/IndexList.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"

namespace GameCore::AI::BehaviorTree {

bool BehaviorTree::s_UpdateFunctionsInitialized;
decltype(BehaviorTree::s_SelectorUpdateFunctions) BehaviorTree::s_SelectorUpdateFunctions;
decltype(BehaviorTree::s_DecoratorUpdateFunctions) BehaviorTree::s_DecoratorUpdateFunctions;
decltype(BehaviorTree::s_SelectorParentFunctions) BehaviorTree::s_SelectorParentFunctions;
decltype(BehaviorTree::s_LeafUpdateFunctions) BehaviorTree::s_LeafUpdateFunctions;
decltype(BehaviorTree::s_DecisionUpdateFunctions) BehaviorTree::s_DecisionUpdateFunctions;
decltype(BehaviorTree::s_ExecuteFunctions) BehaviorTree::s_ExecuteFunctions;
decltype(BehaviorTree::s_NextIndexFunctions) BehaviorTree::s_NextIndexFunctions;
decltype(BehaviorTree::s_LogFunctions) BehaviorTree::s_LogFunctions;

// Linux XP2 RVA 0x26b4600
void BehaviorTree::InitializeUpdateFunctions() {
    s_UpdateFunctionsInitialized = true;
    s_SelectorUpdateFunctions.Reset(nullptr);
    s_DecoratorUpdateFunctions.Reset(nullptr);
    s_SelectorParentFunctions.Reset(nullptr);
    s_LeafUpdateFunctions.Reset(nullptr);
    s_DecisionUpdateFunctions.Reset(nullptr);
    s_ExecuteFunctions.Reset(nullptr);
    s_NextIndexFunctions.Reset(nullptr);
    s_LogFunctions.Reset(nullptr);

    s_SelectorUpdateFunctions[NT_CONCURRENT] = &ConcurrentNode::Update;
    s_SelectorUpdateFunctions[NT_PRIORITY] = &PriorityNode::Update;
    s_SelectorUpdateFunctions[NT_SEQUENCE] = &SequenceNode::Update;

    s_DecoratorUpdateFunctions[NT_CONTRACT_DECORATOR] = &ContractManagerDecorator::Update;
    s_DecoratorUpdateFunctions[NT_DIFFICULTY_DECORATOR] = &DifficultyDecorator::Update;
    s_DecoratorUpdateFunctions[NT_NOT] = &NotNode::Update;
    s_DecoratorUpdateFunctions[NT_INTERVAL_DECORATOR] = &IntervalDecorator::Update;
    s_DecoratorUpdateFunctions[NT_PLAYER_ABILITY_DECORATOR] = &HasPlayerAbilityDecorator::Update;
    s_DecoratorUpdateFunctions[NT_TURNLIMIT_DECORATOR] = &TurnLimitDecorator::Update;
    s_DecoratorUpdateFunctions[NT_NAVAL_CHOOSE_TARGET] = &NavalChooseTargetDecorator::Update;

    s_SelectorParentFunctions[NT_CONCURRENT] = &ConcurrentNode::ParentUpdate;
    s_SelectorParentFunctions[NT_PRIORITY] = &PriorityNode::ParentUpdate;
    s_SelectorParentFunctions[NT_SEQUENCE] = &SequenceNode::ParentUpdate;
    s_SelectorParentFunctions[NT_CONTRACT_DECORATOR] = &ContractManagerDecorator::ParentUpdate;
    s_SelectorParentFunctions[NT_DIFFICULTY_DECORATOR] = &DifficultyDecorator::ParentUpdate;
    s_SelectorParentFunctions[NT_NOT] = &NotNode::ParentUpdate;
    s_SelectorParentFunctions[NT_INTERVAL_DECORATOR] = &IntervalDecorator::ParentUpdate;
    s_SelectorParentFunctions[NT_PLAYER_ABILITY_DECORATOR] = &HasPlayerAbilityDecorator::ParentUpdate;
    s_SelectorParentFunctions[NT_TURNLIMIT_DECORATOR] = &TurnLimitDecorator::ParentUpdate;
    s_SelectorParentFunctions[NT_NAVAL_CHOOSE_TARGET] = &NavalChooseTargetDecorator::ParentUpdate;

    s_LeafUpdateFunctions[NT_ADDGOALTECH] = &AddGoalTechNode::Update;
    s_LeafUpdateFunctions[NT_ARCHAEOLOGIST_DIG] = &ArcheologistDigNode::Update;
    s_LeafUpdateFunctions[NT_ARCHAEOLOGIST_DONATE] = &ArchaeologistDonateNode::Update;
    s_LeafUpdateFunctions[NT_BARBARIAN_SPAWN] = &BarbarianSpawnRateNode::Update;
    s_LeafUpdateFunctions[NT_BUILDIMPROVEMENT] = &BuildImprovementNode::Update;
    s_LeafUpdateFunctions[NT_BUILDMILITARYIMPROVEMENT] = &BuildMilitaryImprovementNode::Update;
    s_LeafUpdateFunctions[NT_BUILDPRODUCTION] = &BuildProductionNode::Update;
    s_LeafUpdateFunctions[NT_BUILD_FROM_CITY] = &BuildFromCityNode::Update;
    s_LeafUpdateFunctions[NT_CITY_ATTACK_UNITS] = &CityAttackUnitsNode::Update;
    s_LeafUpdateFunctions[NT_CLEAR_PLOT] = &ClearPlotNode::Update;
    s_LeafUpdateFunctions[NT_DIPLOMACY] = &OperationDiplomacy::Update;
    s_LeafUpdateFunctions[NT_LAUNCH_INQUISITION] = &LaunchInquisitionNode::Update;
    s_LeafUpdateFunctions[NT_MAKE_FORMATION] = &MakeFormationNode::Update;
    s_LeafUpdateFunctions[NT_OPERATION_MILITARY_FORMATION] = &OperationMakeFormation::Update;
    s_LeafUpdateFunctions[NT_USE_SCRIPTED_COMMAND] = &UseScriptedCommand::Update;
    s_LeafUpdateFunctions[NT_MOVEUNIT] = &MoveUnitNode::Update;
    s_LeafUpdateFunctions[NT_NAVAL_PATROL] = &NavalPatrolNode::Update;
    s_LeafUpdateFunctions[NT_NAVAL_PILLAGE] = &NavalPillageNode::Update;
    s_LeafUpdateFunctions[NT_NOTIFY_OWNER] = &NotifyOwnerNode::Update;
    s_LeafUpdateFunctions[NT_SETTLE_ACTION] = &SettleActionNode::Update;
    s_LeafUpdateFunctions[NT_OPERATION_MOVE] = &OperationMoveNode::Update;
    s_LeafUpdateFunctions[NT_OPERATION_ATTACK] = &OperationAttackTarget::Update;
    s_LeafUpdateFunctions[NT_OPERATION_CHANGE_TARGET] = &OperationChangeTarget::Update;
    s_LeafUpdateFunctions[NT_OPERATION_AIR_ATTACK] = &OperationAirstrikeCityNode::Update;
    s_LeafUpdateFunctions[NT_OPERATION_CITY_ATTACK] = &OperationAttackCityNode::Update;
    s_LeafUpdateFunctions[NT_OPERATION_GARRISON_CITY] = &OperationGarrisonCityNode::Update;
    s_LeafUpdateFunctions[NT_OPERATION_LAUNCH_NUKES] = &LaunchNukesNode::Update;
    s_LeafUpdateFunctions[NT_OPERATION_NAVAL_ESCORT] = &OperationNavalEscort::Update;
    s_LeafUpdateFunctions[NT_OPERATION_PILLAGE] = &OperationPillageCityNode::Update;
    s_LeafUpdateFunctions[NT_OPERATION_PROTECT] = &OperationProtectUnits::Update;
    s_LeafUpdateFunctions[NT_OPERATION_SIEGE_CITY] = &OperationSiegeCityNode::Update;
    s_LeafUpdateFunctions[NT_OPERATION_MOVE_ATTACK] = &OperationAttackUnits::Update;
    s_LeafUpdateFunctions[NT_PROTECT_UNIT] = &ProtectUnitNode::Update;
    s_LeafUpdateFunctions[NT_PURCHASE_PLOT] = &PurchasePlotNode::Update;
    s_LeafUpdateFunctions[NT_SPY_DO_OPERATION] = &SpyDoOperationNode::Update;
    s_LeafUpdateFunctions[NT_SPY_MOVE_TO_CITY] = &SpyMoveToCityNode::Update;
    s_LeafUpdateFunctions[NT_UPGRADE_UNITS] = &UpgradeUnitsNode::Update;
    s_LeafUpdateFunctions[NT_USE_GREAT_PERSON] = &UseGreatPersonNode::Update;

    s_DecisionUpdateFunctions[NT_BARBARIAN_RAID] = &BarbarianRaidingScoreNode::Update;
    s_DecisionUpdateFunctions[NT_BARBARIAN_RECRUIT] = &BarbarianRecruitNode::Update;
    s_DecisionUpdateFunctions[NT_CANCEL_CONTRACT] = &CancelContractNode::Update;
    s_DecisionUpdateFunctions[NT_CHECK_PLOT] = &CheckPlotNode::Update;
    s_DecisionUpdateFunctions[NT_CHOOSE_CITY] = &ChooseCityForBuildingNode::Update;
    s_DecisionUpdateFunctions[NT_CHOOSE_IMPROVEMENT] = &ChooseImprovementNode::Update;
    s_DecisionUpdateFunctions[NT_CITY_THREATENED] = &IsCityThreatenedNode::Update;
    s_DecisionUpdateFunctions[NT_CITY_CAN_ALPHA] = &CanAlphaStrikeCityNode::Update;
    s_DecisionUpdateFunctions[NT_CITY_BUILD_RAILROAD] = &ChooseRailroadTarget::Update;
    s_DecisionUpdateFunctions[NT_DECODE_TRIGGER] = &DecodeTriggerNode::Update;
    s_DecisionUpdateFunctions[NT_FIND_TARGETS] = &FindTargetsNode::Update;
    s_DecisionUpdateFunctions[NT_HAS_VALID_TARGET] = &HasValidTargetNode::Update;
    s_DecisionUpdateFunctions[NT_FINDUNIT] = &FindAvailableUnitNode::Update;
    s_DecisionUpdateFunctions[NT_HAS_GREAT_PERSON] = &HasGreatPersonNode::Update;
    s_DecisionUpdateFunctions[NT_HAS_INQUISITION] = &HasInquisitionNode::Update;
    s_DecisionUpdateFunctions[NT_IS_AT_WAR] = &IsAtWarNode::Update;
    s_DecisionUpdateFunctions[NT_IS_NEAR_FALLOUT] = &IsNearFalloutNode::Update;
    s_DecisionUpdateFunctions[NT_LOCK_UNITS] = &LockUnitsNode::Update;
    s_DecisionUpdateFunctions[NT_LUA_SCRIPT] = &LuaScriptNode::Update;
    s_DecisionUpdateFunctions[NT_OPERATION_IS_READY] = &OperationIsReadyNode::Update;
    s_DecisionUpdateFunctions[NT_RECRUIT_UNITS] = &RecruitUnitsNode::Update;
    s_DecisionUpdateFunctions[NT_RESERVE_PLOT] = &ReservePlotNode::Update;
    s_DecisionUpdateFunctions[NT_RUNTREE] = &RunBehaviorTreeNode::Update;
    s_DecisionUpdateFunctions[NT_SPY_CHOOSE_MISSION] = &SpyChooseMissionNode::Update;
    s_DecisionUpdateFunctions[NT_WILL_USE_NUKES] = &WillUseNukesNode::Update;

    s_ExecuteFunctions[NT_ADDGOALTECH] = &AddGoalTechNode::Execute;
    s_ExecuteFunctions[NT_ARCHAEOLOGIST_DIG] = &ArcheologistDigNode::Execute;
    s_ExecuteFunctions[NT_ARCHAEOLOGIST_DONATE] = &ArchaeologistDonateNode::Execute;
    s_ExecuteFunctions[NT_BARBARIAN_SPAWN] = &BarbarianSpawnRateNode::Execute;
    s_ExecuteFunctions[NT_BUILDIMPROVEMENT] = &BuildImprovementNode::Execute;
    s_ExecuteFunctions[NT_BUILDMILITARYIMPROVEMENT] = &BuildMilitaryImprovementNode::Execute;
    s_ExecuteFunctions[NT_BUILDPRODUCTION] = &BuildProductionNode::Execute;
    s_ExecuteFunctions[NT_BUILD_FROM_CITY] = &BuildFromCityNode::Execute;
    s_ExecuteFunctions[NT_CANCEL_CONTRACT] = &CancelContractNode::Execute;
    s_ExecuteFunctions[NT_CITY_ATTACK_UNITS] = &CityAttackUnitsNode::Execute;
    s_ExecuteFunctions[NT_CLEAR_PLOT] = &ClearPlotNode::Execute;
    s_ExecuteFunctions[NT_DIPLOMACY] = &OperationDiplomacy::Execute;
    s_ExecuteFunctions[NT_LAUNCH_INQUISITION] = &LaunchInquisitionNode::Execute;
    s_ExecuteFunctions[NT_MAKE_FORMATION] = &MakeFormationNode::Execute;
    s_ExecuteFunctions[NT_OPERATION_MILITARY_FORMATION] = &OperationMakeFormation::Execute;
    s_ExecuteFunctions[NT_USE_SCRIPTED_COMMAND] = &UseScriptedCommand::Execute;
    s_ExecuteFunctions[NT_MOVEUNIT] = &MoveUnitNode::Execute;
    s_ExecuteFunctions[NT_NAVAL_PATROL] = &NavalPatrolNode::Execute;
    s_ExecuteFunctions[NT_NAVAL_PILLAGE] = &NavalPillageNode::Execute;
    s_ExecuteFunctions[NT_NOTIFY_OWNER] = &NotifyOwnerNode::Execute;
    s_ExecuteFunctions[NT_SETTLE_ACTION] = &SettleActionNode::Execute;
    s_ExecuteFunctions[NT_OPERATION_MOVE] = &OperationMoveNode::Execute;
    s_ExecuteFunctions[NT_OPERATION_ATTACK] = &OperationAttackTarget::Execute;
    s_ExecuteFunctions[NT_OPERATION_CHANGE_TARGET] = &OperationChangeTarget::Execute;
    s_ExecuteFunctions[NT_OPERATION_AIR_ATTACK] = &OperationAirstrikeCityNode::Execute;
    s_ExecuteFunctions[NT_OPERATION_CITY_ATTACK] = &OperationAttackCityNode::Execute;
    s_ExecuteFunctions[NT_OPERATION_GARRISON_CITY] = &OperationGarrisonCityNode::Execute;
    s_ExecuteFunctions[NT_OPERATION_IS_READY] = &OperationIsReadyNode::Execute;
    s_ExecuteFunctions[NT_OPERATION_LAUNCH_NUKES] = &LaunchNukesNode::Execute;
    s_ExecuteFunctions[NT_OPERATION_NAVAL_ESCORT] = &OperationNavalEscort::Execute;
    s_ExecuteFunctions[NT_OPERATION_PILLAGE] = &OperationPillageCityNode::Execute;
    s_ExecuteFunctions[NT_OPERATION_PROTECT] = &OperationProtectUnits::Execute;
    s_ExecuteFunctions[NT_OPERATION_SIEGE_CITY] = &OperationSiegeCityNode::Execute;
    s_ExecuteFunctions[NT_OPERATION_MOVE_ATTACK] = &OperationAttackUnits::Execute;
    s_ExecuteFunctions[NT_PROTECT_UNIT] = &ProtectUnitNode::Execute;
    s_ExecuteFunctions[NT_PURCHASE_PLOT] = &PurchasePlotNode::Execute;
    s_ExecuteFunctions[NT_RECRUIT_UNITS] = &RecruitUnitsNode::Execute;
    s_ExecuteFunctions[NT_SPY_DO_OPERATION] = &SpyDoOperationNode::Execute;
    s_ExecuteFunctions[NT_SPY_MOVE_TO_CITY] = &SpyMoveToCityNode::Execute;
    s_ExecuteFunctions[NT_UPGRADE_UNITS] = &UpgradeUnitsNode::Execute;
    s_ExecuteFunctions[NT_USE_GREAT_PERSON] = &UseGreatPersonNode::Execute;

    for (uint i = 0; i < s_NextIndexFunctions.get().size(); ++i) {
        s_NextIndexFunctions[i] = &BehaviorTree::DefaultNextIndexFunction;
        s_LogFunctions[i] = &BehaviorTree::DefaultLogFunction;
    }

    s_NextIndexFunctions[NT_DIFFICULTY_DECORATOR] = &DifficultyDecorator::Next;
    s_NextIndexFunctions[NT_INTERVAL_DECORATOR] = &IntervalDecorator::Next;
    s_NextIndexFunctions[NT_NAVAL_CHOOSE_TARGET] = &NavalChooseTargetDecorator::Next;
    s_NextIndexFunctions[NT_CONTRACT_DECORATOR] = &ContractManagerDecorator::Next;
    s_NextIndexFunctions[NT_SEQUENCE] = &SequenceNode::Next;

    s_LogFunctions[NT_ADDGOALTECH] = &AddGoalTechNode::Log;
    s_LogFunctions[NT_ARCHAEOLOGIST_DIG] = &ArcheologistDigNode::Log;
    s_LogFunctions[NT_ARCHAEOLOGIST_DONATE] = &ArchaeologistDonateNode::Log;
    s_LogFunctions[NT_BARBARIAN_RAID] = &BarbarianRaidingScoreNode::Log;
    s_LogFunctions[NT_BARBARIAN_RECRUIT] = &BarbarianRecruitNode::Log;
    s_LogFunctions[NT_BARBARIAN_SPAWN] = &BarbarianSpawnRateNode::Log;
    s_LogFunctions[NT_BUILDIMPROVEMENT] = &BuildImprovementNode::Log;
    s_LogFunctions[NT_BUILDMILITARYIMPROVEMENT] = &BuildMilitaryImprovementNode::Log;
    s_LogFunctions[NT_BUILDPRODUCTION] = &BuildProductionNode::Log;
    s_LogFunctions[NT_BUILD_FROM_CITY] = &BuildFromCityNode::Log;
    s_LogFunctions[NT_CANCEL_CONTRACT] = &CancelContractNode::Log;
    s_LogFunctions[NT_CHECK_PLOT] = &CheckPlotNode::Log;
    s_LogFunctions[NT_CHOOSE_IMPROVEMENT] = &ChooseImprovementNode::Log;
    s_LogFunctions[NT_CITY_ATTACK_UNITS] = &CityAttackUnitsNode::Log;
    s_LogFunctions[NT_CITY_THREATENED] = &IsCityThreatenedNode::Log;
    s_LogFunctions[NT_CITY_CAN_ALPHA] = &CanAlphaStrikeCityNode::Log;
    s_LogFunctions[NT_CITY_BUILD_RAILROAD] = &ChooseRailroadTarget::Log;
    s_LogFunctions[NT_CLEAR_PLOT] = &ClearPlotNode::Log;
    s_LogFunctions[NT_DECODE_TRIGGER] = &DecodeTriggerNode::Log;
    s_LogFunctions[NT_DIPLOMACY] = &OperationDiplomacy::Log;
    s_LogFunctions[NT_FIND_TARGETS] = &FindTargetsNode::Log;
    s_LogFunctions[NT_HAS_VALID_TARGET] = &HasValidTargetNode::Log;
    s_LogFunctions[NT_FINDUNIT] = &FindAvailableUnitNode::Log;
    s_LogFunctions[NT_IS_AT_WAR] = &IsAtWarNode::Log;
    s_LogFunctions[NT_IS_NEAR_FALLOUT] = &IsNearFalloutNode::Log;
    s_LogFunctions[NT_LUA_SCRIPT] = &LuaScriptNode::Log;
    s_LogFunctions[NT_RECRUIT_UNITS] = &RecruitUnitsNode::Log;
    s_LogFunctions[NT_CHOOSE_CITY] = &ChooseCityForBuildingNode::Log;
    s_LogFunctions[NT_LOCK_UNITS] = &LockUnitsNode::Log;
    s_LogFunctions[NT_OPERATION_MILITARY_FORMATION] = &OperationMakeFormation::Log;
    s_LogFunctions[NT_USE_SCRIPTED_COMMAND] = &UseScriptedCommand::Log;
    s_LogFunctions[NT_NAVAL_CHOOSE_TARGET] = &NavalChooseTargetDecorator::Log;
    s_LogFunctions[NT_NAVAL_PATROL] = &NavalPatrolNode::Log;
    s_LogFunctions[NT_NAVAL_PILLAGE] = &NavalPillageNode::Log;
    s_LogFunctions[NT_NOTIFY_OWNER] = &NotifyOwnerNode::Log;
    s_LogFunctions[NT_OPERATION_MOVE] = &OperationMoveNode::Log;
    s_LogFunctions[NT_OPERATION_ATTACK] = &OperationAttackTarget::Log;
    s_LogFunctions[NT_OPERATION_CHANGE_TARGET] = &OperationChangeTarget::Log;
    s_LogFunctions[NT_OPERATION_AIR_ATTACK] = &OperationAirstrikeCityNode::Log;
    s_LogFunctions[NT_OPERATION_CITY_ATTACK] = &OperationAttackCityNode::Log;
    s_LogFunctions[NT_OPERATION_IS_READY] = &OperationIsReadyNode::Log;
    s_LogFunctions[NT_OPERATION_GARRISON_CITY] = &OperationGarrisonCityNode::Log;
    s_LogFunctions[NT_OPERATION_LAUNCH_NUKES] = &LaunchNukesNode::Log;
    s_LogFunctions[NT_OPERATION_NAVAL_ESCORT] = &OperationNavalEscort::Log;
    s_LogFunctions[NT_OPERATION_PILLAGE] = &OperationPillageCityNode::Log;
    s_LogFunctions[NT_OPERATION_PROTECT] = &OperationProtectUnits::Log;
    s_LogFunctions[NT_OPERATION_SIEGE_CITY] = &OperationSiegeCityNode::Log;
    s_LogFunctions[NT_OPERATION_MOVE_ATTACK] = &OperationAttackUnits::Log;
    s_LogFunctions[NT_HAS_GREAT_PERSON] = &HasGreatPersonNode::Log;
    s_LogFunctions[NT_HAS_INQUISITION] = &HasInquisitionNode::Log;
    s_LogFunctions[NT_LAUNCH_INQUISITION] = &LaunchInquisitionNode::Log;
    s_LogFunctions[NT_MAKE_FORMATION] = &MakeFormationNode::Log;
    s_LogFunctions[NT_MOVEUNIT] = &MoveUnitNode::Log;
    s_LogFunctions[NT_PROTECT_UNIT] = &ProtectUnitNode::Log;
    s_LogFunctions[NT_RESERVE_PLOT] = &ReservePlotNode::Log;
    s_LogFunctions[NT_RUNTREE] = &RunBehaviorTreeNode::Log;
    s_LogFunctions[NT_SETTLE_ACTION] = &SettleActionNode::Log;
    s_LogFunctions[NT_SPY_CHOOSE_MISSION] = &SpyChooseMissionNode::Log;
    s_LogFunctions[NT_SPY_DO_OPERATION] = &SpyDoOperationNode::Log;
    s_LogFunctions[NT_SPY_MOVE_TO_CITY] = &SpyMoveToCityNode::Log;
    s_LogFunctions[NT_DIFFICULTY_DECORATOR] = &DifficultyDecorator::Log;
    s_LogFunctions[NT_INTERVAL_DECORATOR] = &IntervalDecorator::Log;
    s_LogFunctions[NT_PLAYER_ABILITY_DECORATOR] = &HasPlayerAbilityDecorator::Log;
    s_LogFunctions[NT_TURNLIMIT_DECORATOR] = &TurnLimitDecorator::Log;
    s_LogFunctions[NT_CONTRACT_DECORATOR] = &ContractManagerDecorator::Log;
    s_LogFunctions[NT_PURCHASE_PLOT] = &PurchasePlotNode::Log;
    s_LogFunctions[NT_UPGRADE_UNITS] = &UpgradeUnitsNode::Log;
    s_LogFunctions[NT_USE_GREAT_PERSON] = &UseGreatPersonNode::Log;
    s_LogFunctions[NT_WILL_USE_NUKES] = &WillUseNukesNode::Log;
}

// Linux XP2 RVA 0x26b38d0
void BehaviorTree::Write(Serialization::OStream& stream) const {
    const unsigned int version = 5;
    stream << version;
    stream << m_numNodes;
    stream << m_treeManager->GetOwner()->GetID();
    stream << m_controlId;
    stream << m_isActive;
    stream << m_isTemporary;
    stream << m_markForDestroy;
    stream << m_allowRecruiting;
    stream << m_actionsTaken;
    stream << m_name;
    stream << m_ownerName;
    Serialization::EnumToStream(stream, m_requestPriority);
    Serialization::EnumToStream(stream, m_recruitPriority);
    stream << m_treeId;
    stream << m_operationId;
    stream << m_presentValue;
    stream << m_trigger;
    stream << m_actionStates;
    stream << m_decisionStates;
    stream << m_definitions;
    stream << m_managedContracts;
}

// Linux XP2 RVA 0x26b3a60
void BehaviorTree::Read(Serialization::IStream& stream) {
    Uninitialize();

    unsigned int version;
    stream >> version;
    unsigned int numNodes;
    stream >> numNodes;
    GameCore::PlayerTypes ownerType;
    Serialization::EnumFromStream(stream, ownerType);
    GameCore::Player::Instance& player = GameCore::Context::Globals::GetPlayer(ownerType);
    Initialize(numNodes, player.GetBehaviorTreeManager(), false);

    stream >> m_controlId;
    if (m_controlId != GameCore::INVALID_ID) {
        if (auto* controller = player.GetAiControlManager().Find(m_controlId.get()))
            controller->Initialize(m_controlId.get(), &m_callbacks);
    }

    stream >> m_isActive;
    stream >> m_isTemporary;
    stream >> m_markForDestroy;
    Serialization::ReadVersioned(stream, m_allowRecruiting, version, 2, true);
    Serialization::ReadVersioned(stream, m_actionsTaken, version, 5, false);
    stream >> m_name;
    stream >> m_ownerName;
    Serialization::EnumFromStream(stream, m_requestPriority.edit());
    Serialization::EnumFromStream(stream, m_recruitPriority.edit());
    stream >> m_treeId;
    Serialization::ReadVersioned(stream, m_operationId.edit(), version, 3, GameCore::INVALID_ID);
    InitializeTreeId(m_treeId.get());
    if (version <= 2) {
        GameCore::AI::Operation::Operation* treeOp =
            player.GetMilitaryAI().GetOperationForTree(m_controlId.get());
        m_operationId = treeOp ? treeOp->GetControlId() : GameCore::INVALID_ID;
    }
    Serialization::ReadVersioned(stream, m_presentValue.edit(), version, 4, FixedPointT<8>(0));
    stream >> m_trigger;
    stream >> m_actionStates;
    stream >> m_decisionStates;
    stream >> m_definitions;
    SyncDefsToBlackboard();
    stream >> m_managedContracts;
}

// Linux XP2 RVA 0x26b3d60
BehaviorTree::BehaviorTree()
    : m_syncArchive(*this, "BehaviorTree", AutoVariable::GetSyncManager()),
      m_numNodes("m_numNodes", m_syncArchive, 0u, false),
      m_definitions("m_definitions", m_syncArchive),
      m_decisionStates("m_decisionStates", m_syncArchive),
      m_actionStates("m_actionStates", m_syncArchive),
      m_parent(nullptr),
      m_isActive("m_isActive", m_syncArchive, false, false),
      m_isTemporary("m_isTemporary", m_syncArchive, false, false),
      m_markForDestroy("m_markForDestroy", m_syncArchive, false, false),
      m_allowRecruiting("m_allowRecruiting", m_syncArchive, true, false),
      m_actionsTaken("m_actionsTaken", m_syncArchive, false, false),
      m_controlId("m_controlId", m_syncArchive, GameCore::INVALID_ID, false),
      m_treeId("m_treeId", m_syncArchive, GameCore::INVALID_ID, false),
      m_requestPriority("m_requestPriority", m_syncArchive, Control::ControlPriority(-1), false),
      m_recruitPriority("m_recruitPriority", m_syncArchive, Control::ControlPriority(-1), false),
      m_presentValue("m_presentValue", m_syncArchive, FixedPointT<8>(0), false),
      m_callbacks(this),
      m_treeManager(nullptr),
      m_onRequestUnitHandle(),
      m_ownerName("m_ownerName", m_syncArchive),
      m_name("m_name", m_syncArchive),
      m_trigger("m_trigger", m_syncArchive),
      m_operationId("m_operationId", m_syncArchive, GameCore::INVALID_ID, false),
      m_managedContracts("m_managedContracts", m_syncArchive) {
    if (!s_UpdateFunctionsInitialized) InitializeUpdateFunctions();
    m_definitions.SetDeltaDesyncCallback(
        fastdelegate::FastDelegate1<FAutoVariableBase*, void>(&BehaviorTree::SynchronizeDefinitions));
}

// Linux XP2 RVA 0x26b5ea0
void BehaviorTree::Uninitialize() {
    auto& contracts = m_managedContracts.edit();
    for (auto& contract : contracts) {
        if (contract.get() && contract->GetOwner() == GetControlId()) {
            contract->CancelContract();
            contract.Release();
        }
    }
    m_managedContracts.edit().clear();

    if (m_treeManager && m_treeManager->GetOwner()) {
        GameCore::AI::Control::Manager* control = &m_treeManager->GetOwner()->GetAiControlManager();
        if (m_controlId != GameCore::INVALID_ID) {
            if (auto* controller = control->Find(m_controlId.get())) {
                if (&controller->GetCallbacks() == &m_callbacks)
                    control->DestroyController(m_controlId.get());
            }
        }
        m_treeManager->GetOwner()->GetSignals().OnRequestUnits.Unsubscribe(m_onRequestUnitHandle);
    }

    for (auto& definition : m_definitions.edit())
        definition.Data.UninitializeData(definition.NodeType);
    m_definitions.edit().clear();
    m_decisionStates.edit().clear();
    m_actionStates.edit().clear();
    m_numNodes = 0;
    m_parent = nullptr;
    m_isActive = false;
    m_isTemporary = false;
    m_markForDestroy = false;
    m_allowRecruiting = true;
    m_actionsTaken = false;
    m_controlId = GameCore::INVALID_ID;
    m_treeId = GameCore::INVALID_ID;
    m_requestPriority = Control::ControlPriority(-1);
    m_recruitPriority = Control::ControlPriority(-1);
    m_ownerName.edit().Empty();
    m_name.edit().Empty();
    m_treeManager = nullptr;
    if (auto* operation = EditOperation()) {
        operation->Uninitialize();
        m_operationId = GameCore::INVALID_ID;
    }
}

// Linux XP2 RVA 0x26b6300
void BehaviorTree::InitializeSignals() {
    m_onRequestUnitHandle = m_treeManager->GetOwner()->GetSignals().OnRequestUnits.Subscribe(
        GameCore::Message::Slot<BehaviorTree, GameCore::IdList, Control::ControlPriority,
                                int, bool, GameCore::IDType>(this, &BehaviorTree::ReleaseUnits));
}

// Linux XP2 RVA 0x26b6520
void BehaviorTree::Reset(Control::ControlPriority priority, bool firstActivation) {
    if (m_requestPriority == priority) {
        char* actionsBegin = reinterpret_cast<char*>(m_actionStates.edit().begin());
        char* actionsEnd = reinterpret_cast<char*>(m_actionStates.edit().end());
        if (actionsEnd - actionsBegin > 0) std::memset(actionsBegin, 0, actionsEnd - actionsBegin);
        m_isActive = false;
        if (m_treeManager) m_treeManager->EditBlackboard().CleanJobs();

        for (auto& contract : m_managedContracts.edit()) {
            if (contract == nullptr ||
                contract->GetProgress() == Control::Contract::ContractProgress::CP_INVALID)
                contract.Release();
        }
        m_managedContracts.edit().erase(
            std::remove(m_managedContracts.edit().begin(), m_managedContracts.edit().end(), nullptr),
            m_managedContracts.edit().end());
        m_actionsTaken = false;
    }
}

// Linux XP2 RVA 0x26b66b0
bool BehaviorTree::Update(Control::ControlPriority priority) {
    bool result = true;
    if (m_numNodes.get() == 0 || !m_treeManager || !(m_requestPriority == priority) ||
        m_markForDestroy.get())
        return result;

    GameCore::Player::Instance* owner = m_treeManager->GetOwner();
    if (m_actionStates.get()[0] != ACTION_STATE::BT_READY &&
        m_actionStates.get()[0] != ACTION_STATE::BT_DEFERRED) {
        result = m_actionStates.get()[0] != ACTION_STATE::BT_READY;
    } else {
        for (unsigned int i = 0; i < m_numNodes.get(); i = Next(i)) {
            NodeDefinition& definition = m_definitions.edit()[i];
            DecisionState& decision = m_decisionStates.edit()[i];
            m_actionStates.edit()[i] = UpdateNode(i, *owner, definition, decision);
            if (m_actionStates.get()[i] == ACTION_STATE::BT_ERROR)
                m_actionStates.edit()[0] = ACTION_STATE::BT_ERROR;
        }

        ACTION_STATE topActionState = m_actionStates.get()[0];
        if (topActionState != ACTION_STATE::BT_READY && topActionState != ACTION_STATE::BT_ERROR &&
            topActionState != ACTION_STATE::BT_DEFERRED) {
            DoGameCoreActions(priority);
            m_actionsTaken = true;
        }
        result = topActionState != ACTION_STATE::BT_DEFERRED;
    }
    return result;
}

// Linux XP2 RVA 0x26b6890
ACTION_STATE BehaviorTree::UpdateNode(unsigned int index, const GameCore::Player::Instance& owner,
                                      NodeDefinition& definition, DecisionState& decision) {
    unsigned int parentIndex = m_decisionStates.get()[index].Parent;
    bool runFromDeferred = false;
    if (parentIndex != index) {
        runFromDeferred = true;
        if (m_actionStates.get()[parentIndex] != ACTION_STATE::BT_DEFERRED)
            runFromDeferred = false;
    }

    ACTION_STATE result;
    switch (definition.NodeShape) {
    case NODE_SHAPE::NS_DECISION:
    case NODE_SHAPE::NS_SUBTREE: {
        if (!s_DecisionUpdateFunctions[definition.NodeType]) return ACTION_STATE::BT_ERROR;
        auto update = s_DecisionUpdateFunctions[definition.NodeType];
        NodeData& data = definition.Data;
        ACTION_STATE selectorState = m_actionStates.get()[index];
        result = update(data, selectorState, runFromDeferred, owner, *this);
        break;
    }
    case NODE_SHAPE::NS_PARENT:
        if (!s_SelectorUpdateFunctions[definition.NodeType]) return ACTION_STATE::BT_ERROR;
        result = s_SelectorUpdateFunctions[definition.NodeType](decision, definition.Data);
        break;
    case NODE_SHAPE::NS_LEAF:
        if (!s_LeafUpdateFunctions[definition.NodeType]) return ACTION_STATE::BT_ERROR;
        result = s_LeafUpdateFunctions[definition.NodeType](definition.Data, owner, *this);
        break;
    case NODE_SHAPE::NS_DECORATOR:
        if (!s_DecoratorUpdateFunctions[definition.NodeType]) return ACTION_STATE::BT_ERROR;
        result = s_DecoratorUpdateFunctions[definition.NodeType](
            decision, definition.Data, owner, *this);
        break;
    default:
        return ACTION_STATE::BT_ERROR;
    }
    if (runFromDeferred) return ACTION_STATE::BT_DEFERRED;
    return result;
}

// Linux XP2 RVA 0x26b6a20
unsigned int BehaviorTree::Next(unsigned int index) {
    DecisionState& currentDecision = m_decisionStates.edit()[index];
    const unsigned int nextIndex = s_NextIndexFunctions[m_definitions.get()[index].NodeType](
        index, currentDecision);
    const unsigned int parentsNextIndex = ParentUpdate(index);
    return nextIndex > parentsNextIndex ? nextIndex : parentsNextIndex;
}

// Linux XP2 RVA 0x26b6a90
void BehaviorTree::DoGameCoreActions(Control::ControlPriority priority) {
    if (m_requestPriority.get() != priority || m_actionsTaken.get()) return;

    GameCore::Context::Globals::GetLogging()->GetLogFile(0xfb86ecbfu);
    for (unsigned int i = 0; i < m_numNodes.get(); ++i) {
        const NodeDefinition& definition = m_definitions.get()[i];
        const NODE_TYPE nodeType = definition.NodeType;
        if (!s_ExecuteFunctions[nodeType]) continue;
        if (m_actionStates.get()[i] == ACTION_STATE::BT_SUCCESS ||
            m_actionStates.get()[i] == ACTION_STATE::BT_RUNNING) {
            s_ExecuteFunctions[nodeType](m_definitions.edit()[i].Data, *this, *m_treeManager,
                                         *m_treeManager->GetOwner());
        }
    }

    if (!m_markForDestroy.get() &&
        (!m_isTemporary.get() || GetActionState() == ACTION_STATE::BT_RUNNING ||
         GetActionState() == ACTION_STATE::BT_READY))
        ReleaseUnusedUnits();
    m_actionsTaken = true;
}

// Linux XP2 RVA 0x26b6c40
void BehaviorTree::ReleaseUnusedUnits() {
    GameCore::Player::Instance* owner = m_treeManager->GetOwner();
    GameCore::IdList myUnits;
    if (!owner->IsHuman()) {
        owner->GetAiControlManager().GetMyUnits(m_controlId.get(), myUnits);
        GameCore::IdList::iterator it = myUnits.begin();
        while (it != myUnits.end()) {
            GameCore::Unit::Instance* unit = owner->GetUnits().Find(*it);
            if (unit && !unit->HasProcessedTurn()) {
                if (m_allowRecruiting.get() && m_operationId == GameCore::INVALID_ID)
                    unit->SetAiController(GameCore::INVALID_ID);
                else
                    unit->SetProcessedTurn(true);
            }
            ++it;
        }
    }
}

// Linux XP2 RVA 0x26b6d70
GameCore::IdList BehaviorTree::ReleaseUnits(Control::ControlPriority priority, int value,
                                            bool steal, GameCore::IDType requestor) {
    GameCore::IdList ownedUnits;
    GameCore::IdList releasedUnits;
    if (!m_treeManager || !m_treeManager->GetOwner()) return ownedUnits;
    if (m_controlId.get() != requestor) {
        if (CanRecruit() | steal) {
            bool release = false;
            if (m_requestPriority.get() < priority) {
                release = true;
            } else if (CanRecruit()) {
                if (m_requestPriority.get() == priority &&
                    m_presentValue.get().AsInt() < value)
                    release = true;
            }
            if (release) {
                m_treeManager->GetOwner()->GetAiControlManager().GetMyUnits(m_controlId.get(), ownedUnits);
                const GameCore::Player::Units& playerUnits = m_treeManager->GetOwner()->GetUnits();
                for (unsigned int& unitId : ownedUnits) {
                    GameCore::Unit::Instance *const & unit = playerUnits.Find(unitId);
                    if (!unit || unit->IsDelayedDeath()) continue;
                    if (unit->GetFormation()->GetUnitCount() == 1) releasedUnits.push_back(unitId);
                }
            }
        }
    }
    return releasedUnits;
}

// Linux XP2 RVA 0x26b72b0
unsigned int BehaviorTree::ParentUpdate(unsigned int index) {
    unsigned int parent = m_decisionStates.get()[index].Parent;
    while (parent < index) {
        NODE_TYPE nodeType = m_definitions.get()[parent].NodeType;
        const NODE_SHAPE nodeShape = m_definitions.get()[parent].NodeShape;
        if (nodeShape != NODE_SHAPE::NS_PARENT && nodeShape != NODE_SHAPE::NS_DECORATOR)
            break;
        if (!s_SelectorParentFunctions[nodeType]) break;
        auto update = s_SelectorParentFunctions[nodeType];

        ACTION_STATE& currentState = m_actionStates.edit()[parent];
        const ACTION_STATE childState = m_actionStates.edit()[index];
        NodeData& data = m_definitions.edit()[parent].Data;
        DecisionState& decision = m_decisionStates.edit()[parent];
        const unsigned int nextIndex = update(currentState, childState, index, data, decision);
        if (!nextIndex) break;
        if (nextIndex > ParentUpdate(m_decisionStates.get()[index].Parent)) return nextIndex;
        index = m_decisionStates.get()[index].Parent;
        parent = m_decisionStates.get()[index].Parent;
    }
    return 0;
}

// Linux XP2 RVA 0x1fcce50
void BehaviorTree::AssignTrigger(const GameModifierAnalysis& trigger) {
    m_trigger = trigger;
}

// Linux XP2 RVA 0x1fcce60
IDType BehaviorTree::GetControlId() const {
    return m_parent ? m_parent->GetControlId() : m_controlId.get();
}

// Linux XP2 RVA 0x1fe4830
IDType BehaviorTree::GetTreeId() const {
    return m_parent ? m_parent->GetTreeId() : m_treeId.get();
}

// Linux XP2 RVA 0x1fe4d20
void BehaviorTree::ChangeOwnerName(const ::String::Basic& name) {
    m_ownerName = name;
}

// Linux XP2 RVA 0x1fe4d30
void BehaviorTree::SetPresentValue(GameCore::FixedPoint value) {
    m_presentValue = value;
}

// Linux XP2 RVA 0x214eeb0
Control::ControlPriority BehaviorTree::GetRecruitPriority() const {
    if (m_recruitPriority != Control::ControlPriority::CP_INVALID_PRIORITY)
        return m_recruitPriority.get();
    return GetRequestPriority();
}

// Linux XP2 RVA 0x214f930
Control::ControlPriority BehaviorTree::GetRequestPriority() const {
    return m_parent ? m_parent->GetRequestPriority() : m_requestPriority.get();
}

// Linux XP2 RVA 0x1fe4d40
void BehaviorTree::SetRecruitPriority(GameCore::AI::Control::ControlPriority priority) {
    m_recruitPriority = priority;
}

// Linux XP2 RVA 0x1fe5980
void BehaviorTree::MarkForDestroy() {
    m_markForDestroy = true;
}

// Linux XP2 RVA 0x26b5c90
BehaviorTree::~BehaviorTree() {
    Uninitialize();
}

// Linux XP2 RVA 0x26b61d0
void BehaviorTree::Initialize(unsigned int numNodes, GameCore::AI::BehaviorTree::Manager & manager, bool isPrototype) {
    m_numNodes = numNodes;
    if (m_numNodes.get()) {
        m_definitions.edit().resize(numNodes);
        m_decisionStates.edit().resize(numNodes);
        m_actionStates.edit().resize(numNodes, ACTION_STATE::BT_READY);
        std::memset(m_definitions.edit().data(), 0, sizeof(NodeDefinition) * numNodes);
        std::memset(m_decisionStates.edit().data(), 0, sizeof(DecisionState) * numNodes);
    } else {
        m_definitions.edit().clear();
        m_decisionStates.edit().clear();
        m_actionStates.edit().clear();
    }
    m_treeManager = &manager;
    if (!isPrototype) InitializeSignals();
}

// Linux XP2 RVA 0x26b63a0
void BehaviorTree::InitializePostLoad() {
    for (auto& handle : m_managedContracts.edit()) handle.InitializePostLoad();
}

// Linux XP2 RVA 0x26b63f0
void BehaviorTree::InitializeTreeId(IDType index) {
    m_treeId = index;
    const Player::ComponentID id{m_treeManager->GetOwner()->GetID(), index, Player::ComponentID::AI_BEHAVIORTREE};
    m_syncArchive.SetID(id.GetBits());
    m_syncArchive.getHeader().SetPriority(5);
    m_syncArchive.SetDebugFullPayloadDeltaUnion(true);
}

// Linux XP2 RVA 0x26b6480
Operation::Operation* BehaviorTree::EditOperation() {
    if (!m_treeManager) return nullptr;
    return m_treeManager->GetOwner()->GetMilitaryAI().EditOperation(m_operationId.get());
}

// Linux XP2 RVA 0x26b5c20
void BehaviorTree::SynchronizeDefinitions(FAutoVariableBase* nodeDefs) {
    const Player::ComponentID id(nodeDefs->GetOwnerID());
    const PlayerTypes owner = id.GetPlayer();
    auto& manager = Player::Manager::GetInstance().GetPlayer(owner).GetBehaviorTreeManager();
    if (auto* tree = manager.FindById(id.GetID())) tree->SyncDefsToBlackboard();
}

// Linux XP2 RVA 0x26b64b0
void BehaviorTree::AddToAiControl(Player::Instance& player, Control::ControlPriority priority) {
    if (auto* controller = player.GetAiControlManager().CreateController(&m_callbacks)) {
        controller->SetRunPriority(priority);
        m_controlId = controller->GetID();
    }
    m_requestPriority = priority;
}

// Linux XP2 RVA 0x26b6f50
bool BehaviorTree::CheckForDestroy(Control::ControlPriority priority) {
    if (m_requestPriority.get() != priority) return false;
    if (m_markForDestroy.get() ||
        (m_isTemporary.get() && GetActionState() != ACTION_STATE::BT_RUNNING &&
         GetActionState() != ACTION_STATE::BT_READY)) {
        m_treeManager->DestroyTree(m_treeId.get(), m_operationId.get());
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x26b6fb0
int BehaviorTree::CreateChildTree(const ::String::Basic & treeName, const char * tags) {
    return -1;
}

// Linux XP2 RVA 0x26b6fc0
GameCore::AI::BehaviorTree::BehaviorTree * BehaviorTree::GetChildTree(int i) {
    return nullptr;
}

// Linux XP2 RVA 0x26b6fd0
GameCore::AI::BehaviorTree::BehaviorTree & BehaviorTree::GetNextChild() {
    return *this;
}

// Linux XP2 RVA 0x26b6fe0
const Blackboard& BehaviorTree::GetBlackboard() const {
    return m_treeManager->GetBlackboard();
}

// Linux XP2 RVA 0x26b6ff0
Blackboard& BehaviorTree::EditBlackboard() {
    return m_treeManager->EditBlackboard();
}

// Linux XP2 RVA 0x26b7030
const Operation::Operation* BehaviorTree::GetOperation() const {
    if (!m_treeManager) return nullptr;
    return m_treeManager->GetOwner()->GetMilitaryAI().GetOperation(m_operationId.get());
}

// Linux XP2 RVA 0x26b7000
void BehaviorTree::AssignOperation(GameCore::AI::Operation::Operation * operation) {
    m_operationId = operation->GetControlId();
}

// Linux XP2 RVA 0x26b7060
void BehaviorTree::ManageContract(GameCore::AI::Control::Handle & contract) {
    m_managedContracts.edit().push_back(contract);
}

// Linux XP2 RVA 0x26b7080
Control::Handle BehaviorTree::GetContract(IDType id) {
    for (const auto& contract : m_managedContracts.get())
        if (contract->GetId() == id) return contract;
    return {};
}

// Linux XP2 RVA 0x26b7110
const Control::Handle BehaviorTree::GetContract(IDType id) const {
    for (const auto& contract : m_managedContracts.get())
        if (contract->GetId() == id) return contract;
    return {};
}

// Linux XP2 RVA 0x26b71a0
void BehaviorTree::RemoveContract(IDType id) {
    m_managedContracts.edit().erase(
        std::remove_if(m_managedContracts.edit().begin(), m_managedContracts.edit().end(),
                       [&id](const Control::Handle& contract) { return contract->GetId() == id; }),
        m_managedContracts.edit().end());
}

// Linux XP2 RVA 0x26b7760
const ::String::Basic& BehaviorTree::GetTreeName() const {
    return m_name.get();
}

// Linux XP2 RVA 0x26b8400
ACTION_STATE BehaviorTree::GetActionState() const {
    ACTION_STATE result = ACTION_STATE::BT_ERROR;
    if (m_numNodes.get()) result = m_actionStates.get()[0];
    return result;
}

// Linux XP2 RVA 0x26d72c0
GameCore::FixedPoint BehaviorTree::GetPresentValue() const {
    return m_presentValue.get();
}

// Linux XP2 RVA 0x26e5860
bool BehaviorTree::IsInitialized() const {
    return m_numNodes.get() != 0;
}

// Linux XP2 RVA 0x26b7460
void BehaviorTree::SyncDefsToBlackboard() {
    if (!m_treeManager) return;
    for (auto& def : m_definitions.edit())
        def.Data.SyncNodeData(def.NodeType, m_treeManager->EditBlackboard());
}

// Linux XP2 RVA 0x26b8ba0
unsigned int BehaviorTree::DefaultNextIndexFunction(unsigned int index, const GameCore::AI::BehaviorTree::DecisionState & decision) {
    return index + 1;
}

// Linux XP2 RVA 0x26dc9a0
void BehaviorTree::Activate() {
    m_isActive = true;
}

// Linux XP2 RVA 0x26ddac0
void BehaviorTree::SetAllowRecruiting(bool allow) {
    m_allowRecruiting = allow;
}

// Linux XP2 RVA 0x26e5970
void BehaviorTree::MakeTemporary() {
    m_isTemporary = true;
}

// Linux XP2 RVA 0x26e5c20
FAutoArchive & BehaviorTree::GetAutoArchive() {
    return m_syncArchive;
}

} // namespace GameCore::AI::BehaviorTree

// Linux XP2 RVA 0x1fe5970
const GameCore::AI::GameModifierAnalysis & GameCore::AI::BehaviorTree::BehaviorTree::GetTrigger() const { return m_trigger.get(); }

// Linux XP2 RVA 0x2167520
bool GameCore::AI::BehaviorTree::BehaviorTree::CanRecruit() const { return m_allowRecruiting.get(); }
