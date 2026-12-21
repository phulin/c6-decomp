#include "GameCore/Definition/VisibilityCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Visibility.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221f010
GameCore::Definition::Visibility * VisibilityCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2277750
    auto* row = new Visibility();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetName(query->GetText(1));
    row->SetIsRevealAgendas(query->GetBool(2));
    row->SetVisibilityType(query->GetText(3));
    return row;
}

// Linux XP2 RVA 0x221f0d0
const char * VisibilityCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Visibilities";
}

// Linux XP2 RVA 0x221f0e0
const char * VisibilityCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Name, RevealAgendas, VisibilityType FROM Visibilities ORDER BY rowid";
}

} // namespace GameCore::Definition
