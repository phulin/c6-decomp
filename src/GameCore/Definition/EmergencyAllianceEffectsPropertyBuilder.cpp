#include "GameCore/Definition/EmergencyAllianceEffectsPropertyBuilder.hpp"
#include "GameCore/Definition/emergency_alliance.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x228fcb0
const char* EmergencyAllianceEffectsPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from EmergencyBuffs as T1 "
           "inner join EmergencyAlliances as T2 on T2.EmergencyType = T1.EmergencyType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x228fd60
void EmergencyAllianceEffectsPropertyBuilder::AssignProperty(
    EmergencyAlliance* row, EmergencyBuffReferenceCollection&& value) {
    row->SetEffects(std::move(value));
}

} // namespace GameCore::Definition
