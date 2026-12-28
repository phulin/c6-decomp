#pragma once
#include "GameCore/Definition/Improvement_MODECollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Improvement_MODE.hpp"
namespace GameCore::Definition {
inline const char * Improvement_MODECollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Improvements_MODE";
}
}
namespace GameCore::Definition {
inline const char * Improvement_MODECollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Corporation, ImprovementType, Industry FROM Improvements_MODE ORDER BY rowid";
}
}
