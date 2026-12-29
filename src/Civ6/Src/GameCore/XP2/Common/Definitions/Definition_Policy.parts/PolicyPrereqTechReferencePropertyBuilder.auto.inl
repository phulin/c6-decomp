#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy.parts/PolicyPrereqTechReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
namespace GameCore::Definition {
inline const char * PolicyPrereqTechReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Technologies as T1 "
           "inner join Policies as T2 on T2.PrereqTech = T1.TechnologyType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void PolicyPrereqTechReferencePropertyBuilder::AssignProperty(GameCore::Definition::Policy * row, const GameCore::Definition::Technology * value) {
    row->SetPrereqTechReference(value);
}
}
