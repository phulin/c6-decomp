#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyGoalText.h"
namespace GameCore::Definition {
inline const char * EmergencyGoalTextCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from EmergencyGoalTexts";
}
}
namespace GameCore::Definition {
inline const char * EmergencyGoalTextCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, GoalDescription, GoalType, ListGoal, ShortGoalDescription, ShortTargetGoalDescription,"
           " TargetListGoal, TentativeGoalDescription FROM EmergencyGoalTexts ORDER BY rowid";
}
}
