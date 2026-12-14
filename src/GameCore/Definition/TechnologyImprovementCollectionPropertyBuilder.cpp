#include "GameCore/Definition/TechnologyImprovementCollectionPropertyBuilder.hpp"
#include "GameCore/Player/Techs.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2321fc0
const char* TechnologyImprovementCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Improvements as T1 "
           "inner join Technologies as T2 on T2.TechnologyType = T1.PrereqTech "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x2322000
void TechnologyImprovementCollectionPropertyBuilder::AssignProperty(
    Technology* row, ImprovementReferenceCollection&& value) {
    row->SetImprovementCollection(std::move(value));
}

} // namespace GameCore::Definition
