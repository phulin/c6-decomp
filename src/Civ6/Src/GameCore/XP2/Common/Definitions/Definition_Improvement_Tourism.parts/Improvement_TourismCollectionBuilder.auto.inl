#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_Tourism.h"
namespace GameCore::Definition {
inline const char * Improvement_TourismCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Improvement_Tourism";
}
}
namespace GameCore::Definition {
inline const char * Improvement_TourismCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, ImprovementType, PrereqCivic, PrereqTech, ScalingFactor, TourismSource FROM "
           "Improvement_Tourism ORDER BY rowid";
}
}
