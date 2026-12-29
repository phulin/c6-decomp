#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/ResourceResourceProjectCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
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
