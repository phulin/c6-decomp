#include "GameCore/Definition/ExcludedAdjacencyCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/ExcludedAdjacency.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f8330
GameCore::Definition::ExcludedAdjacency * ExcludedAdjacencyCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2232fb0
    auto* row = new ExcludedAdjacency();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetTraitType(query->GetText(1));
    row->SetYieldChangeId(query->GetText(2));
    return row;
}

// Linux XP2 RVA 0x21f83d0
const char * ExcludedAdjacencyCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from ExcludedAdjacencies";
}

// Linux XP2 RVA 0x21f83e0
const char * ExcludedAdjacencyCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, TraitType, YieldChangeId FROM ExcludedAdjacencies ORDER BY rowid";
}

} // namespace GameCore::Definition
