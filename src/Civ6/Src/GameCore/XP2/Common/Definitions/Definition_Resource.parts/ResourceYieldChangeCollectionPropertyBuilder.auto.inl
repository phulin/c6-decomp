#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/ResourceYieldChangeCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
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
