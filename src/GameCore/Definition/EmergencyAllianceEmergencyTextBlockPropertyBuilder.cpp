#include "GameCore/Definition/EmergencyAllianceEmergencyTextBlockPropertyBuilder.hpp"
#include "GameCore/Definition/EmergencyAlliance.hpp"
#include "GameCore/Definition/EmergencyText.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2290050
const char * EmergencyAllianceEmergencyTextBlockPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from EmergencyTexts as T1 "
           "inner join EmergencyAlliances as T2 on T2.EmergencyText = T1.Type "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x22900b0
void EmergencyAllianceEmergencyTextBlockPropertyBuilder::AssignProperty(GameCore::Definition::EmergencyAlliance * row, const GameCore::Definition::EmergencyText * value) {
    row->SetEmergencyTextBlock(value);
}

} // namespace GameCore::Definition
