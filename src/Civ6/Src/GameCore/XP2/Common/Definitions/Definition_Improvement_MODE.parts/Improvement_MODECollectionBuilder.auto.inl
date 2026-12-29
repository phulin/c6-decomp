#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_MODE.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_MODE.h"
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
