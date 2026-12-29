#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance.parts/EmergencyAllianceEmergencyTextBlockPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyText.h"
namespace GameCore::Definition {
inline const char * EmergencyAllianceEmergencyTextBlockPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from EmergencyTexts as T1 "
           "inner join EmergencyAlliances as T2 on T2.EmergencyText = T1.Type "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void EmergencyAllianceEmergencyTextBlockPropertyBuilder::AssignProperty(GameCore::Definition::EmergencyAlliance * row, const GameCore::Definition::EmergencyText * value) {
    row->SetEmergencyTextBlock(value);
}
}
