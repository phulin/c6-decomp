#pragma once

#include "XP2/Types.hpp"

namespace Simulation {

// XP2 stores these in GameCore and GameCore::AI globals. Each active game
// owns its own set so switching sessions also switches definition indices.
struct AiIndices {
    GameCore::PseudoYieldTypes PSEUDOYIELD_CLEAR_BANDIT_CAMPS{-1};
    GameCore::PseudoYieldTypes PSEUDOYIELD_CITY_BASE{-1};
    GameCore::PseudoYieldTypes PSEUDOYIELD_CITY_DEFENSES{-1};
    GameCore::PseudoYieldTypes PSEUDOYIELD_CITY_DEFENDING_UNITS{-1};
    GameCore::PseudoYieldTypes PSEUDOYIELD_CITY_ORIGINAL_CAPITAL{-1};
    GameCore::PseudoYieldTypes PSEUDOYIELD_CITY_POPULATION{-1};
    GameCore::PseudoYieldTypes PSEUDOYIELD_DIPLOMATIC_FAVOR{-1};
    GameCore::PseudoYieldTypes PSEUDOYIELD_DIPLOMATIC_GRIEVANCE{-1};
    GameCore::PseudoYieldTypes PSEUDOYIELD_DIPLOMATIC_VICTORY_POINT{-1};
    GameCore::PseudoYieldTypes PSEUDOYIELD_GOLDENAGE_POINT{-1};
    GameCore::PseudoYieldTypes PSEUDOYIELD_GOVERNOR{-1};
    GameCore::PseudoYieldTypes PSEUDOYIELD_GPP_GENERAL{-1};
    GameCore::PseudoYieldTypes PSEUDOYIELD_GPP_ADMIRAL{-1};
    GameCore::PseudoYieldTypes PSEUDOYIELD_GPP_ENGINEER{-1};
    GameCore::PseudoYieldTypes PSEUDOYIELD_GPP_MERCHANT{-1};
    GameCore::PseudoYieldTypes PSEUDOYIELD_GPP_PROPHET{-1};
    GameCore::PseudoYieldTypes PSEUDOYIELD_GPP_SCIENTIST{-1};
    GameCore::PseudoYieldTypes PSEUDOYIELD_GPP_WRITER{-1};
    GameCore::PseudoYieldTypes PSEUDOYIELD_GPP_ARTIST{-1};
    GameCore::PseudoYieldTypes PSEUDOYIELD_GPP_MUSICIAN{-1};
    GameCore::PseudoYieldTypes PSEUDOYIELD_HAPPINESS{-1};
    GameCore::PseudoYieldTypes PSEUDOYIELD_INFLUENCE{-1};
    GameCore::PseudoYieldTypes PSEUDOYIELD_IMPROVEMENT{-1};
    GameCore::PseudoYieldTypes PSEUDOYIELD_ENVIRONMENT{-1};
    GameCore::PseudoYieldTypes PSEUDOYIELD_RELIGIOUS_CONVERT_EMPIRE{-1};
    GameCore::PseudoYieldTypes PSEUDOYIELD_UNIT_ARCHAEOLOGIST{-1};
    GameCore::PseudoYieldTypes PSEUDOYIELD_UNIT_COMBAT{-1};
    GameCore::PseudoYieldTypes PSEUDOYIELD_UNIT_NAVAL_COMBAT{-1};
    GameCore::PseudoYieldTypes PSEUDOYIELD_UNIT_AIR_COMBAT{-1};
    GameCore::PseudoYieldTypes PSEUDOYIELD_UNIT_EXPLORER{-1};
    GameCore::PseudoYieldTypes PSEUDOYIELD_UNIT_SETTLER{-1};
    GameCore::PseudoYieldTypes PSEUDOYIELD_UNIT_RELIGIOUS{-1};
    GameCore::PseudoYieldTypes PSEUDOYIELD_UNIT_TRADE{-1};
    GameCore::PseudoYieldTypes PSEUDOYIELD_UNIT_SPY{-1};
    GameCore::PseudoYieldTypes PSEUDOYIELD_DISTRICT{-1};
    GameCore::PseudoYieldTypes PSEUDOYIELD_WONDER{-1};
    GameCore::PseudoYieldTypes PSEUDOYIELD_GREATWORK_SCULPTURE{-1};
    GameCore::PseudoYieldTypes PSEUDOYIELD_GREATWORK_PORTRAIT{-1};
    GameCore::PseudoYieldTypes PSEUDOYIELD_GREATWORK_LANDSCAPE{-1};
    GameCore::PseudoYieldTypes PSEUDOYIELD_GREATWORK_RELIGIOUS{-1};
    GameCore::PseudoYieldTypes PSEUDOYIELD_GREATWORK_ARTIFACT{-1};
    GameCore::PseudoYieldTypes PSEUDOYIELD_GREATWORK_WRITING{-1};
    GameCore::PseudoYieldTypes PSEUDOYIELD_GREATWORK_MUSIC{-1};
    GameCore::PseudoYieldTypes PSEUDOYIELD_GREATWORK_RELIC{-1};
    GameCore::PseudoYieldTypes PSEUDOYIELD_DIPLOMATIC_BONUS{-1};
    GameCore::PseudoYieldTypes PSEUDOYIELD_NUCLEAR_WEAPON{-1};
    GameCore::PseudoYieldTypes PSEUDOYIELD_RESOURCE_LUXURY{-1};
    GameCore::PseudoYieldTypes PSEUDOYIELD_CIVIC{-1};
    GameCore::PseudoYieldTypes PSEUDOYIELD_SPACE_RACE{-1};
    GameCore::PseudoYieldTypes PSEUDOYIELD_STANDING_ARMY_NUMBER{-1};
    GameCore::PseudoYieldTypes PSEUDOYIELD_STANDING_ARMY_VALUE{-1};
    GameCore::PseudoYieldTypes PSEUDOYIELD_TECHNOLOGY{-1};
    GameCore::PseudoYieldTypes PSEUDOYIELD_TOURISM{-1};

    GameCore::UnitTypes UNIT_BUILDER{-1};

    GameCore::AI::AiEvent AI_EVENT_GAIN_TECH{-1};
    GameCore::AI::AiEvent AI_EVENT_GAIN_CIVIC{-1};
    GameCore::AI::AiEvent AI_EVENT_UNIT_CAPTURED{-1};
    GameCore::AI::AiEvent AI_EVENT_DESIRE_SETTLE{-1};
    GameCore::AI::AiEvent AI_EVENT_MANAGE_GREAT_PERSON{-1};
    GameCore::AI::AiEvent AI_EVENT_MANAGE_SPY{-1};
    GameCore::AI::AiEvent AI_EVENT_MANAGE_ARCHAEOLOGIST{-1};
    GameCore::AI::AiEvent AI_EVENT_NEEDS_RAILROAD{-1};
    GameCore::AI::AiEvent AI_EVENT_RELIGIOUS_CITY_CONVERTED{-1};
    GameCore::AI::AiEvent AI_EVENT_FOUNDED_RELIGION{-1};

    GameCore::AI::CitySiteConditions NEAREST_ENEMY_CITY{-1};
    GameCore::AI::CitySiteConditions NEAREST_FRIENDLY_CITY{-1};
    GameCore::AI::CitySiteConditions NEW_RESOURCES{-1};
    GameCore::AI::CitySiteConditions YIELD_INNER{-1};
    GameCore::AI::CitySiteConditions YIELD_TOTAL{-1};
    GameCore::AI::CitySiteConditions COAST{-1};
    GameCore::AI::CitySiteConditions FRESH_WATER{-1};
    GameCore::AI::CitySiteConditions SPECIFIC_RESOURCE{-1};
    GameCore::AI::CitySiteConditions SPECIFIC_FEATURE{-1};
    GameCore::AI::CitySiteConditions RESOURCE_CLASS{-1};
    GameCore::AI::CitySiteConditions FOREIGN_CONTINENT{-1};
    GameCore::AI::CitySiteConditions CULTURAL_PRESSURE{-1};

    GameCore::AI::CitySettlementPreferences SETTLEMENT_MIN_VALUE_NEEDED{-1};
    GameCore::AI::CitySettlementPreferences SETTLEMENT_ADDITIONAL_VALUE_PER_CITY{-1};
    GameCore::AI::CitySettlementPreferences SETTLEMENT_DECAY_TURNS{-1};
    GameCore::AI::CitySettlementPreferences SETTLEMENT_DECAY_AMOUNT{-1};
    GameCore::AI::CitySettlementPreferences SETTLEMENT_CITY_MINIMUM_VALUE{-1};
    GameCore::AI::CitySettlementPreferences SETTLEMENT_CITY_VALUE_MULTIPLIER{-1};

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

    GameCore::RouteTypes ROUTE_RAILROAD{-1};
};

} // namespace Simulation
