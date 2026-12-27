#pragma once
#include "GameCore/Definition/Improvement_BonusYieldChangePrereqTechReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Improvement_BonusYieldChange.hpp"
#include "GameCore/Definition/Technology.hpp"
namespace GameCore::Definition {
inline const char * Improvement_BonusYieldChangePrereqTechReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Technologies as T1 "
           "inner join Improvement_BonusYieldChanges as T2 on T2.PrereqTech = T1.TechnologyType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void Improvement_BonusYieldChangePrereqTechReferencePropertyBuilder::AssignProperty(GameCore::Definition::Improvement_BonusYieldChange * row, const GameCore::Definition::Technology * value) {
    row->SetPrereqTechReference(value);
}
}
