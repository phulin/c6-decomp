#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TriggeredBehaviorTree.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiEvent.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BehaviorTree.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class TriggeredBehaviorTreeEventReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::TriggeredBehaviorTreeEventReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2323680
    static const char * GetPropertySql();
    // XP2 declaration 0x23236e0
    static void AssignProperty(GameCore::Definition::TriggeredBehaviorTree * triggeredBehaviorTree, const GameCore::Definition::AiEvent * eventReference);
};

inline const char * TriggeredBehaviorTreeEventReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from AiEvents as T1 "
           "inner join TriggeredBehaviorTrees as T2 on T2.AIEvent = T1.EventType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void TriggeredBehaviorTreeEventReferencePropertyBuilder::AssignProperty(GameCore::Definition::TriggeredBehaviorTree * row, const GameCore::Definition::AiEvent * value) {
    row->SetEventReference(value);
}

class TriggeredBehaviorTreeTreeReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::TriggeredBehaviorTreeTreeReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2323710
    static const char * GetPropertySql();
    // XP2 declaration 0x2323770
    static void AssignProperty(GameCore::Definition::TriggeredBehaviorTree * triggeredBehaviorTree, const GameCore::Definition::BehaviorTree * treeReference);
};

inline const char * TriggeredBehaviorTreeTreeReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from BehaviorTrees as T1 "
           "inner join TriggeredBehaviorTrees as T2 on T2.TreeName = T1.TreeName "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void TriggeredBehaviorTreeTreeReferencePropertyBuilder::AssignProperty(GameCore::Definition::TriggeredBehaviorTree * row, const GameCore::Definition::BehaviorTree * value) {
    row->SetTreeReference(value);
}

// Linux XP2 RVA 0x221a4e0
void TriggeredBehaviorTree::SetOperationName(const char * operationName) {
    if (operationName) m_OperationName = operationName;
    else m_OperationName.Clear();
}

// Linux XP2 RVA 0x231eb20
const char * TriggeredBehaviorTree::GetTypeName() const {
    return m_TriggerType.c_str();
}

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

// Linux XP2 RVA 0x2211df0
void ResolveReferences_TriggeredBehaviorTreeEventReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::TriggeredBehaviorTreeCollection & rows, const GameCore::Definition::AiEventCollection & targets) {
    TriggeredBehaviorTreeEventReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211e00
void ResolveReferences_TriggeredBehaviorTreeTreeReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::TriggeredBehaviorTreeCollection & rows, const GameCore::Definition::BehaviorTreeCollection & targets) {
    TriggeredBehaviorTreeTreeReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TriggeredBehaviorTree.parts/TriggeredBehaviorTree.auto.inl"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221a4a0
void TriggeredBehaviorTree::SetAIEvent(const char * aIEvent) {
    if (aIEvent) {
        m_AIEvent = aIEvent;
        m_AIEventHash = GameCore::Utilities::MakeHash(aIEvent);
    } else {
        m_AIEvent.Empty();
        m_AIEventHash = 0;
    }
}

// Linux XP2 RVA 0x221a540
void TriggeredBehaviorTree::SetTreeName(const char * treeName) {
    if (treeName) {
        m_TreeName = treeName;
    } else {
        m_TreeName.Empty();
    }
}

// Linux XP2 RVA 0x221a560
void TriggeredBehaviorTree::SetTriggerType(const char * triggerType) {
    if (triggerType) {
        m_TriggerType = triggerType;
        m_TriggerTypeHash = GameCore::Utilities::MakeHash(triggerType);
    } else {
        m_TriggerType.Empty();
        m_TriggerTypeHash = 0;
    }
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
