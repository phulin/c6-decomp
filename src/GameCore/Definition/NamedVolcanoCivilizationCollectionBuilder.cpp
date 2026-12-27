#include "GameCore/Definition/NamedVolcanoCivilizationCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/NamedVolcanoCivilization.hpp"
#include "au/GameCore/Definition/NamedVolcanoCivilizationCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22046a0
GameCore::Definition::NamedVolcanoCivilization * NamedVolcanoCivilizationCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2240e40
    auto* row = new NamedVolcanoCivilization();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetCivilizationType(query->GetText(1));
    row->SetNamedVolcanoType(query->GetText(2));
    return row;
}





} // namespace GameCore::Definition
