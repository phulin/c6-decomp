#include "GameCore/Definition/District_AdjacencyCollectionBuilder.hpp"

#include "Database/interfaces.hpp"
#include "GameCore/Definition/district_adjacency.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f54a0
District_Adjacency* District_AdjacencyCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1* query) {
    auto row = std::make_unique<District_Adjacency>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetDistrictType(query->GetText(1));
    row->SetYieldChangeId(query->GetText(2));
    return row.release();
}

// Linux XP2 RVA 0x21f5540
const char* District_AdjacencyCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from District_Adjacencies";
}

// Linux XP2 RVA 0x21f5550
const char* District_AdjacencyCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, DistrictType, YieldChangeId FROM District_Adjacencies ORDER BY rowid";
}

} // namespace GameCore::Definition
