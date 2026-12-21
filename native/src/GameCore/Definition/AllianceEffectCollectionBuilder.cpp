#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/AllianceEffectCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/AllianceEffect.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21e9070
GameCore::Definition::AllianceEffect * AllianceEffectCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2221a30
    auto* row = new AllianceEffect();
    row->SetDatabaseRowId(query->GetInt(0));
    if (query->ColumnType(1) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetAllianceType(nullptr);
    } else {
        row->SetAllianceType(query->GetText(1));
    }
    row->SetLevelRequirement(query->GetInt(2));
    if (query->ColumnType(3) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetModifierID(nullptr);
    } else {
        row->SetModifierID(query->GetText(3));
    }
    return row;
}

// Linux XP2 RVA 0x21e9170
const char * AllianceEffectCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from AllianceEffects";
}

// Linux XP2 RVA 0x21e9180
const char * AllianceEffectCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AllianceType, LevelRequirement, ModifierID FROM AllianceEffects ORDER BY rowid";
}

} // namespace GameCore::Definition
