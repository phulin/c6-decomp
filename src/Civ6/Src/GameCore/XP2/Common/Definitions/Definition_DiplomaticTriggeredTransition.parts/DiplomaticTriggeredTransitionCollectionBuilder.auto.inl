#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticTriggeredTransition.h"
namespace GameCore::Definition {
inline const char * DiplomaticTriggeredTransitionCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from DiplomaticTriggeredTransitions";
}
}
namespace GameCore::Definition {
inline const char * DiplomaticTriggeredTransitionCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CivilizationLevel, OpponentCivilizationLevel, TransitionState, TriggerType FROM "
           "DiplomaticTriggeredTransitions ORDER BY rowid";
}
}
