#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotionSet.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"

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

// Linux XP2 RVA 0x21fbee0
void GovernorPromotionSet::SetGovernorPromotion(const char * governorPromotion) {
    if (governorPromotion) {
        m_GovernorPromotion = governorPromotion;
    } else {
        m_GovernorPromotion.Empty();
    }
}

// Linux XP2 RVA 0x21fbf00
void GovernorPromotionSet::SetGovernorType(const char * governorType) {
    if (governorType) {
        m_GovernorType = governorType;
    } else {
        m_GovernorType.Empty();
    }
}

// Linux XP2 RVA 0x21fbfc0
const char * GovernorPromotionSetCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from GovernorPromotionSets";
}

// Linux XP2 RVA 0x21fbfd0
const char * GovernorPromotionSetCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, GovernorPromotion, GovernorType FROM GovernorPromotionSets ORDER BY rowid";
}

} // namespace GameCore::Definition
