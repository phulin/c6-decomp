#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidResource.parts/Improvement_ValidResourceImprovementReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidResource.h"
namespace GameCore::Definition {
inline const char * Improvement_ValidResourceImprovementReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Improvements as T1 "
           "inner join Improvement_ValidResources as T2 on T2.ImprovementType = T1.ImprovementType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void Improvement_ValidResourceImprovementReferencePropertyBuilder::AssignProperty(GameCore::Definition::Improvement_ValidResource * row, const GameCore::Definition::Improvement * value) {
    row->SetImprovementReference(value);
}
}
