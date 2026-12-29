#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotionModifier.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotion.h"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class GovernorPromotionModifierGovernorPromotionReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::GovernorPromotionModifierGovernorPromotionReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2295a50
    static const char * GetPropertySql();
    // XP2 declaration 0x2295a90
    static void AssignProperty(GameCore::Definition::GovernorPromotionModifier * governorPromotionModifier, const GameCore::Definition::GovernorPromotion * governorPromotionReference);
};

inline const char * GovernorPromotionModifierGovernorPromotionReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from GovernorPromotions as T1 "
           "inner join GovernorPromotionModifiers as T2 on T2.GovernorPromotionType = T1.GovernorPromotionType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void GovernorPromotionModifierGovernorPromotionReferencePropertyBuilder::AssignProperty(GameCore::Definition::GovernorPromotionModifier * row, const GameCore::Definition::GovernorPromotion * value) {
    row->SetGovernorPromotionReference(value);
}

// Linux XP2 RVA 0x21fbd10
GameCore::Definition::GovernorPromotionModifier * GovernorPromotionModifierCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2237180
    auto* row = new GovernorPromotionModifier();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetGovernorPromotionType(query->GetText(1));
    row->SetModifierId(query->GetText(2));
    return row;
}

// Linux XP2 RVA 0x21fbdd0
void ResolveReferences_GovernorPromotionModifierGovernorPromotionReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::GovernorPromotionModifierCollection & rows, const GameCore::Definition::GovernorPromotionCollection & targets) {
    GovernorPromotionModifierGovernorPromotionReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21fbcd0
void GovernorPromotionModifier::SetGovernorPromotionType(const char * governorPromotionType) {
    if (governorPromotionType) {
        m_GovernorPromotionType = governorPromotionType;
    } else {
        m_GovernorPromotionType.Empty();
    }
}

// Linux XP2 RVA 0x21fbcf0
void GovernorPromotionModifier::SetModifierId(const char * modifierId) {
    if (modifierId) {
        m_ModifierId = modifierId;
    } else {
        m_ModifierId.Empty();
    }
}

// Linux XP2 RVA 0x21fbdb0
const char * GovernorPromotionModifierCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from GovernorPromotionModifiers";
}

// Linux XP2 RVA 0x21fbdc0
const char * GovernorPromotionModifierCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, GovernorPromotionType, ModifierId FROM GovernorPromotionModifiers ORDER BY rowid";
}

} // namespace GameCore::Definition
