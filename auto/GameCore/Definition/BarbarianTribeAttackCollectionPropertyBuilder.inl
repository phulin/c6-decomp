#pragma once
#include "GameCore/Definition/BarbarianTribeAttackCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/BarbarianTribe.hpp"
namespace GameCore::Definition {
inline const char * BarbarianTribeAttackCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from BarbarianAttackForces as T1 "
           "inner join BarbarianTribeForces as T2 on T2.AttackForceType = T1.AttackForceType "
           "inner join BarbarianTribes as T3 on T3.TribeType = T2.TribeType "
           "where T3.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void BarbarianTribeAttackCollectionPropertyBuilder::AssignProperty(BarbarianTribe * barbarianTribe, BarbarianAttackForceReferenceCollection && attackCollection) {
    barbarianTribe->SetAttackCollection(std::move(attackCollection));
}
}
