#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Discussion.parts/DiscussionEmergencyReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Discussion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance.h"
namespace GameCore::Definition {
inline const char * DiscussionEmergencyReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from EmergencyAlliances as T1 "
           "inner join Emergencies_XP2 as T2 on T2.EmergencyType = T1.EmergencyType "
           "inner join Discussions as T3 on T3.EmergencyType = T2.EmergencyType "
           "where T3.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void DiscussionEmergencyReferencePropertyBuilder::AssignProperty(GameCore::Definition::Discussion * row, const GameCore::Definition::EmergencyAlliance * value) {
    row->SetEmergencyReference(value);
}
}
