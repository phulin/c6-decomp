#include <utility>
#include "GameCore/Definition/ImprovementValidResourcesPropertyBuilder.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Improvement_ValidResource.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2298280
const char * ImprovementValidResourcesPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Improvement_ValidResources as T1 "
           "inner join Improvements as T2 on T2.ImprovementType = T1.ImprovementType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x2298310
void ImprovementValidResourcesPropertyBuilder::AssignProperty(Improvement * improvement, Improvement_ValidResourceReferenceCollection && validResources) {
    improvement->SetValidResources(std::move(validResources));
}

} // namespace GameCore::Definition
