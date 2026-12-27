#pragma once
#include "GameCore/Definition/NamedMountainCivilizationNamedMountainReferencePropertyBuilder.hpp"
#include "GameCore/Definition/NamedMountain.hpp"
#include "GameCore/Definition/NamedMountainCivilization.hpp"
namespace GameCore::Definition {
inline const char * NamedMountainCivilizationNamedMountainReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from NamedMountains as T1 "
           "inner join NamedMountainCivilizations as T2 on T2.NamedMountainType = T1.NamedMountainType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void NamedMountainCivilizationNamedMountainReferencePropertyBuilder::AssignProperty(GameCore::Definition::NamedMountainCivilization * row, const GameCore::Definition::NamedMountain * value) {
    row->SetNamedMountainReference(value);
}
}
