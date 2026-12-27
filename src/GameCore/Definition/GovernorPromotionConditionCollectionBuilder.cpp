#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/GovernorPromotionConditionCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/GovernorPromotionCondition.hpp"
#include "au/GameCore/Definition/GovernorPromotionConditionCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fbbc0
GameCore::Definition::GovernorPromotionCondition * GovernorPromotionConditionCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2237000
    auto* row = new GovernorPromotionCondition();
    row->SetDatabaseRowId(query->GetInt(0));
    if (query->ColumnType(1) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetEarliestGameEra(nullptr);
    } else {
        row->SetEarliestGameEra(query->GetText(1));
    }
    row->SetGovernorPromotionType(query->GetText(2));
    row->SetIsHiddenWithoutPrereqs(query->GetBool(3));
    return row;
}





} // namespace GameCore::Definition
