#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotionCondition.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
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
