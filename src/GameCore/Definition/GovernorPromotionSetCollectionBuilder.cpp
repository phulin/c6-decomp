#include "GameCore/Definition/GovernorPromotionSetCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/GovernorPromotionSet.hpp"
#include "au/GameCore/Definition/GovernorPromotionSetCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fbf20
GameCore::Definition::GovernorPromotionSet * GovernorPromotionSetCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2237360
    auto* row = new GovernorPromotionSet();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetGovernorPromotion(query->GetText(1));
    row->SetGovernorType(query->GetText(2));
    return row;
}





} // namespace GameCore::Definition
