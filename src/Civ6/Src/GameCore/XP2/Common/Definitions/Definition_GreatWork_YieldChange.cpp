#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork_YieldChange.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class GreatWork_YieldChangeYieldReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::GreatWork_YieldChangeYieldReferencePropertyBuilder> {
public:
    // XP2 declaration 0x22969f0
    static const char * GetPropertySql();
    // XP2 declaration 0x2296a20
    static void AssignProperty(GameCore::Definition::GreatWork_YieldChange * greatWork_YieldChange, const GameCore::Definition::Yield * yieldReference);
};

inline const char * GreatWork_YieldChangeYieldReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Yields as T1 "
           "inner join GreatWork_YieldChanges as T2 on T2.YieldType = T1.YieldType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void GreatWork_YieldChangeYieldReferencePropertyBuilder::AssignProperty(GameCore::Definition::GreatWork_YieldChange * row, const GameCore::Definition::Yield * value) {
    row->SetYieldReference(value);
}

// Linux XP2 RVA 0x21fe2c0
GameCore::Definition::GreatWork_YieldChange * GreatWork_YieldChangeCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2239640
    auto* row = new GreatWork_YieldChange();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetGreatWorkType(query->GetText(1));
    row->SetYieldChange(query->GetInt(2));
    row->SetYieldType(query->GetText(3));
    return row;
}

// Linux XP2 RVA 0x21fe3a0
void ResolveReferences_GreatWork_YieldChangeYieldReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::GreatWork_YieldChangeCollection & rows, const GameCore::Definition::YieldCollection & targets) {
    GreatWork_YieldChangeYieldReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork_YieldChange.parts/GreatWork_YieldChange.auto.inl"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fe280
void GreatWork_YieldChange::SetGreatWorkType(const char * greatWorkType) {
    if (greatWorkType) {
        m_GreatWorkType = greatWorkType;
    } else {
        m_GreatWorkType.Empty();
    }
}

// Linux XP2 RVA 0x21fe2a0
void GreatWork_YieldChange::SetYieldType(const char * yieldType) {
    if (yieldType) {
        m_YieldType = yieldType;
    } else {
        m_YieldType.Empty();
    }
}

// Linux XP2 RVA 0x21fe380
const char * GreatWork_YieldChangeCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from GreatWork_YieldChanges";
}

// Linux XP2 RVA 0x21fe390
const char * GreatWork_YieldChangeCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, GreatWorkType, YieldChange, YieldType FROM GreatWork_YieldChanges ORDER BY rowid";
}

} // namespace GameCore::Definition
