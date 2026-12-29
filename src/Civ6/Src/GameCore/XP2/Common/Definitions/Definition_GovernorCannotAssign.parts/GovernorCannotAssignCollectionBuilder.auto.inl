#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorCannotAssign.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorCannotAssign.h"
namespace GameCore::Definition {
inline const char * GovernorCannotAssignCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from GovernorsCannotAssign";
}
}
namespace GameCore::Definition {
inline const char * GovernorCannotAssignCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CannotAssign, GovernorType FROM GovernorsCannotAssign ORDER BY rowid";
}
}
