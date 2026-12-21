#include "GameCore/Definition/District_GreatPersonPointCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/District_GreatPersonPoint.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f5970
GameCore::Definition::District_GreatPersonPoint * District_GreatPersonPointCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2230910
    auto* row = new District_GreatPersonPoint();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetDistrictType(query->GetText(1));
    row->SetGreatPersonClassType(query->GetText(2));
    row->SetPointsPerTurn(query->GetInt(3));
    return row;
}

// Linux XP2 RVA 0x21f5a30
const char * District_GreatPersonPointCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from District_GreatPersonPoints";
}

// Linux XP2 RVA 0x21f5a40
const char * District_GreatPersonPointCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, DistrictType, GreatPersonClassType, PointsPerTurn FROM District_GreatPersonPoints "
           "ORDER BY rowid";
}

} // namespace GameCore::Definition
