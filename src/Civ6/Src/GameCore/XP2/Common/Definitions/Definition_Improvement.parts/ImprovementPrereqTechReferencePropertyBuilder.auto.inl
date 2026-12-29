#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementPrereqTechReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
namespace GameCore::Definition {
inline const char * ImprovementPrereqTechReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Technologies as T1 "
           "inner join Improvements as T2 on T2.PrereqTech = T1.TechnologyType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void ImprovementPrereqTechReferencePropertyBuilder::AssignProperty(GameCore::Definition::Improvement * row, const GameCore::Definition::Technology * value) {
    row->SetPrereqTechReference(value);
}
}
