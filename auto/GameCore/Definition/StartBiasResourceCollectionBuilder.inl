#pragma once
#include "GameCore/Definition/StartBiasResourceCollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * StartBiasResourceCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from StartBiasResources";
}
}
namespace GameCore::Definition {
inline const char * StartBiasResourceCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CivilizationType, ResourceType, Tier FROM StartBiasResources ORDER BY rowid";
}
}
