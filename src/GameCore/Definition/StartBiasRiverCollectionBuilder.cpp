#include "GameCore/Definition/StartBiasRiverCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/StartBiasRiver.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2217ec0
GameCore::Definition::StartBiasRiver * StartBiasRiverCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x226ea10
    auto* row = new StartBiasRiver();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetCivilizationType(query->GetText(1));
    row->SetTier(query->GetInt(2));
    return row;
}

// Linux XP2 RVA 0x2217f60
const char * StartBiasRiverCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from StartBiasRivers";
}

// Linux XP2 RVA 0x2217f70
const char * StartBiasRiverCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CivilizationType, Tier FROM StartBiasRivers ORDER BY rowid";
}

} // namespace GameCore::Definition
