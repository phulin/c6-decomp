#include "GameCore/Definition/TraitModifierCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/TraitModifier.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221a3e0
GameCore::Definition::TraitModifier * TraitModifierCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    auto row = std::make_unique<TraitModifier>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetModifierId(query->GetText(1));
    row->SetTraitType(query->GetText(2));
    return row.release();
}

// Linux XP2 RVA 0x221a480
const char * TraitModifierCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from TraitModifiers";
}

// Linux XP2 RVA 0x221a490
const char * TraitModifierCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, ModifierId, TraitType FROM TraitModifiers ORDER BY rowid";
}

} // namespace GameCore::Definition
