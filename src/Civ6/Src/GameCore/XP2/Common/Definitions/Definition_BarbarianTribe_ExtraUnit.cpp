#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe_ExtraUnit.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe_ExtraUnit.parts/BarbarianTribe_ExtraUnit.auto.inl"

namespace GameCore::Definition {

GameCore::Definition::BarbarianTribe_ExtraUnit * BarbarianTribe_ExtraUnitCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2222910
    auto* row = new BarbarianTribe_ExtraUnit();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetNumber(query->GetInt(1));
    row->SetTribeType(query->GetText(2));
    row->SetUnitType(query->GetText(3));
    return row;
}

// Linux XP2 RVA 0x21ea630
void BarbarianTribe_ExtraUnit::SetTribeType(const char * tribeType) {
    if (tribeType) {
        m_TribeType = tribeType;
        m_TribeTypeHash = GameCore::Utilities::MakeHash(tribeType);
    } else {
        m_TribeType.Empty();
        m_TribeTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21ea670
void BarbarianTribe_ExtraUnit::SetUnitType(const char * unitType) {
    if (unitType) {
        m_UnitType = unitType;
        m_UnitTypeHash = GameCore::Utilities::MakeHash(unitType);
    } else {
        m_UnitType.Empty();
        m_UnitTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21ea770
const char * BarbarianTribe_ExtraUnitCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from BarbarianTribe_ExtraUnits";
}

// Linux XP2 RVA 0x21ea780
const char * BarbarianTribe_ExtraUnitCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Number, TribeType, UnitType FROM BarbarianTribe_ExtraUnits ORDER BY rowid";
}

} // namespace GameCore::Definition
