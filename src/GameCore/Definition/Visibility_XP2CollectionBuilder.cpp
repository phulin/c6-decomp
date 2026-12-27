#include "GameCore/Definition/Visibility_XP2CollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Visibility_XP2.hpp"
#include "au/GameCore/Definition/Visibility_XP2CollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221f130
GameCore::Definition::Visibility_XP2 * Visibility_XP2CollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x22777d0
    auto* row = new Visibility_XP2();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetIsEspionageViewAll(query->GetBool(1));
    row->SetIsEspionageViewCapital(query->GetBool(2));
    row->SetVisibilityType(query->GetText(3));
    return row;
}





} // namespace GameCore::Definition
