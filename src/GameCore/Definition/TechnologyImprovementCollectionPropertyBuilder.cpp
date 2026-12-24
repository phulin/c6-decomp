#include <utility>
#include "GameCore/Definition/TechnologyImprovementCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Player/Techs.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2321fc0
const char * TechnologyImprovementCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Improvements as T1 "
           "inner join Technologies as T2 on T2.TechnologyType = T1.PrereqTech "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x2322000
void TechnologyImprovementCollectionPropertyBuilder::AssignProperty(Technology * technology, ImprovementReferenceCollection && improvementCollection) {
    technology->SetImprovementCollection(std::move(improvementCollection));
}

} // namespace GameCore::Definition
