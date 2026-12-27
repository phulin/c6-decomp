#pragma once
#include "GameCore/Definition/DiplomaticVisibilitySourcePrereqTechReferencePropertyBuilder.hpp"
#include "GameCore/Definition/DiplomaticVisibilitySource.hpp"
#include "GameCore/Definition/Technology.hpp"
namespace GameCore::Definition {
inline const char * DiplomaticVisibilitySourcePrereqTechReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Technologies as T1 "
           "inner join DiplomaticVisibilitySources as T2 on T2.PrereqTech = T1.TechnologyType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void DiplomaticVisibilitySourcePrereqTechReferencePropertyBuilder::AssignProperty(GameCore::Definition::DiplomaticVisibilitySource * row, const GameCore::Definition::Technology * value) {
    row->SetPrereqTechReference(value);
}
}
