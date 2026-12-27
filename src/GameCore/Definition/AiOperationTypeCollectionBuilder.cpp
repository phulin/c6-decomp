#include "GameCore/Definition/AiOperationTypeCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/AiOperationType.hpp"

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

// Linux XP2 RVA 0x21e8cd0
const char * AiOperationTypeCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from AiOperationTypes";
}

// Linux XP2 RVA 0x21e8ce0
const char * AiOperationTypeCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, OperationType, Value FROM AiOperationTypes ORDER BY rowid";
}

} // namespace GameCore::Definition
