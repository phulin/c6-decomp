#include <utility>
#include "GameCore/Definition/LeaderTraitCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/Leader.hpp"
#include "GameCore/Definition/Trait.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22997a0
const char * LeaderTraitCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Traits as T1 "
           "inner join LeaderTraits as T2 on T2.TraitType = T1.TraitType "
           "inner join Leaders as T3 on T3.LeaderType = T2.LeaderType "
           "where T3.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x22997b0
void LeaderTraitCollectionPropertyBuilder::AssignProperty(Leader * leader, TraitReferenceCollection && traitCollection) {
    leader->SetTraitCollection(std::move(traitCollection));
}

} // namespace GameCore::Definition
