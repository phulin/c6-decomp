#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/ResourceHarvestsPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
namespace GameCore::Definition {
inline const char * ResourceHarvestsPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Resource_Harvests as T1 "
           "inner join Resources as T2 on T2.ResourceType = T1.ResourceType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void ResourceHarvestsPropertyBuilder::AssignProperty(Resource * resource, Resource_HarvestReferenceCollection && harvests) {
    resource->SetHarvests(std::move(harvests));
}
}
