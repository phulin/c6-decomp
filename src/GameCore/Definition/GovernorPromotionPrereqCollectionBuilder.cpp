#include "GameCore/Definition/GovernorPromotionPrereqCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/GovernorPromotionPrereq.hpp"
#include "au/GameCore/Definition/GovernorPromotionPrereqCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fbe20
GameCore::Definition::GovernorPromotionPrereq * GovernorPromotionPrereqCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x22372f0
    auto* row = new GovernorPromotionPrereq();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetGovernorPromotionType(query->GetText(1));
    row->SetPrereqGovernorPromotion(query->GetText(2));
    return row;
}





} // namespace GameCore::Definition
