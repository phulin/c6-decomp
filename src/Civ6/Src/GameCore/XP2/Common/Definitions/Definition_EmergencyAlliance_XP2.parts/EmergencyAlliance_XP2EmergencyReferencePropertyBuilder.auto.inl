#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance_XP2.parts/EmergencyAlliance_XP2EmergencyReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance_XP2.h"
namespace GameCore::Definition {
inline const char * EmergencyAlliance_XP2EmergencyReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from EmergencyAlliances as T1 "
           "inner join Emergencies_XP2 as T2 on T2.EmergencyType = T1.EmergencyType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void EmergencyAlliance_XP2EmergencyReferencePropertyBuilder::AssignProperty(GameCore::Definition::EmergencyAlliance_XP2 * row, const GameCore::Definition::EmergencyAlliance * value) {
    row->SetEmergencyReference(value);
}
}
