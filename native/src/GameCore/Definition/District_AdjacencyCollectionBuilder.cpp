#include "GameCore/Definition/District_AdjacencyCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/District_Adjacency.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f54a0
GameCore::Definition::District_Adjacency * District_AdjacencyCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2230220
    auto* row = new District_Adjacency();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetDistrictType(query->GetText(1));
    row->SetYieldChangeId(query->GetText(2));
    return row;
}

// Linux XP2 RVA 0x21f5540
const char * District_AdjacencyCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from District_Adjacencies";
}

// Linux XP2 RVA 0x21f5550
const char * District_AdjacencyCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, DistrictType, YieldChangeId FROM District_Adjacencies ORDER BY rowid";
}

} // namespace GameCore::Definition
