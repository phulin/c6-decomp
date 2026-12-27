#pragma once
#include "GameCore/Definition/BoostHandlerBoostTypeReferencePropertyBuilder.hpp"
#include "GameCore/Definition/BoostHandler.hpp"
#include "GameCore/Definition/BoostName.hpp"
namespace GameCore::Definition {
inline const char * BoostHandlerBoostTypeReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from BoostNames as T1 "
           "inner join BoostHandlers as T2 on T2.TechBoostType = T1.BoostType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void BoostHandlerBoostTypeReferencePropertyBuilder::AssignProperty(GameCore::Definition::BoostHandler * row, const GameCore::Definition::BoostName * value) {
    row->SetBoostTypeReference(value);
}
}
