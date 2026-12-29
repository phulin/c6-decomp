#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedSeaCivilization.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "au/GameCore/Definition/NamedSeaCivilizationCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2204450
GameCore::Definition::NamedSeaCivilization * NamedSeaCivilizationCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2240b20
    auto* row = new NamedSeaCivilization();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetCivilizationType(query->GetText(1));
    row->SetNamedSeaType(query->GetText(2));
    return row;
}

} // namespace GameCore::Definition
