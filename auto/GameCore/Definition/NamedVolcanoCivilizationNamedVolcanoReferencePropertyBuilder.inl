#pragma once
#include "GameCore/Definition/NamedVolcanoCivilizationNamedVolcanoReferencePropertyBuilder.hpp"
#include "GameCore/Definition/NamedVolcano.hpp"
#include "GameCore/Definition/NamedVolcanoCivilization.hpp"
namespace GameCore::Definition {
inline const char * NamedVolcanoCivilizationNamedVolcanoReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from NamedVolcanoes as T1 "
           "inner join NamedVolcanoCivilizations as T2 on T2.NamedVolcanoType = T1.NamedVolcanoType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void NamedVolcanoCivilizationNamedVolcanoReferencePropertyBuilder::AssignProperty(GameCore::Definition::NamedVolcanoCivilization * row, const GameCore::Definition::NamedVolcano * value) {
    row->SetNamedVolcanoReference(value);
}
}
