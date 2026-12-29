#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_BonusYieldChange.parts/Improvement_BonusYieldChangePrereqTechReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_BonusYieldChange.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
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
