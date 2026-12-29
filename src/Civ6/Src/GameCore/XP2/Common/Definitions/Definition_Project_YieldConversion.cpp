#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_YieldConversion.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class Project_YieldConversionProjectReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Project_YieldConversionProjectReferencePropertyBuilder> {
public:
    // XP2 declaration 0x229be20
    static const char * GetPropertySql();
    // XP2 declaration 0x229be50
    static void AssignProperty(GameCore::Definition::Project_YieldConversion * project_YieldConversion, const GameCore::Definition::Project * projectReference);
};

inline const char * Project_YieldConversionProjectReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Projects as T1 "
           "inner join Project_YieldConversions as T2 on T2.ProjectType = T1.ProjectType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void Project_YieldConversionProjectReferencePropertyBuilder::AssignProperty(GameCore::Definition::Project_YieldConversion * row, const GameCore::Definition::Project * value) {
    row->SetProjectReference(value);
}

class Project_YieldConversionYieldReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Project_YieldConversionYieldReferencePropertyBuilder> {
public:
    // XP2 declaration 0x229be70
    static const char * GetPropertySql();
    // XP2 declaration 0x229be80
    static void AssignProperty(GameCore::Definition::Project_YieldConversion * project_YieldConversion, const GameCore::Definition::Yield * yieldReference);
};

inline const char * Project_YieldConversionYieldReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Yields as T1 "
           "inner join Project_YieldConversions as T2 on T2.YieldType = T1.YieldType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void Project_YieldConversionYieldReferencePropertyBuilder::AssignProperty(GameCore::Definition::Project_YieldConversion * row, const GameCore::Definition::Yield * value) {
    row->SetYieldReference(value);
}

// Linux XP2 RVA 0x2207440
GameCore::Definition::Project_YieldConversion * Project_YieldConversionCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2243df0
    auto* row = new Project_YieldConversion();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetPercentOfProductionRate(query->GetInt(1));
    row->SetProjectType(query->GetText(2));
    row->SetYieldType(query->GetText(3));
    return row;
}

// Linux XP2 RVA 0x2207520
void ResolveReferences_Project_YieldConversionProjectReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Project_YieldConversionCollection & rows, const GameCore::Definition::ProjectCollection & targets) {
    Project_YieldConversionProjectReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2207530
void ResolveReferences_Project_YieldConversionYieldReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Project_YieldConversionCollection & rows, const GameCore::Definition::YieldCollection & targets) {
    Project_YieldConversionYieldReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_YieldConversion.parts/Project_YieldConversion.auto.inl"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2207400
void Project_YieldConversion::SetProjectType(const char * projectType) {
    if (projectType) {
        m_ProjectType = projectType;
    } else {
        m_ProjectType.Empty();
    }
}

// Linux XP2 RVA 0x2207420
void Project_YieldConversion::SetYieldType(const char * yieldType) {
    if (yieldType) {
        m_YieldType = yieldType;
    } else {
        m_YieldType.Empty();
    }
}

// Linux XP2 RVA 0x2207500
const char * Project_YieldConversionCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Project_YieldConversions";
}

// Linux XP2 RVA 0x2207510
const char * Project_YieldConversionCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, PercentOfProductionRate, ProjectType, YieldType FROM Project_YieldConversions ORDER BY"
           " rowid";
}

} // namespace GameCore::Definition
