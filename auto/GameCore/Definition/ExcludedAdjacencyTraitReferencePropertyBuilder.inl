#pragma once
#include "GameCore/Definition/ExcludedAdjacencyTraitReferencePropertyBuilder.hpp"
#include "GameCore/Definition/ExcludedAdjacency.hpp"
#include "GameCore/Definition/Trait.hpp"
namespace GameCore::Definition {
inline const char * ExcludedAdjacencyTraitReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Traits as T1 "
           "inner join ExcludedAdjacencies as T2 on T2.TraitType = T1.TraitType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void ExcludedAdjacencyTraitReferencePropertyBuilder::AssignProperty(GameCore::Definition::ExcludedAdjacency * row, const GameCore::Definition::Trait * value) {
    row->SetTraitReference(value);
}
}
