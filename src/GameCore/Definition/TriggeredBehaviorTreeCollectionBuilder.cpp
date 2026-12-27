#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/TriggeredBehaviorTreeCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/TriggeredBehaviorTree.hpp"
#include "au/GameCore/Definition/TriggeredBehaviorTreeCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221a5a0
GameCore::Definition::TriggeredBehaviorTree * TriggeredBehaviorTreeCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2272bb0
    auto* row = new TriggeredBehaviorTree();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetAIEvent(query->GetText(1));
    if (query->ColumnType(2) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetOperationName(nullptr);
    } else {
        row->SetOperationName(query->GetText(2));
    }
    row->SetPriority(query->GetInt(3));
    row->SetTreeName(query->GetText(4));
    row->SetTriggerType(query->GetText(5));
    return row;
}





} // namespace GameCore::Definition
