#include "GameCore/Definition/WMDCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/WMD.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221f3d0
GameCore::Definition::WMD * WMDCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x22778d0
    auto* row = new WMD();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetIsAffectBuildings(query->GetBool(1));
    row->SetIsAffectImprovements(query->GetBool(2));
    row->SetIsAffectPopulation(query->GetBool(3));
    row->SetIsAffectResources(query->GetBool(4));
    row->SetIsAffectRoutes(query->GetBool(5));
    row->SetIsAffectUnits(query->GetBool(6));
    row->SetBlastRadius(query->GetInt(7));
    row->SetFalloutDuration(query->GetInt(8));
    row->SetICBMStrikeRange(query->GetInt(9));
    row->SetMaintenance(query->GetInt(10));
    row->SetName(query->GetText(11));
    row->SetWeaponType(query->GetText(12));
    return row;
}

// Linux XP2 RVA 0x221f590
const char * WMDCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from WMDs";
}

// Linux XP2 RVA 0x221f5a0
const char * WMDCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AffectBuildings, AffectImprovements, AffectPopulation, AffectResources, AffectRoutes, "
           "AffectUnits, BlastRadius, FalloutDuration, ICBMStrikeRange, Maintenance, Name, WeaponType FROM WMDs "
           "ORDER BY rowid";
}

} // namespace GameCore::Definition
