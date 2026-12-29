#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_Harvest.h"
namespace GameCore::Definition {
inline const char * Resource_HarvestCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Resource_Harvests";
}
}
namespace GameCore::Definition {
inline const char * Resource_HarvestCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Amount, PrereqTech, ResourceType, YieldType FROM Resource_Harvests ORDER BY rowid";
}
}
