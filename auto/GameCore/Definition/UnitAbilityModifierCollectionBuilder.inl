#pragma once
#include "GameCore/Definition/UnitAbilityModifierCollectionBuilder.hpp"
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
