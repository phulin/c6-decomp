#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/ResourceStrategicUnitCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
namespace GameCore::Definition {
inline const char * ResourceStrategicUnitCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Units as T1 "
           "inner join Resources as T2 on T2.ResourceType = T1.StrategicResource "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void ResourceStrategicUnitCollectionPropertyBuilder::AssignProperty(Resource * resource, UnitReferenceCollection && strategicUnitCollection) {
    resource->SetStrategicUnitCollection(std::move(strategicUnitCollection));
}
}
