#include "GameCore/Definition/AiOperationTypeCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/AiOperationType.hpp"
#include "au/GameCore/Definition/AiOperationTypeCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21e8c30
GameCore::Definition::AiOperationType * AiOperationTypeCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x22217b0
    auto* row = new AiOperationType();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetOperationType(query->GetText(1));
    row->SetValue(query->GetInt(2));
    return row;
}





} // namespace GameCore::Definition
