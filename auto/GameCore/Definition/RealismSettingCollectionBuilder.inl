#pragma once
#include "GameCore/Definition/RealismSettingCollectionBuilder.hpp"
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
