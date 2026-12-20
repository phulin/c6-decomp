#include "GameCore/Definition/EmergencyBuffEmergencyRefPropertyBuilder.hpp"
#include "GameCore/Definition/EmergencyAlliance.hpp"
#include "GameCore/Definition/EmergencyBuff.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2290bf0
const char * EmergencyBuffEmergencyRefPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from EmergencyAlliances as T1 "
           "inner join EmergencyBuffs as T2 on T2.EmergencyType = T1.EmergencyType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2290c20
void EmergencyBuffEmergencyRefPropertyBuilder::AssignProperty(GameCore::Definition::EmergencyBuff * row, const GameCore::Definition::EmergencyAlliance * value) {
    row->SetEmergencyRef(value);
}

} // namespace GameCore::Definition
