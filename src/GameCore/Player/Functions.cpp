#include "GameCore/Player/Functions.hpp"

namespace GameCore::Player {

// Linux XP2 RVA 0x2aaf200
int GetNumberOfTurnsIncurionIsRemembered(GameCore::PromiseTypes ePromiseType) {
    return ePromiseType == PromiseTypes::INCURSION_AGENDA_WITH_SHIELD_OR_ON_IT_AT_WAR_BONUS_APPLIED
        ? -1 : 50;
}

// Linux XP2 RVA 0x2aaf9b0
int GetPromiseCompletionTurns(GameCore::PromiseTypes ePromiseType) {
    switch (ePromiseType) {
    case PromiseTypes::PROMISE_DONT_CONVERT_MY_CITIES:
    case PromiseTypes::PROMISE_DONT_SETTLE_NEAR_ME:
    case PromiseTypes::PROMISE_DONT_DIG_UP_MY_ARTIFACTS:
    case PromiseTypes::PLEDGE_KEEP_TROOPS_AWAY_FROM_ME:
    case PromiseTypes::PROMISE_DONT_SPY_ON_ME:
        return 30;
    default:
        return 7;
    }
}

// Linux XP2 RVA 0x2aaf9a0
int GetPromiseComplianceAllowanceTurns(GameCore::PromiseTypes ePromiseType) {
    return ePromiseType == PromiseTypes::PLEDGE_KEEP_TROOPS_AWAY_FROM_ME ? 5 : 0;
}

} // namespace GameCore::Player
