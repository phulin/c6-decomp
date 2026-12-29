#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AppealHousingChange.h"
namespace GameCore::Definition {
inline const char * AppealHousingChangeCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from AppealHousingChanges";
}
}
namespace GameCore::Definition {
inline const char * AppealHousingChangeCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AppealChange, Description, DistrictType, MinimumValue FROM AppealHousingChanges ORDER "
           "BY rowid";
}
}
