#include "GameCore/Definition/GovernmentBonusNameCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/GovernmentBonusName.hpp"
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
