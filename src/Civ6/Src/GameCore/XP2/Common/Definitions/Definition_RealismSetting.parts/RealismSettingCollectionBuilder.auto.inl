#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RealismSetting.h"
namespace GameCore::Definition {
inline const char * RealismSettingCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from RealismSettings";
}
}
namespace GameCore::Definition {
inline const char * RealismSettingCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, ClimateChangePoints, ExtraRange, Name, PercentVolcanoesActive, RealismSettingType FROM"
           " RealismSettings ORDER BY rowid";
}
}
