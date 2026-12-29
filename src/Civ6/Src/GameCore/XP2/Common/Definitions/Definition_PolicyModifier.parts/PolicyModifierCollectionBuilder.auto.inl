#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PolicyModifier.h"
namespace GameCore::Definition {
inline const char * PolicyModifierCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from PolicyModifiers";
}
}
namespace GameCore::Definition {
inline const char * PolicyModifierCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, ModifierId, PolicyType FROM PolicyModifiers ORDER BY rowid";
}
}
