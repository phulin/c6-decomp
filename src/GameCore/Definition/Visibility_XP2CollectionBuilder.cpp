#include "GameCore/Definition/Visibility_XP2CollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Visibility_XP2.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221f130
GameCore::Definition::Visibility_XP2 * Visibility_XP2CollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x22777d0
    auto* row = new Visibility_XP2();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetIsEspionageViewAll(query->GetBool(1));
    row->SetIsEspionageViewCapital(query->GetBool(2));
    row->SetVisibilityType(query->GetText(3));
    return row;
}

// Linux XP2 RVA 0x221f1f0
const char * Visibility_XP2CollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Visibilities_XP2";
}

// Linux XP2 RVA 0x221f200
const char * Visibility_XP2CollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, EspionageViewAll, EspionageViewCapital, VisibilityType FROM Visibilities_XP2 ORDER BY "
           "rowid";
}

} // namespace GameCore::Definition
