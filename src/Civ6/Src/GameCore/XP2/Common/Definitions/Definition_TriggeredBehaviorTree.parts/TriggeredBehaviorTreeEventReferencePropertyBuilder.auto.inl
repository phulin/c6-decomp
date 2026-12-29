#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TriggeredBehaviorTree.parts/TriggeredBehaviorTreeEventReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiEvent.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TriggeredBehaviorTree.h"
namespace GameCore::Definition {
inline const char * TriggeredBehaviorTreeEventReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from AiEvents as T1 "
           "inner join TriggeredBehaviorTrees as T2 on T2.AIEvent = T1.EventType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void TriggeredBehaviorTreeEventReferencePropertyBuilder::AssignProperty(GameCore::Definition::TriggeredBehaviorTree * row, const GameCore::Definition::AiEvent * value) {
    row->SetEventReference(value);
}
}
