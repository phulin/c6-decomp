#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature_Remove.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class Feature_RemoveFeatureReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Feature_RemoveFeatureReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2293980
    static const char * GetPropertySql();
    // XP2 declaration 0x22939b0
    static void AssignProperty(GameCore::Definition::Feature_Remove * feature_Remove, const GameCore::Definition::Feature * featureReference);
};

inline const char * Feature_RemoveFeatureReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Features as T1 "
           "inner join Feature_Removes as T2 on T2.FeatureType = T1.FeatureType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void Feature_RemoveFeatureReferencePropertyBuilder::AssignProperty(GameCore::Definition::Feature_Remove * row, const GameCore::Definition::Feature * value) {
    row->SetFeatureReference(value);
}

class Feature_RemoveYieldReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Feature_RemoveYieldReferencePropertyBuilder> {
public:
    // XP2 declaration 0x22939d0
    static const char * GetPropertySql();
    // XP2 declaration 0x22939e0
    static void AssignProperty(GameCore::Definition::Feature_Remove * feature_Remove, const GameCore::Definition::Yield * yieldReference);
};

inline const char * Feature_RemoveYieldReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Yields as T1 "
           "inner join Feature_Removes as T2 on T2.YieldType = T1.YieldType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void Feature_RemoveYieldReferencePropertyBuilder::AssignProperty(GameCore::Definition::Feature_Remove * row, const GameCore::Definition::Yield * value) {
    row->SetYieldReference(value);
}

// Linux XP2 RVA 0x21f9470
GameCore::Definition::Feature_Remove * Feature_RemoveCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2234b40
    auto* row = new Feature_Remove();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetFeatureType(query->GetText(1));
    row->SetYield(query->GetInt(2));
    row->SetYieldType(query->GetText(3));
    return row;
}

// Linux XP2 RVA 0x21f9550
void ResolveReferences_Feature_RemoveFeatureReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Feature_RemoveCollection & rows, const GameCore::Definition::FeatureCollection & targets) {
    Feature_RemoveFeatureReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f9560
void ResolveReferences_Feature_RemoveYieldReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Feature_RemoveCollection & rows, const GameCore::Definition::YieldCollection & targets) {
    Feature_RemoveYieldReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature_Remove.parts/Feature_Remove.auto.inl"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f9430
void Feature_Remove::SetFeatureType(const char * featureType) {
    if (featureType) {
        m_FeatureType = featureType;
    } else {
        m_FeatureType.Empty();
    }
}

// Linux XP2 RVA 0x21f9450
void Feature_Remove::SetYieldType(const char * yieldType) {
    if (yieldType) {
        m_YieldType = yieldType;
    } else {
        m_YieldType.Empty();
    }
}

// Linux XP2 RVA 0x21f9530
const char * Feature_RemoveCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Feature_Removes";
}

// Linux XP2 RVA 0x21f9540
const char * Feature_RemoveCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, FeatureType, Yield, YieldType FROM Feature_Removes ORDER BY rowid";
}

} // namespace GameCore::Definition
