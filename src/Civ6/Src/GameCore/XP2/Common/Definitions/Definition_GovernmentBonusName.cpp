#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernmentBonusName.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/GovernmentBonusName.cpp.h"
#include "au/GameCore/Definition/GovernmentBonusNameCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fae90
GameCore::Definition::GovernmentBonusName * GovernmentBonusNameCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2236300
    auto* row = new GovernmentBonusName();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetGovernmentBonusType(query->GetText(1));
    return row;
}

} // namespace GameCore::Definition
