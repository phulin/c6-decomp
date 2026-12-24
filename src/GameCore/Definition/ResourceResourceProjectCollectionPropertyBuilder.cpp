#include <utility>
#include "GameCore/Definition/ResourceResourceProjectCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/Resource.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x231fcb0
const char * ResourceResourceProjectCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Projects as T1 "
           "inner join Resources as T2 on T2.ResourceType = T1.PrereqResource "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x231fcc0
void ResourceResourceProjectCollectionPropertyBuilder::AssignProperty(Resource * resource, ProjectReferenceCollection && resourceProjectCollection) {
    resource->SetResourceProjectCollection(std::move(resourceProjectCollection));
}

} // namespace GameCore::Definition
