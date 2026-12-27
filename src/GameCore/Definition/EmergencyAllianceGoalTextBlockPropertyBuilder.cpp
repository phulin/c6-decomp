#include "GameCore/Definition/EmergencyAllianceGoalTextBlockPropertyBuilder.hpp"
#include "GameCore/Definition/EmergencyAlliance.hpp"
#include "GameCore/Definition/EmergencyGoalText.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22900e0
const char * EmergencyAllianceGoalTextBlockPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from EmergencyGoalTexts as T1 "
           "inner join EmergencyAlliances as T2 on T2.GoalText = T1.GoalType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2290140
void EmergencyAllianceGoalTextBlockPropertyBuilder::AssignProperty(GameCore::Definition::EmergencyAlliance * row, const GameCore::Definition::EmergencyGoalText * value) {
    row->SetGoalTextBlock(value);
}

} // namespace GameCore::Definition
