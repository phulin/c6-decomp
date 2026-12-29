#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ResourceIndustry.h"
namespace GameCore::Definition {
inline const char * ResourceIndustryCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from ResourceIndustries";
}
}
namespace GameCore::Definition {
inline const char * ResourceIndustryCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, ResourceEffect, ResourceEffectTExt, ResourceType FROM ResourceIndustries ORDER BY "
           "rowid";
}
}
