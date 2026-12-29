#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CorporationName.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CorporationName.h"
namespace GameCore::Definition {
inline const char * CorporationNameCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from CorporationNames";
}
}
namespace GameCore::Definition {
inline const char * CorporationNameCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, ID, NameType, TextKey FROM CorporationNames ORDER BY rowid";
}
}
