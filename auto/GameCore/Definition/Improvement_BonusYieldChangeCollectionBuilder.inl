#pragma once
#include "GameCore/Definition/Improvement_BonusYieldChangeCollectionBuilder.hpp"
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
