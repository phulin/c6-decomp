#pragma once
#include "GameCore/Definition/BeliefBeliefClassTypeReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Belief.hpp"
#include "GameCore/Definition/BeliefClass.hpp"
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
