#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Flavor.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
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
