#include "GameCore/Definition/DeforestationLevelCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/DeforestationLevel.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f2160
GameCore::Definition::DeforestationLevel * DeforestationLevelCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x222b730
    auto* row = new DeforestationLevel();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetDeforestationPointsPerTurn(query->GetInt(1));
    row->SetDeforestationType(query->GetText(2));
    row->SetDescription(query->GetText(3));
    row->SetMaxDeforestationPercent(query->GetInt(4));
    row->SetName(query->GetText(5));
    return row;
}

// Linux XP2 RVA 0x21f2260
const char * DeforestationLevelCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from DeforestationLevels";
}

// Linux XP2 RVA 0x21f2270
const char * DeforestationLevelCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, DeforestationPointsPerTurn, DeforestationType, Description, MaxDeforestationPercent, "
           "Name FROM DeforestationLevels ORDER BY rowid";
}

} // namespace GameCore::Definition
