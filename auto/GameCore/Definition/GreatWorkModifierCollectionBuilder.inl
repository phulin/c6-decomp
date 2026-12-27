#pragma once
#include "GameCore/Definition/GreatWorkModifierCollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * GreatWorkModifierCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from GreatWorkModifiers";
}
}
namespace GameCore::Definition {
inline const char * GreatWorkModifierCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, GreatWorkType, ModifierID FROM GreatWorkModifiers ORDER BY rowid";
}
}
