#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_YieldChange.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class Improvement_YieldChangeImprovementReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Improvement_YieldChangeImprovementReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2298fc0
    static const char * GetPropertySql();
    // XP2 declaration 0x2298ff0
    static void AssignProperty(GameCore::Definition::Improvement_YieldChange * improvement_YieldChange, const GameCore::Definition::Improvement * improvementReference);
};

inline const char * Improvement_YieldChangeImprovementReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Improvements as T1 "
           "inner join Improvement_YieldChanges as T2 on T2.ImprovementType = T1.ImprovementType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void Improvement_YieldChangeImprovementReferencePropertyBuilder::AssignProperty(GameCore::Definition::Improvement_YieldChange * row, const GameCore::Definition::Improvement * value) {
    row->SetImprovementReference(value);
}

class Improvement_YieldChangeYieldReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Improvement_YieldChangeYieldReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2299010
    static const char * GetPropertySql();
    // XP2 declaration 0x2299020
    static void AssignProperty(GameCore::Definition::Improvement_YieldChange * improvement_YieldChange, const GameCore::Definition::Yield * yieldReference);
};

inline const char * Improvement_YieldChangeYieldReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Yields as T1 "
           "inner join Improvement_YieldChanges as T2 on T2.YieldType = T1.YieldType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void Improvement_YieldChangeYieldReferencePropertyBuilder::AssignProperty(GameCore::Definition::Improvement_YieldChange * row, const GameCore::Definition::Yield * value) {
    row->SetYieldReference(value);
}

// Linux XP2 RVA 0x2201090
GameCore::Definition::Improvement_YieldChange * Improvement_YieldChangeCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x223d630
    auto* row = new Improvement_YieldChange();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetImprovementType(query->GetText(1));
    row->SetYieldChange(query->GetInt(2));
    row->SetYieldType(query->GetText(3));
    return row;
}

// Linux XP2 RVA 0x2201170
void ResolveReferences_Improvement_YieldChangeImprovementReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Improvement_YieldChangeCollection & rows, const GameCore::Definition::ImprovementCollection & targets) {
    Improvement_YieldChangeImprovementReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2201180
void ResolveReferences_Improvement_YieldChangeYieldReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Improvement_YieldChangeCollection & rows, const GameCore::Definition::YieldCollection & targets) {
    Improvement_YieldChangeYieldReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_YieldChange.parts/Improvement_YieldChange.auto.inl"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2201050
void Improvement_YieldChange::SetImprovementType(const char * improvementType) {
    if (improvementType) {
        m_ImprovementType = improvementType;
    } else {
        m_ImprovementType.Empty();
    }
}

// Linux XP2 RVA 0x2201070
void Improvement_YieldChange::SetYieldType(const char * yieldType) {
    if (yieldType) {
        m_YieldType = yieldType;
    } else {
        m_YieldType.Empty();
    }
}

// Linux XP2 RVA 0x2201150
const char * Improvement_YieldChangeCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Improvement_YieldChanges";
}

// Linux XP2 RVA 0x2201160
const char * Improvement_YieldChangeCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, ImprovementType, YieldChange, YieldType FROM Improvement_YieldChanges ORDER BY rowid";
}

} // namespace GameCore::Definition
