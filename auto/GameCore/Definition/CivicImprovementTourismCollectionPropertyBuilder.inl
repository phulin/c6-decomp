#pragma once
#include "GameCore/Definition/CivicImprovementTourismCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/Civic.hpp"
namespace GameCore::Definition {
inline const char * CivicImprovementTourismCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Improvement_Tourism as T1 "
           "inner join Civics as T2 on T2.CivicType = T1.PrereqCivic "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void CivicImprovementTourismCollectionPropertyBuilder::AssignProperty(Civic * civic, Improvement_TourismReferenceCollection && improvementTourismCollection) {
    civic->SetImprovementTourismCollection(std::move(improvementTourismCollection));
}
}
