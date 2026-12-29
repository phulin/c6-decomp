#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::AI::BehaviorTree {

enum class ACTION_STATE : int { BT_READY = 0, BT_SUCCESS = 1, BT_RUNNING = 2, BT_FAILURE = 3, BT_ERROR = 4, BT_DEFERRED = 5, BT_NUM = 6, };

static const char * const ACTION_STATE_NAMES[] = {"READY", "SUCCESS", "RUNNING", "FAILURE", "ERROR", "DEFERRED", "INVALID"};

struct DecisionState {
    unsigned int Parent;
    unsigned int Jump;
    unsigned int FirstChild;
    unsigned int LastChild;
    unsigned int StartAt;
};

enum NODE_SHAPE { NS_PARENT = 0, NS_LEAF = 1, NS_DECISION = 2, NS_DECORATOR = 3, NS_SUBTREE = 4, };

} // namespace GameCore::AI::BehaviorTree

#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.h"

namespace GameCore::AI::BehaviorTree {

struct GetterData {
    static const int MAX_TREE_DATA = 9;
    GameCore::AI::BehaviorTree::SharedData<void *> Get[9];
};

} // namespace GameCore::AI::BehaviorTree

class AutoVariableString;
namespace GameCore::AI::BehaviorTree { class Blackboard; }
namespace GameCore::AI::BehaviorTree { class ConcurrentNode; }
namespace GameCore::AI::BehaviorTree { class OperationAttackUnits; }
namespace GameCore::AI::BehaviorTree { class OperationChangeTarget; }
namespace GameCore::AI::BehaviorTree { class OperationNavalEscort; }
namespace GameCore::AI::BehaviorTree { class OperationProtectUnits; }
namespace GameCore::AI::BehaviorTree { class SequenceNode; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/NodeDataStructs.h"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::AI::BehaviorTree {

union NodeData {
    GameCore::AI::BehaviorTree::AddGoalTechData AddGoalTech;
    GameCore::AI::BehaviorTree::ArcheologistDigData ArchaeologistDig;
    GameCore::AI::BehaviorTree::ArcheologistDonateData ArchaeologistDonate;
    GameCore::AI::BehaviorTree::BarbarianRaidingScoreData BarbarianRaiding;
    GameCore::AI::BehaviorTree::BarbarianRecruitData BarbarianRecruit;
    GameCore::AI::BehaviorTree::BarbarianSpawnRateData BarbarianSpawn;
    GameCore::AI::BehaviorTree::BuildFromCityData BuildFromCity;
    GameCore::AI::BehaviorTree::BuildImprovementData BuildImprovement;
    GameCore::AI::BehaviorTree::BuildMilitaryImprovementData BuildMilitaryImprovement;
    GameCore::AI::BehaviorTree::BuildProductionData BuildProduction;
    GameCore::AI::BehaviorTree::CancelContractData CancelContract;
    GameCore::AI::BehaviorTree::CheckPlotData CheckPlot;
    GameCore::AI::BehaviorTree::ChooseCityData ChooseCity;
    GameCore::AI::BehaviorTree::ChooseImprovementData ChooseImprovement;
    GameCore::AI::BehaviorTree::CityAttackUnitsData CityAttackUnits;
    GameCore::AI::BehaviorTree::CityBuildRailroadData CityBuildRailroad;
    GameCore::AI::BehaviorTree::ClearPlotData ClearPlot;
    GameCore::AI::BehaviorTree::ConcurrentNodeData ConcurrentNode;
    GameCore::AI::BehaviorTree::ContractData Contracts;
    GameCore::AI::BehaviorTree::DecodeTriggerData DecodeTrigger;
    GameCore::AI::BehaviorTree::DiplomacyData Diplomacy;
    GameCore::AI::BehaviorTree::FindTargetsData FindTargets;
    GameCore::AI::BehaviorTree::FindUnitsData FindUnits;
    GameCore::AI::BehaviorTree::GarrisonCityData GarrisonCity;
    GameCore::AI::BehaviorTree::HasGreatPersonData HasGreatPerson;
    GameCore::AI::BehaviorTree::HasInquisitionData HasInquisition;
    GameCore::AI::BehaviorTree::HasPlayerAbilityData HasPlayerAbility;
    GameCore::AI::BehaviorTree::InDifficultyData InDifficulty;
    GameCore::AI::BehaviorTree::IntervalData Interval;
    GameCore::AI::BehaviorTree::IsAtWarData IsAtWar;
    GameCore::AI::BehaviorTree::IsNearFalloutData IsNearFallout;
    GameCore::AI::BehaviorTree::IsCityThreatenedData IsCityThreatened;
    GameCore::AI::BehaviorTree::LaunchInquisitionData LaunchInquisition;
    GameCore::AI::BehaviorTree::LaunchNukesData LaunchNukes;
    GameCore::AI::BehaviorTree::LockUnitsData LockUnits;
    GameCore::AI::BehaviorTree::LuaScriptData LuaScript;
    GameCore::AI::BehaviorTree::MakeFormationData MakeFormation;
    GameCore::AI::BehaviorTree::MoveUnitData MoveUnit;
    GameCore::AI::BehaviorTree::NavalChooseTargetData NavalChooseTarget;
    GameCore::AI::BehaviorTree::NotifyOwnerData NotifyOwner;
    GameCore::AI::BehaviorTree::OperationAirAssaultData OperationAirAssault;
    GameCore::AI::BehaviorTree::OperationAttackUnitsData OperationAttackUnits;
    GameCore::AI::BehaviorTree::OperationChangeTargetData OperationChangeTarget;
    GameCore::AI::BehaviorTree::OperationIsReadyData OperationIsReady;
    GameCore::AI::BehaviorTree::OperationMoveData OperationMove;
    GameCore::AI::BehaviorTree::OperationNavalEscortData OperationNavalEscort;
    GameCore::AI::BehaviorTree::OperationPillageData OperationPillage;
    GameCore::AI::BehaviorTree::OperationProtectUnitsData OperationProtectUnits;
    GameCore::AI::BehaviorTree::ProtectUnitData ProtectUnit;
    GameCore::AI::BehaviorTree::PurchasePlotData PurchasePlot;
    GameCore::AI::BehaviorTree::RecruitUnitsData RecruitUnits;
    GameCore::AI::BehaviorTree::ReservePlotData ReservePlot;
    GameCore::AI::BehaviorTree::RunBehaviorTreeData RunBehaviorTree;
    GameCore::AI::BehaviorTree::SequenceNodeData SequenceNode;
    GameCore::AI::BehaviorTree::SettleActionData SettleAction;
    GameCore::AI::BehaviorTree::SpyChooseMissionData SpyChooseMission;
    GameCore::AI::BehaviorTree::SpyDoOperationData SpyDoOperation;
    GameCore::AI::BehaviorTree::SpyMoveToCityData SpyMoveToCity;
    GameCore::AI::BehaviorTree::TurnLimitData TurnLimit;
    GameCore::AI::BehaviorTree::UpgradeUnitsData UpgradeUnits;
    GameCore::AI::BehaviorTree::UseGreatPersonData UseGreatPerson;
    GameCore::AI::BehaviorTree::GetterData GetData;
    // XP2 declaration 0x26eb070
    void ReadNodeData(::Serialization::IStream & stream, GameCore::AI::BehaviorTree::NODE_TYPE node);
    // XP2 declaration 0x26e9ff0
    void WriteNodeData(::Serialization::OStream & stream, GameCore::AI::BehaviorTree::NODE_TYPE node) const;
    // XP2 declaration 0x26ec780
    AutoVariableString ToStringNodeData(GameCore::AI::BehaviorTree::NODE_TYPE node) const;
    // XP2 declaration 0x26ec930
    void SyncNodeData(GameCore::AI::BehaviorTree::NODE_TYPE node, GameCore::AI::BehaviorTree::Blackboard & blackboard);
    // XP2 declaration 0x26ed440
    void UninitializeData(GameCore::AI::BehaviorTree::NODE_TYPE node);
};

} // namespace GameCore::AI::BehaviorTree

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::AI::BehaviorTree {

struct NodeDefinition {
    GameCore::AI::BehaviorTree::NODE_SHAPE NodeShape;
    GameCore::AI::BehaviorTree::NODE_TYPE NodeType;
    GameCore::AI::BehaviorTree::NodeData Data;
    uint NumSharedData;
    // XP2 declaration 0x26e2380
    // XP2 declaration 0x26e2460
    // XP2 declaration 0x26e2540
    // XP2 declaration 0x26e2620
    // XP2 declaration 0x26e2700
    // XP2 declaration 0x26e27e0
    // XP2 declaration 0x26e28c0
    // XP2 declaration 0x26e29a0
    // XP2 declaration 0x26e2a80
    // XP2 declaration 0x26e2b60
    // XP2 declaration 0x26e2c40
    // XP2 declaration 0x26e2d20
    template<class MethodT0>
    GameCore::AI::BehaviorTree::SharedData<MethodT0> & Get(unsigned int i);
};

// Linux XP2 template NodeDefinition.Get
template<class T>
SharedData<T>& NodeDefinition::Get(unsigned i) {
    C6_ASSERT(sizeof(SharedData<T>) == sizeof(SharedData<void*>));
    return reinterpret_cast<SharedData<T>&>(Data.GetData.Get[i]);
}

extern NODE_TYPE NT_CONCURRENT;
extern NODE_TYPE NT_PRIORITY;
extern NODE_TYPE NT_SEQUENCE;
extern NODE_TYPE NT_ADDGOALTECH;
extern NODE_TYPE NT_BUILD_FROM_CITY;
extern NODE_TYPE NT_FINDUNIT;
extern NODE_TYPE NT_NOTIFY_OWNER;
extern NODE_TYPE NT_BARBARIAN_SPAWN;
extern NODE_TYPE NT_RUNTREE;
extern NODE_TYPE NT_OPERATION_MOVE;
extern NODE_TYPE NT_DECODE_TRIGGER;
extern NODE_TYPE NT_CHOOSE_CITY;
extern NODE_TYPE NT_BUILDIMPROVEMENT;
extern NODE_TYPE NT_BUILDMILITARYIMPROVEMENT;
extern NODE_TYPE NT_BUILDPRODUCTION;
extern NODE_TYPE NT_MOVEUNIT;
extern NODE_TYPE NT_OPERATION_ATTACK;
extern NODE_TYPE NT_NOT;
extern NODE_TYPE NT_PURCHASE_PLOT;
extern NODE_TYPE NT_RECRUIT_UNITS;
extern NODE_TYPE NT_OPERATION_MOVE_ATTACK;
extern NODE_TYPE NT_CHOOSE_IMPROVEMENT;
extern NODE_TYPE NT_BARBARIAN_RAID;
extern NODE_TYPE NT_DIFFICULTY_DECORATOR;
extern NODE_TYPE NT_SETTLE_ACTION;
extern NODE_TYPE NT_CHECK_PLOT;
extern NODE_TYPE NT_CLEAR_PLOT;
extern NODE_TYPE NT_BARBARIAN_RECRUIT;
extern NODE_TYPE NT_INTERVAL_DECORATOR;
extern NODE_TYPE NT_OPERATION_PROTECT;
extern NODE_TYPE NT_TURNLIMIT_DECORATOR;
extern NODE_TYPE NT_OPERATION_CHANGE_TARGET;
extern NODE_TYPE NT_OPERATION_IS_READY;
extern NODE_TYPE NT_CONTRACT_DECORATOR;
extern NODE_TYPE NT_OPERATION_AIR_ATTACK;
extern NODE_TYPE NT_OPERATION_CITY_ATTACK;
extern NODE_TYPE NT_MAKE_FORMATION;
extern NODE_TYPE NT_PROTECT_UNIT;
extern NODE_TYPE NT_CITY_ATTACK_UNITS;
extern NODE_TYPE NT_NAVAL_CHOOSE_TARGET;
extern NODE_TYPE NT_NAVAL_PATROL;
extern NODE_TYPE NT_NAVAL_PILLAGE;
extern NODE_TYPE NT_RESERVE_PLOT;
extern NODE_TYPE NT_OPERATION_PILLAGE;
extern NODE_TYPE NT_OPERATION_SIEGE_CITY;
extern NODE_TYPE NT_OPERATION_GARRISON_CITY;
extern NODE_TYPE NT_CITY_THREATENED;
extern NODE_TYPE NT_CITY_CAN_ALPHA;
extern NODE_TYPE NT_CITY_BUILD_RAILROAD;
extern NODE_TYPE NT_IS_AT_WAR;
extern NODE_TYPE NT_FIND_TARGETS;
extern NODE_TYPE NT_HAS_VALID_TARGET;
extern NODE_TYPE NT_UPGRADE_UNITS;
extern NODE_TYPE NT_HAS_GREAT_PERSON;
extern NODE_TYPE NT_USE_GREAT_PERSON;
extern NODE_TYPE NT_CANCEL_CONTRACT;
extern NODE_TYPE NT_LOCK_UNITS;
extern NODE_TYPE NT_DIPLOMACY;
extern NODE_TYPE NT_SPY_CHOOSE_MISSION;
extern NODE_TYPE NT_SPY_DO_OPERATION;
extern NODE_TYPE NT_SPY_MOVE_TO_CITY;
extern NODE_TYPE NT_ARCHAEOLOGIST_DIG;
extern NODE_TYPE NT_ARCHAEOLOGIST_DONATE;
extern NODE_TYPE NT_OPERATION_NAVAL_ESCORT;
extern NODE_TYPE NT_PLAYER_ABILITY_DECORATOR;
extern NODE_TYPE NT_HAS_INQUISITION;
extern NODE_TYPE NT_LAUNCH_INQUISITION;
extern NODE_TYPE NT_WILL_USE_NUKES;
extern NODE_TYPE NT_OPERATION_LAUNCH_NUKES;
extern NODE_TYPE NT_IS_NEAR_FALLOUT;
extern NODE_TYPE NT_LUA_SCRIPT;
extern NODE_TYPE NT_OPERATION_MILITARY_FORMATION;
extern NODE_TYPE NT_USE_SCRIPTED_COMMAND;

// XP2 declaration 0x26c2a60
void InitializeBehaviorTreeNodeIndices();

} // namespace GameCore::AI::BehaviorTree
