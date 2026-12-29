#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe_UnitCondition.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe_UnitCondition.parts/BarbarianTribe_UnitCondition.auto.inl"

namespace GameCore::Definition {

void BarbarianTribe_UnitCondition::SetReplacesUnitType(const char * replacesUnitType) {
    if (replacesUnitType) {
        m_ReplacesUnitType = replacesUnitType;
        m_ReplacesUnitTypeHash = GameCore::Utilities::MakeHash(replacesUnitType);
    } else {
        m_ReplacesUnitType.Clear();
        m_ReplacesUnitTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21eadd0
GameCore::Definition::BarbarianTribe_UnitCondition * BarbarianTribe_UnitConditionCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2222cf0
    auto* row = new BarbarianTribe_UnitCondition();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetMaxPerTribe(query->GetInt(1));
    if (query->ColumnType(2) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetReplacesUnitType(nullptr);
    } else {
        row->SetReplacesUnitType(query->GetText(2));
    }
    row->SetTribeType(query->GetText(3));
    row->SetUnitType(query->GetText(4));
    return row;
}

// Linux XP2 RVA 0x21ead50
void BarbarianTribe_UnitCondition::SetTribeType(const char * tribeType) {
    if (tribeType) {
        m_TribeType = tribeType;
        m_TribeTypeHash = GameCore::Utilities::MakeHash(tribeType);
    } else {
        m_TribeType.Empty();
        m_TribeTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21ead90
void BarbarianTribe_UnitCondition::SetUnitType(const char * unitType) {
    if (unitType) {
        m_UnitType = unitType;
        m_UnitTypeHash = GameCore::Utilities::MakeHash(unitType);
    } else {
        m_UnitType.Empty();
        m_UnitTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21eaed0
const char * BarbarianTribe_UnitConditionCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from BarbarianTribe_UnitConditions";
}

// Linux XP2 RVA 0x21eaee0
const char * BarbarianTribe_UnitConditionCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, MaxPerTribe, ReplacesUnitType, TribeType, UnitType FROM BarbarianTribe_UnitConditions "
           "ORDER BY rowid";
}

} // namespace GameCore::Definition
