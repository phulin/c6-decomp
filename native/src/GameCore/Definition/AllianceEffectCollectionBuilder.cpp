#include "GameCore/Definition/AllianceEffectCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/AllianceEffect.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21e9070
GameCore::Definition::AllianceEffect * AllianceEffectCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    auto row = std::make_unique<AllianceEffect>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetAllianceType(query->ColumnType(1) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(1));
    row->SetLevelRequirement(query->GetInt(2));
    row->SetModifierID(query->ColumnType(3) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(3));
    return row.release();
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
