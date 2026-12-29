#include "Reconstruction/inc/GameCore/AI/BehaviorTree/Functions.hpp"
#include "Reconstruction/src/GameCore/AI/BehaviorTree/NodeTypes.hpp"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Reconstruction/src/GameCore/Types/Functions.inl"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"

namespace GameCore::AI::BehaviorTree {

NODE_TYPE NT_CONCURRENT;
NODE_TYPE NT_PRIORITY;
NODE_TYPE NT_SEQUENCE;
NODE_TYPE NT_ADDGOALTECH;
NODE_TYPE NT_BUILD_FROM_CITY;
NODE_TYPE NT_FINDUNIT;
NODE_TYPE NT_NOTIFY_OWNER;
NODE_TYPE NT_BARBARIAN_SPAWN;
NODE_TYPE NT_RUNTREE;
NODE_TYPE NT_OPERATION_MOVE;
NODE_TYPE NT_DECODE_TRIGGER;
NODE_TYPE NT_CHOOSE_CITY;
NODE_TYPE NT_BUILDIMPROVEMENT;
NODE_TYPE NT_BUILDMILITARYIMPROVEMENT;
NODE_TYPE NT_BUILDPRODUCTION;
NODE_TYPE NT_MOVEUNIT;
NODE_TYPE NT_OPERATION_ATTACK;
NODE_TYPE NT_NOT;
NODE_TYPE NT_PURCHASE_PLOT;
NODE_TYPE NT_RECRUIT_UNITS;
NODE_TYPE NT_OPERATION_MOVE_ATTACK;
NODE_TYPE NT_CHOOSE_IMPROVEMENT;
NODE_TYPE NT_BARBARIAN_RAID;
NODE_TYPE NT_DIFFICULTY_DECORATOR;
NODE_TYPE NT_SETTLE_ACTION;
NODE_TYPE NT_CHECK_PLOT;
NODE_TYPE NT_CLEAR_PLOT;
NODE_TYPE NT_BARBARIAN_RECRUIT;
NODE_TYPE NT_INTERVAL_DECORATOR;
NODE_TYPE NT_OPERATION_PROTECT;
NODE_TYPE NT_TURNLIMIT_DECORATOR;
NODE_TYPE NT_OPERATION_CHANGE_TARGET;
NODE_TYPE NT_OPERATION_IS_READY;
NODE_TYPE NT_CONTRACT_DECORATOR;
NODE_TYPE NT_OPERATION_AIR_ATTACK;
NODE_TYPE NT_OPERATION_CITY_ATTACK;
NODE_TYPE NT_MAKE_FORMATION;
NODE_TYPE NT_PROTECT_UNIT;
NODE_TYPE NT_CITY_ATTACK_UNITS;
NODE_TYPE NT_NAVAL_CHOOSE_TARGET;
NODE_TYPE NT_NAVAL_PATROL;
NODE_TYPE NT_NAVAL_PILLAGE;
NODE_TYPE NT_RESERVE_PLOT;
NODE_TYPE NT_OPERATION_PILLAGE;
NODE_TYPE NT_OPERATION_SIEGE_CITY;
NODE_TYPE NT_OPERATION_GARRISON_CITY;
NODE_TYPE NT_CITY_THREATENED;
NODE_TYPE NT_CITY_CAN_ALPHA;
NODE_TYPE NT_CITY_BUILD_RAILROAD;
NODE_TYPE NT_IS_AT_WAR;
NODE_TYPE NT_FIND_TARGETS;
NODE_TYPE NT_HAS_VALID_TARGET;
NODE_TYPE NT_UPGRADE_UNITS;
NODE_TYPE NT_HAS_GREAT_PERSON;
NODE_TYPE NT_USE_GREAT_PERSON;
NODE_TYPE NT_CANCEL_CONTRACT;
NODE_TYPE NT_LOCK_UNITS;
NODE_TYPE NT_DIPLOMACY;
NODE_TYPE NT_SPY_CHOOSE_MISSION;
NODE_TYPE NT_SPY_DO_OPERATION;
NODE_TYPE NT_SPY_MOVE_TO_CITY;
NODE_TYPE NT_ARCHAEOLOGIST_DIG;
NODE_TYPE NT_ARCHAEOLOGIST_DONATE;
NODE_TYPE NT_OPERATION_NAVAL_ESCORT;
NODE_TYPE NT_PLAYER_ABILITY_DECORATOR;
NODE_TYPE NT_HAS_INQUISITION;
NODE_TYPE NT_LAUNCH_INQUISITION;
NODE_TYPE NT_WILL_USE_NUKES;
NODE_TYPE NT_OPERATION_LAUNCH_NUKES;
NODE_TYPE NT_IS_NEAR_FALLOUT;
NODE_TYPE NT_LUA_SCRIPT;
NODE_TYPE NT_OPERATION_MILITARY_FORMATION;
NODE_TYPE NT_USE_SCRIPTED_COMMAND;

// Linux XP2 RVA 0x26c2a60
void InitializeBehaviorTreeNodeIndices() {
    NT_CONCURRENT = Types::GetIndex(static_cast<NODE_TYPE>(Utilities::MakeHash("Concurrent")));
    NT_PRIORITY = Types::GetIndex(static_cast<NODE_TYPE>(Utilities::MakeHash("Priority")));
    NT_SEQUENCE = Types::GetIndex(static_cast<NODE_TYPE>(Utilities::MakeHash("Sequence")));
    NT_ADDGOALTECH = Types::GetIndex(static_cast<NODE_TYPE>(Utilities::MakeHash("Add Goal Tech")));
    NT_BUILD_FROM_CITY = Types::GetIndex(static_cast<NODE_TYPE>(Utilities::MakeHash("Build Unit")));
    NT_FINDUNIT = Types::GetIndex(static_cast<NODE_TYPE>(Utilities::MakeHash("Find Available Unit")));
    NT_NOTIFY_OWNER = Types::GetIndex(static_cast<NODE_TYPE>(Utilities::MakeHash("Notify Owner")));
    NT_BARBARIAN_SPAWN = Types::GetIndex(static_cast<NODE_TYPE>(Utilities::MakeHash("Barbarian Spawn Change")));
    NT_RUNTREE = Types::GetIndex(static_cast<NODE_TYPE>(Utilities::MakeHash("Run Behavior Tree")));
    NT_OPERATION_MOVE = Types::GetIndex(static_cast<NODE_TYPE>(Utilities::MakeHash("Operation Move")));
    NT_DECODE_TRIGGER = Types::GetIndex(static_cast<NODE_TYPE>(Utilities::MakeHash("Decode Trigger")));
    NT_CHOOSE_CITY = Types::GetIndex(static_cast<NODE_TYPE>(Utilities::MakeHash("Choose City")));
    NT_BUILDIMPROVEMENT = Types::GetIndex(static_cast<NODE_TYPE>(Utilities::MakeHash("Build Improvement")));
    NT_BUILDMILITARYIMPROVEMENT = Types::GetIndex(static_cast<NODE_TYPE>(Utilities::MakeHash("Build Military Improvement")));
    NT_BUILDPRODUCTION = Types::GetIndex(static_cast<NODE_TYPE>(Utilities::MakeHash("Build Production")));
    NT_MOVEUNIT = Types::GetIndex(static_cast<NODE_TYPE>(Utilities::MakeHash("Move Unit")));
    NT_OPERATION_ATTACK = Types::GetIndex(static_cast<NODE_TYPE>(Utilities::MakeHash("Operation Attack")));
    NT_NOT = Types::GetIndex(static_cast<NODE_TYPE>(Utilities::MakeHash("Not")));
    NT_PURCHASE_PLOT = Types::GetIndex(static_cast<NODE_TYPE>(Utilities::MakeHash("Purchase Plot")));
    NT_RECRUIT_UNITS = Types::GetIndex(static_cast<NODE_TYPE>(Utilities::MakeHash("Recruit Units")));
    NT_OPERATION_MOVE_ATTACK = Types::GetIndex(static_cast<NODE_TYPE>(Utilities::MakeHash("Operation Attack Units")));
    NT_CHOOSE_IMPROVEMENT = Types::GetIndex(static_cast<NODE_TYPE>(Utilities::MakeHash("Choose Improvement")));
    NT_BARBARIAN_RAID = Types::GetIndex(static_cast<NODE_TYPE>(Utilities::MakeHash("Barbarian Raid Check")));
    NT_DIFFICULTY_DECORATOR = Types::GetIndex(static_cast<NODE_TYPE>(Utilities::MakeHash("In Difficulty Range")));
    NT_SETTLE_ACTION = Types::GetIndex(static_cast<NODE_TYPE>(Utilities::MakeHash("Settle")));
    NT_CHECK_PLOT = Types::GetIndex(static_cast<NODE_TYPE>(Utilities::MakeHash("Check Plot")));
    NT_CLEAR_PLOT = Types::GetIndex(static_cast<NODE_TYPE>(Utilities::MakeHash("Clear Plot")));
    NT_BARBARIAN_RECRUIT = Types::GetIndex(static_cast<NODE_TYPE>(Utilities::MakeHash("Barbarian Recruit")));
    NT_INTERVAL_DECORATOR = Types::GetIndex(static_cast<NODE_TYPE>(Utilities::MakeHash("Interval")));
    NT_OPERATION_PROTECT = Types::GetIndex(static_cast<NODE_TYPE>(Utilities::MakeHash("Operation Defend Units")));
    NT_TURNLIMIT_DECORATOR = Types::GetIndex(static_cast<NODE_TYPE>(Utilities::MakeHash("Turn Limiter")));
    NT_OPERATION_CHANGE_TARGET = Types::GetIndex(static_cast<NODE_TYPE>(Utilities::MakeHash("Operation Change Target")));
    NT_OPERATION_IS_READY = Types::GetIndex(static_cast<NODE_TYPE>(Utilities::MakeHash("Operation Is Ready")));
    NT_CONTRACT_DECORATOR = Types::GetIndex(static_cast<NODE_TYPE>(Utilities::MakeHash("Contract Manager Decorator")));
    NT_OPERATION_AIR_ATTACK = Types::GetIndex(static_cast<NODE_TYPE>(Utilities::MakeHash("Operation Air Assault")));
    NT_OPERATION_CITY_ATTACK = Types::GetIndex(static_cast<NODE_TYPE>(Utilities::MakeHash("Operation Attack City")));
    NT_MAKE_FORMATION = Types::GetIndex(static_cast<NODE_TYPE>(Utilities::MakeHash("Make Formation")));
    NT_PROTECT_UNIT = Types::GetIndex(static_cast<NODE_TYPE>(Utilities::MakeHash("Protect Unit")));
    NT_CITY_ATTACK_UNITS = Types::GetIndex(static_cast<NODE_TYPE>(Utilities::MakeHash("City Attack")));
    NT_NAVAL_CHOOSE_TARGET = Types::GetIndex(static_cast<NODE_TYPE>(Utilities::MakeHash("Naval Choose Target")));
    NT_NAVAL_PATROL = Types::GetIndex(static_cast<NODE_TYPE>(Utilities::MakeHash("Naval Patrol")));
    NT_NAVAL_PILLAGE = Types::GetIndex(static_cast<NODE_TYPE>(Utilities::MakeHash("Naval Pillage")));
    NT_RESERVE_PLOT = Types::GetIndex(static_cast<NODE_TYPE>(Utilities::MakeHash("Reserve Plot")));
    NT_OPERATION_PILLAGE = Types::GetIndex(static_cast<NODE_TYPE>(Utilities::MakeHash("Operation Pillage")));
    NT_OPERATION_SIEGE_CITY = Types::GetIndex(static_cast<NODE_TYPE>(Utilities::MakeHash("Operation Siege City")));
    NT_OPERATION_GARRISON_CITY = Types::GetIndex(static_cast<NODE_TYPE>(Utilities::MakeHash("Garrison City")));
    NT_CITY_THREATENED = Types::GetIndex(static_cast<NODE_TYPE>(Utilities::MakeHash("Is City Threatened")));
    NT_CITY_CAN_ALPHA = Types::GetIndex(static_cast<NODE_TYPE>(Utilities::MakeHash("Can Alpha City")));
    NT_CITY_BUILD_RAILROAD = Types::GetIndex(static_cast<NODE_TYPE>(Utilities::MakeHash("Railroad Target")));
    NT_IS_AT_WAR = Types::GetIndex(static_cast<NODE_TYPE>(Utilities::MakeHash("Is At War")));
    NT_FIND_TARGETS = Types::GetIndex(static_cast<NODE_TYPE>(Utilities::MakeHash("Find Unit Targets")));
    NT_HAS_VALID_TARGET = Types::GetIndex(static_cast<NODE_TYPE>(Utilities::MakeHash("Has Valid Target")));
    NT_UPGRADE_UNITS = Types::GetIndex(static_cast<NODE_TYPE>(Utilities::MakeHash("Upgrade Units")));
    NT_HAS_GREAT_PERSON = Types::GetIndex(static_cast<NODE_TYPE>(Utilities::MakeHash("Has Great Person")));
    NT_USE_GREAT_PERSON = Types::GetIndex(static_cast<NODE_TYPE>(Utilities::MakeHash("Use Great Person")));
    NT_CANCEL_CONTRACT = Types::GetIndex(static_cast<NODE_TYPE>(Utilities::MakeHash("Cancel Contract")));
    NT_LOCK_UNITS = Types::GetIndex(static_cast<NODE_TYPE>(Utilities::MakeHash("Lock Units")));
    NT_DIPLOMACY = Types::GetIndex(static_cast<NODE_TYPE>(Utilities::MakeHash("Operation Diplomacy")));
    NT_SPY_CHOOSE_MISSION = Types::GetIndex(static_cast<NODE_TYPE>(Utilities::MakeHash("SPY: Choose Mission")));
    NT_SPY_DO_OPERATION = Types::GetIndex(static_cast<NODE_TYPE>(Utilities::MakeHash("SPY: Do Operation")));
    NT_SPY_MOVE_TO_CITY = Types::GetIndex(static_cast<NODE_TYPE>(Utilities::MakeHash("SPY: Travel")));
    NT_ARCHAEOLOGIST_DIG = Types::GetIndex(static_cast<NODE_TYPE>(Utilities::MakeHash("ARCHAEOLOGY: Dig")));
    NT_ARCHAEOLOGIST_DONATE = Types::GetIndex(static_cast<NODE_TYPE>(Utilities::MakeHash("ARCHAEOLOGY: Donate")));
    NT_OPERATION_NAVAL_ESCORT = Types::GetIndex(static_cast<NODE_TYPE>(Utilities::MakeHash("Operation Naval Escort")));
    NT_PLAYER_ABILITY_DECORATOR = Types::GetIndex(static_cast<NODE_TYPE>(Utilities::MakeHash("Has Player Ability")));
    NT_HAS_INQUISITION = Types::GetIndex(static_cast<NODE_TYPE>(Utilities::MakeHash("Has Inquisition")));
    NT_LAUNCH_INQUISITION = Types::GetIndex(static_cast<NODE_TYPE>(Utilities::MakeHash("Launch Inquisition")));
    NT_WILL_USE_NUKES = Types::GetIndex(static_cast<NODE_TYPE>(Utilities::MakeHash("Will use nukes")));
    NT_OPERATION_LAUNCH_NUKES = Types::GetIndex(static_cast<NODE_TYPE>(Utilities::MakeHash("Operation Launch nuke")));
    NT_IS_NEAR_FALLOUT = Types::GetIndex(static_cast<NODE_TYPE>(Utilities::MakeHash("Is Near Fallout")));
    NT_LUA_SCRIPT = Types::GetIndex(static_cast<NODE_TYPE>(Utilities::MakeHash("LUA Script Condition")));
    NT_OPERATION_MILITARY_FORMATION = Types::GetIndex(static_cast<NODE_TYPE>(Utilities::MakeHash("Operation Military Formation")));
    NT_USE_SCRIPTED_COMMAND = Types::GetIndex(static_cast<NODE_TYPE>(Utilities::MakeHash("Use Scripted Command")));
}

} // namespace GameCore::AI::BehaviorTree
