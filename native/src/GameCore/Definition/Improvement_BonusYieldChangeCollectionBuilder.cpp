#include "GameCore/Definition/Improvement_BonusYieldChangeCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Improvement_BonusYieldChange.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21ffe70
GameCore::Definition::Improvement_BonusYieldChange * Improvement_BonusYieldChangeCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    auto row = std::make_unique<Improvement_BonusYieldChange>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetBonusYieldChange(query->GetInt(1));
    row->SetId(query->GetInt(2));
    row->SetImprovementType(query->GetText(3));
    row->SetPrereqCivic(query->ColumnType(4) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(4));
    row->SetPrereqTech(query->ColumnType(5) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(5));
    row->SetYieldType(query->GetText(6));
    return row.release();
}

// Linux XP2 RVA 0x21fffd0
const char * Improvement_BonusYieldChangeCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Improvement_BonusYieldChanges";
}

// Linux XP2 RVA 0x21fffe0
const char * Improvement_BonusYieldChangeCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, BonusYieldChange, Id, ImprovementType, PrereqCivic, PrereqTech, YieldType FROM "
           "Improvement_BonusYieldChanges ORDER BY rowid";
}

} // namespace GameCore::Definition
