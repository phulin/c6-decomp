#include "GameCore/Definition/Governor_XP2CollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Governor_XP2.hpp"
#include "au/GameCore/Definition/Governor_XP2CollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fc140
GameCore::Definition::Governor_XP2 * Governor_XP2CollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2237640
    auto* row = new Governor_XP2();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetIsAssignToMajor(query->GetBool(1));
    row->SetGovernorType(query->GetText(2));
    return row;
}





} // namespace GameCore::Definition
