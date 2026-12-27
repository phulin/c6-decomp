#include "GameCore/Definition/AppealHousingChangeCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/AppealHousingChange.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21e9310
GameCore::Definition::AppealHousingChange * AppealHousingChangeCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2221b30
    auto* row = new AppealHousingChange();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetAppealChange(query->GetInt(1));
    row->SetDescription(query->GetText(2));
    row->SetDistrictType(query->GetText(3));
    row->SetMinimumValue(query->GetInt(4));
    return row;
}

// Linux XP2 RVA 0x21e93f0
const char * AppealHousingChangeCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from AppealHousingChanges";
}

// Linux XP2 RVA 0x21e9400
const char * AppealHousingChangeCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AppealChange, Description, DistrictType, MinimumValue FROM AppealHousingChanges ORDER "
           "BY rowid";
}

} // namespace GameCore::Definition
