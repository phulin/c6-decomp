#pragma once
#include "GameCore/Definition/DiplomaticVisibilitySourceTraitReferencePropertyBuilder.hpp"
#include "GameCore/Definition/DiplomaticVisibilitySource.hpp"
#include "GameCore/Definition/Trait.hpp"
namespace GameCore::Definition {
inline const char * DiplomaticVisibilitySourceTraitReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Traits as T1 "
           "inner join DiplomaticVisibilitySources as T2 on T2.TraitType = T1.TraitType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void DiplomaticVisibilitySourceTraitReferencePropertyBuilder::AssignProperty(GameCore::Definition::DiplomaticVisibilitySource * row, const GameCore::Definition::Trait * value) {
    row->SetTraitReference(value);
}
}
