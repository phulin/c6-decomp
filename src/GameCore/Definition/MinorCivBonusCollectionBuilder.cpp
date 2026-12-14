#include "GameCore/Definition/MinorCivBonusCollectionBuilder.hpp"
#include "Database/interfaces.hpp"
#include "GameCore/Definition/minor_civ_bonus.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22027a0
MinorCivBonus* MinorCivBonusCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1* query) {
    auto row = std::make_unique<MinorCivBonus>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetMinorCivBonusType(query->GetText(1));
    row->SetName(query->GetText(2));
    return row.release();
}

// Linux XP2 RVA 0x2202840
const char* MinorCivBonusCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from MinorCivBonuses";
}

// Linux XP2 RVA 0x2202850
const char* MinorCivBonusCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, MinorCivBonusType, Name FROM MinorCivBonuses ORDER BY rowid";
}

} // namespace GameCore::Definition
