#pragma once
#include "GameCore/Definition/ResourceCorporationCollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * ResourceCorporationCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from ResourceCorporations";
}
}
namespace GameCore::Definition {
inline const char * ResourceCorporationCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, ResourceEffect, ResourceEffectTExt, ResourceType FROM ResourceCorporations ORDER BY "
           "rowid";
}
}
