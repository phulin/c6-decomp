#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotionPrereq.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"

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

// Linux XP2 RVA 0x21fbde0
void GovernorPromotionPrereq::SetGovernorPromotionType(const char * governorPromotionType) {
    if (governorPromotionType) {
        m_GovernorPromotionType = governorPromotionType;
    } else {
        m_GovernorPromotionType.Empty();
    }
}

// Linux XP2 RVA 0x21fbe00
void GovernorPromotionPrereq::SetPrereqGovernorPromotion(const char * prereqGovernorPromotion) {
    if (prereqGovernorPromotion) {
        m_PrereqGovernorPromotion = prereqGovernorPromotion;
    } else {
        m_PrereqGovernorPromotion.Empty();
    }
}

// Linux XP2 RVA 0x21fbec0
const char * GovernorPromotionPrereqCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from GovernorPromotionPrereqs";
}

// Linux XP2 RVA 0x21fbed0
const char * GovernorPromotionPrereqCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, GovernorPromotionType, PrereqGovernorPromotion FROM GovernorPromotionPrereqs ORDER BY "
           "rowid";
}

} // namespace GameCore::Definition
