#include <utility>
#include "GameCore/Definition/ImprovementValidBuildUnitsPropertyBuilder.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Improvement_ValidBuildUnit.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2297ed0
const char * ImprovementValidBuildUnitsPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Improvement_ValidBuildUnits as T1 "
           "inner join Improvements as T2 on T2.ImprovementType = T1.ImprovementType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x2297f60
void ImprovementValidBuildUnitsPropertyBuilder::AssignProperty(Improvement * improvement, Improvement_ValidBuildUnitReferenceCollection && validBuildUnits) {
    improvement->SetValidBuildUnits(std::move(validBuildUnits));
}

} // namespace GameCore::Definition
