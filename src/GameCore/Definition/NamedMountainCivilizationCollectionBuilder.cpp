#include "GameCore/Definition/NamedMountainCivilizationCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/NamedMountainCivilization.hpp"
#include "au/GameCore/Definition/NamedMountainCivilizationCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2203d60
GameCore::Definition::NamedMountainCivilization * NamedMountainCivilizationCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x22401c0
    auto* row = new NamedMountainCivilization();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetCivilizationType(query->GetText(1));
    row->SetNamedMountainType(query->GetText(2));
    return row;
}





} // namespace GameCore::Definition
