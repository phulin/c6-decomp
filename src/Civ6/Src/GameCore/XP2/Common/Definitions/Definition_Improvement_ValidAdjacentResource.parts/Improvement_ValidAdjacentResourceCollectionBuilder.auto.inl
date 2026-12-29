#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidAdjacentResource.h"
namespace GameCore::Definition {
inline const char * Improvement_ValidAdjacentResourceCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Improvement_ValidAdjacentResources";
}
}
namespace GameCore::Definition {
inline const char * Improvement_ValidAdjacentResourceCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, ImprovementType, ResourceType FROM Improvement_ValidAdjacentResources ORDER BY rowid";
}
}
