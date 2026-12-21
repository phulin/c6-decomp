#include "GameCore/Definition/UnitPromotionPrereqCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/UnitPromotionPrereq.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221ddb0
GameCore::Definition::UnitPromotionPrereq * UnitPromotionPrereqCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x22767c0
    auto* row = new UnitPromotionPrereq();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetPrereqUnitPromotion(query->GetText(1));
    row->SetUnitPromotion(query->GetText(2));
    return row;
}

// Linux XP2 RVA 0x221de50
const char * UnitPromotionPrereqCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from UnitPromotionPrereqs";
}

// Linux XP2 RVA 0x221de60
const char * UnitPromotionPrereqCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, PrereqUnitPromotion, UnitPromotion FROM UnitPromotionPrereqs ORDER BY rowid";
}

} // namespace GameCore::Definition
