#include <utility>
#include "GameCore/Definition/BarbarianTribeNameAttackCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/BarbarianAttackForce.hpp"
#include "GameCore/Definition/BarbarianTribeName.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2283b20
const char * BarbarianTribeNameAttackCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from BarbarianAttackForces as T1 "
           "inner join BarbarianTribeForces as T2 on T2.AttackForceType = T1.AttackForceType "
           "inner join BarbarianTribeNames as T3 on T3.TribeNameType = T2.SpecificTribeType "
           "where T3.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x2283b50
void BarbarianTribeNameAttackCollectionPropertyBuilder::AssignProperty(BarbarianTribeName * barbarianTribeName, BarbarianAttackForceReferenceCollection && attackCollection) {
    barbarianTribeName->SetAttackCollection(std::move(attackCollection));
}

} // namespace GameCore::Definition
