#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_WMD.parts/WMDEffects.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_WMD.parts/WMD.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_WMD.h"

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

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_WMD.parts/WMD.auto.inl"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221f370
void WMD::SetName(const char * name) {
    if (name) {
        m_Name = name;
    } else {
        m_Name.Empty();
    }
}

// Linux XP2 RVA 0x221f390
void WMD::SetWeaponType(const char * weaponType) {
    if (weaponType) {
        m_WeaponType = weaponType;
        m_WeaponTypeHash = GameCore::Utilities::MakeHash(weaponType);
    } else {
        m_WeaponType.Empty();
        m_WeaponTypeHash = 0;
    }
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
