#pragma once
#include "GameCore/Definition/AiBuildSpecializationYieldReferencePropertyBuilder.hpp"
#include "GameCore/Definition/AiBuildSpecialization.hpp"
#include "GameCore/Definition/Yield.hpp"
namespace GameCore::Definition {
inline const char * AiBuildSpecializationYieldReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Yields as T1 "
           "inner join AiBuildSpecializations as T2 on T2.BuildingYield = T1.YieldType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void AiBuildSpecializationYieldReferencePropertyBuilder::AssignProperty(GameCore::Definition::AiBuildSpecialization * row, const GameCore::Definition::Yield * value) {
    row->SetYieldReference(value);
}
}
