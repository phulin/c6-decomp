#pragma once
#include "GameCore/Definition/BoostBoostReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Boost.hpp"
#include "GameCore/Definition/BoostName.hpp"
namespace GameCore::Definition {
inline const char * BoostBoostReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from BoostNames as T1 "
           "inner join Boosts as T2 on T2.BoostClass = T1.BoostType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void BoostBoostReferencePropertyBuilder::AssignProperty(GameCore::Definition::Boost * row, const GameCore::Definition::BoostName * value) {
    row->SetBoostReference(value);
}
}
