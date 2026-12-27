#pragma once
#include "GameCore/Definition/TraitModifierCollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * TraitModifierCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from TraitModifiers";
}
}
namespace GameCore::Definition {
inline const char * TraitModifierCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, ModifierId, TraitType FROM TraitModifiers ORDER BY rowid";
}
}
