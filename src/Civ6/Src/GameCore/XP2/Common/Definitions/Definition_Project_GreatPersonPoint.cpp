#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_GreatPersonPoint.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/Project_GreatPersonPoint.cpp.h"
#include "au/GameCore/Definition/Project_GreatPersonPointCollectionBuilder.cpp.h"
#include "au/GameCore/Definition/Project_GreatPersonPointGreatPersonClassReferencePropertyBuilder.cpp.h"
#include "au/GameCore/Definition/Project_GreatPersonPointProjectReferencePropertyBuilder.cpp.h"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class Project_GreatPersonPointGreatPersonClassReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Project_GreatPersonPointGreatPersonClassReferencePropertyBuilder> {
public:
    // XP2 declaration 0x229b8e0
    static const char * GetPropertySql();
    // XP2 declaration 0x229b910
    static void AssignProperty(GameCore::Definition::Project_GreatPersonPoint * project_GreatPersonPoint, const GameCore::Definition::GreatPersonClass * greatPersonClassReference);
};

inline const char * Project_GreatPersonPointGreatPersonClassReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from GreatPersonClasses as T1 "
           "inner join Project_GreatPersonPoints as T2 on T2.GreatPersonClassType = T1.GreatPersonClassType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void Project_GreatPersonPointGreatPersonClassReferencePropertyBuilder::AssignProperty(GameCore::Definition::Project_GreatPersonPoint * row, const GameCore::Definition::GreatPersonClass * value) {
    row->SetGreatPersonClassReference(value);
}

class Project_GreatPersonPointProjectReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Project_GreatPersonPointProjectReferencePropertyBuilder> {
public:
    // XP2 declaration 0x229b930
    static const char * GetPropertySql();
    // XP2 declaration 0x229b940
    static void AssignProperty(GameCore::Definition::Project_GreatPersonPoint * project_GreatPersonPoint, const GameCore::Definition::Project * projectReference);
};

inline const char * Project_GreatPersonPointProjectReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Projects as T1 "
           "inner join Project_GreatPersonPoints as T2 on T2.ProjectType = T1.ProjectType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void Project_GreatPersonPointProjectReferencePropertyBuilder::AssignProperty(GameCore::Definition::Project_GreatPersonPoint * row, const GameCore::Definition::Project * value) {
    row->SetProjectReference(value);
}

// Linux XP2 RVA 0x2206a20
GameCore::Definition::Project_GreatPersonPoint * Project_GreatPersonPointCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2243250
    auto* row = new Project_GreatPersonPoint();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetGreatPersonClassType(query->GetText(1));
    row->SetPointProgressionModel(query->GetText(2));
    row->SetPointProgressionParam1(query->GetInt(3));
    row->SetPoints(query->GetInt(4));
    row->SetProjectType(query->GetText(5));
    return row;
}

// Linux XP2 RVA 0x2206b40
void ResolveReferences_Project_GreatPersonPointGreatPersonClassReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Project_GreatPersonPointCollection & rows, const GameCore::Definition::GreatPersonClassCollection & targets) {
    Project_GreatPersonPointGreatPersonClassReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2206b50
void ResolveReferences_Project_GreatPersonPointProjectReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Project_GreatPersonPointCollection & rows, const GameCore::Definition::ProjectCollection & targets) {
    Project_GreatPersonPointProjectReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

} // namespace GameCore::Definition
