#include "GameCore/Definition/NamedLakeCivilizationCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/NamedLakeCivilization.hpp"
#include "au/GameCore/Definition/NamedLakeCivilizationCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2203b10
GameCore::Definition::NamedLakeCivilization * NamedLakeCivilizationCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x223fea0
    auto* row = new NamedLakeCivilization();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetCivilizationType(query->GetText(1));
    row->SetNamedLakeType(query->GetText(2));
    return row;
}





} // namespace GameCore::Definition
