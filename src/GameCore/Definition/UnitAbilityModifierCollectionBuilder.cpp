#include "GameCore/Definition/UnitAbilityModifierCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/UnitAbilityModifier.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221c460
GameCore::Definition::UnitAbilityModifier * UnitAbilityModifierCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2275410
    auto* row = new UnitAbilityModifier();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetModifierId(query->GetText(1));
    row->SetUnitAbilityType(query->GetText(2));
    return row;
}

// Linux XP2 RVA 0x221c500
const char * UnitAbilityModifierCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from UnitAbilityModifiers";
}

// Linux XP2 RVA 0x221c510
const char * UnitAbilityModifierCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, ModifierId, UnitAbilityType FROM UnitAbilityModifiers ORDER BY rowid";
}

} // namespace GameCore::Definition
