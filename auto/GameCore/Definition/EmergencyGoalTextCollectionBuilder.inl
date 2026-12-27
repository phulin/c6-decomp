#pragma once
#include "GameCore/Definition/EmergencyGoalTextCollectionBuilder.hpp"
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
