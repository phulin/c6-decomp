#pragma once
#include "GameCore/Definition/TraitModifierCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/Trait.hpp"
namespace GameCore::Definition {
inline const char * TraitModifierCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from TraitModifiers as T1 "
           "inner join Traits as T2 on T2.TraitType = T1.TraitType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void TraitModifierCollectionPropertyBuilder::AssignProperty(Trait * trait, TraitModifierReferenceCollection && modifierCollection) {
    trait->SetModifierCollection(std::move(modifierCollection));
}
}
