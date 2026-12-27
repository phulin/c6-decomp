#pragma once
#include "GameCore/Definition/HappinessCollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * HappinessCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Happinesses";
}
}
namespace GameCore::Definition {
inline const char * HappinessCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, GrowthModifier, HappinessType, MaximumAmenityScore, MinimumAmenityScore, Name, "
           "NonFoodYieldModifier, RebellionPoints FROM Happinesses ORDER BY rowid";
}
}
