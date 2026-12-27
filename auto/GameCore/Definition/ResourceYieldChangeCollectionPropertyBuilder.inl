#pragma once
#include "GameCore/Definition/ResourceYieldChangeCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/Resource.hpp"
namespace GameCore::Definition {
inline const char * ResourceYieldChangeCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Resource_YieldChanges as T1 "
           "inner join Resources as T2 on T2.ResourceType = T1.ResourceType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void ResourceYieldChangeCollectionPropertyBuilder::AssignProperty(Resource * resource, Resource_YieldChangeReferenceCollection && yieldChangeCollection) {
    resource->SetYieldChangeCollection(std::move(yieldChangeCollection));
}
}
