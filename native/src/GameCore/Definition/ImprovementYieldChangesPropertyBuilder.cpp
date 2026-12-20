#include <utility>
#include "GameCore/Definition/ImprovementYieldChangesPropertyBuilder.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Improvement_YieldChange.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2298630
const char * ImprovementYieldChangesPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Improvement_YieldChanges as T1 "
           "inner join Improvements as T2 on T2.ImprovementType = T1.ImprovementType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x22986c0
void ImprovementYieldChangesPropertyBuilder::AssignProperty(Improvement * improvement, Improvement_YieldChangeReferenceCollection && yieldChanges) {
    improvement->SetYieldChanges(std::move(yieldChanges));
}

} // namespace GameCore::Definition
