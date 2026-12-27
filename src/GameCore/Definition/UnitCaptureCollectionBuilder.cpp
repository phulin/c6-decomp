#include "GameCore/Definition/UnitCaptureCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/UnitCapture.hpp"
#include "au/GameCore/Definition/UnitCaptureCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221c830
GameCore::Definition::UnitCapture * UnitCaptureCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2275680
    auto* row = new UnitCapture();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetBecomesUnitType(query->GetText(1));
    row->SetCapturedUnitType(query->GetText(2));
    return row;
}





} // namespace GameCore::Definition
