#pragma once
#include "GameCore/Definition/Improvement_ValidResourceCollectionBuilder.hpp"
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
