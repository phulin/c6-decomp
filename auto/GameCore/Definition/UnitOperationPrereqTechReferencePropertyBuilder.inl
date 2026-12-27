#pragma once
#include "GameCore/Definition/UnitOperationPrereqTechReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Definition/UnitOperation.hpp"
namespace GameCore::Definition {
inline const char * UnitOperationPrereqTechReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Technologies as T1 "
           "inner join UnitOperations as T2 on T2.PrereqTech = T1.TechnologyType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void UnitOperationPrereqTechReferencePropertyBuilder::AssignProperty(GameCore::Definition::UnitOperation * row, const GameCore::Definition::Technology * value) {
    row->SetPrereqTechReference(value);
}
}
