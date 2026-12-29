#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Happiness.h"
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
