#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyBuff.h"
namespace GameCore::Definition {
inline const char * EmergencyBuffCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from EmergencyBuffs";
}
}
namespace GameCore::Definition {
inline const char * EmergencyBuffCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Description, EmergencyType, ModifierID FROM EmergencyBuffs ORDER BY rowid";
}
}
