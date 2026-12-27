#pragma once
#include "GameCore/Definition/ResourceStrategicUnitCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/Resource.hpp"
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
