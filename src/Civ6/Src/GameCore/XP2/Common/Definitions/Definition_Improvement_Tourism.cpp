#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_Tourism.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class Improvement_TourismImprovementReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Improvement_TourismImprovementReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2298b90
    static const char * GetPropertySql();
    // XP2 declaration 0x2298bc0
    static void AssignProperty(GameCore::Definition::Improvement_Tourism * improvement_Tourism, const GameCore::Definition::Improvement * improvementReference);
};

inline const char * Improvement_TourismImprovementReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Improvements as T1 "
           "inner join Improvement_Tourism as T2 on T2.ImprovementType = T1.ImprovementType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void Improvement_TourismImprovementReferencePropertyBuilder::AssignProperty(GameCore::Definition::Improvement_Tourism * row, const GameCore::Definition::Improvement * value) {
    row->SetImprovementReference(value);
}

class Improvement_TourismPrereqCivicReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Improvement_TourismPrereqCivicReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2298be0
    static const char * GetPropertySql();
    // XP2 declaration 0x2298bf0
    static void AssignProperty(GameCore::Definition::Improvement_Tourism * improvement_Tourism, const GameCore::Definition::Civic * prereqCivicReference);
};

inline const char * Improvement_TourismPrereqCivicReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Civics as T1 "
           "inner join Improvement_Tourism as T2 on T2.PrereqCivic = T1.CivicType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void Improvement_TourismPrereqCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::Improvement_Tourism * row, const GameCore::Definition::Civic * value) {
    row->SetPrereqCivicReference(value);
}

class Improvement_TourismPrereqTechReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Improvement_TourismPrereqTechReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2298c10
    static const char * GetPropertySql();
    // XP2 declaration 0x2298c20
    static void AssignProperty(GameCore::Definition::Improvement_Tourism * improvement_Tourism, const GameCore::Definition::Technology * prereqTechReference);
};

inline const char * Improvement_TourismPrereqTechReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Technologies as T1 "
           "inner join Improvement_Tourism as T2 on T2.PrereqTech = T1.TechnologyType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void Improvement_TourismPrereqTechReferencePropertyBuilder::AssignProperty(GameCore::Definition::Improvement_Tourism * row, const GameCore::Definition::Technology * value) {
    row->SetPrereqTechReference(value);
}

// Linux XP2 RVA 0x22002b0
void Improvement_Tourism::SetPrereqCivic(const char * prereqCivic) {
    if (prereqCivic) m_PrereqCivic = prereqCivic;
    else m_PrereqCivic.Clear();
}

// Linux XP2 RVA 0x2200310
void Improvement_Tourism::SetPrereqTech(const char * prereqTech) {
    if (prereqTech) m_PrereqTech = prereqTech;
    else m_PrereqTech.Clear();
}

// Linux XP2 RVA 0x231cb20
const char * Improvement_Tourism::GetTypeName() const {
    return m_ImprovementType.c_str();
}

// Linux XP2 RVA 0x22003b0
GameCore::Definition::Improvement_Tourism * Improvement_TourismCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x223c0c0
    auto* row = new Improvement_Tourism();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetImprovementType(query->GetText(1));
    if (query->ColumnType(2) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetPrereqCivic(nullptr);
    } else {
        row->SetPrereqCivic(query->GetText(2));
    }
    if (query->ColumnType(3) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetPrereqTech(nullptr);
    } else {
        row->SetPrereqTech(query->GetText(3));
    }
    row->SetScalingFactor(query->GetInt(4));
    row->SetTourismSource(query->GetText(5));
    return row;
}

// Linux XP2 RVA 0x2200510
void ResolveReferences_Improvement_TourismImprovementReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Improvement_TourismCollection & rows, const GameCore::Definition::ImprovementCollection & targets) {
    Improvement_TourismImprovementReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2200520
void ResolveReferences_Improvement_TourismPrereqCivicReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Improvement_TourismCollection & rows, const GameCore::Definition::CivicCollection & targets) {
    Improvement_TourismPrereqCivicReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2200530
void ResolveReferences_Improvement_TourismPrereqTechReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Improvement_TourismCollection & rows, const GameCore::Definition::TechnologyCollection & targets) {
    Improvement_TourismPrereqTechReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_Tourism.parts/Improvement_Tourism.auto.inl"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2200270
void Improvement_Tourism::SetImprovementType(const char * improvementType) {
    if (improvementType) {
        m_ImprovementType = improvementType;
        m_ImprovementTypeHash = GameCore::Utilities::MakeHash(improvementType);
    } else {
        m_ImprovementType.Empty();
        m_ImprovementTypeHash = 0;
    }
}

// Linux XP2 RVA 0x2200370
void Improvement_Tourism::SetTourismSource(const char * tourismSource) {
    if (tourismSource) {
        m_TourismSource = tourismSource;
        m_TourismSourceHash = GameCore::Utilities::MakeHash(tourismSource);
    } else {
        m_TourismSource.Empty();
        m_TourismSourceHash = 0;
    }
}

// Linux XP2 RVA 0x22004f0
const char * Improvement_TourismCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Improvement_Tourism";
}

// Linux XP2 RVA 0x2200500
const char * Improvement_TourismCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, ImprovementType, PrereqCivic, PrereqTech, ScalingFactor, TourismSource FROM "
           "Improvement_Tourism ORDER BY rowid";
}

} // namespace GameCore::Definition
