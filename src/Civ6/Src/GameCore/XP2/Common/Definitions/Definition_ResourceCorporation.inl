#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ResourceCorporation.h"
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
