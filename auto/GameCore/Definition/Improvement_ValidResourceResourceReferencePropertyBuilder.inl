#pragma once
#include "GameCore/Definition/Improvement_ValidResourceResourceReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Improvement_ValidResource.hpp"
#include "GameCore/Definition/Resource.hpp"
namespace GameCore::Definition {
inline const char * Improvement_ValidResourceResourceReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Resources as T1 "
           "inner join Improvement_ValidResources as T2 on T2.ResourceType = T1.ResourceType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void Improvement_ValidResourceResourceReferencePropertyBuilder::AssignProperty(GameCore::Definition::Improvement_ValidResource * row, const GameCore::Definition::Resource * value) {
    row->SetResourceReference(value);
}
}
