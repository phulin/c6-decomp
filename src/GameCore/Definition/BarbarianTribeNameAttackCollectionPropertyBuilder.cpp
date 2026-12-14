#include "GameCore/Definition/BarbarianTribeNameAttackCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/barbarian_tribe_name.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2283b20
const char* BarbarianTribeNameAttackCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from BarbarianAttackForces as T1 "
           "inner join BarbarianTribeForces as T2 on T2.AttackForceType = T1.AttackForceType "
           "inner join BarbarianTribeNames as T3 on T3.TribeNameType = T2.SpecificTribeType "
           "where T3.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x2283b50
void BarbarianTribeNameAttackCollectionPropertyBuilder::AssignProperty(
    BarbarianTribeName* row, BarbarianAttackForceReferenceCollection&& value) {
    row->SetAttackCollection(std::move(value));
}

} // namespace GameCore::Definition
