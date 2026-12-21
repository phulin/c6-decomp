#include "GameCore/Definition/RealismSettingCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/RealismSetting.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2209f50
GameCore::Definition::RealismSetting * RealismSettingCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2246270
    auto* row = new RealismSetting();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetClimateChangePoints(query->GetInt(1));
    row->SetIsExtraRange(query->GetBool(2));
    row->SetName(query->GetText(3));
    row->SetPercentVolcanoesActive(query->GetInt(4));
    row->SetRealismSettingType(query->GetText(5));
    return row;
}

// Linux XP2 RVA 0x220a050
const char * RealismSettingCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from RealismSettings";
}

// Linux XP2 RVA 0x220a060
const char * RealismSettingCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, ClimateChangePoints, ExtraRange, Name, PercentVolcanoesActive, RealismSettingType FROM"
           " RealismSettings ORDER BY rowid";
}

} // namespace GameCore::Definition
