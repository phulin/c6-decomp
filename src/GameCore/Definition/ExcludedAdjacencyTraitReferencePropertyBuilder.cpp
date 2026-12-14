#include "GameCore/Definition/ExcludedAdjacencyTraitReferencePropertyBuilder.hpp"
#include "GameCore/Definition/excluded_adjacency.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22927f0
const char* ExcludedAdjacencyTraitReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Traits as T1 "
           "inner join ExcludedAdjacencies as T2 on T2.TraitType = T1.TraitType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2292830
void ExcludedAdjacencyTraitReferencePropertyBuilder::AssignProperty(
    ExcludedAdjacency* row, const Trait* value) {
    row->SetTraitReference(value);
}

} // namespace GameCore::Definition
