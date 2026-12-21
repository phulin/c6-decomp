#include "GameCore/Definition/Unit_BuildingPrereqCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Unit_BuildingPrereq.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221e3b0
GameCore::Definition::Unit_BuildingPrereq * Unit_BuildingPrereqCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2276fb0
    auto* row = new Unit_BuildingPrereq();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetNumSupported(query->GetInt(1));
    row->SetPrereqBuilding(query->GetText(2));
    row->SetUnit(query->GetText(3));
    return row;
}

// Linux XP2 RVA 0x221e470
const char * Unit_BuildingPrereqCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Unit_BuildingPrereqs";
}

// Linux XP2 RVA 0x221e480
const char * Unit_BuildingPrereqCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, NumSupported, PrereqBuilding, Unit FROM Unit_BuildingPrereqs ORDER BY rowid";
}

} // namespace GameCore::Definition
