#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionPrereq.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "au/GameCore/Definition/UnitPromotionPrereqCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221ddb0
GameCore::Definition::UnitPromotionPrereq * UnitPromotionPrereqCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x22767c0
    auto* row = new UnitPromotionPrereq();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetPrereqUnitPromotion(query->GetText(1));
    row->SetUnitPromotion(query->GetText(2));
    return row;
}

} // namespace GameCore::Definition
