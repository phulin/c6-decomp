#pragma once
#include "GameCore/Definition/PolicyModifierCollectionBuilder.hpp"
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
