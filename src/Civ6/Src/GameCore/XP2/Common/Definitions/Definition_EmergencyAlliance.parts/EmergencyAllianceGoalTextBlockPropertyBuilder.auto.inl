#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance.parts/EmergencyAllianceGoalTextBlockPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyGoalText.h"
namespace GameCore::Definition {
inline const char * EmergencyAllianceGoalTextBlockPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from EmergencyGoalTexts as T1 "
           "inner join EmergencyAlliances as T2 on T2.GoalText = T1.GoalType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void EmergencyAllianceGoalTextBlockPropertyBuilder::AssignProperty(GameCore::Definition::EmergencyAlliance * row, const GameCore::Definition::EmergencyGoalText * value) {
    row->SetGoalTextBlock(value);
}
}
