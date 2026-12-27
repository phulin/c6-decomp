#pragma once
#include "GameCore/Definition/GreatWorkModifierCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/GreatWorkModifier.hpp"
namespace GameCore::Definition {
inline GameCore::Definition::GreatWorkModifier * GreatWorkModifierCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2238f20
    auto* row = new GreatWorkModifier();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetGreatWorkType(query->GetText(1));
    row->SetModifierID(query->GetText(2));
    return row;
}
}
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
