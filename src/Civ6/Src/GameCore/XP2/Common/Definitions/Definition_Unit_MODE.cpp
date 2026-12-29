#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_MODE.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x231ed50
const char * Unit_MODE::GetTypeName() const {
    return m_UnitType.c_str();
}

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_MODE.parts/Unit_MODE.auto.inl"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221e490
void Unit_MODE::SetUnitType(const char * unitType) {
    if (unitType) {
        m_UnitType = unitType;
        m_UnitTypeHash = GameCore::Utilities::MakeHash(unitType);
    } else {
        m_UnitType.Empty();
        m_UnitTypeHash = 0;
    }
}

// Linux XP2 RVA 0x221e4d0
GameCore::Definition::Unit_MODE * Unit_MODECollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2277230
    auto* row = new Unit_MODE();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetActionCharges(query->GetInt(1));
    row->SetUnitType(query->GetText(2));
    return row;
}

// Linux XP2 RVA 0x221e570
const char * Unit_MODECollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Units_MODE";
}

// Linux XP2 RVA 0x221e580
const char * Unit_MODECollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, ActionCharges, UnitType FROM Units_MODE ORDER BY rowid";
}

} // namespace GameCore::Definition
