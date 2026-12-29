#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAbilityModifier.h"
namespace GameCore::Definition {
inline const char * UnitAbilityModifierCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from UnitAbilityModifiers";
}
}
namespace GameCore::Definition {
inline const char * UnitAbilityModifierCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, ModifierId, UnitAbilityType FROM UnitAbilityModifiers ORDER BY rowid";
}
}
