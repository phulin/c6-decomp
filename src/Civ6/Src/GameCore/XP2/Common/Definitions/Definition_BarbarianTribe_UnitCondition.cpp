#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe_UnitCondition.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe_UnitCondition.parts/BarbarianTribe_UnitCondition.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe_UnitCondition.parts/BarbarianTribe_UnitConditionCollectionBuilder.auto.inl"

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

} // namespace GameCore::Definition
