#include "GameCore/Definition/CivilizationCitizenNameCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/CivilizationCitizenName.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21efcd0
GameCore::Definition::CivilizationCitizenName * CivilizationCitizenNameCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x222a420
    auto* row = new CivilizationCitizenName();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetCitizenName(query->GetText(1));
    row->SetCivilizationType(query->GetText(2));
    row->SetIsFemale(query->GetBool(3));
    row->SetIsModern(query->GetBool(4));
    return row;
}

// Linux XP2 RVA 0x21efdb0
const char * CivilizationCitizenNameCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from CivilizationCitizenNames";
}

// Linux XP2 RVA 0x21efdc0
const char * CivilizationCitizenNameCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CitizenName, CivilizationType, Female, Modern FROM CivilizationCitizenNames ORDER BY "
           "rowid";
}

} // namespace GameCore::Definition
