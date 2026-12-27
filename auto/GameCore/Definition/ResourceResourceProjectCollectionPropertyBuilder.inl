#pragma once
#include "GameCore/Definition/ResourceResourceProjectCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/Resource.hpp"
namespace GameCore::Definition {
inline const char * ResourceResourceProjectCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Projects as T1 "
           "inner join Resources as T2 on T2.ResourceType = T1.PrereqResource "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void ResourceResourceProjectCollectionPropertyBuilder::AssignProperty(Resource * resource, ProjectReferenceCollection && resourceProjectCollection) {
    resource->SetResourceProjectCollection(std::move(resourceProjectCollection));
}
}
