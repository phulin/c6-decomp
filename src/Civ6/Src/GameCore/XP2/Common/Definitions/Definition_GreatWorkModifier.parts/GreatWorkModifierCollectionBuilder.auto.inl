#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkModifier.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkModifier.h"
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
