#include "GameCore/Definition/DiplomaticStateTransitionCollectionBuilder.hpp"
#include "GameCore/Definition/DiplomaticStateTransition.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f3bc0
const char * DiplomaticStateTransitionCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from DiplomaticStateTransitions";
}

// Linux XP2 RVA 0x21f3bd0
const char * DiplomaticStateTransitionCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AllowTransitionCheck, AllowTransitionMax, AllowTransitionMin, BaseState, "
           "OnTransitionAction, RequireTransitionMax, RequireTransitionMin, ThrottleTurns, TransitionState FROM "
           "DiplomaticStateTransitions ORDER BY rowid";
}

} // namespace GameCore::Definition
