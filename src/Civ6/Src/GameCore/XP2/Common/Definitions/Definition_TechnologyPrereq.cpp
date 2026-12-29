#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TechnologyPrereq.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "au/GameCore/Definition/TechnologyPrereqCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2219920
GameCore::Definition::TechnologyPrereq * TechnologyPrereqCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2271aa0
    auto* row = new TechnologyPrereq();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetPrereqTech(query->GetText(1));
    row->SetTechnology(query->GetText(2));
    return row;
}

} // namespace GameCore::Definition
