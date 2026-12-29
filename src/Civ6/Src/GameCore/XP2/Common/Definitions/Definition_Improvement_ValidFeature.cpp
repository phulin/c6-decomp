#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidFeature.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidFeature.parts/Improvement_ValidFeature.auto.inl"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class Improvement_ValidFeatureFeatureReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Improvement_ValidFeatureFeatureReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2298d90
    static const char * GetPropertySql();
    // XP2 declaration 0x2298dd0
    static void AssignProperty(GameCore::Definition::Improvement_ValidFeature * improvement_ValidFeature, const GameCore::Definition::Feature * featureReference);
};

inline const char * Improvement_ValidFeatureFeatureReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Features as T1 "
           "inner join Improvement_ValidFeatures as T2 on T2.FeatureType = T1.FeatureType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void Improvement_ValidFeatureFeatureReferencePropertyBuilder::AssignProperty(GameCore::Definition::Improvement_ValidFeature * row, const GameCore::Definition::Feature * value) {
    row->SetFeatureReference(value);
}

class Improvement_ValidFeaturePrereqCivicReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Improvement_ValidFeaturePrereqCivicReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2298df0
    static const char * GetPropertySql();
    // XP2 declaration 0x2298e00
    static void AssignProperty(GameCore::Definition::Improvement_ValidFeature * improvement_ValidFeature, const GameCore::Definition::Civic * prereqCivicReference);
};

inline const char * Improvement_ValidFeaturePrereqCivicReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Civics as T1 "
           "inner join Improvement_ValidFeatures as T2 on T2.PrereqCivic = T1.CivicType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void Improvement_ValidFeaturePrereqCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::Improvement_ValidFeature * row, const GameCore::Definition::Civic * value) {
    row->SetPrereqCivicReference(value);
}

class Improvement_ValidFeaturePrereqTechReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Improvement_ValidFeaturePrereqTechReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2298e20
    static const char * GetPropertySql();
    // XP2 declaration 0x2298e30
    static void AssignProperty(GameCore::Definition::Improvement_ValidFeature * improvement_ValidFeature, const GameCore::Definition::Technology * prereqTechReference);
};

inline const char * Improvement_ValidFeaturePrereqTechReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Technologies as T1 "
           "inner join Improvement_ValidFeatures as T2 on T2.PrereqTech = T1.TechnologyType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void Improvement_ValidFeaturePrereqTechReferencePropertyBuilder::AssignProperty(GameCore::Definition::Improvement_ValidFeature * row, const GameCore::Definition::Technology * value) {
    row->SetPrereqTechReference(value);
}

// Linux XP2 RVA 0x2200910
void Improvement_ValidFeature::SetPrereqCivic(const char * prereqCivic) {
    if (prereqCivic) m_PrereqCivic = prereqCivic;
    else m_PrereqCivic.Clear();
}

// Linux XP2 RVA 0x2200970
void Improvement_ValidFeature::SetPrereqTech(const char * prereqTech) {
    if (prereqTech) m_PrereqTech = prereqTech;
    else m_PrereqTech.Clear();
}

// Linux XP2 RVA 0x22009d0
GameCore::Definition::Improvement_ValidFeature * Improvement_ValidFeatureCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x223cae0
    auto* row = new Improvement_ValidFeature();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetFeatureType(query->GetText(1));
    row->SetImprovementType(query->GetText(2));
    if (query->ColumnType(3) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetPrereqCivic(nullptr);
    } else {
        row->SetPrereqCivic(query->GetText(3));
    }
    if (query->ColumnType(4) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetPrereqTech(nullptr);
    } else {
        row->SetPrereqTech(query->GetText(4));
    }
    return row;
}

// Linux XP2 RVA 0x2200b10
void ResolveReferences_Improvement_ValidFeatureFeatureReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Improvement_ValidFeatureCollection & rows, const GameCore::Definition::FeatureCollection & targets) {
    Improvement_ValidFeatureFeatureReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2200b20
void ResolveReferences_Improvement_ValidFeaturePrereqCivicReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Improvement_ValidFeatureCollection & rows, const GameCore::Definition::CivicCollection & targets) {
    Improvement_ValidFeaturePrereqCivicReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2200b30
void ResolveReferences_Improvement_ValidFeaturePrereqTechReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Improvement_ValidFeatureCollection & rows, const GameCore::Definition::TechnologyCollection & targets) {
    Improvement_ValidFeaturePrereqTechReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x22008d0
void Improvement_ValidFeature::SetFeatureType(const char * featureType) {
    if (featureType) {
        m_FeatureType = featureType;
    } else {
        m_FeatureType.Empty();
    }
}

// Linux XP2 RVA 0x22008f0
void Improvement_ValidFeature::SetImprovementType(const char * improvementType) {
    if (improvementType) {
        m_ImprovementType = improvementType;
    } else {
        m_ImprovementType.Empty();
    }
}

// Linux XP2 RVA 0x2200af0
const char * Improvement_ValidFeatureCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Improvement_ValidFeatures";
}

// Linux XP2 RVA 0x2200b00
const char * Improvement_ValidFeatureCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, FeatureType, ImprovementType, PrereqCivic, PrereqTech FROM Improvement_ValidFeatures "
           "ORDER BY rowid";
}

} // namespace GameCore::Definition
