#pragma once
#include "GameCore/Definition/ResourceImprovementAdjacentResourceCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/Resource.hpp"
namespace GameCore::Definition {
inline const char * ResourceImprovementAdjacentResourceCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Improvement_ValidAdjacentResources as T1 "
           "inner join Resources as T2 on T2.ResourceType = T1.ResourceType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void ResourceImprovementAdjacentResourceCollectionPropertyBuilder::AssignProperty(Resource * resource, Improvement_ValidAdjacentResourceReferenceCollection && improvementAdjacentResourceCollection) {
    resource->SetImprovementAdjacentResourceCollection(std::move(improvementAdjacentResourceCollection));
}
}
