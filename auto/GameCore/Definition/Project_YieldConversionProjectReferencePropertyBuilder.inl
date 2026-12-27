#pragma once
#include "GameCore/Definition/Project_YieldConversionProjectReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/Project_YieldConversion.hpp"
namespace GameCore::Definition {
inline const char * Project_YieldConversionProjectReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Projects as T1 "
           "inner join Project_YieldConversions as T2 on T2.ProjectType = T1.ProjectType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void Project_YieldConversionProjectReferencePropertyBuilder::AssignProperty(GameCore::Definition::Project_YieldConversion * row, const GameCore::Definition::Project * value) {
    row->SetProjectReference(value);
}
}
