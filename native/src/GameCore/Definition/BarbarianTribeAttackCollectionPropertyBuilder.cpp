#include <utility>
#include "GameCore/Definition/BarbarianTribeAttackCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/BarbarianAttackForce.hpp"
#include "GameCore/Definition/BarbarianTribe.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2283370
const char * BarbarianTribeAttackCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from BarbarianAttackForces as T1 "
           "inner join BarbarianTribeForces as T2 on T2.AttackForceType = T1.AttackForceType "
           "inner join BarbarianTribes as T3 on T3.TribeType = T2.TribeType "
           "where T3.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x2283430
void BarbarianTribeAttackCollectionPropertyBuilder::AssignProperty(BarbarianTribe * barbarianTribe, BarbarianAttackForceReferenceCollection && attackCollection) {
    barbarianTribe->SetAttackCollection(std::move(attackCollection));
}

} // namespace GameCore::Definition
