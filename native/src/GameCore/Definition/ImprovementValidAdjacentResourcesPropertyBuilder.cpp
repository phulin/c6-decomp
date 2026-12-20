#include "GameCore/Definition/ImprovementValidAdjacentResourcesPropertyBuilder.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Improvement_ValidAdjacentResource.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22977d0
const char * ImprovementValidAdjacentResourcesPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Improvement_ValidAdjacentResources as T1 "
           "inner join Improvements as T2 on T2.ImprovementType = T1.ImprovementType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

} // namespace GameCore::Definition
