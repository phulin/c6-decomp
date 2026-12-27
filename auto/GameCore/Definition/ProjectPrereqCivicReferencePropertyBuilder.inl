#pragma once
#include "GameCore/Definition/ProjectPrereqCivicReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/Project.hpp"
namespace GameCore::Definition {
inline const char * ProjectPrereqCivicReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Civics as T1 "
           "inner join Projects as T2 on T2.PrereqCivic = T1.CivicType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void ProjectPrereqCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::Project * row, const GameCore::Definition::Civic * value) {
    row->SetPrereqCivicReference(value);
}
}
