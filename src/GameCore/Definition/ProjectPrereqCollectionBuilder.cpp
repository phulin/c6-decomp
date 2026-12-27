#include "GameCore/Definition/ProjectPrereqCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/ProjectPrereq.hpp"
#include "au/GameCore/Definition/ProjectPrereqCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2206740
GameCore::Definition::ProjectPrereq * ProjectPrereqCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2242d60
    auto* row = new ProjectPrereq();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetMinimumPlayerInstances(query->GetInt(1));
    row->SetPrereqProjectType(query->GetText(2));
    row->SetProjectType(query->GetText(3));
    return row;
}





} // namespace GameCore::Definition
