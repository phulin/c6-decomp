#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidResource.h"
namespace GameCore::Definition {
inline const char * Improvement_ValidResourceCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Improvement_ValidResources";
}
}
namespace GameCore::Definition {
inline const char * Improvement_ValidResourceCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, ImprovementType, MustRemoveFeature, ResourceType FROM Improvement_ValidResources ORDER"
           " BY rowid";
}
}
