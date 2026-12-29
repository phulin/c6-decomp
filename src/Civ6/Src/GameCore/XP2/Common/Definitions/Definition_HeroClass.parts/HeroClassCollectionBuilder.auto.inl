#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClass.h"
namespace GameCore::Definition {
inline const char * HeroClassCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from HeroClasses";
}
}
namespace GameCore::Definition {
inline const char * HeroClassCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, ArtifactGreatWorkType, CreationProjectType, Description, DiscoveryMinEraType, "
           "EpicGreatWorkType, HeroClassType, Name, UnitType FROM HeroClasses ORDER BY rowid";
}
}
