#include "GameCore/Definition/RandomEvent_PillagedDistrictCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/RandomEvent_PillagedDistrict.hpp"
#include "au/GameCore/Definition/RandomEvent_PillagedDistrictCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2209980
GameCore::Definition::RandomEvent_PillagedDistrict * RandomEvent_PillagedDistrictCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2246040
    auto* row = new RandomEvent_PillagedDistrict();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetDistrictType(query->GetText(1));
    row->SetRandomEventType(query->GetText(2));
    return row;
}





} // namespace GameCore::Definition
