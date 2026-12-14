#include "GameCore/Definition/LeaderTraitCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/leader.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22997a0
const char* LeaderTraitCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Traits as T1 "
           "inner join LeaderTraits as T2 on T2.TraitType = T1.TraitType "
           "inner join Leaders as T3 on T3.LeaderType = T2.LeaderType "
           "where T3.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x22997b0
void LeaderTraitCollectionPropertyBuilder::AssignProperty(
    Leader* row, TraitReferenceCollection&& value) {
    row->SetTraitCollection(std::move(value));
}

} // namespace GameCore::Definition
