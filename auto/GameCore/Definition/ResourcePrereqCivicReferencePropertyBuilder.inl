#pragma once
#include "GameCore/Definition/ResourcePrereqCivicReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/Resource.hpp"
namespace GameCore::Definition {
inline const char * ResourcePrereqCivicReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Civics as T1 "
           "inner join Resources as T2 on T2.PrereqCivic = T1.CivicType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void ResourcePrereqCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::Resource * row, const GameCore::Definition::Civic * value) {
    row->SetPrereqCivicReference(value);
}
}
