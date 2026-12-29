#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_BonusYieldChange.h"
namespace GameCore::Definition {
inline const char * Improvement_BonusYieldChangeCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Improvement_BonusYieldChanges";
}
}
namespace GameCore::Definition {
inline const char * Improvement_BonusYieldChangeCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, BonusYieldChange, Id, ImprovementType, PrereqCivic, PrereqTech, YieldType FROM "
           "Improvement_BonusYieldChanges ORDER BY rowid";
}
}
