#include "GameCore/AI/BehaviorTree/Functions.hpp"

#include "GameCore/AI/BehaviorTree/Factory.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26c2a60
void InitializeBehaviorTreeNodeIndices() {
    // The simulator dispatches on dense local slots. Store the native collection
    // indices separately so a new game can load a different definition order.
    auto& indices = GlobalAi::IsInstanced()
        ? Context::Globals::GetGame()->GetGlobalAi().indices.behavior_tree_nodes
        : Factory::Edit().detachedIndices;
    indices.assign(static_cast<unsigned>(NODE_TYPE::Count), NODE_TYPE::NT_INVALID_NODE);
    const auto bind = [&](NODE_TYPE slot, const char* name) {
        indices[static_cast<unsigned>(slot)] = Types::GetIndex(static_cast<NODE_TYPE>(Utilities::MakeHash(name)));
    };
    using enum NODE_TYPE;
    bind(NT_CONCURRENT, "Concurrent");
    bind(NT_PRIORITY, "Priority");
    bind(NT_SEQUENCE, "Sequence");
    bind(NT_ADDGOALTECH, "Add Goal Tech");
    bind(NT_BUILD_FROM_CITY, "Build Unit");
    bind(NT_FINDUNIT, "Find Available Unit");
    bind(NT_NOTIFY_OWNER, "Notify Owner");
    bind(NT_BARBARIAN_SPAWN, "Barbarian Spawn Change");
    bind(NT_RUNTREE, "Run Behavior Tree");
    bind(NT_OPERATION_MOVE, "Operation Move");
    bind(NT_DECODE_TRIGGER, "Decode Trigger");
    bind(NT_CHOOSE_CITY, "Choose City");
    bind(NT_BUILDIMPROVEMENT, "Build Improvement");
    bind(NT_BUILDMILITARYIMPROVEMENT, "Build Military Improvement");
    bind(NT_BUILDPRODUCTION, "Build Production");
    bind(NT_MOVEUNIT, "Move Unit");
    bind(NT_OPERATION_ATTACK, "Operation Attack");
    bind(NT_NOT, "Not");
    bind(NT_PURCHASE_PLOT, "Purchase Plot");
    bind(NT_RECRUIT_UNITS, "Recruit Units");
    bind(NT_OPERATION_MOVE_ATTACK, "Operation Attack Units");
    bind(NT_CHOOSE_IMPROVEMENT, "Choose Improvement");
    bind(NT_BARBARIAN_RAID, "Barbarian Raid Check");
    bind(NT_DIFFICULTY_DECORATOR, "In Difficulty Range");
    bind(NT_SETTLE_ACTION, "Settle");
    bind(NT_CHECK_PLOT, "Check Plot");
    bind(NT_CLEAR_PLOT, "Clear Plot");
    bind(NT_BARBARIAN_RECRUIT, "Barbarian Recruit");
    bind(NT_INTERVAL_DECORATOR, "Interval");
    bind(NT_OPERATION_PROTECT, "Operation Defend Units");
    bind(NT_TURNLIMIT_DECORATOR, "Turn Limiter");
    bind(NT_OPERATION_CHANGE_TARGET, "Operation Change Target");
    bind(NT_OPERATION_IS_READY, "Operation Is Ready");
    bind(NT_CONTRACT_DECORATOR, "Contract Manager Decorator");
    bind(NT_OPERATION_AIR_ATTACK, "Operation Air Assault");
    bind(NT_OPERATION_CITY_ATTACK, "Operation Attack City");
    bind(NT_MAKE_FORMATION, "Make Formation");
    bind(NT_PROTECT_UNIT, "Protect Unit");
    bind(NT_CITY_ATTACK_UNITS, "City Attack");
    bind(NT_NAVAL_CHOOSE_TARGET, "Naval Choose Target");
    bind(NT_NAVAL_PATROL, "Naval Patrol");
    bind(NT_NAVAL_PILLAGE, "Naval Pillage");
    bind(NT_RESERVE_PLOT, "Reserve Plot");
    bind(NT_OPERATION_PILLAGE, "Operation Pillage");
    bind(NT_OPERATION_SIEGE_CITY, "Operation Siege City");
    bind(NT_OPERATION_GARRISON_CITY, "Garrison City");
    bind(NT_CITY_THREATENED, "Is City Threatened");
    bind(NT_CITY_CAN_ALPHA, "Can Alpha City");
    bind(NT_CITY_BUILD_RAILROAD, "Railroad Target");
    bind(NT_IS_AT_WAR, "Is At War");
    bind(NT_FIND_TARGETS, "Find Unit Targets");
    bind(NT_HAS_VALID_TARGET, "Has Valid Target");
    bind(NT_UPGRADE_UNITS, "Upgrade Units");
    bind(NT_HAS_GREAT_PERSON, "Has Great Person");
    bind(NT_USE_GREAT_PERSON, "Use Great Person");
    bind(NT_CANCEL_CONTRACT, "Cancel Contract");
    bind(NT_LOCK_UNITS, "Lock Units");
    bind(NT_DIPLOMACY, "Operation Diplomacy");
    bind(NT_SPY_CHOOSE_MISSION, "SPY: Choose Mission");
    bind(NT_SPY_DO_OPERATION, "SPY: Do Operation");
    bind(NT_SPY_MOVE_TO_CITY, "SPY: Travel");
    bind(NT_ARCHAEOLOGIST_DIG, "ARCHAEOLOGY: Dig");
    bind(NT_ARCHAEOLOGIST_DONATE, "ARCHAEOLOGY: Donate");
    bind(NT_OPERATION_NAVAL_ESCORT, "Operation Naval Escort");
    bind(NT_PLAYER_ABILITY_DECORATOR, "Has Player Ability");
    bind(NT_HAS_INQUISITION, "Has Inquisition");
    bind(NT_LAUNCH_INQUISITION, "Launch Inquisition");
    bind(NT_WILL_USE_NUKES, "Will use nukes");
    bind(NT_OPERATION_LAUNCH_NUKES, "Operation Launch nuke");
    bind(NT_IS_NEAR_FALLOUT, "Is Near Fallout");
    bind(NT_LUA_SCRIPT, "LUA Script Condition");
    bind(NT_OPERATION_MILITARY_FORMATION, "Operation Military Formation");
    bind(NT_USE_SCRIPTED_COMMAND, "Use Scripted Command");
}

} // namespace GameCore::AI::BehaviorTree
