#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_BonusYieldChange.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class Improvement_BonusYieldChangeImprovementReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Improvement_BonusYieldChangeImprovementReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2298a30
    static const char * GetPropertySql();
    // XP2 declaration 0x2298a60
    static void AssignProperty(GameCore::Definition::Improvement_BonusYieldChange * improvement_BonusYieldChange, const GameCore::Definition::Improvement * improvementReference);
};

inline const char * Improvement_BonusYieldChangeImprovementReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Improvements as T1 "
           "inner join Improvement_BonusYieldChanges as T2 on T2.ImprovementType = T1.ImprovementType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void Improvement_BonusYieldChangeImprovementReferencePropertyBuilder::AssignProperty(GameCore::Definition::Improvement_BonusYieldChange * row, const GameCore::Definition::Improvement * value) {
    row->SetImprovementReference(value);
}

class Improvement_BonusYieldChangePrereqCivicReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Improvement_BonusYieldChangePrereqCivicReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2298a80
    static const char * GetPropertySql();
    // XP2 declaration 0x2298a90
    static void AssignProperty(GameCore::Definition::Improvement_BonusYieldChange * improvement_BonusYieldChange, const GameCore::Definition::Civic * prereqCivicReference);
};

inline const char * Improvement_BonusYieldChangePrereqCivicReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Civics as T1 "
           "inner join Improvement_BonusYieldChanges as T2 on T2.PrereqCivic = T1.CivicType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void Improvement_BonusYieldChangePrereqCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::Improvement_BonusYieldChange * row, const GameCore::Definition::Civic * value) {
    row->SetPrereqCivicReference(value);
}

class Improvement_BonusYieldChangePrereqTechReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Improvement_BonusYieldChangePrereqTechReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2298ab0
    static const char * GetPropertySql();
    // XP2 declaration 0x2298ac0
    static void AssignProperty(GameCore::Definition::Improvement_BonusYieldChange * improvement_BonusYieldChange, const GameCore::Definition::Technology * prereqTechReference);
};

inline const char * Improvement_BonusYieldChangePrereqTechReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Technologies as T1 "
           "inner join Improvement_BonusYieldChanges as T2 on T2.PrereqTech = T1.TechnologyType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void Improvement_BonusYieldChangePrereqTechReferencePropertyBuilder::AssignProperty(GameCore::Definition::Improvement_BonusYieldChange * row, const GameCore::Definition::Technology * value) {
    row->SetPrereqTechReference(value);
}

class Improvement_BonusYieldChangeYieldReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Improvement_BonusYieldChangeYieldReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2298ae0
    static const char * GetPropertySql();
    // XP2 declaration 0x2298af0
    static void AssignProperty(GameCore::Definition::Improvement_BonusYieldChange * improvement_BonusYieldChange, const GameCore::Definition::Yield * yieldReference);
};

inline const char * Improvement_BonusYieldChangeYieldReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Yields as T1 "
           "inner join Improvement_BonusYieldChanges as T2 on T2.YieldType = T1.YieldType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void Improvement_BonusYieldChangeYieldReferencePropertyBuilder::AssignProperty(GameCore::Definition::Improvement_BonusYieldChange * row, const GameCore::Definition::Yield * value) {
    row->SetYieldReference(value);
}

// Linux XP2 RVA 0x21ffd90
void Improvement_BonusYieldChange::SetPrereqCivic(const char * prereqCivic) {
    if (prereqCivic) m_PrereqCivic = prereqCivic;
    else m_PrereqCivic.Clear();
}

// Linux XP2 RVA 0x21ffdf0
void Improvement_BonusYieldChange::SetPrereqTech(const char * prereqTech) {
    if (prereqTech) m_PrereqTech = prereqTech;
    else m_PrereqTech.Clear();
}

// Linux XP2 RVA 0x21ffe70
GameCore::Definition::Improvement_BonusYieldChange * Improvement_BonusYieldChangeCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x223b920
    auto* row = new Improvement_BonusYieldChange();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetBonusYieldChange(query->GetInt(1));
    row->SetId(query->GetInt(2));
    row->SetImprovementType(query->GetText(3));
    if (query->ColumnType(4) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetPrereqCivic(nullptr);
    } else {
        row->SetPrereqCivic(query->GetText(4));
    }
    if (query->ColumnType(5) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetPrereqTech(nullptr);
    } else {
        row->SetPrereqTech(query->GetText(5));
    }
    row->SetYieldType(query->GetText(6));
    return row;
}

// Linux XP2 RVA 0x21ffff0
void ResolveReferences_Improvement_BonusYieldChangeImprovementReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Improvement_BonusYieldChangeCollection & rows, const GameCore::Definition::ImprovementCollection & targets) {
    Improvement_BonusYieldChangeImprovementReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2200000
void ResolveReferences_Improvement_BonusYieldChangePrereqCivicReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Improvement_BonusYieldChangeCollection & rows, const GameCore::Definition::CivicCollection & targets) {
    Improvement_BonusYieldChangePrereqCivicReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2200010
void ResolveReferences_Improvement_BonusYieldChangePrereqTechReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Improvement_BonusYieldChangeCollection & rows, const GameCore::Definition::TechnologyCollection & targets) {
    Improvement_BonusYieldChangePrereqTechReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2200020
void ResolveReferences_Improvement_BonusYieldChangeYieldReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Improvement_BonusYieldChangeCollection & rows, const GameCore::Definition::YieldCollection & targets) {
    Improvement_BonusYieldChangeYieldReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_BonusYieldChange.parts/Improvement_BonusYieldChange.auto.inl"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21ffd70
void Improvement_BonusYieldChange::SetImprovementType(const char * improvementType) {
    if (improvementType) {
        m_ImprovementType = improvementType;
    } else {
        m_ImprovementType.Empty();
    }
}

// Linux XP2 RVA 0x21ffe50
void Improvement_BonusYieldChange::SetYieldType(const char * yieldType) {
    if (yieldType) {
        m_YieldType = yieldType;
    } else {
        m_YieldType.Empty();
    }
}

// Linux XP2 RVA 0x21fffd0
const char * Improvement_BonusYieldChangeCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Improvement_BonusYieldChanges";
}

// Linux XP2 RVA 0x21fffe0
const char * Improvement_BonusYieldChangeCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, BonusYieldChange, Id, ImprovementType, PrereqCivic, PrereqTech, YieldType FROM "
           "Improvement_BonusYieldChanges ORDER BY rowid";
}

} // namespace GameCore::Definition
