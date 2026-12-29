#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CivicPrereq.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "au/GameCore/Definition/CivicPrereqCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21ef640
GameCore::Definition::CivicPrereq * CivicPrereqCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2229510
    auto* row = new CivicPrereq();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetCivic(query->GetText(1));
    row->SetPrereqCivic(query->GetText(2));
    return row;
}

} // namespace GameCore::Definition
