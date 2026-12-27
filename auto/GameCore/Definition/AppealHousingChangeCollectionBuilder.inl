#pragma once
#include "GameCore/Definition/AppealHousingChangeCollectionBuilder.hpp"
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
