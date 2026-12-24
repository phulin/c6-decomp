#include <utility>
#include "GameCore/Definition/CivicImprovementTourismCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/Improvement_Tourism.hpp"
#include "GameCore/Player/Culture.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22887c0
const char * CivicImprovementTourismCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Improvement_Tourism as T1 "
           "inner join Civics as T2 on T2.CivicType = T1.PrereqCivic "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x2288850
void CivicImprovementTourismCollectionPropertyBuilder::AssignProperty(Civic * civic, Improvement_TourismReferenceCollection && improvementTourismCollection) {
    civic->SetImprovementTourismCollection(std::move(improvementTourismCollection));
}

} // namespace GameCore::Definition
