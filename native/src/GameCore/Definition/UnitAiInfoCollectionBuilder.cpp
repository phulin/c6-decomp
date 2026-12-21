#include "GameCore/Definition/UnitAiInfoCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/UnitAiInfo.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221c580
GameCore::Definition::UnitAiInfo * UnitAiInfoCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2275480
    auto* row = new UnitAiInfo();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetAiType(query->GetText(1));
    row->SetUnitType(query->GetText(2));
    return row;
}

// Linux XP2 RVA 0x221c620
const char * UnitAiInfoCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from UnitAiInfos";
}

// Linux XP2 RVA 0x221c630
const char * UnitAiInfoCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AiType, UnitType FROM UnitAiInfos ORDER BY rowid";
}

} // namespace GameCore::Definition
