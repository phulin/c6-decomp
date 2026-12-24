#include "GameCore/Definition/Improvement_XP2CollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Improvement_XP2.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2200f40
GameCore::Definition::Improvement_XP2 * Improvement_XP2CollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x223d5a0
    auto* row = new Improvement_XP2();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetIsAllowImpassableMovement(query->GetBool(1));
    row->SetIsBuildOnAdjacentPlot(query->GetBool(2));
    row->SetIsDisasterResistant(query->GetBool(3));
    row->SetImprovementType(query->GetText(4));
    row->SetIsPreventsDrought(query->GetBool(5));
    return row;
}

// Linux XP2 RVA 0x2201030
const char * Improvement_XP2CollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Improvements_XP2";
}

// Linux XP2 RVA 0x2201040
const char * Improvement_XP2CollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AllowImpassableMovement, BuildOnAdjacentPlot, DisasterResistant, ImprovementType, "
           "PreventsDrought FROM Improvements_XP2 ORDER BY rowid";
}

} // namespace GameCore::Definition
