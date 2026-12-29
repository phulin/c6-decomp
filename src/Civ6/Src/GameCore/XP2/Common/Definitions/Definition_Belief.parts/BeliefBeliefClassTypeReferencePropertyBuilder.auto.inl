#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Belief.parts/BeliefBeliefClassTypeReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Belief.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BeliefClass.h"
namespace GameCore::Definition {
inline const char * BeliefBeliefClassTypeReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from BeliefClasses as T1 "
           "inner join Beliefs as T2 on T2.BeliefClassType = T1.BeliefClassType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void BeliefBeliefClassTypeReferencePropertyBuilder::AssignProperty(GameCore::Definition::Belief * row, const GameCore::Definition::BeliefClass * value) {
    row->SetBeliefClassTypeReference(value);
}
}
