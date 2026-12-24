#include <utility>
#include "GameCore/Definition/TraitModifierCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/Trait.hpp"
#include "GameCore/Definition/TraitModifier.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2323300
const char * TraitModifierCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from TraitModifiers as T1 "
           "inner join Traits as T2 on T2.TraitType = T1.TraitType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x2323390
void TraitModifierCollectionPropertyBuilder::AssignProperty(Trait * trait, TraitModifierReferenceCollection && modifierCollection) {
    trait->SetModifierCollection(std::move(modifierCollection));
}

} // namespace GameCore::Definition
