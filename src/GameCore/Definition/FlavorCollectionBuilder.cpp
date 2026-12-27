#include "GameCore/Definition/FlavorCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Flavor.hpp"
#include "au/GameCore/Definition/FlavorCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f99b0
GameCore::Definition::Flavor * FlavorCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2235050
    auto* row = new Flavor();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetFlavorType(query->GetText(1));
    return row;
}





} // namespace GameCore::Definition
