#pragma once
#include "GameCore/Definition/Resource_ConsumptionTechnologyReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Resource_Consumption.hpp"
#include "GameCore/Definition/Technology.hpp"
namespace GameCore::Definition {
inline const char * Resource_ConsumptionTechnologyReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Technologies as T1 "
           "inner join Resource_Consumption as T2 on T2.ObsoleteTech = T1.TechnologyType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void Resource_ConsumptionTechnologyReferencePropertyBuilder::AssignProperty(GameCore::Definition::Resource_Consumption * row, const GameCore::Definition::Technology * value) {
    row->SetTechnologyReference(value);
}
}
