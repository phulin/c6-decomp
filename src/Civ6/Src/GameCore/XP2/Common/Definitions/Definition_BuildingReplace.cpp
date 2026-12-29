#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BuildingReplace.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class BuildingReplaceBaseBuildingReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BuildingReplaceBaseBuildingReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2287500
    static const char * GetPropertySql();
    // XP2 declaration 0x2287530
    static void AssignProperty(GameCore::Definition::BuildingReplace * buildingReplace, const GameCore::Definition::Building * baseBuildingReference);
};

inline const char * BuildingReplaceBaseBuildingReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Buildings as T1 "
           "inner join BuildingReplaces as T2 on T2.ReplacesBuildingType = T1.BuildingType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void BuildingReplaceBaseBuildingReferencePropertyBuilder::AssignProperty(GameCore::Definition::BuildingReplace * row, const GameCore::Definition::Building * value) {
    row->SetBaseBuildingReference(value);
}

class BuildingReplaceReplacementBuildingReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BuildingReplaceReplacementBuildingReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2287550
    static const char * GetPropertySql();
    // XP2 declaration 0x2287560
    static void AssignProperty(GameCore::Definition::BuildingReplace * buildingReplace, const GameCore::Definition::Building * replacementBuildingReference);
};

inline const char * BuildingReplaceReplacementBuildingReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Buildings as T1 "
           "inner join BuildingReplaces as T2 on T2.CivUniqueBuildingType = T1.BuildingType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void BuildingReplaceReplacementBuildingReferencePropertyBuilder::AssignProperty(GameCore::Definition::BuildingReplace * row, const GameCore::Definition::Building * value) {
    row->SetReplacementBuildingReference(value);
}

// Linux XP2 RVA 0x21ed980
GameCore::Definition::BuildingReplace * BuildingReplaceCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2226c40
    auto* row = new BuildingReplace();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetCivUniqueBuildingType(query->GetText(1));
    row->SetReplacesBuildingType(query->GetText(2));
    return row;
}

// Linux XP2 RVA 0x21eda40
void ResolveReferences_BuildingReplaceBaseBuildingReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BuildingReplaceCollection & rows, const GameCore::Definition::BuildingCollection & targets) {
    BuildingReplaceBaseBuildingReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21eda50
void ResolveReferences_BuildingReplaceReplacementBuildingReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BuildingReplaceCollection & rows, const GameCore::Definition::BuildingCollection & targets) {
    BuildingReplaceReplacementBuildingReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BuildingReplace.parts/BuildingReplace.auto.inl"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21ed920
void BuildingReplace::SetCivUniqueBuildingType(const char * civUniqueBuildingType) {
    if (civUniqueBuildingType) {
        m_CivUniqueBuildingType = civUniqueBuildingType;
        m_CivUniqueBuildingTypeHash = GameCore::Utilities::MakeHash(civUniqueBuildingType);
    } else {
        m_CivUniqueBuildingType.Empty();
        m_CivUniqueBuildingTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21ed960
void BuildingReplace::SetReplacesBuildingType(const char * replacesBuildingType) {
    if (replacesBuildingType) {
        m_ReplacesBuildingType = replacesBuildingType;
    } else {
        m_ReplacesBuildingType.Empty();
    }
}

// Linux XP2 RVA 0x21eda20
const char * BuildingReplaceCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from BuildingReplaces";
}

// Linux XP2 RVA 0x21eda30
const char * BuildingReplaceCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CivUniqueBuildingType, ReplacesBuildingType FROM BuildingReplaces ORDER BY rowid";
}

} // namespace GameCore::Definition
