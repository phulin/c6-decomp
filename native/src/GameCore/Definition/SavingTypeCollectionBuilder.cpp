#include "GameCore/Definition/SavingTypeCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/SavingType.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2216f00
GameCore::Definition::SavingType * SavingTypeCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    auto row = std::make_unique<SavingType>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetSavingType(query->GetText(1));
    return row.release();
}

// Linux XP2 RVA 0x2216f80
const char * SavingTypeCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from SavingTypes";
}

// Linux XP2 RVA 0x2216f90
const char * SavingTypeCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, SavingType FROM SavingTypes ORDER BY rowid";
}

} // namespace GameCore::Definition
