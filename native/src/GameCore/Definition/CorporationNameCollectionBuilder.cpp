#include "GameCore/Definition/CorporationNameCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/CorporationName.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f1a70
GameCore::Definition::CorporationName * CorporationNameCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    auto row = std::make_unique<CorporationName>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetID(query->GetInt(1));
    row->SetNameType(query->GetText(2));
    row->SetTextKey(query->GetText(3));
    return row.release();
}

// Linux XP2 RVA 0x21f1b30
const char * CorporationNameCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from CorporationNames";
}

// Linux XP2 RVA 0x21f1b40
const char * CorporationNameCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, ID, NameType, TextKey FROM CorporationNames ORDER BY rowid";
}

} // namespace GameCore::Definition
