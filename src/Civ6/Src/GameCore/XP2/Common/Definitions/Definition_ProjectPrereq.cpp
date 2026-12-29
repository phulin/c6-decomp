#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ProjectPrereq.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class ProjectPrereqPrereqProjectReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::ProjectPrereqPrereqProjectReferencePropertyBuilder> {
public:
    // XP2 declaration 0x229b7d0
    static const char * GetPropertySql();
    // XP2 declaration 0x229b800
    static void AssignProperty(GameCore::Definition::ProjectPrereq * projectPrereq, const GameCore::Definition::Project * prereqProjectReference);
};

inline const char * ProjectPrereqPrereqProjectReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Projects as T1 "
           "inner join ProjectPrereqs as T2 on T2.PrereqProjectType = T1.ProjectType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void ProjectPrereqPrereqProjectReferencePropertyBuilder::AssignProperty(GameCore::Definition::ProjectPrereq * row, const GameCore::Definition::Project * value) {
    row->SetPrereqProjectReference(value);
}

class ProjectPrereqProjectReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::ProjectPrereqProjectReferencePropertyBuilder> {
public:
    // XP2 declaration 0x229b820
    static const char * GetPropertySql();
    // XP2 declaration 0x229b830
    static void AssignProperty(GameCore::Definition::ProjectPrereq * projectPrereq, const GameCore::Definition::Project * projectReference);
};

inline const char * ProjectPrereqProjectReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Projects as T1 "
           "inner join ProjectPrereqs as T2 on T2.ProjectType = T1.ProjectType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void ProjectPrereqProjectReferencePropertyBuilder::AssignProperty(GameCore::Definition::ProjectPrereq * row, const GameCore::Definition::Project * value) {
    row->SetProjectReference(value);
}

// Linux XP2 RVA 0x2206740
GameCore::Definition::ProjectPrereq * ProjectPrereqCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2242d60
    auto* row = new ProjectPrereq();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetMinimumPlayerInstances(query->GetInt(1));
    row->SetPrereqProjectType(query->GetText(2));
    row->SetProjectType(query->GetText(3));
    return row;
}

// Linux XP2 RVA 0x2206820
void ResolveReferences_ProjectPrereqPrereqProjectReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::ProjectPrereqCollection & rows, const GameCore::Definition::ProjectCollection & targets) {
    ProjectPrereqPrereqProjectReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2206830
void ResolveReferences_ProjectPrereqProjectReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::ProjectPrereqCollection & rows, const GameCore::Definition::ProjectCollection & targets) {
    ProjectPrereqProjectReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ProjectPrereq.parts/ProjectPrereq.auto.inl"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2206700
void ProjectPrereq::SetPrereqProjectType(const char * prereqProjectType) {
    if (prereqProjectType) {
        m_PrereqProjectType = prereqProjectType;
    } else {
        m_PrereqProjectType.Empty();
    }
}

// Linux XP2 RVA 0x2206720
void ProjectPrereq::SetProjectType(const char * projectType) {
    if (projectType) {
        m_ProjectType = projectType;
    } else {
        m_ProjectType.Empty();
    }
}

// Linux XP2 RVA 0x2206800
const char * ProjectPrereqCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from ProjectPrereqs";
}

// Linux XP2 RVA 0x2206810
const char * ProjectPrereqCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, MinimumPlayerInstances, PrereqProjectType, ProjectType FROM ProjectPrereqs ORDER BY "
           "rowid";
}

} // namespace GameCore::Definition
