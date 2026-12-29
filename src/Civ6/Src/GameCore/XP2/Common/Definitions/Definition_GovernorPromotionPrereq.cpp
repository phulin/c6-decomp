#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotionPrereq.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "au/GameCore/Definition/GovernorPromotionPrereq.cpp.h"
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
