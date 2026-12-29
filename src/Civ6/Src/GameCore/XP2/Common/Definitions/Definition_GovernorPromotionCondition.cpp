#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotionCondition.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotionCondition.parts/GovernorPromotionCondition.auto.inl"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class GovernorPromotionConditionEarliestGameEraReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::GovernorPromotionConditionEarliestGameEraReferencePropertyBuilder> {
public:
    // XP2 declaration 0x22959f0
    static const char * GetPropertySql();
    // XP2 declaration 0x2295a30
    static void AssignProperty(GameCore::Definition::GovernorPromotionCondition * governorPromotionCondition, const GameCore::Definition::Era * earliestGameEraReference);
};

inline const char * GovernorPromotionConditionEarliestGameEraReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Eras as T1 "
           "inner join GovernorPromotionConditions as T2 on T2.EarliestGameEra = T1.EraType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void GovernorPromotionConditionEarliestGameEraReferencePropertyBuilder::AssignProperty(GameCore::Definition::GovernorPromotionCondition * row, const GameCore::Definition::Era * value) {
    row->SetEarliestGameEraReference(value);
}

// Linux XP2 RVA 0x231c640
const char * GovernorPromotionCondition::GetTypeName() const {
    return m_GovernorPromotionType.c_str();
}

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

// Linux XP2 RVA 0x21fbcc0
void ResolveReferences_GovernorPromotionConditionEarliestGameEraReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::GovernorPromotionConditionCollection & rows, const GameCore::Definition::EraCollection & targets) {
    GovernorPromotionConditionEarliestGameEraReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21fbb20
void GovernorPromotionCondition::SetEarliestGameEra(const char * earliestGameEra) {
    if (earliestGameEra) m_EarliestGameEra = earliestGameEra;
    else m_EarliestGameEra.Clear();
}

// Linux XP2 RVA 0x21fbb80
void GovernorPromotionCondition::SetGovernorPromotionType(const char * governorPromotionType) {
    if (governorPromotionType) {
        m_GovernorPromotionType = governorPromotionType;
        m_GovernorPromotionTypeHash = GameCore::Utilities::MakeHash(governorPromotionType);
    } else {
        m_GovernorPromotionType.Empty();
        m_GovernorPromotionTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21fbca0
const char * GovernorPromotionConditionCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from GovernorPromotionConditions";
}

// Linux XP2 RVA 0x21fbcb0
const char * GovernorPromotionConditionCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, EarliestGameEra, GovernorPromotionType, HiddenWithoutPrereqs FROM "
           "GovernorPromotionConditions ORDER BY rowid";
}

} // namespace GameCore::Definition
