#pragma once
#include "GameCore/Definition/ResourceIndustryCollectionBuilder.hpp"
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
