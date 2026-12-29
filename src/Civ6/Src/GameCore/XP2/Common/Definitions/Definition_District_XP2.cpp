#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_XP2.parts/District_XP2Value.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_XP2.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_XP2.parts/District_XP2.auto.inl"

namespace GameCore::Definition {

// Linux XP2 RVA 0x231bb30
const char * District_XP2::GetTypeName() const {
    return m_DistrictType.c_str();
}

// Linux XP2 RVA 0x21f5c20
GameCore::Definition::District_XP2 * District_XP2CollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2230e30
    auto* row = new District_XP2();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetAttackRange(query->GetInt(1));
    row->SetIsCanal(query->GetBool(2));
    row->SetDistrictType(query->GetText(3));
    row->SetIsOnePerRiver(query->GetBool(4));
    row->SetIsPreventsDrought(query->GetBool(5));
    row->SetIsPreventsFloods(query->GetBool(6));
    return row;
}

// Linux XP2 RVA 0x21f5be0
void District_XP2::SetDistrictType(const char * districtType) {
    if (districtType) {
        m_DistrictType = districtType;
        m_DistrictTypeHash = GameCore::Utilities::MakeHash(districtType);
    } else {
        m_DistrictType.Empty();
        m_DistrictTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21f5d30
const char * District_XP2CollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Districts_XP2";
}

// Linux XP2 RVA 0x21f5d40
const char * District_XP2CollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AttackRange, Canal, DistrictType, OnePerRiver, PreventsDrought, PreventsFloods FROM "
           "Districts_XP2 ORDER BY rowid";
}

} // namespace GameCore::Definition
