#pragma once
#include "GameCore/Definition/NamedLakeCivilizationNamedLakeReferencePropertyBuilder.hpp"
#include "GameCore/Definition/NamedLake.hpp"
#include "GameCore/Definition/NamedLakeCivilization.hpp"
namespace GameCore::Definition {
inline const char * NamedLakeCivilizationNamedLakeReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from NamedLakes as T1 "
           "inner join NamedLakeCivilizations as T2 on T2.NamedLakeType = T1.NamedLakeType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void NamedLakeCivilizationNamedLakeReferencePropertyBuilder::AssignProperty(GameCore::Definition::NamedLakeCivilization * row, const GameCore::Definition::NamedLake * value) {
    row->SetNamedLakeReference(value);
}
}
