#include "GameCore/Definition/TechnologyImprovementTourismCollectionPropertyBuilder.hpp"
#include "GameCore/Player/Techs.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x23222e0
const char* TechnologyImprovementTourismCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Improvement_Tourism as T1 "
           "inner join Technologies as T2 on T2.TechnologyType = T1.PrereqTech "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x23222f0
void TechnologyImprovementTourismCollectionPropertyBuilder::AssignProperty(
    Technology* row, Improvement_TourismReferenceCollection&& value) {
    row->SetImprovementTourismCollection(std::move(value));
}

} // namespace GameCore::Definition
