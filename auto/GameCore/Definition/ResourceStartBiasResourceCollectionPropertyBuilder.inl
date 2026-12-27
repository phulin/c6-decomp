#pragma once
#include "GameCore/Definition/ResourceStartBiasResourceCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/Resource.hpp"
namespace GameCore::Definition {
inline const char * ResourceStartBiasResourceCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from StartBiasResources as T1 "
           "inner join Resources as T2 on T2.ResourceType = T1.ResourceType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void ResourceStartBiasResourceCollectionPropertyBuilder::AssignProperty(Resource * resource, StartBiasResourceReferenceCollection && startBiasResourceCollection) {
    resource->SetStartBiasResourceCollection(std::move(startBiasResourceCollection));
}
}
