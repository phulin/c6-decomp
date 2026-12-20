#pragma once

namespace GameCore::AI {
enum class MoveType : int;
enum class AiScoutUseType : int;
enum class AiTargetType : int;
}

namespace Simulation {

struct TacticalIndices {
    GameCore::AI::MoveType MOVE_FIRST_TURN_SETTLER{-1};
    GameCore::AI::MoveType MOVE_TO_SAFETY{-1};
    GameCore::AI::MoveType MOVE_EXPLORE{-1};
    GameCore::AI::MoveType MOVE_END_TURN{-1};
    GameCore::AI::MoveType MOVE_ATTACK_HIGH_PRIORITY{-1};
    GameCore::AI::MoveType MOVE_ATTACK_MEDIUM_PRIORITY{-1};
    GameCore::AI::MoveType MOVE_ATTACK_LOW_PRIORITY{-1};
    GameCore::AI::MoveType MOVE_ATTACK_CIVILIANS{-1};
    GameCore::AI::MoveType MOVE_ATTACK_ENEMY_DISTRICT{-1};
    GameCore::AI::MoveType MOVE_ATTACK_LEADER_FORMATION{-1};
    GameCore::AI::MoveType MOVE_ATTACK_SUPPORT_FORMATION{-1};
    GameCore::AI::MoveType MOVE_BUILDER_OUTSIDE_RING{-1};
    GameCore::AI::MoveType MOVE_DEFEND_CAMP{-1};
    GameCore::AI::MoveType MOVE_ATTACK_CAMP{-1};
    GameCore::AI::MoveType MOVE_HEAL{-1};
    GameCore::AI::MoveType MOVE_MAKE_MILITARY_FORMATION{-1};
    GameCore::AI::MoveType MOVE_CHASE_TARGET{-1};
    GameCore::AI::MoveType MOVE_WANDER{-1};
    GameCore::AI::MoveType MOVE_PILLAGE_IMPROVEMENT{-1};
    GameCore::AI::MoveType MOVE_PILLAGE_DISTRICT{-1};
    GameCore::AI::MoveType MOVE_PLUNDER_TRADER{-1};
    GameCore::AI::MoveType MOVE_GATHER_GOODY_HUT{-1};
    GameCore::AI::MoveType MOVE_GREAT_PERSON{-1};
    GameCore::AI::MoveType MOVE_PROMOTE_UNIT{-1};
    GameCore::AI::MoveType MOVE_ROCKBAND{-1};
    GameCore::AI::MoveType MOVE_MISSIONARIES{-1};
    GameCore::AI::MoveType MOVE_WANDER_NEAR_CAMP{-1};
    GameCore::AI::MoveType MOVE_RELIGIOUS_COMBAT{-1};
    GameCore::AI::MoveType MOVE_RELIGIOUS_HEAL{-1};
    GameCore::AI::MoveType MOVE_WANDER_NEAR_CITY{-1};
    GameCore::AI::MoveType MOVE_COASTAL_RAID{-1};
    GameCore::AI::MoveType MOVE_FOUND_NATIONAL_PARK{-1};
    GameCore::AI::MoveType MOVE_AIR_DEPLOY{-1};
    GameCore::AI::MoveType MOVE_AIR_ASSAULT{-1};
    GameCore::AI::MoveType MOVE_AIR_REBASE{-1};
    GameCore::AI::MoveType MOVE_BARBARIAN_RAMPAGE{-1};
    GameCore::AI::MoveType MOVE_ZOMBIE_HORDE{-1};

    GameCore::AI::AiScoutUseType DEFAULT_LAND_SCOUTS{-1};
    GameCore::AI::AiScoutUseType DEFAULT_NAVAL_SCOUTS{-1};
    GameCore::AI::AiScoutUseType LAND_SCOUTS_PER_PRIMARY_REGION{-1};
    GameCore::AI::AiScoutUseType LAND_SCOUTS_PER_SECONDARY_REGION{-1};
    GameCore::AI::AiScoutUseType NAVAL_SCOUTS_FOR_WORLD_EXPLORATION{-1};

    GameCore::AI::AiTargetType TARGET_MY_CITY{-1};
    GameCore::AI::AiTargetType TARGET_ENEMY_COMBAT_DISTRICT{-1};
    GameCore::AI::AiTargetType TARGET_ENEMY_PASSIVE_DISTRICT{-1};
    GameCore::AI::AiTargetType TARGET_NEUTRAL_CITY{-1};
    GameCore::AI::AiTargetType TARGET_BARBARIAN_CAMP{-1};
    GameCore::AI::AiTargetType TARGET_NEUTRAL_CIVILIAN{-1};
    GameCore::AI::AiTargetType TARGET_RELIGIOUS_UNIT{-1};
    GameCore::AI::AiTargetType TARGET_TRADER{-1};
    GameCore::AI::AiTargetType TARGET_CIVILIAN{-1};
    GameCore::AI::AiTargetType TARGET_LOW_PRIORITY_UNIT{-1};
    GameCore::AI::AiTargetType TARGET_MEDIUM_PRIORITY_UNIT{-1};
    GameCore::AI::AiTargetType TARGET_HIGH_PRIORITY_UNIT{-1};
    GameCore::AI::AiTargetType TARGET_ENEMY_IMPROVEMENT{-1};
    GameCore::AI::AiTargetType TARGET_SETTLE_LOCATION{-1};
    GameCore::AI::AiTargetType TARGET_GOODY_HUT{-1};
    GameCore::AI::AiTargetType TARGET_ALLY_SUPPORT{-1};
    GameCore::AI::AiTargetType TARGET_AIR_UNIT{-1};
    GameCore::AI::AiTargetType TARGET_NAVAL_SUPERIORITY{-1};
    GameCore::AI::AiTargetType TARGET_SCRIPT_SUPPLIED{-1};
    GameCore::AI::AiTargetType TARGET_DISASTER_CAPABLE{-1};
};

} // namespace Simulation
