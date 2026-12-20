#include <utility>
#include "GameCore/Definition/ResourceImprovementAdjacentResourceCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/Improvement_ValidAdjacentResource.hpp"
#include "GameCore/Definition/Resource.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x231fbf0
const char * ResourceImprovementAdjacentResourceCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Improvement_ValidAdjacentResources as T1 "
           "inner join Resources as T2 on T2.ResourceType = T1.ResourceType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x231fc00
void ResourceImprovementAdjacentResourceCollectionPropertyBuilder::AssignProperty(Resource * resource, Improvement_ValidAdjacentResourceReferenceCollection && improvementAdjacentResourceCollection) {
    resource->SetImprovementAdjacentResourceCollection(std::move(improvementAdjacentResourceCollection));
}

} // namespace GameCore::Definition
