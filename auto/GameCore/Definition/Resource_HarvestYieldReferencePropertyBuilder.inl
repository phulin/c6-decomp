#pragma once
#include "GameCore/Definition/Resource_HarvestYieldReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Resource_Harvest.hpp"
#include "GameCore/Definition/Yield.hpp"
namespace GameCore::Definition {
inline const char * Resource_HarvestYieldReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Yields as T1 "
           "inner join Resource_Harvests as T2 on T2.YieldType = T1.YieldType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void Resource_HarvestYieldReferencePropertyBuilder::AssignProperty(GameCore::Definition::Resource_Harvest * row, const GameCore::Definition::Yield * value) {
    row->SetYieldReference(value);
}
}
