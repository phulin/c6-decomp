#pragma once
#include "GameCore/Definition/GreatPersonIndividualGreatWorkCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/GreatPersonIndividual.hpp"
namespace GameCore::Definition {
inline const char * GreatPersonIndividualGreatWorkCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from GreatWorks as T1 "
           "inner join GreatPersonIndividuals as T2 on T2.GreatPersonIndividualType = T1.GreatPersonIndividualType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void GreatPersonIndividualGreatWorkCollectionPropertyBuilder::AssignProperty(GreatPersonIndividual * greatPersonIndividual, GreatWorkReferenceCollection && greatWorkCollection) {
    greatPersonIndividual->SetGreatWorkCollection(std::move(greatWorkCollection));
}
}
