#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/BarbarianTribe_UnitConditionCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/BarbarianTribe_UnitCondition.hpp"
#include "au/GameCore/Definition/BarbarianTribe_UnitConditionCollectionBuilder.cpp.h"

namespace GameCore::Definition {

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
