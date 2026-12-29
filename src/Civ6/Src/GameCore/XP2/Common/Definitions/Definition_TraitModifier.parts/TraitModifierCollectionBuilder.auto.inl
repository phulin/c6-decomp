#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TraitModifier.h"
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
