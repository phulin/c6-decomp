#include "GameCore/Definition/TriggeredBehaviorTreeEventReferencePropertyBuilder.hpp"
#include "GameCore/Definition/AiEvent.hpp"
#include "GameCore/Definition/TriggeredBehaviorTree.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2323680
const char * TriggeredBehaviorTreeEventReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from AiEvents as T1 "
           "inner join TriggeredBehaviorTrees as T2 on T2.AIEvent = T1.EventType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x23236e0
void TriggeredBehaviorTreeEventReferencePropertyBuilder::AssignProperty(GameCore::Definition::TriggeredBehaviorTree * row, const GameCore::Definition::AiEvent * value) {
    row->SetEventReference(value);
}

} // namespace GameCore::Definition
