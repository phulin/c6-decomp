#include "GameCore/Definition/CorporationNameCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/CorporationName.hpp"
#include "au/GameCore/Definition/CorporationNameCollectionBuilder.cpp.h"

namespace GameCore::Definition {







} // namespace GameCore::Definition

namespace GameCore::Definition {

GameCore::Definition::CorporationName * CorporationNameCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x222b4a0
    auto* row = new CorporationName();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetID(query->GetInt(1));
    row->SetNameType(query->GetText(2));
    row->SetTextKey(query->GetText(3));
    return row;
}

} // namespace GameCore::Definition
