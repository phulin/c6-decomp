#include "GameCore/Definition/EmergencyAllianceRewardsPropertyBuilder.hpp"
#include "GameCore/Definition/emergency_alliance.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2290170
const char* EmergencyAllianceRewardsPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from EmergencyRewards as T1 "
           "inner join EmergencyAlliances as T2 on T2.EmergencyType = T1.EmergencyType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x2290200
void EmergencyAllianceRewardsPropertyBuilder::AssignProperty(
    EmergencyAlliance* row, EmergencyRewardReferenceCollection&& value) {
    row->SetRewards(std::move(value));
}

} // namespace GameCore::Definition
