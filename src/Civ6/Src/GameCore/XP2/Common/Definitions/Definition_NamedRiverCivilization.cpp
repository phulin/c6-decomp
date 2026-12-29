#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedRiverCivilization.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "au/GameCore/Definition/NamedRiverCivilizationCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2204200
GameCore::Definition::NamedRiverCivilization * NamedRiverCivilizationCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2240800
    auto* row = new NamedRiverCivilization();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetCivilizationType(query->GetText(1));
    row->SetNamedRiverType(query->GetText(2));
    return row;
}

} // namespace GameCore::Definition
