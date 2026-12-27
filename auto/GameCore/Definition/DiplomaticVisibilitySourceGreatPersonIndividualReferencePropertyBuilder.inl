#pragma once
#include "GameCore/Definition/DiplomaticVisibilitySourceGreatPersonIndividualReferencePropertyBuilder.hpp"
#include "GameCore/Definition/DiplomaticVisibilitySource.hpp"
#include "GameCore/Definition/GreatPersonIndividual.hpp"
namespace GameCore::Definition {
inline const char * DiplomaticVisibilitySourceGreatPersonIndividualReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from GreatPersonIndividuals as T1 "
           "inner join DiplomaticVisibilitySources as T2 on T2.GreatPersonIndividualType = T1.GreatPersonIndividualType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void DiplomaticVisibilitySourceGreatPersonIndividualReferencePropertyBuilder::AssignProperty(GameCore::Definition::DiplomaticVisibilitySource * row, const GameCore::Definition::GreatPersonIndividual * value) {
    row->SetGreatPersonIndividualReference(value);
}
}
