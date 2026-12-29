#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotionSet.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "au/GameCore/Definition/GovernorPromotionSet.cpp.h"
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
