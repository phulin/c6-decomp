#include "GameCore/Definition/UnitPromotionClassCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/UnitPromotionClass.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221dca0
GameCore::Definition::UnitPromotionClass * UnitPromotionClassCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    auto row = std::make_unique<UnitPromotionClass>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetName(query->GetText(1));
    row->SetPromotionClassType(query->GetText(2));
    return row.release();
}

// Linux XP2 RVA 0x221dd50
const char * UnitPromotionClassCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from UnitPromotionClasses";
}

// Linux XP2 RVA 0x221dd60
const char * UnitPromotionClassCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Name, PromotionClassType FROM UnitPromotionClasses ORDER BY rowid";
}

} // namespace GameCore::Definition
