#pragma once
#include "GameCore/Definition/GreatWorkGreatPersonReferencePropertyBuilder.hpp"
#include "GameCore/Definition/GreatPersonIndividual.hpp"
#include "GameCore/Definition/GreatWork.hpp"
namespace GameCore::Definition {
inline const char * GreatWorkGreatPersonReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from GreatPersonIndividuals as T1 "
           "inner join GreatWorks as T2 on T2.GreatPersonIndividualType = T1.GreatPersonIndividualType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void GreatWorkGreatPersonReferencePropertyBuilder::AssignProperty(GameCore::Definition::GreatWork * row, const GameCore::Definition::GreatPersonIndividual * value) {
    row->SetGreatPersonReference(value);
}
}
