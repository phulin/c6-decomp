#include "GameCore/Definition/GovernorPromotionModifierCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/GovernorPromotionModifier.hpp"
#include "au/GameCore/Definition/GovernorPromotionModifierCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fbd10
GameCore::Definition::GovernorPromotionModifier * GovernorPromotionModifierCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2237180
    auto* row = new GovernorPromotionModifier();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetGovernorPromotionType(query->GetText(1));
    row->SetModifierId(query->GetText(2));
    return row;
}





} // namespace GameCore::Definition
