#include "GameCore/Definition/NamedDesertCivilizationCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/NamedDesertCivilization.hpp"
#include "au/GameCore/Definition/NamedDesertCivilizationCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22038c0
GameCore::Definition::NamedDesertCivilization * NamedDesertCivilizationCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x223fb80
    auto* row = new NamedDesertCivilization();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetCivilizationType(query->GetText(1));
    row->SetNamedDesertType(query->GetText(2));
    return row;
}





} // namespace GameCore::Definition
