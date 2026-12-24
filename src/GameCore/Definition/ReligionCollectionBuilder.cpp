#include "GameCore/Definition/ReligionCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Religion.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x220a110
GameCore::Definition::Religion * ReligionCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2246310
    auto* row = new Religion();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetColor(query->GetText(1));
    row->SetIconString(query->GetText(2));
    row->SetName(query->GetText(3));
    row->SetIsPantheon(query->GetBool(4));
    row->SetReligionType(query->GetText(5));
    row->SetIsRequiresCustomName(query->GetBool(6));
    return row;
}

// Linux XP2 RVA 0x220a230
const char * ReligionCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Religions";
}

// Linux XP2 RVA 0x220a240
const char * ReligionCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Color, IconString, Name, Pantheon, ReligionType, RequiresCustomName FROM Religions "
           "ORDER BY rowid";
}

} // namespace GameCore::Definition
