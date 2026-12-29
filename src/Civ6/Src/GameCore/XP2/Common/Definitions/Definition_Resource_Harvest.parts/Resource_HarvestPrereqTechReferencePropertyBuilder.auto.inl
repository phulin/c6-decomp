#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_Harvest.parts/Resource_HarvestPrereqTechReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_Harvest.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
namespace GameCore::Definition {
inline const char * Resource_HarvestPrereqTechReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Technologies as T1 "
           "inner join Resource_Harvests as T2 on T2.PrereqTech = T1.TechnologyType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void Resource_HarvestPrereqTechReferencePropertyBuilder::AssignProperty(GameCore::Definition::Resource_Harvest * row, const GameCore::Definition::Technology * value) {
    row->SetPrereqTechReference(value);
}
}
