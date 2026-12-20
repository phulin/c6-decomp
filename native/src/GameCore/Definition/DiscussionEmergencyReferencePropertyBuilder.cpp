#include "GameCore/Definition/DiscussionEmergencyReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Discussion.hpp"
#include "GameCore/Definition/EmergencyAlliance.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x228d150
const char * DiscussionEmergencyReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from EmergencyAlliances as T1 "
           "inner join Emergencies_XP2 as T2 on T2.EmergencyType = T1.EmergencyType "
           "inner join Discussions as T3 on T3.EmergencyType = T2.EmergencyType "
           "where T3.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x228d1b0
void DiscussionEmergencyReferencePropertyBuilder::AssignProperty(GameCore::Definition::Discussion * row, const GameCore::Definition::EmergencyAlliance * value) {
    row->SetEmergencyReference(value);
}

} // namespace GameCore::Definition
