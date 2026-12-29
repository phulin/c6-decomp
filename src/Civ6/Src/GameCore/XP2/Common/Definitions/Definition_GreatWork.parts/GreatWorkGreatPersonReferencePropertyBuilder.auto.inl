#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.parts/GreatWorkGreatPersonReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonIndividual.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.h"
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
