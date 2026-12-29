#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_InvalidAdjacentFeature.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class Improvement_InvalidAdjacentFeatureFeatureReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Improvement_InvalidAdjacentFeatureFeatureReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2298b10
    static const char * GetPropertySql();
    // XP2 declaration 0x2298b40
    static void AssignProperty(GameCore::Definition::Improvement_InvalidAdjacentFeature * improvement_InvalidAdjacentFeature, const GameCore::Definition::Feature * featureReference);
};

inline const char * Improvement_InvalidAdjacentFeatureFeatureReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Features as T1 "
           "inner join Improvement_InvalidAdjacentFeatures as T2 on T2.FeatureType = T1.FeatureType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void Improvement_InvalidAdjacentFeatureFeatureReferencePropertyBuilder::AssignProperty(GameCore::Definition::Improvement_InvalidAdjacentFeature * row, const GameCore::Definition::Feature * value) {
    row->SetFeatureReference(value);
}

class Improvement_InvalidAdjacentFeatureImprovementReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Improvement_InvalidAdjacentFeatureImprovementReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2298b60
    static const char * GetPropertySql();
    // XP2 declaration 0x2298b70
    static void AssignProperty(GameCore::Definition::Improvement_InvalidAdjacentFeature * improvement_InvalidAdjacentFeature, const GameCore::Definition::Improvement * improvementReference);
};

inline const char * Improvement_InvalidAdjacentFeatureImprovementReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Improvements as T1 "
           "inner join Improvement_InvalidAdjacentFeatures as T2 on T2.ImprovementType = T1.ImprovementType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void Improvement_InvalidAdjacentFeatureImprovementReferencePropertyBuilder::AssignProperty(GameCore::Definition::Improvement_InvalidAdjacentFeature * row, const GameCore::Definition::Improvement * value) {
    row->SetImprovementReference(value);
}

// Linux XP2 RVA 0x2200070
GameCore::Definition::Improvement_InvalidAdjacentFeature * Improvement_InvalidAdjacentFeatureCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x223bde0
    auto* row = new Improvement_InvalidAdjacentFeature();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetFeatureType(query->GetText(1));
    row->SetImprovementType(query->GetText(2));
    return row;
}

// Linux XP2 RVA 0x2200130
void ResolveReferences_Improvement_InvalidAdjacentFeatureFeatureReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Improvement_InvalidAdjacentFeatureCollection & rows, const GameCore::Definition::FeatureCollection & targets) {
    Improvement_InvalidAdjacentFeatureFeatureReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2200140
void ResolveReferences_Improvement_InvalidAdjacentFeatureImprovementReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Improvement_InvalidAdjacentFeatureCollection & rows, const GameCore::Definition::ImprovementCollection & targets) {
    Improvement_InvalidAdjacentFeatureImprovementReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_InvalidAdjacentFeature.parts/Improvement_InvalidAdjacentFeature.auto.inl"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2200030
void Improvement_InvalidAdjacentFeature::SetFeatureType(const char * featureType) {
    if (featureType) {
        m_FeatureType = featureType;
    } else {
        m_FeatureType.Empty();
    }
}

// Linux XP2 RVA 0x2200050
void Improvement_InvalidAdjacentFeature::SetImprovementType(const char * improvementType) {
    if (improvementType) {
        m_ImprovementType = improvementType;
    } else {
        m_ImprovementType.Empty();
    }
}

// Linux XP2 RVA 0x2200110
const char * Improvement_InvalidAdjacentFeatureCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Improvement_InvalidAdjacentFeatures";
}

// Linux XP2 RVA 0x2200120
const char * Improvement_InvalidAdjacentFeatureCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, FeatureType, ImprovementType FROM Improvement_InvalidAdjacentFeatures ORDER BY rowid";
}

} // namespace GameCore::Definition
