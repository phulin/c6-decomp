#include "GameCore/Definition/BeliefBeliefClassTypeReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Belief.hpp"
#include "GameCore/Definition/BeliefClass.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2284050
const char * BeliefBeliefClassTypeReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from BeliefClasses as T1 "
           "inner join Beliefs as T2 on T2.BeliefClassType = T1.BeliefClassType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x22840e0
void BeliefBeliefClassTypeReferencePropertyBuilder::AssignProperty(GameCore::Definition::Belief * row, const GameCore::Definition::BeliefClass * value) {
    row->SetBeliefClassTypeReference(value);
}

} // namespace GameCore::Definition
