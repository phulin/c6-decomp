#pragma once
#include "GameCore/Definition/HeroClassDiscoveryMinEraReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/HeroClass.hpp"
namespace GameCore::Definition {
inline const char * HeroClassDiscoveryMinEraReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Eras as T1 "
           "inner join HeroClasses as T2 on T2.DiscoveryMinEraType = T1.EraType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void HeroClassDiscoveryMinEraReferencePropertyBuilder::AssignProperty(GameCore::Definition::HeroClass * row, const GameCore::Definition::Era * value) {
    row->SetDiscoveryMinEraReference(value);
}
}
