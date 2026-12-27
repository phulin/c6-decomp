#include "GameCore/Definition/District_CitizenGreatPersonPointCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/District_CitizenGreatPersonPoint.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f56d0
GameCore::Definition::District_CitizenGreatPersonPoint * District_CitizenGreatPersonPointCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2230410
    auto* row = new District_CitizenGreatPersonPoint();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetDistrictType(query->GetText(1));
    row->SetGreatPersonClassType(query->GetText(2));
    row->SetPointsPerTurn(query->GetInt(3));
    return row;
}

// Linux XP2 RVA 0x21f5790
const char * District_CitizenGreatPersonPointCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from District_CitizenGreatPersonPoints";
}

// Linux XP2 RVA 0x21f57a0
const char * District_CitizenGreatPersonPointCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, DistrictType, GreatPersonClassType, PointsPerTurn FROM "
           "District_CitizenGreatPersonPoints ORDER BY rowid";
}

} // namespace GameCore::Definition
