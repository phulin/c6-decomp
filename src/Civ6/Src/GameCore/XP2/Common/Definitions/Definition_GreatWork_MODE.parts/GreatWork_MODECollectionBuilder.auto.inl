#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork_MODE.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork_MODE.h"
namespace GameCore::Definition {
inline const char * GreatWork_MODECollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from GreatWorks_MODE";
}
}
namespace GameCore::Definition {
inline const char * GreatWork_MODECollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, GreatWorkType, RequiredGovernor FROM GreatWorks_MODE ORDER BY rowid";
}
}
