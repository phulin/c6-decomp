#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonIndividual.parts/GreatPersonIndividualGreatPersonClassReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonIndividual.h"
namespace GameCore::Definition {
inline const char * GreatPersonIndividualGreatPersonClassReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from GreatPersonClasses as T1 "
           "inner join GreatPersonIndividuals as T2 on T2.GreatPersonClassType = T1.GreatPersonClassType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void GreatPersonIndividualGreatPersonClassReferencePropertyBuilder::AssignProperty(GameCore::Definition::GreatPersonIndividual * row, const GameCore::Definition::GreatPersonClass * value) {
    row->SetGreatPersonClassReference(value);
}
}
