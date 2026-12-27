#pragma once
#include "GameCore/Definition/AiBuildSpecializationCollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * AiBuildSpecializationCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from AiBuildSpecializations";
}
}
namespace GameCore::Definition {
inline const char * AiBuildSpecializationCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, BuildingYield, IncludeDefense, IncludeMilitaryUnits, IncludePopulation, "
           "IncludeTradeUnits, PrioritizationYield, PriorityOffset, SpecializationType FROM "
           "AiBuildSpecializations ORDER BY rowid";
}
}
