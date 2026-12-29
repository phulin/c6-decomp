#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedOceanCivilization.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "au/GameCore/Definition/NamedOceanCivilizationCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2203fb0
GameCore::Definition::NamedOceanCivilization * NamedOceanCivilizationCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x22404e0
    auto* row = new NamedOceanCivilization();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetCivilizationType(query->GetText(1));
    row->SetNamedOceanType(query->GetText(2));
    return row;
}

} // namespace GameCore::Definition
