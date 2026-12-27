#include "GameCore/Definition/UnitAiInfoCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/UnitAiInfo.hpp"
#include "au/GameCore/Definition/UnitAiInfoCollectionBuilder.cpp.h"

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





} // namespace GameCore::Definition
