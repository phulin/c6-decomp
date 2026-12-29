#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/ResourceImprovementAdjacentResourceCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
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
