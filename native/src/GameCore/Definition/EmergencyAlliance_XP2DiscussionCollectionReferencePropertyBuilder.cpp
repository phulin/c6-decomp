#include "GameCore/Definition/EmergencyAlliance_XP2DiscussionCollectionReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Discussion.hpp"
#include "GameCore/Definition/EmergencyAlliance_XP2.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22904f0
const char * EmergencyAlliance_XP2DiscussionCollectionReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Discussions as T1 "
           "inner join Emergencies_XP2 as T2 on T2.EmergencyType = T1.EmergencyType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

} // namespace GameCore::Definition
