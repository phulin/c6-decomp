#include "GameCore/Definition/Strategy_PriorityCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Strategy_Priority.hpp"
#include "au/GameCore/Definition/Strategy_PriorityCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22190a0
GameCore::Definition::Strategy_Priority * Strategy_PriorityCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2270660
    auto* row = new Strategy_Priority();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetListType(query->GetText(1));
    row->SetStrategyType(query->GetText(2));
    return row;
}





} // namespace GameCore::Definition
