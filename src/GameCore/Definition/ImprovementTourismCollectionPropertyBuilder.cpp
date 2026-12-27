#include <utility>
#include "GameCore/Definition/ImprovementTourismCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Improvement_Tourism.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2297770
const char * ImprovementTourismCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Improvement_Tourism as T1 "
           "inner join Improvements as T2 on T2.ImprovementType = T1.ImprovementType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x2297780
void ImprovementTourismCollectionPropertyBuilder::AssignProperty(Improvement * improvement, Improvement_TourismReferenceCollection && tourismCollection) {
    improvement->SetTourismCollection(std::move(tourismCollection));
}

} // namespace GameCore::Definition
