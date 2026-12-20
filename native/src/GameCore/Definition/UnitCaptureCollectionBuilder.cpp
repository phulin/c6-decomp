#include "GameCore/Definition/UnitCaptureCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/UnitCapture.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221c830
GameCore::Definition::UnitCapture * UnitCaptureCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    auto row = std::make_unique<UnitCapture>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetBecomesUnitType(query->GetText(1));
    row->SetCapturedUnitType(query->GetText(2));
    return row.release();
}

// Linux XP2 RVA 0x221c8d0
const char * UnitCaptureCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from UnitCaptures";
}

// Linux XP2 RVA 0x221c8e0
const char * UnitCaptureCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, BecomesUnitType, CapturedUnitType FROM UnitCaptures ORDER BY rowid";
}

} // namespace GameCore::Definition
