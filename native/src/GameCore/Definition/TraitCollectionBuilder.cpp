#include "GameCore/Definition/TraitCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Trait.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221a240
GameCore::Definition::Trait * TraitCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    auto row = std::make_unique<Trait>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetDescription(query->ColumnType(1) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(1));
    row->SetIsInternalOnly(query->GetBool(2));
    row->SetName(query->ColumnType(3) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(3));
    row->SetTraitType(query->GetText(4));
    return row.release();
}

// Linux XP2 RVA 0x221a360
const char * TraitCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Traits";
}

// Linux XP2 RVA 0x221a370
const char * TraitCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Description, InternalOnly, Name, TraitType FROM Traits ORDER BY rowid";
}

} // namespace GameCore::Definition
