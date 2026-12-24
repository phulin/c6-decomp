#include "GameCore/Definition/FlavorCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Flavor.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f99b0
GameCore::Definition::Flavor * FlavorCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2235050
    auto* row = new Flavor();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetFlavorType(query->GetText(1));
    return row;
}

// Linux XP2 RVA 0x21f9a30
const char * FlavorCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Flavors";
}

// Linux XP2 RVA 0x21f9a40
const char * FlavorCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, FlavorType FROM Flavors ORDER BY rowid";
}

} // namespace GameCore::Definition
