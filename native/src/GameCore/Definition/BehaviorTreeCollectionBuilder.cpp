#include "GameCore/Definition/BehaviorTreeCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/BehaviorTree.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21eaf30
GameCore::Definition::BehaviorTree * BehaviorTreeCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    auto row = std::make_unique<BehaviorTree>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetTreeName(query->GetText(1));
    return row.release();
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
