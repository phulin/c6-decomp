#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/ResourceStartBiasResourceCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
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
