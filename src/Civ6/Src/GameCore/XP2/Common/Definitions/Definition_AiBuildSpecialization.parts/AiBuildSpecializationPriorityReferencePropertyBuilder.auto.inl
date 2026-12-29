#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiBuildSpecialization.parts/AiBuildSpecializationPriorityReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiBuildSpecialization.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
namespace GameCore::Definition {
inline const char * AiBuildSpecializationPriorityReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Yields as T1 "
           "inner join AiBuildSpecializations as T2 on T2.PrioritizationYield = T1.YieldType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void AiBuildSpecializationPriorityReferencePropertyBuilder::AssignProperty(GameCore::Definition::AiBuildSpecialization * row, const GameCore::Definition::Yield * value) {
    row->SetPriorityReference(value);
}
}
