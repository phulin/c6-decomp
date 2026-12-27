#include "GameCore/Definition/CityEventCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/CityEvent.hpp"
#include "au/GameCore/Definition/CityEventCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21eed80
GameCore::Definition::CityEvent * CityEventCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2228420
    auto* row = new CityEvent();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetEventType(query->GetText(1));
    return row;
}





} // namespace GameCore::Definition
