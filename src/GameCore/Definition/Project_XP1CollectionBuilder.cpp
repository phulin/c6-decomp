#include "GameCore/Definition/Project_XP1CollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Project_XP1.hpp"
#include "au/GameCore/Definition/Project_XP1CollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2206f40
GameCore::Definition::Project_XP1 * Project_XP1CollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2243810
    auto* row = new Project_XP1();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetIdentityPerCitizenChange(query->GetFloat(1));
    row->SetProjectType(query->GetText(2));
    row->SetIsUnlocksFromEffect(query->GetBool(3));
    return row;
}





} // namespace GameCore::Definition
