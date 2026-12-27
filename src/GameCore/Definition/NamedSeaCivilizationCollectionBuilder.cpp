#include "GameCore/Definition/NamedSeaCivilizationCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/NamedSeaCivilization.hpp"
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
