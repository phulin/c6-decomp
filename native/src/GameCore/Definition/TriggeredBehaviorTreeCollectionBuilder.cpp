#include "GameCore/Definition/TriggeredBehaviorTreeCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/TriggeredBehaviorTree.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221a5a0
GameCore::Definition::TriggeredBehaviorTree * TriggeredBehaviorTreeCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    auto row = std::make_unique<TriggeredBehaviorTree>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetAIEvent(query->GetText(1));
    row->SetOperationName(query->ColumnType(2) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(2));
    row->SetPriority(query->GetInt(3));
    row->SetTreeName(query->GetText(4));
    row->SetTriggerType(query->GetText(5));
    return row.release();
}

// Linux XP2 RVA 0x221a6c0
const char * TriggeredBehaviorTreeCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from TriggeredBehaviorTrees";
}

// Linux XP2 RVA 0x221a6d0
const char * TriggeredBehaviorTreeCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AIEvent, OperationName, Priority, TreeName, TriggerType FROM TriggeredBehaviorTrees "
           "ORDER BY rowid";
}

} // namespace GameCore::Definition
