#pragma once

namespace GameCore::AI {
enum class DiplomaticActions : int;
enum class DiplomaticStates : int;
}

namespace Simulation {

struct DiplomacyIndices {
    GameCore::AI::DiplomaticActions DIPLOACTION_RESIDENT_EMBASSY{-1};
    GameCore::AI::DiplomaticActions DIPLOACTION_DEMAND_TRIBUTE{-1};
    GameCore::AI::DiplomaticActions DIPLOACTION_OPEN_BORDERS{-1};
    GameCore::AI::DiplomaticActions DIPLOACTION_DEFENSIVE_PACT{-1};
    GameCore::AI::DiplomaticActions DIPLOACTION_JOINT_WAR{-1};
    GameCore::AI::DiplomaticActions DIPLOACTION_THIRD_PARTY_WAR{-1};
    GameCore::AI::DiplomaticActions DIPLOACTION_RESEARCH_AGREEMENT{-1};
    GameCore::AI::DiplomaticActions DIPLOACTION_REQUEST_ASSISTANCE{-1};
    GameCore::AI::DiplomaticActions DIPLOACTION_DENOUNCE{-1};
    GameCore::AI::DiplomaticActions DIPLOACTION_MAKE_PEACE{-1};
    GameCore::AI::DiplomaticActions DIPLOACTION_DIPLOMATIC_DELEGATION{-1};
    GameCore::AI::DiplomaticActions DIPLOACTION_ALLIANCE{-1};
    GameCore::AI::DiplomaticActions DIPLOACTION_DECLARE_FRIENDSHIP{-1};
    GameCore::AI::DiplomaticActions DIPLOACTION_GRANT_INFLUENCE_TOKEN{-1};
    GameCore::AI::DiplomaticActions DIPLOACTION_GIFT_UNIT{-1};
    GameCore::AI::DiplomaticActions DIPLOACTION_MILITARY_REQUEST{-1};
    GameCore::AI::DiplomaticActions DIPLOACTION_DECLARE_WAR_MINOR_CIV{-1};
    GameCore::AI::DiplomaticActions DIPLOACTION_DECLARE_SURPRISE_WAR{-1};
    GameCore::AI::DiplomaticActions DIPLOACTION_DECLARE_FORMAL_WAR{-1};
    GameCore::AI::DiplomaticActions DIPLOACTION_DECLARE_HOLY_WAR{-1};
    GameCore::AI::DiplomaticActions DIPLOACTION_DECLARE_LIBERATION_WAR{-1};
    GameCore::AI::DiplomaticActions DIPLOACTION_DECLARE_RECONQUEST_WAR{-1};
    GameCore::AI::DiplomaticActions DIPLOACTION_DECLARE_PROTECTORATE_WAR{-1};
    GameCore::AI::DiplomaticActions DIPLOACTION_DECLARE_COLONIAL_WAR{-1};
    GameCore::AI::DiplomaticActions DIPLOACTION_DECLARE_TERRITORIAL_WAR{-1};
    GameCore::AI::DiplomaticActions DIPLOACTION_DECLARE_GOLDEN_AGE_WAR{-1};
    GameCore::AI::DiplomaticActions DIPLOACTION_DECLARE_WAR_OF_RETRIBUTION{-1};
    GameCore::AI::DiplomaticActions DIPLOACTION_DECLARE_IDEOLOGICAL_WAR{-1};
    GameCore::AI::DiplomaticActions DIPLOACTION_PROPOSE_TRADE{-1};
    GameCore::AI::DiplomaticActions DIPLOACTION_ALLIANCE_RESEARCH{-1};
    GameCore::AI::DiplomaticActions DIPLOACTION_ALLIANCE_MILITARY{-1};
    GameCore::AI::DiplomaticActions DIPLOACTION_ALLIANCE_ECONOMIC{-1};
    GameCore::AI::DiplomaticActions DIPLOACTION_ALLIANCE_CULTURAL{-1};
    GameCore::AI::DiplomaticActions DIPLOACTION_ALLIANCE_RELIGIOUS{-1};
    GameCore::AI::DiplomaticActions DIPLOACTION_ALLIANCE_TEAMUP{-1};
    GameCore::AI::DiplomaticActions DIPLOACTION_VIEW_TRADE{-1};
    GameCore::AI::DiplomaticActions DIPLOACTION_VIEW_DEMAND{-1};
    GameCore::AI::DiplomaticActions DIPLOACTION_USE_NUCLEAR_WEAPON{-1};
    GameCore::AI::DiplomaticActions DIPLOACTION_LIBERATE_CITY{-1};
    GameCore::AI::DiplomaticActions DIPLOACTION_KEEP_PROMISE_DONT_SPY{-1};
    GameCore::AI::DiplomaticActions DIPLOACTION_KEEP_PROMISE_DONT_CONVERT{-1};
    GameCore::AI::DiplomaticActions DIPLOACTION_KEEP_PROMISE_DONT_DIG_ARTIFACTS{-1};
    GameCore::AI::DiplomaticActions DIPLOACTION_KEEP_PROMISE_DONT_SETTLE_TOO_NEAR{-1};
    GameCore::AI::DiplomaticActions DIPLOACTION_KEEP_DONT_ATTACK_CITY_STATE{-1};
    GameCore::AI::DiplomaticActions DIPLOACTION_KEEP_DONT_ATTACK_ALLY{-1};
    GameCore::AI::DiplomaticActions DIPLOACTION_PROPOSE_PEACE_DEAL{-1};
    GameCore::AI::DiplomaticStates DIPLO_STATE_ALLIED{-1};
    GameCore::AI::DiplomaticStates DIPLO_STATE_DECLARED_FRIEND{-1};
    GameCore::AI::DiplomaticStates DIPLO_STATE_FRIENDLY{-1};
    GameCore::AI::DiplomaticStates DIPLO_STATE_NEUTRAL{-1};
    GameCore::AI::DiplomaticStates DIPLO_STATE_UNFRIENDLY{-1};
    GameCore::AI::DiplomaticStates DIPLO_STATE_DENOUNCED{-1};
    GameCore::AI::DiplomaticStates DIPLO_STATE_WAR{-1};
    GameCore::AI::DiplomaticStates DIPLO_STATE_NO_INFLUENCE{-1};
    GameCore::AI::DiplomaticStates DIPLO_STATE_INFLUENTIAL{-1};
    GameCore::AI::DiplomaticStates DIPLO_STATE_MAX_INFLUENCE{-1};
    GameCore::AI::DiplomaticStates DIPLO_STATE_WAR_WITH_MINOR{-1};
    GameCore::AI::DiplomaticStates DIPLO_STATE_AWARE{-1};
    GameCore::AI::DiplomaticStates DIPLO_STATE_PATRON{-1};
    GameCore::AI::DiplomaticStates DIPLO_STATE_PROTECTOR{-1};
    GameCore::AI::DiplomaticStates DIPLO_STATE_WAR_WITH_MAJOR{-1};
    GameCore::AI::DiplomaticStates DIPLO_STATE_MINOR_MINOR{-1};
    GameCore::AI::DiplomaticStates DIPLO_STATE_MINOR_MINOR_WAR{-1};
};

} // namespace Simulation
