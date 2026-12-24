#include <utility>
#include "GameCore/Definition/ResourceStartBiasResourceCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definition/StartBiasResource.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x231fce0
const char * ResourceStartBiasResourceCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from StartBiasResources as T1 "
           "inner join Resources as T2 on T2.ResourceType = T1.ResourceType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x231fcf0
void ResourceStartBiasResourceCollectionPropertyBuilder::AssignProperty(Resource * resource, StartBiasResourceReferenceCollection && startBiasResourceCollection) {
    resource->SetStartBiasResourceCollection(std::move(startBiasResourceCollection));
}

} // namespace GameCore::Definition
