#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiBuildSpecialization.h"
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
