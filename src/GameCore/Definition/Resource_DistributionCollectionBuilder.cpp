#include "GameCore/Definition/Resource_DistributionCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Resource_Distribution.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2215cb0
GameCore::Definition::Resource_Distribution * Resource_DistributionCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x226c8e0
    // Linux XP2 RVA 0x227fe20
    auto* row = new Resource_Distribution();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetAverage(query->GetInt(1));
    row->SetContinents(query->GetInt(2));
    row->SetPercentAdjusted(query->GetInt(3));
    row->SetPlentiful(query->GetInt(4));
    row->SetScarce(query->GetInt(5));
    return row;
}

// Linux XP2 RVA 0x2215da0
const char * Resource_DistributionCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Resource_Distribution";
}

// Linux XP2 RVA 0x2215db0
const char * Resource_DistributionCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Average, Continents, PercentAdjusted, Plentiful, Scarce FROM Resource_Distribution "
           "ORDER BY rowid";
}

} // namespace GameCore::Definition
