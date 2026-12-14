#include "GameCore/Definition/ImprovementBonusYieldChangesPropertyBuilder.hpp"
#include "GameCore/Definition/improvement.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2297010
const char* ImprovementBonusYieldChangesPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Improvement_BonusYieldChanges as T1 "
           "inner join Improvements as T2 on T2.ImprovementType = T1.ImprovementType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x22970a0
void ImprovementBonusYieldChangesPropertyBuilder::AssignProperty(
    Improvement* row, Improvement_BonusYieldChangeReferenceCollection&& value) {
    row->SetBonusYieldChanges(std::move(value));
}

} // namespace GameCore::Definition
