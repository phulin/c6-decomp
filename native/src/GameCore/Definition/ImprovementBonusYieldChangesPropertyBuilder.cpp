#include <utility>
#include "GameCore/Definition/ImprovementBonusYieldChangesPropertyBuilder.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Improvement_BonusYieldChange.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2297010
const char * ImprovementBonusYieldChangesPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Improvement_BonusYieldChanges as T1 "
           "inner join Improvements as T2 on T2.ImprovementType = T1.ImprovementType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x22970a0
void ImprovementBonusYieldChangesPropertyBuilder::AssignProperty(Improvement * improvement, Improvement_BonusYieldChangeReferenceCollection && bonusYieldChanges) {
    improvement->SetBonusYieldChanges(std::move(bonusYieldChanges));
}

} // namespace GameCore::Definition
