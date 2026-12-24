#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Definition/BehaviorTreeCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/BehaviorTree.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21eaf30
GameCore::Definition::BehaviorTree * BehaviorTreeCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2222d90
    auto* row = new BehaviorTree();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetTreeName(query->GetText(1));
    return row;
}

// Linux XP2 RVA 0x21eafb0
const char * BehaviorTreeCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from BehaviorTrees";
}

// Linux XP2 RVA 0x21eafc0
const char * BehaviorTreeCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, TreeName FROM BehaviorTrees ORDER BY rowid";
}

} // namespace GameCore::Definition
